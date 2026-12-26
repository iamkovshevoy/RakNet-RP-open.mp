#if defined _player_disconnect_included
	#endinput
#endif
#define _player_disconnect_included

#include <YSI_Coding\y_hooks>

// The player leaves the server: the place to come back, the things in use, the saving.

// A kicked player, or one whose place is not trusted, comes back at the station
static stock LeaveCheckPlace(playerid)
{
	new Float:distance = GetPlayerDistanceFromPoint(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);

	if(g_spectate_id[playerid] != -1)
	{
		SpectateLoadPlace(playerid);
		distance = 0.0;
	}


	new bool:teleported = distance > g_legal_distance[playerid];
	new bool:outside = g_old_pos[playerid][2] < 0.0 || g_old_pos[playerid][0] >= 20000.0 || g_old_pos[playerid][1] >= 20000.0;

	if(!teleported && !outside && g_player_info[playerid][pi_kicked] == 0)
		return;


	g_old_pos[playerid][0] = 1742.3113;
	g_old_pos[playerid][1] = -1860.0815;
	g_old_pos[playerid][2] = 13.5792;
	g_player_info[playerid][pi_virtual_world] = g_player_info[playerid][pi_interior] = 0;
	g_player_info[playerid][pi_kicked] = 0;
}


static stock LeaveCasino(playerid)
{
	if(g_casino_table_id[playerid] <= 0)
		return;


	if(g_status_game[playerid] > 0)
		CasinoFreeSeat(playerid);


	g_casino_table_id[playerid] = g_status_game[playerid] = g_object_id[playerid] = g_casino_sector_key[playerid] = g_object_type[playerid] = 0;
}


static stock LeaveSaveVehicle(playerid)
{
	new
		vehicleid = g_player_info[playerid][pi_vehicleid],
		Float:health;

	if(vehicleid == 0)
		return;


	GetVehicleHealth(vehicleid, health);
	g_vehicle_info[vehicleid][vi_vehicle_health] = (health < 250.0) ? 250.0 : health;
	InventorySaveVehicle(vehicleid);
	g_player_info[playerid][pi_vehicleid] = 0;
}


static stock LeaveSaveHouse(playerid)
{
	new
		houseid = g_player_info[playerid][pi_house],
		query[119];

	if(houseid == -1)
		return;


	format(
		query,
		sizeof query,
		"UPDATE `"TBL_HOUSE"` SET `Owned` = '%i', `Lock` = '%i' WHERE `ID` = '%i'",
		g_house_info[houseid][hi_owned],
		g_house_info[houseid][hi_lock],
		g_house_info[houseid][hi_id]
	);
	mysql_tquery(g_sql, query, "", "");
}


// The unofficial jobs, the bus and the rented vehicle
static stock LeaveJobs(playerid)
{
	new bool:working;

	for(new i = 0; i < MAX_FOOT_JOBS; i++)
	{
		if(!g_player_unofficial_job[playerid][i])
			continue;


		g_player_unofficial_job[playerid][i] = false;
		working = true;
	}


	if(working)
		DisablePlayerCheckpoint(playerid);


	if(g_transport_duty[playerid] == 2)
		BusEndRoute(playerid);


	if(g_player_rent_car[playerid] != -1)
	{
		SetVehicleToRespawnEx(g_player_rent_car[playerid]);
		g_player_rent_car[playerid] = -1;
	}
}


static stock LeaveTellAdmins(playerid)
{
	new
		level = g_player_info[playerid][pi_admin_level],
		text[62];

	if(!g_has_access[playerid])
		return;


	if(level <= 0 || level >= 6)
		return;


	format(text, sizeof text, "[A%i][%i] %s покинул сервер", level, playerid, g_player_info[playerid][pi_name]);
	AdminMessage(text, COLOR_WHITE);
}


// Only for a player who has logged in
static stock LeaveSaveAccount(playerid)
{
	LeaveCasino(playerid);
	g_carry_anim[playerid] = g_player_info[playerid][pi_online] = 0;
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	ResetCarInfo(playerid);
	GpsStop(playerid);

	g_player_info[playerid][pi_hygiene] = min(g_player_info[playerid][pi_hygiene], 100);
	g_player_info[playerid][pi_eat] = min(g_player_info[playerid][pi_eat], 100);
	g_player_info[playerid][pi_drink] = min(g_player_info[playerid][pi_drink], 100);
	g_player_info[playerid][pi_total_date] += g_unix - g_player_info[playerid][pi_login_date];

	LeaveSaveVehicle(playerid);
	LeaveSaveHouse(playerid);
	PhoneDrop(playerid);
	LeaveJobs(playerid);
	LeaveTellAdmins(playerid);

	if(g_player_info[playerid][pi_health] <= 0.0) // left while dying
	{
		g_death[playerid] = g_unix + 180;
		g_player_info[playerid][pi_health] = 100;
	}


	CraftReturnItems(playerid);
	InventoryStoreSave(playerid); // the window could be open
	AccountSave(playerid);
}


// Those who were going to the player by a call: he has left or died
stock MissionsDropTarget(playerid)
{
	foreach(new i: Player)
	{
		if(g_wanted_mission[i] != playerid)
			continue;


		GpsStop(i);
		SendClientMessage(i, COLOR_INFO, "[!] Связь потеряна");
		g_wanted_mission[i] = -1;
	}
}


static stock LeaveDestroyTextdraws(playerid, PlayerText:textdraws[], count)
{
	for(new i = 0; i < count; i++)
	{
		PlayerTextDrawDestroy(playerid, textdraws[i]);
		textdraws[i] = PlayerText:INVALID_TEXT_DRAW;
	}
}


static stock LeaveDestroyScreen(playerid)
{
	for(new i = 0; i < sizeof g_zone_info; i++)
		GangZoneHideForPlayer(playerid, g_zone_ids[i]);


	TextDrawHideForPlayer(playerid, g_site_textdraw);

	PlayerTextDrawDestroy(playerid, g_gui_admin_menu[playerid]);
	g_gui_admin_menu[playerid] = PlayerText:INVALID_TEXT_DRAW;
	LeaveDestroyTextdraws(playerid, g_gui_infobox[playerid], sizeof g_gui_infobox[]);
	LeaveDestroyTextdraws(playerid, g_gui_speedometer[playerid], sizeof g_gui_speedometer[]);
	LeaveDestroyTextdraws(playerid, g_gui_loadmenu[playerid], sizeof g_gui_loadmenu[]);
	LeaveDestroyTextdraws(playerid, g_gui_inventory[playerid], sizeof g_gui_inventory[]);
	TargetDestroyPanel(playerid);
	AuthDestroyKeypad(playerid);
}


// The order matters: the account is saved before the values are cleared
hook OnPlayerDisconnect(playerid, reason)
{
	LeaveCheckPlace(playerid);
	g_player_info[playerid][pi_anti_attack] = 0;
	Iter_Clear(g_streamed_players[playerid]);
	AuthDropUnfinished(playerid);

	if(g_player_info[playerid][pi_online] != 0)
		LeaveSaveAccount(playerid);
	else
		AccountRelease(playerid);


	TaxiOnDriverDisconnect(playerid);
	MissionsDropTarget(playerid);
	LeaveDestroyScreen(playerid);
	PlayerReset(playerid);
	SessionRenew(playerid);


	return 1;
}
