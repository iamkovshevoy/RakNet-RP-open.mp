#if defined _admin_spectate_included
	#endinput
#endif
#define _admin_spectate_included

#include <YSI_Coding\y_hooks>

// An administrator watches a player: the place to come back, the camera and the panel with the state of the player.

stock Spectate_SavePlace(playerid)
{
	SetPVarInt(playerid, "SpectateWorld", g_PlayerInfo[playerid][pVirtualWorld]);
	SetPVarInt(playerid, "SpectateInterior", g_PlayerInfo[playerid][pInterior]);
	SetPVarFloat(playerid, "SpectateX", g_OldPos[playerid][0]);
	SetPVarFloat(playerid, "SpectateY", g_OldPos[playerid][1]);
	SetPVarFloat(playerid, "SpectateZ", g_OldPos[playerid][2]);
}

stock Spectate_LoadPlace(playerid)
{
	g_PlayerInfo[playerid][pVirtualWorld] = GetPVarInt(playerid, "SpectateWorld");
	g_PlayerInfo[playerid][pInterior] = GetPVarInt(playerid, "SpectateInterior");
	g_OldPos[playerid][0] = GetPVarFloat(playerid, "SpectateX");
	g_OldPos[playerid][1] = GetPVarFloat(playerid, "SpectateY");
	g_OldPos[playerid][2] = GetPVarFloat(playerid, "SpectateZ");
}

static stock Spectate_GetSpeed(Float:x, Float:y, Float:z)
{
	return floatround(floatsqroot(x * x + y * y + z * z) * 160);
}

static stock Spectate_ShowPanel(playerid, targetid, vehicleid)
{
	new text[200], Float:health, Float:armour, Float:x, Float:y, Float:z;
	if(vehicleid)
	{
		GetVehicleVelocity(vehicleid, x, y, z);
		GetVehicleHealth(vehicleid, health);
		format(text, sizeof(text), "~n~FUEL %.0f~n~CARHP %.1f~n~SPEED %i.0~n~~n~", g_VehicleInfo[vehicleid][Fuel], health, Spectate_GetSpeed(x, y, z));
	}
	else
	{
		GetPlayerVelocity(targetid, x, y, z);
		format(text, sizeof(text), "~n~SPEED %i.0~n~", Spectate_GetSpeed(x, y, z));
	}

	GetPlayerHealth(targetid, health);
	GetPlayerArmour(targetid, armour);
	format(text, sizeof(text), "%s~n~~w~PING %i~n~HP %.0f~n~AR %.0f~n~~n~WARN %i~n~MUTE %i~n~JAIL %i~n~~n~CASH %i~n~BANK %i~n~", text,
		GetPlayerPing(targetid), health, armour,
		g_PlayerInfo[targetid][pWarns], g_PlayerInfo[targetid][pMuteTime], g_PlayerInfo[targetid][pJailedTime],
		g_PlayerInfo[targetid][pRCash], g_PlayerInfo[targetid][pBank]);
	PlayerTextDrawSetString(playerid, g_GuiAdminmenu[playerid], "%s", text);
}

stock UpdateSpectate(playerid, targetid)
{
	new const vehicleid = GetPlayerVehicleID(targetid);
	SetPlayerInterior_R(playerid, g_PlayerInfo[targetid][pInterior]);
	SetPlayerVirtualWorld_R(playerid, g_PlayerInfo[targetid][pVirtualWorld]);
	TogglePlayerSpectating(playerid, true);
	if(vehicleid) PlayerSpectateVehicle(playerid, vehicleid);
	else PlayerSpectatePlayer(playerid, targetid);
	g_SpectateID[playerid] = targetid;
	Spectate_ShowPanel(playerid, targetid, vehicleid);
	return 1;
}

stock StartSpectate(playerid, targetid)
{
	g_AirbreakWait[playerid] = g_Unix + 10;
	g_LegalDistance[playerid] = ON_FLY_DISTANCE;
	UpdateSpectate(playerid, targetid);
	PlayerTextDrawShow(playerid, g_GuiAdminmenu[playerid]);
	return 1;
}

stock StopSpectate(playerid)
{
	g_AirbreakWait[playerid] = g_Unix+10;
	
	TogglePlayerSpectating(playerid, false);
	HideMenuForPlayer(g_Reconmenu,playerid);
	g_SpectateID[playerid] = -1;
	g_Spectate[playerid] = -1;
	
	Spectate_LoadPlace(playerid);
	Spawn_ToOldPlace(playerid);
	
	PlayerTextDrawHide(playerid, g_GuiAdminmenu[playerid]);
	g_LegalDistance[playerid] = ON_FOOT_DISTANCE;
	return 1;
}

// Otherwise the menu would work on the next player with the same id
hook OnPlayerDisconnect(playerid, reason)
{
	foreach(new i: Player)
	{
		if(i == playerid || g_SpectateID[i] != playerid) continue;
		StopSpectate(i);
		SendClientMessage(i, COLOR_NEON_STAGE_3, "Игрок %s [%i] вышел с сервера, слежение завершено", g_PlayerInfo[playerid][pName], playerid);
	}
	return 1;
}
