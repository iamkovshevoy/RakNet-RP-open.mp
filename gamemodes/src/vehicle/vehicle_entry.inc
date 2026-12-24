#if defined _vehicle_vehicle_entry_included
	#endinput
#endif
#define _vehicle_vehicle_entry_included

#include <YSI_Coding\y_hooks>

// A player starts to get in or out of a vehicle. When he already sits in it, see player_state.inc.

static const ENTRY_NO_LICENCE[] = "[!] У вас нет прав для вождения этого транспорта (( /gps - автошкола ))";

static stock bool:EntryNeedsLicence(vehicleid)
{
	switch(g_vehicle_info[vehicleid][vi_model])
	{
		case 462, 481, 509, 510, 586:
			return false; // scooters and bicycles
	}

	return true;
}


// The seat of the driver belongs to the one who works on this vehicle and already sits in it
static stock bool:EntryIsTaken(playerid, vehicleid, job)
{
	foreach(new i: g_streamed_players[playerid])
	{
		if(g_player_info[i][pi_job] == job && GetPlayerVehicleID(i) == vehicleid)
			return true;
	}

	return false;
}


static stock bool:EntryIsTakenByPupil(playerid, vehicleid)
{
	foreach(new i: g_streamed_players[playerid])
	{
		if(g_practice[i] == 1 && GetPlayerVehicleID(i) == vehicleid)
			return true;
	}

	return false;
}


static stock EntryGetJob(vehicleid)
{
	if(g_vehicle_info[vehicleid][vi_faction] == 38)
		return 4;


	if(TransportIsBus(vehicleid))
		return 1;


	if(g_vehicle_info[vehicleid][vi_faction] == 34)
		return 3;


	if(TransportIsTaxi(vehicleid))
		return 2;


	return 0;
}


static stock bool:EntryToSchool(playerid, vehicleid, bool:driver)
{
	if(g_practice[playerid] == 1 && driver)
	{
		if(!EntryIsTakenByPupil(playerid, vehicleid))
			return true;


		SendNoKeyNotice(playerid);


		return false;
	}


	SendNoKeyNotice(playerid);

	if(g_practice[playerid] != 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Садитесь на водительское место");
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет ключей от этого транспорта");


	return false;
}


static stock bool:EntryIsAllowed(playerid, vehicleid, bool:driver)
{
	if(driver && g_player_info[playerid][pi_car_lic] == 0 && g_practice[playerid] != 1 && EntryNeedsLicence(vehicleid))
	{
		SendClientMessage(playerid, COLOR_WARNING, ENTRY_NO_LICENCE);
		SendNoKeyNotice(playerid);

		return false;
	}


	if(g_vehicle_info[vehicleid][vi_faction] == 31)
		return EntryToSchool(playerid, vehicleid, driver);


	if(g_practice[playerid] == 1)
	{
		SendNoKeyNotice(playerid);
		SendClientMessage(playerid, COLOR_WARNING, ENTRY_NO_LICENCE);
		Dialog_Open(
			playerid,
			Dialog:PracticeCancel,
			DIALOG_STYLE_MSGBOX,
			"Практика",
			"Садитесь в красный транспорт у автошколы!\n\nХотите отменить сдачу на права?",
			"Да",
			"Нет"
		);

		return false;
	}


	new job = EntryGetJob(vehicleid);

	if(job && driver && EntryIsTaken(playerid, vehicleid, job))
	{
		SendNoKeyNotice(playerid);

		return false;
	}


	// a passenger who got out of another bus during his ride
	if(job == 1 && g_player_info[playerid][pi_job] != 1 && g_player_exit_count[playerid] != -1 && g_last_bus[playerid] != vehicleid)
	{
		BusEndRoute(playerid);

		return false;
	}


	return true;
}


hook OnPlayerEnterVehicle(playerid, vehicleid, ispassenger)
{
	if(g_vehicle_info[vehicleid][vi_locked] == 1)
		SetVehicleParamsForPlayer(vehicleid, playerid, 0, 1);

	else if(!EntryIsAllowed(playerid, vehicleid, !ispassenger))
		return 1;


	g_use_enter[playerid] = true;
	g_id_veh[playerid] = vehicleid;


	return 1;
}


hook OnPlayerExitVehicle(playerid, vehicleid)
{
	ResetCarInfo(playerid);

	return 1;
}
