#if defined _vehicle_vehicle_entry_included
	#endinput
#endif
#define _vehicle_vehicle_entry_included

#include <YSI_Coding\y_hooks>

// A player starts to get in or out of a vehicle. When he already sits in it, see player_state.inc.

static const ENTRY_NO_LICENCE[] = "[!] У вас нет прав для вождения этого транспорта (( /gps - автошкола ))";

static stock bool:Entry_NeedsLicence(vehicleid)
{
	switch(g_VehicleInfo[vehicleid][Model])
	{
		case 462, 481, 509, 510, 586: return false; // scooters and bicycles
	}
	return true;
}

// The seat of the driver belongs to the one who works on this vehicle and already sits in it
static stock bool:Entry_IsTaken(playerid, vehicleid, job)
{
	foreach(new i: g_OnPlayersStream[playerid])
	{
		if(g_PlayerInfo[i][pJob] == job && GetPlayerVehicleID(i) == vehicleid) return true;
	}
	return false;
}

static stock bool:Entry_IsTakenByPupil(playerid, vehicleid)
{
	foreach(new i: g_OnPlayersStream[playerid])
	{
		if(g_Practice[i] == 1 && GetPlayerVehicleID(i) == vehicleid) return true;
	}
	return false;
}

static stock Entry_GetJob(vehicleid)
{
	if(g_VehicleInfo[vehicleid][Faction] == 38) return 4;
	if(Transport_IsBus(vehicleid)) return 1;
	if(g_VehicleInfo[vehicleid][Faction] == 34) return 3;
	if(Transport_IsTaxi(vehicleid)) return 2;
	return 0;
}

static stock bool:Entry_ToSchool(playerid, vehicleid, bool:driver)
{
	if(g_Practice[playerid] == 1 && driver)
	{
		if(!Entry_IsTakenByPupil(playerid, vehicleid)) return true;
		NoKey(playerid);
		return false;
	}

	NoKey(playerid);
	if(g_Practice[playerid]) SendClientMessage(playerid, COLOR_WARNING, "[!] Садитесь на водительское место");
	else SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет ключей от этого транспорта");
	return false;
}

static stock bool:Entry_IsAllowed(playerid, vehicleid, bool:driver)
{
	if(driver && g_PlayerInfo[playerid][pCarLic] == 0 && g_Practice[playerid] != 1 && Entry_NeedsLicence(vehicleid))
	{
		SendClientMessage(playerid, COLOR_WARNING, ENTRY_NO_LICENCE);
		NoKey(playerid);
		return false;
	}
	if(g_VehicleInfo[vehicleid][Faction] == 31) return Entry_ToSchool(playerid, vehicleid, driver);
	if(g_Practice[playerid] == 1)
	{
		NoKey(playerid);
		SendClientMessage(playerid, COLOR_WARNING, ENTRY_NO_LICENCE);
		Dialog_Open(playerid, Dialog:PracticeCancel, DIALOG_STYLE_MSGBOX, "Практика", "Садитесь в красный транспорт у автошколы!\n\nХотите отменить сдачу на права?", "Да", "Нет");
		return false;
	}

	new job = Entry_GetJob(vehicleid);
	if(job && driver && Entry_IsTaken(playerid, vehicleid, job))
	{
		NoKey(playerid);
		return false;
	}
	// a passenger who got out of another bus during his ride
	if(job == 1 && g_PlayerInfo[playerid][pJob] != 1 && g_PlayerExitCount[playerid] != -1 && g_LastBUS[playerid] != vehicleid)
	{
		Bus_EndRoute(playerid);
		return false;
	}
	return true;
}

hook OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if(g_VehicleInfo[vehicleid][Locked] == 1) SetVehicleParamsForPlayer(vehicleid, playerid, 0, 1);
	else if(!Entry_IsAllowed(playerid, vehicleid, !ispassenger)) return 1;

	g_UseEnter[playerid] = true;
	g_IdVeh[playerid] = vehicleid;
	return 1;
}

hook OnPlayerExitVehicle(playerid, vehicleid)
{
	ResetCarInfo(playerid);
	return 1;
}
