#if defined _player_disconnect_included
	#endinput
#endif
#define _player_disconnect_included

#include <YSI_Coding\y_hooks>

// The player leaves the server: the place to come back, the things in use, the saving.

// A kicked player, or one whose place is not trusted, comes back at the station
stock Leave_CheckPlace(playerid)
{
	new Float:distance = GetPlayerDistanceFromPoint(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	if(g_SpectateID[playerid] != -1)
	{
		Spectate_LoadPlace(playerid);
		distance = 0.0;
	}

	new bool:teleported = distance > g_LegalDistance[playerid];
	new bool:outside = g_OldPos[playerid][2] < 0.0 || g_OldPos[playerid][0] >= 20000.0 || g_OldPos[playerid][1] >= 20000.0;
	if(!teleported && !outside && g_PlayerInfo[playerid][pKicked] == 0) return;

	g_OldPos[playerid][0] = 1742.3113;
	g_OldPos[playerid][1] = -1860.0815;
	g_OldPos[playerid][2] = 13.5792;
	g_PlayerInfo[playerid][pVirtualWorld] = g_PlayerInfo[playerid][pInterior] = 0;
	g_PlayerInfo[playerid][pKicked] = 0;
}

static stock Leave_Casino(playerid)
{
	if(g_CasinoTableId[playerid] <= 0) return;
	if(g_StatusGame[playerid] > 0) Casino_FreeSeat(playerid);
	g_CasinoTableId[playerid] = g_StatusGame[playerid] = g_ObjectId[playerid] = g_CasinoSectorKey[playerid] = g_ObjectType[playerid] = 0;
}

static stock Leave_SaveVehicle(playerid)
{
	new vehicleid = g_PlayerInfo[playerid][pPLAYER_CAR], Float:health;
	if(vehicleid == 0) return;

	GetVehicleHealth(vehicleid, health);
	g_VehicleInfo[vehicleid][vehicleHealth] = (health < 250.0) ? 250.0 : health;
	mysql_vehicle_INVENTORY_ALL(vehicleid);
	g_PlayerInfo[playerid][pPLAYER_CAR] = 0;
}

static stock Leave_SaveHouse(playerid)
{
	new houseid = g_PlayerInfo[playerid][pHouse1], query[100];
	if(houseid == -1) return;

	format(query, sizeof(query), "UPDATE house SET Owned=%i,`Lock`=%i WHERE ID=%i", g_HouseInfo[houseid][hOwned], g_HouseInfo[houseid][hLock], g_HouseInfo[houseid][hID]);
	mysql_tquery(g_SQL, query, "", "");
}

// The unofficial jobs, the bus and the rented vehicle
static stock Leave_Jobs(playerid)
{
	new bool:working;
	for(new i; i < MAX_FOOT_JOBS; i++)
	{
		if(!g_PlayerUnofficialJob[playerid][i]) continue;
		g_PlayerUnofficialJob[playerid][i] = false;
		working = true;
	}
	if(working) DisablePlayerCheckpoint(playerid);
	if(g_TransportDuty[playerid] == 2) Bus_EndRoute(playerid);
	if(g_PlayerRentCar[playerid] != -1)
	{
		SetVehicleToRespawn_R(g_PlayerRentCar[playerid]);
		g_PlayerRentCar[playerid] = -1;
	}
}

static stock Leave_TellAdmins(playerid)
{
	new level = g_PlayerInfo[playerid][pAdminLevel], text[62];
	if(!g_HasAccess[playerid] || level <= 0 || level >= 6) return;

	format(text, sizeof(text), "[A%d][%i] %s покинул сервер", level, playerid, g_PlayerInfo[playerid][pName]);
	AdminMessage(text, COLOR_WHITE);
}

// Only for a player who has logged in
stock Leave_SaveAccount(playerid)
{
	Leave_Casino(playerid);
	g_CarryAnim[playerid] = g_PlayerInfo[playerid][pOnline] = 0;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	ResetCarInfo(playerid);
	GPS_OFF(playerid);

	g_PlayerInfo[playerid][pHygiene] = min(g_PlayerInfo[playerid][pHygiene], 100);
	g_PlayerInfo[playerid][pEat] = min(g_PlayerInfo[playerid][pEat], 100);
	g_PlayerInfo[playerid][pDrink] = min(g_PlayerInfo[playerid][pDrink], 100);
	g_PlayerInfo[playerid][pTotalDate] += g_Unix - g_PlayerInfo[playerid][pLoginDate];

	Leave_SaveVehicle(playerid);
	Leave_SaveHouse(playerid);
	Phone_Drop(playerid);
	Leave_Jobs(playerid);
	Leave_TellAdmins(playerid);

	if(g_PlayerInfo[playerid][pHealth] <= 0.0) // left while dying
	{
		g_Death[playerid] = g_Unix + 180;
		g_PlayerInfo[playerid][pHealth] = 100;
	}
	Account_Save(playerid);
}

// Those who were going to the player by a call: he has left or died
stock Missions_DropTarget(playerid)
{
	foreach(new i: Player)
	{
		if(g_WantedMission[i] != playerid) continue;
		GPS_OFF(i);
		SendClientMessage(i, COLOR_NEON_STAGE_4, "[!] Связь потеряна");
		g_WantedMission[i] = -1;
	}
}

static stock Leave_DestroyTextdraws(playerid, PlayerText:textdraws[], count)
{
	for(new i; i < count; i++)
	{
		PlayerTextDrawDestroy(playerid, textdraws[i]);
		textdraws[i] = PlayerText:INVALID_TEXT_DRAW;
	}
}

stock Leave_DestroyScreen(playerid)
{
	for(new i; i < sizeof(g_ZoneInfo); i++) GangZoneHideForPlayer(playerid, g_ZoneIDs[i]);
	TextDrawHideForPlayer(playerid, g_Textdrawsite);

	PlayerTextDrawDestroy(playerid, g_GuiAdminmenu[playerid]);
	g_GuiAdminmenu[playerid] = PlayerText:INVALID_TEXT_DRAW;
	Leave_DestroyTextdraws(playerid, g_GuiInfobox[playerid], sizeof(g_GuiInfobox[]));
	Leave_DestroyTextdraws(playerid, g_GuiSpeedometer[playerid], sizeof(g_GuiSpeedometer[]));
	Leave_DestroyTextdraws(playerid, g_GuiLoadmenu[playerid], sizeof(g_GuiLoadmenu[]));
	Leave_DestroyTextdraws(playerid, g_GuiInventory[playerid], sizeof(g_GuiInventory[]));
	Target_DestroyPanel(playerid);
	Auth_DestroyKeypad(playerid);
}

// The order matters: the account is saved before the values are cleared
hook OnPlayerDisconnect(playerid, reason)
{
	Leave_CheckPlace(playerid);
	g_PlayerInfo[playerid][pAntiAttack] = 0;
	Iter_Clear(g_OnPlayersStream[playerid]);
	Auth_DropUnfinished(playerid);
	if(g_PlayerInfo[playerid][pOnline]) Leave_SaveAccount(playerid);

	Taxi_OnDriverDisconnect(playerid);
	Missions_DropTarget(playerid);
	Leave_DestroyScreen(playerid);
	Player_Reset(playerid);
	Session_Renew(playerid);
	return 1;
}
