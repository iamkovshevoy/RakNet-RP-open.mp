#if defined _world_teleport_included
	#endinput
#endif
#define _world_teleport_included

#include <YSI_Coding\y_hooks>

// Pickups at the doors of TELEPORTS.

stock TeleportCreateAll()
{
	for(new i = 0; i < sizeof TELEPORTS; i++)
	{
		g_teleport_pickup[i] = CreateDynamicPickup(
			1318,
			23,
			TELEPORTS[i][tp_from_x],
			TELEPORTS[i][tp_from_y],
			TELEPORTS[i][tp_from_z],
			TELEPORTS[i][tp_from_world],
			TELEPORTS[i][tp_from_interior]
		);
	}
}


// Returns -1 if the pickup is not a door. E_STREAMER_EXTRA_ID is not used: rakcheat keeps weapons there.
static stock TeleportFind(pickupid)
{
	for(new i = 0; i < sizeof TELEPORTS; i++)
	{
		if(g_teleport_pickup[i] == pickupid)
			return i;
	}

	return -1;
}


static stock bool:TeleportCanEnter(playerid, E_TELEPORT_ACCESS:access)
{
	new member = g_player_info[playerid][pi_member];

	switch(access)
	{
		case ACCESS_ARMY_51:
		{
			if(member == 10)
				return true;


			SendClientMessage(playerid, COLOR_WARNING, "[!] Вход только для Армии 51");
		}

		case ACCESS_BARRACKS_PASS:
		{
			if(member == 10)
				return true;


			if(g_army_pass[playerid][1] != 0)
				return true;


			SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет пропуска в казармы");
		}

		case ACCESS_CARRIER_PASS:
		{
			if(member == 9)
				return true;


			if(g_army_pass[playerid][0] != 0)
				return true;


			SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет пропуска на авианосец");
		}

		case ACCESS_STATE_EMPLOYEE:
		{
			if(member != 0 && !(12 <= member <= 22))
				return true;


			SendClientMessage(playerid, COLOR_SUCCESS, "[Продавец] Вы не похожи на госслужащего");
		}

		case ACCESS_DRUG_DEN:
		{
			if(member == 0)
				return true;


			if(17 <= member <= 20)
				return true;


			SendClientMessage(playerid, COLOR_SUCCESS, "[Дилер] Ты не похож на мафиози, катись отсюда");
		}

		case ACCESS_WEAPON_LICENCE:
		{
			if(g_player_info[playerid][pi_weapon_wipe] != 0)
				return true;


			SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет лицензии на покупку оружия, посетите полицейский участок");
		}

		case ACCESS_NOT_HOMELESS:
		{
			if(SKIN_DATA[g_player_info[playerid][pi_skin]][sk_wear] != 2)
				return true;


			SendClientMessage(playerid, COLOR_SUCCESS, "[Охрана] Вы не можете в таком виде войти в магазин");
		}

		case ACCESS_DRESSED, ACCESS_VIP_DRESSED:
		{
			if(access == ACCESS_VIP_DRESSED && g_player_info[playerid][pi_donate_rank] < 1)
				SendClientMessage(playerid, COLOR_SUCCESS, "[Охрана] Вход только для VIP-персон");

			else if(SKIN_DATA[g_player_info[playerid][pi_skin]][sk_wear] > 0)
				SendClientMessage(playerid, COLOR_SUCCESS, "[Охрана] Ты не можешь войти в таком виде, смени одежду");

			else
				return true;
		}

		default:
			return true;
	}

	return false;
}


static stock TeleportDoAction(playerid, E_TELEPORT_ACTION:action)
{
	switch(action)
	{
		case ACTION_NONE:
			return;

		case ACTION_REMOVE_CHECKPOINT:
			DisablePlayerCheckpoint(playerid);

		case ACTION_SCHOOL_DESK:
			SetPlayerCheckpoint(playerid, -2026.8046, -114.3426, 1035.1719, 1.0);

		case ACTION_POLICE_DESK:
			SetPlayerCheckpoint(playerid, 238.9918, 79.9560, 1005.0391, 1.0);

		case ACTION_POLICE_DESK_LV:
			SetPlayerCheckpoint(playerid, 235.4622, 165.7468, 1003.0300, 1.0);

		case ACTION_JOB_CENTRE_DESK:
			SetPlayerCheckpoint(playerid, 1490.2899, 1305.8259, 1093.2964, 1.5);

		case ACTION_BANK:
			g_atm_id[playerid] = 0;

		case ACTION_CASINO_ENTER:
		{
			SetPlayerTime(playerid, 23, 0);
			SetPlayerWeather(playerid, 7);
		}

		case ACTION_CASINO_LEAVE:
		{
			SetPlayerTime(playerid, g_hour, g_minute);
			SetPlayerWeather(playerid, g_weather);
		}

		case ACTION_LEAVE_STUDIO:
		{
			if(g_called_studio[playerid] != 3)
				return;


			new string[46];

			format(string, sizeof string, "%s покинул прямой эфир", g_player_info[playerid][pi_name]);
			SendFactionMessage(23, COLOR_NEWS, string);
			g_called_studio[playerid] = 0;
		}

		case ACTION_END_JOB:
		{
			if(!JobIsOnFoot(playerid))
				return;


			JobClearOnFoot(playerid);
			RemovePlayerAttachedObjectEx(playerid, 7);
			DisablePlayerCheckpoint(playerid);
		}
	}
}


static stock TeleportUse(playerid, index)
{
	if(!TeleportCanEnter(playerid, TELEPORTS[index][tp_access]))
		return;


	SetPlayerVirtualWorldEx(playerid, TELEPORTS[index][tp_to_world]);
	SetPlayerPosEx(playerid, TELEPORTS[index][tp_to_x], TELEPORTS[index][tp_to_y], TELEPORTS[index][tp_to_z]);
	SetPlayerFacingAngle(playerid, TELEPORTS[index][tp_to_angle]);
	SetPlayerInteriorEx(playerid, TELEPORTS[index][tp_to_interior]);
	SetCameraBehindPlayer(playerid);

	if(TELEPORTS[index][tp_warehouse] != KEEP_WAREHOUSE)
		g_faction_warehouse_id[playerid] = TELEPORTS[index][tp_warehouse];


	TeleportDoAction(playerid, TELEPORTS[index][tp_action]);
}


hook OnPlayerPickUpDynamicPickup(playerid, pickupid)
{
	if(g_player_info[playerid][pi_online] == 0)
		return 1;


	if(g_player_info[playerid][pi_afk] > 2)
		return 1;


	if(g_inventory_open[playerid] == 1)
		HidePlayerInventory(playerid);

	else if(g_shop_open[playerid] == 1)
		HidePlayerBuy(playerid);


	new
		Float:x,
		Float:y,
		Float:z;

	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_X, x);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Y, y);
	Streamer_GetFloatData(STREAMER_TYPE_PICKUP, pickupid, E_STREAMER_Z, z);

	if(!IsPlayerInRangeOfPoint(playerid, 2.0, x, y, z))
		return 1;


	new teleport = TeleportFind(pickupid);

	if(teleport != -1)
		TeleportUse(playerid, teleport);

	else if(g_army_material_pickup[0] <= pickupid <= g_army_material_pickup[8])
		GangTakeArmyMaterial(playerid);


	return 1;
}
