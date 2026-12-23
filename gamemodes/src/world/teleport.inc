#if defined _world_teleport_included
	#endinput
#endif
#define _world_teleport_included

#include <YSI_Coding\y_hooks>

// Pickups at the doors of TELEPORTS.

stock Teleport_CreateAll()
{
	for(new i; i < sizeof(TELEPORTS); i++)
	{
		g_TeleportPickup[i] = CreateDynamicPickup(1318, 23, TELEPORTS[i][tFromX], TELEPORTS[i][tFromY], TELEPORTS[i][tFromZ], TELEPORTS[i][tFromWorld], TELEPORTS[i][tFromInterior]);
	}
}

// Returns -1 if the pickup is not a door. E_STREAMER_EXTRA_ID is not used: rakcheat keeps weapons there.
stock Teleport_Find(pickupid)
{
	for(new i; i < sizeof(TELEPORTS); i++)
	{
		if(g_TeleportPickup[i] == pickupid) return i;
	}
	return -1;
}

static stock bool:Teleport_CanEnter(playerid, TeleportAccess:access)
{
	new member = g_PlayerInfo[playerid][pMember];
	switch(access)
	{
		case ACCESS_ARMY_51:
		{
			if(member == 10) return true;
			SendClientMessage(playerid,COLOR_WARNING,"[!] Вход только для Армии 51");
		}
		case ACCESS_BARRACKS_PASS:
		{
			if(member == 10 || g_ArmyPass[playerid][1] != 0) return true;
			SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет пропуска в казармы");
		}
		case ACCESS_CARRIER_PASS:
		{
			if(member == 9 || g_ArmyPass[playerid][0] != 0) return true;
			SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет пропуска в авианосец");
		}
		case ACCESS_STATE_EMPLOYEE:
		{
			if(member != 0 && !(12 <= member <= 22)) return true;
			SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[Продавец] Вы не похожи на госслужащего");
		}
		case ACCESS_DRUG_DEN:
		{
			if(member == 0 || 17 <= member <= 20) return true;
			SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[Дилер] Ты не похож на мафиози, катись отсюда");
		}
		case ACCESS_WEAPON_LICENCE:
		{
			if(g_PlayerInfo[playerid][pWeaponWipe] != 0) return true;
			SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет лицензии на покупку оружия, посетите полицейский участок");
		}
		case ACCESS_NOT_HOMELESS:
		{
			if(SKIN_DATA[g_PlayerInfo[playerid][pSkin]][sWear] != 2) return true;
			SendClientMessage(playerid,COLOR_NEON_STAGE_1,"[Охрана] Вы не можете в таком виде войти в магазин");
		}
		case ACCESS_DRESSED, ACCESS_VIP_DRESSED:
		{
			if(access == ACCESS_VIP_DRESSED && g_PlayerInfo[playerid][pDonate_Rank] < 1) SendClientMessage(playerid,COLOR_NEON_STAGE_1,"[Охрана] Вход только для VIP персон");
			else if(SKIN_DATA[g_PlayerInfo[playerid][pSkin]][sWear] > 0) SendClientMessage(playerid,COLOR_NEON_STAGE_1,"[Охрана] Ты не можешь войти в таком виде, смени одежду");
			else return true;
		}
		default: return true;
	}
	return false;
}

static stock Teleport_DoAction(playerid, TeleportAction:action)
{
	switch(action)
	{
		case ACTION_NONE: return;
		case ACTION_REMOVE_CHECKPOINT: DisablePlayerCheckpoint(playerid);
		case ACTION_SCHOOL_DESK: SetPlayerCheckpoint(playerid,-2026.8046,-114.3426,1035.1719, 1.0);
		case ACTION_POLICE_DESK: SetPlayerCheckpoint(playerid,238.9918,79.9560,1005.0391, 1.0);
		case ACTION_POLICE_DESK_LV: SetPlayerCheckpoint(playerid,235.4622,165.7468,1003.0300, 1.0);
		case ACTION_JOB_CENTRE_DESK: SetPlayerCheckpoint(playerid,1490.2899,1305.8259,1093.2964, 1.5);
		case ACTION_BANK: g_AtmId[playerid] = 0;
		case ACTION_CASINO_ENTER:
		{
			SetPlayerTime(playerid, 23, 0);
			SetPlayerWeather(playerid, 7);
		}
		case ACTION_CASINO_LEAVE:
		{
			SetPlayerTime(playerid, g_Tmphour, g_Tmpminute);
			SetPlayerWeather(playerid, g_Tmpweather);
		}
		case ACTION_LEAVE_STUDIO:
		{
			if(g_CalledStudio[playerid] != 3) return;
			new string[46];
			format(string, sizeof(string), "%s покинул прямой эфир",g_PlayerInfo[playerid][pName]);
			FMessage(23,COLOR_NEWS,string);
			g_CalledStudio[playerid] = 0;
		}
		case ACTION_END_JOB:
		{
			if(!Job_IsOnFoot(playerid)) return;
			Job_ClearOnFoot(playerid);
			RemovePlayerAttachedObject_R(playerid,7);
			DisablePlayerCheckpoint(playerid);
		}
	}
}

stock Teleport_Use(playerid, index)
{
	if(!Teleport_CanEnter(playerid, TELEPORTS[index][tAccess])) return;

	SetPlayerVirtualWorld_R(playerid, TELEPORTS[index][tToWorld]);
	SetPlayerPos_R(playerid, TELEPORTS[index][tToX], TELEPORTS[index][tToY], TELEPORTS[index][tToZ]);
	SetPlayerFacingAngle(playerid, TELEPORTS[index][tToAngle]);
	SetPlayerInterior_R(playerid, TELEPORTS[index][tToInterior]);
	SetCameraBehindPlayer(playerid);

	if(TELEPORTS[index][tWarehouse] != KEEP_WAREHOUSE) g_FactionWarehouseId[playerid] = TELEPORTS[index][tWarehouse];
	Teleport_DoAction(playerid, TELEPORTS[index][tAction]);
}

hook OnPlayerPickUpDynamicPickup(playerid, pickupid)
{
	if(!g_PlayerInfo[playerid][pOnline] || g_PlayerInfo[playerid][pAFK] > 2) return 1;
	if(g_Shower[playerid] == 1) HidePlayerInventory(playerid);
	else if(g_Showerbuy[playerid] == 1) HidePlayerBuy(playerid);

	new Float:x, Float:y, Float:z;
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_X, x);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Y, y);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Z, z);
	if(!IsPlayerInRangeOfPoint(playerid, 2.0, x, y, z)) return 1;

	new teleport = Teleport_Find(pickupid);
	if(teleport != -1) Teleport_Use(playerid, teleport);
	else if(g_ArmyMaterialPickup[0] <= pickupid <= g_ArmyMaterialPickup[8]) Gang_TakeArmyMaterial(playerid);
	return 1;
}
