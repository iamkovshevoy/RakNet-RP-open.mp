#if defined _admin_spectate_included
	#endinput
#endif
#define _admin_spectate_included

#include <YSI_Coding\y_hooks>

// An administrator watches a player: the place to come back, the camera and the panel with the state of the player.

stock SpectateSavePlace(playerid)
{
	g_player_temp[playerid][pt_spectate_world] = g_player_info[playerid][pi_virtual_world];
	g_player_temp[playerid][pt_spectate_interior] = g_player_info[playerid][pi_interior];
	g_player_temp[playerid][pt_spectate_pos][0] = g_old_pos[playerid][0];
	g_player_temp[playerid][pt_spectate_pos][1] = g_old_pos[playerid][1];
	g_player_temp[playerid][pt_spectate_pos][2] = g_old_pos[playerid][2];
}


stock SpectateLoadPlace(playerid)
{
	g_player_info[playerid][pi_virtual_world] = g_player_temp[playerid][pt_spectate_world];
	g_player_info[playerid][pi_interior] = g_player_temp[playerid][pt_spectate_interior];
	g_old_pos[playerid][0] = g_player_temp[playerid][pt_spectate_pos][0];
	g_old_pos[playerid][1] = g_player_temp[playerid][pt_spectate_pos][1];
	g_old_pos[playerid][2] = g_player_temp[playerid][pt_spectate_pos][2];
}


static stock SpectateGetSpeed(Float:x, Float:y, Float:z)
{
	return floatround(floatsqroot(x * x + y * y + z * z) * 160);
}


static stock SpectateShowPanel(playerid, targetid, vehicleid)
{
	new
		text[200],
		Float:health,
		Float:armour,
		Float:x,
		Float:y,
		Float:z;

	if(vehicleid != 0)
	{
		GetVehicleVelocity(vehicleid, x, y, z);
		GetVehicleHealth(vehicleid, health);
		format(text, sizeof text, "~n~FUEL %.0f~n~CARHP %.1f~n~SPEED %i.0~n~~n~", g_vehicle_info[vehicleid][vi_fuel], health, SpectateGetSpeed(x, y, z));
	}
	else
	{
		GetPlayerVelocity(targetid, x, y, z);
		format(text, sizeof text, "~n~SPEED %i.0~n~", SpectateGetSpeed(x, y, z));
	}


	GetPlayerHealth(targetid, health);
	GetPlayerArmour(targetid, armour);
	format(text, sizeof text, "%s~n~~w~PING %i~n~HP %.0f~n~AR %.0f~n~~n~WARN %i~n~MUTE %i~n~JAIL %i~n~~n~CASH %i~n~BANK %i~n~", text,
		GetPlayerPing(targetid), health, armour,
		g_player_info[targetid][pi_warns], g_player_info[targetid][pi_mute_time], g_player_info[targetid][pi_jailed_time],
		g_player_info[targetid][pi_cash], g_player_info[targetid][pi_bank]);
	PlayerTextDrawSetString(playerid, g_gui_admin_menu[playerid], "%s", text);
}


stock UpdateSpectate(playerid, targetid)
{
	new const vehicleid = GetPlayerVehicleID(targetid);

	SetPlayerInteriorEx(playerid, g_player_info[targetid][pi_interior]);
	SetPlayerVirtualWorldEx(playerid, g_player_info[targetid][pi_virtual_world]);
	TogglePlayerSpectating(playerid, true);

	if(vehicleid != 0)
		PlayerSpectateVehicle(playerid, vehicleid);
	else
		PlayerSpectatePlayer(playerid, targetid);


	g_spectate_id[playerid] = targetid;
	SpectateShowPanel(playerid, targetid, vehicleid);


	return 1;
}


stock StartSpectate(playerid, targetid)
{
	g_airbreak_wait[playerid] = g_unix + 10;
	g_legal_distance[playerid] = ON_FLY_DISTANCE;
	UpdateSpectate(playerid, targetid);
	PlayerTextDrawShow(playerid, g_gui_admin_menu[playerid]);

	return 1;
}


stock StopSpectate(playerid)
{
	g_airbreak_wait[playerid] = g_unix + 10;

	TogglePlayerSpectating(playerid, false);
	HideMenuForPlayer(g_recon_menu, playerid);
	g_spectate_id[playerid] = -1;
	g_spectate[playerid] = -1;

	SpectateLoadPlace(playerid);
	SpawnToOldPlace(playerid);

	PlayerTextDrawHide(playerid, g_gui_admin_menu[playerid]);
	g_legal_distance[playerid] = ON_FOOT_DISTANCE;

	return 1;
}


// Otherwise the menu would work on the next player with the same id
hook OnPlayerDisconnect(playerid, reason)
{
	foreach(new i: Player)
	{
		if(i == playerid)
			continue;


		if(g_spectate_id[i] != playerid)
			continue;


		StopSpectate(i);
		SendClientMessage(i, COLOR_DANGER, "Игрок %s [%i] вышел с сервера, слежение завершено", g_player_info[playerid][pi_name], playerid);
	}

	return 1;
}
