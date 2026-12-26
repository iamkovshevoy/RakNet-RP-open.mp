#if defined _vehicle_vehicle_events_included
	#endinput
#endif
#define _vehicle_vehicle_events_included

#include <YSI_Coding\y_hooks>

// Vehicle callbacks of the server.

static stock VehicleApplyColours(vehicleid)
{
	ChangeVehicleColours(vehicleid, g_vehicle_info[vehicleid][vi_color][0], g_vehicle_info[vehicleid][vi_color][1]);
}


static stock VehicleApplyPosition(vehicleid, interior, world)
{
	LinkVehicleToInterior(vehicleid, interior);
	SetVehicleVirtualWorld(vehicleid, world);
	SetVehiclePosition(
		vehicleid,
		g_vehicle_info[vehicleid][vi_current_pos][0],
		g_vehicle_info[vehicleid][vi_current_pos][1],
		g_vehicle_info[vehicleid][vi_current_pos][2]
	);
	SetVehicleZAngle(vehicleid, g_vehicle_info[vehicleid][vi_current_pos][3]);
}


// The one who rented the vehicle loses it
static stock VehicleEndRent(vehicleid)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_rent_car[i] != vehicleid)
			continue;


		g_player_rent_car[i] = -1;
		SendClientMessage(i, COLOR_DANGER, "[Аренда] Вы потеряли арендованный транспорт, контракт расторгнут");
	}


	g_vehicle_info[vehicleid][vi_locked] = g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
	VehicleApplyParams(vehicleid);
}


static stock VehicleSpawnRented(vehicleid)
{
	VehicleEndRent(vehicleid);
	VehicleApplyColours(vehicleid);
	SetVehicleNumberPlate(vehicleid, "RakNet");
	g_vehicle_info[vehicleid][vi_fuel] = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];
	SetVehicleHealthEx(vehicleid, 1000);
}


static stock VehicleSpawnOwned(vehicleid)
{
	VehicleApplyPosition(vehicleid, g_vehicle_info[vehicleid][vi_interior], g_vehicle_info[vehicleid][vi_world]);
	SetVehicleHealthEx(vehicleid, g_vehicle_info[vehicleid][vi_vehicle_health]);
	VehicleApplyColours(vehicleid);
	VehicleApplyParams(vehicleid);

	for(new i = 0; i < VEHICLE_COMPONENTS; i++)
		AddVehicleComponent(vehicleid, ITEM_INFO[g_vehicle_info[vehicleid][vi_components][i]][ii_objectid]);
}


static stock VehicleSpawnPublic(vehicleid)
{
	VehicleApplyPosition(vehicleid, 0, 0);
	SetVehicleHealthEx(vehicleid, 1000);

	for(new i = 0; i < MAX_VEHICLE_OBJECTS; i++)
		DestroyDynamicObject(g_vehicle_info[vehicleid][vi_objects][i]);


	VehicleApplyColours(vehicleid);

	switch(g_vehicle_info[vehicleid][vi_faction])
	{
		// the vehicles of the jobs and of the driving school get a full tank
		case 30..34, 38, 150, 300, 301, 322, 332..334:
			g_vehicle_info[vehicleid][vi_fuel] = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];
	}


	SetVehicleNumberPlate(vehicleid, "RakNet");
	VehicleApplyParams(vehicleid);
}


hook OnVehicleSpawn(vehicleid)
{
	if(g_admin_vehicle[vehicleid] == true)
	{
		HideVeh(vehicleid);

		return 1;
	}


	if(g_driver_vehicle_old[vehicleid] != -1)
		g_car_id[g_driver_vehicle_old[vehicleid]] = 0;


	g_driver_vehicle[vehicleid] = -1;
	g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;

	if(g_vehicle_info[vehicleid][vi_vehicle_health] < 250.0)
		g_vehicle_info[vehicleid][vi_vehicle_health] = 250.0;


	if(g_rent_car_tf[vehicleid] == true)
		VehicleSpawnRented(vehicleid);

	else if(g_vehicle_info[vehicleid][vi_base_type] == 3 && g_vehicle_info[vehicleid][vi_owned] > -1)
		VehicleSpawnOwned(vehicleid);

	else
		VehicleSpawnPublic(vehicleid);


	return 1;
}


// The driver has got out of the vehicle and it is destroyed: the practice or the route of a bus is over
static stock bool:VehicleEndWork(vehicleid)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_death_reason[i] == 2 && g_car_id[i] == vehicleid)
		{
			PracticeAbort(i);
			SetVehicleToRespawnEx(vehicleid);

			return true;
		}


		if(g_death_reason[i] == 3 && g_last_bus[i] == vehicleid)
		{
			BusPay(i, vehicleid);
			BusEndRoute(i);

			return true;
		}
	}

	return false;
}


const DESTROYED_WARNING_PAUSE = 10; // seconds, a cheater may destroy many vehicles at once

static g_destroyed_warning[MAX_PLAYERS]; // until when the administration is not told again

// Either an empty vehicle is honestly blown up or it is the cheat /scar: the administration decides.
// What is in the boot stays then.
static stock VehicleWarnDestroyed(vehicleid, killerid)
{
	if(g_unix < g_destroyed_warning[killerid])
		return;


	g_destroyed_warning[killerid] = g_unix + DESTROYED_WARNING_PAUSE;

	new text[LEN_MESSAGE];

	format(text, sizeof text, "< Warning > %s[%i] уничтожил(а) чужой транспорт %s[%i], возможно использование /scar",
		g_player_info[killerid][pi_name], killerid, CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_name], vehicleid);
	AdminMessage(text, COLOR_DANGER);
}


hook OnVehicleDeath(vehicleid, killerid)
{
	if(vehicleid != g_car_id[killerid] && g_driver_vehicle_old[vehicleid] != killerid)
	{
		VehicleWarnDestroyed(vehicleid, killerid);

		return 1;
	}


	if(g_admin_vehicle[vehicleid] == true)
	{
		HideVeh(vehicleid);

		return 1;
	}


	if(VehicleEndWork(vehicleid))
		return 1;


	if(g_rent_car_tf[vehicleid] == true)
		VehicleEndRent(vehicleid);


	VehicleCloseBootWindows(vehicleid);

	for(new i = 0; i < INV_CELLS; i++)
		g_vehicle_info[vehicleid][vi_items][i] = g_vehicle_info[vehicleid][vi_amounts][i] = 0;


	g_vehicle_info[vehicleid][vi_vehicle_health] = 250.0;


	return 1;
}


hook OnVehicleStreamOut(vehicleid, forplayerid)
{
	if(vehicleid == INVALID_VEHICLE_ID)
		return 0;

	else if(forplayerid == INVALID_PLAYER_ID)
		return 0;

	else if(g_target_vehicle[forplayerid] > -1 && g_target_vehicle[forplayerid] == vehicleid)
	{
		TimerStop(g_active_time[forplayerid]);
		TargetHidePanel(forplayerid);
		g_target_vehicle[forplayerid] = -1;
	}

	return 1;
}


hook OnVehicleDamageStatusUpdate(vehicleid, playerid) // вызывается когда читер ломает визуалььно авто.
{
	GetVehicleHealth(vehicleid, g_vehicle_info[vehicleid][vi_vehicle_health]);

	return 1;
}


hook OnUnoccupiedVehicleUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z)
{
	new
		Float:x,
		Float:y,
		Float:z; // rakcheat checks the parameters after the hook, they stay as they are

	GetVehiclePos(vehicleid, x, y, z);

	if(!IsPlayerInRangeOfPoint(playerid, 10, x, y, z))
		return 0;

	return 1;
}


hook OnVehicleMod(playerid, vehicleid, componentid)
{
	Kick(playerid);
	RemoveVehicleComponent(vehicleid, componentid);
	SetVehicleToRespawnEx(vehicleid);

	return 0;
}


hook OnVehiclePaintjob(playerid, vehicleid, paintjobid)
{
	Kick(playerid);
	SetVehicleToRespawnEx(vehicleid);

	return 1;
}


hook OnVehicleRespray(playerid, vehicleid, color1, color2)
{
	Kick(playerid);
	SetVehicleToRespawnEx(vehicleid);

	return 0;
}


hook OnEnterExitModShop(playerid, enterexit, interiorid)
{
	Kick(playerid);

	new vehicleid = GetPlayerVehicleID(playerid);

	if(vehicleid != 0)
		SetVehicleToRespawnEx(vehicleid);

	return 1;
}
