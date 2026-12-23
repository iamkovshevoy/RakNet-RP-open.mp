#if defined _vehicle_vehicle_events_included
	#endinput
#endif
#define _vehicle_vehicle_events_included

#include <YSI_Coding\y_hooks>

// Vehicle callbacks of the server.

static stock Vehicle_ApplyColours(vehicleid)
{
	ChangeVehicleColours(vehicleid, g_VehicleInfo[vehicleid][vColor][0], g_VehicleInfo[vehicleid][vColor][1]);
}

static stock Vehicle_ApplyPosition(vehicleid, interior, world)
{
	LinkVehicleToInterior(vehicleid, interior);
	SetVehicleVirtualWorld(vehicleid, world);
	SetVehiclePosition(vehicleid, g_VehicleInfo[vehicleid][vCurrentPos][0], g_VehicleInfo[vehicleid][vCurrentPos][1], g_VehicleInfo[vehicleid][vCurrentPos][2]);
	SetVehicleZAngle(vehicleid, g_VehicleInfo[vehicleid][vCurrentPos][3]);
}

// The one who rented the vehicle loses it
static stock Vehicle_EndRent(vehicleid)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || g_PlayerRentCar[i] != vehicleid) continue;
		g_PlayerRentCar[i] = -1;
		SendClientMessage(i, COLOR_NEON_STAGE_3, "[Аренда] Вы потеряли арендованный транспорт, контракт расторгнут");
	}
	g_VehicleInfo[vehicleid][Locked] = g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
	Vehicle_ApplyParams(vehicleid);
}

static stock Vehicle_SpawnRented(vehicleid)
{
	Vehicle_EndRent(vehicleid);
	Vehicle_ApplyColours(vehicleid);
	SetVehicleNumberPlate(vehicleid, "RakNet");
	g_VehicleInfo[vehicleid][Fuel] = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
	SetVehicleHealth_R(vehicleid, 1000);
}

static stock Vehicle_SpawnOwned(vehicleid)
{
	Vehicle_ApplyPosition(vehicleid, g_VehicleInfo[vehicleid][vInt], g_VehicleInfo[vehicleid][vVirt]);
	SetVehicleHealth_R(vehicleid, g_VehicleInfo[vehicleid][vehicleHealth]);
	Vehicle_ApplyColours(vehicleid);
	Vehicle_ApplyParams(vehicleid);
	for(new i; i < 14; i++) AddVehicleComponent(vehicleid, ITEM_INFO[g_VehicleInfo[vehicleid][Car_Component][i]][Objectid]);
}

static stock Vehicle_SpawnPublic(vehicleid)
{
	Vehicle_ApplyPosition(vehicleid, 0, 0);
	SetVehicleHealth_R(vehicleid, 1000);
	for(new i; i < 3; i++) DestroyDynamicObject(g_VehicleInfo[vehicleid][Car_Objects][i]);
	Vehicle_ApplyColours(vehicleid);
	switch(g_VehicleInfo[vehicleid][Faction])
	{
		// the vehicles of the jobs and of the driving school get a full tank
		case 30..34, 38, 150, 300, 301, 322, 332..334: g_VehicleInfo[vehicleid][Fuel] = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
	}
	SetVehicleNumberPlate(vehicleid, "RakNet");
	Vehicle_ApplyParams(vehicleid);
}

hook OnVehicleSpawn(vehicleid)
{
	if(g_AdminVehicle[vehicleid] == true)
	{
		HideVeh(vehicleid);
		return 1;
	}
	if(g_DriverVehicleOld[vehicleid] != -1) g_CarId[g_DriverVehicleOld[vehicleid]] = 0;
	g_DriverVehicle[vehicleid] = -1;
	g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
	if(g_VehicleInfo[vehicleid][vehicleHealth] < 250.0) g_VehicleInfo[vehicleid][vehicleHealth] = 250.0;

	if(g_RentCarTF[vehicleid] == true) Vehicle_SpawnRented(vehicleid);
	else if(g_VehicleInfo[vehicleid][BASE_TYPE] == 3 && g_VehicleInfo[vehicleid][Owned] > -1) Vehicle_SpawnOwned(vehicleid);
	else Vehicle_SpawnPublic(vehicleid);
	return 1;
}

// The driver has got out of the vehicle and it is destroyed: the practice or the route of a bus is over
static stock bool:Vehicle_EndWork(vehicleid)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline]) continue;
		if(g_DeathReason[i] == 2 && g_CarId[i] == vehicleid)
		{
			Practice_Cancel(i);
			SetVehicleToRespawn_R(vehicleid);
			return true;
		}
		if(g_DeathReason[i] == 3 && g_LastBUS[i] == vehicleid)
		{
			Bus_Pay(i, vehicleid);
			Bus_EndRoute(i);
			return true;
		}
	}
	return false;
}

const DESTROYED_WARNING_PAUSE = 10; // seconds, a cheater may destroy many vehicles at once

static g_DestroyedWarning[MAX_PLAYERS]; // until when the administration is not told again

// Either an empty vehicle is honestly blown up or it is the cheat /scar: the administration decides.
// What is in the boot stays then.
static stock Vehicle_WarnDestroyed(vehicleid, killerid)
{
	if(g_Unix < g_DestroyedWarning[killerid]) return;
	g_DestroyedWarning[killerid] = g_Unix + DESTROYED_WARNING_PAUSE;

	new text[144];
	format(text, sizeof(text), "< Warning > %s[%i] уничтожил(а) чужой транспорт %s[%i], возможно использование /scar",
		g_PlayerInfo[killerid][pName], killerid, CAR_DATA[g_VehicleInfo[vehicleid][Model]][vName], vehicleid);
	AdminMessage(text, COLOR_NEON_STAGE_3);
}

hook OnVehicleDeath(vehicleid, killerid)
{
	if(vehicleid != g_CarId[killerid] && g_DriverVehicleOld[vehicleid] != killerid)
	{
		Vehicle_WarnDestroyed(vehicleid, killerid);
		return 1;
	}
	if(g_AdminVehicle[vehicleid] == true)
	{
		HideVeh(vehicleid);
		return 1;
	}
	if(Vehicle_EndWork(vehicleid)) return 1;

	if(g_RentCarTF[vehicleid] == true) Vehicle_EndRent(vehicleid);
	for(new i; i < INV_CELLS; i++) g_VehicleInfo[vehicleid][Inventory_Car][i] = g_VehicleInfo[vehicleid][Inventory_Car_Value][i] = 0;
	g_VehicleInfo[vehicleid][vehicleHealth] = 250.0;
	return 1;
}

hook OnVehicleStreamOut(vehicleid, forplayerid)
{
	if(vehicleid == INVALID_VEHICLE_ID) return 0;
	else if(forplayerid == INVALID_PLAYER_ID) return 0;
	else if(g_Targetcar[forplayerid] > -1 && g_Targetcar[forplayerid] == vehicleid)
	{
		Timer_Stop(g_ActiveTime[forplayerid]);
		Target_HidePanel(forplayerid);
		g_Targetcar[forplayerid] = -1;
	}
	return 1;
}

hook OnVehicleDamageStatusUpdate(vehicleid, playerid) // вызывается когда читер ломает визуалььно авто.
{
	GetVehicleHealth(vehicleid, g_VehicleInfo[vehicleid][vehicleHealth]);
	return 1;
}

hook OnUnoccupiedVehicleUpdate(vehicleid, playerid, passenger_seat, Float:new_x, Float:new_y, Float:new_z, Float:vel_x, Float:vel_y, Float:vel_z)
{
	new Float:x, Float:y, Float:z; // rakcheat checks the parameters after the hook, they stay as they are
	GetVehiclePos(vehicleid, x, y, z);
	if(!IsPlayerInRangeOfPoint(playerid, 10, x, y, z)) return 0;
	return 1;
}

hook OnVehicleMod(playerid, vehicleid, componentid)
{
    Kick(playerid);
	RemoveVehicleComponent(vehicleid,componentid);
	SetVehicleToRespawn_R(vehicleid);
    return 0;
}

hook OnVehiclePaintjob(playerid, vehicleid, paintjobid)
{
    Kick(playerid);
	SetVehicleToRespawn_R(vehicleid);
    return 1;
}

hook OnVehicleRespray(playerid, vehicleid, color1, color2)
{
    Kick(playerid);
	SetVehicleToRespawn_R(vehicleid);
    return 0;
}

hook OnEnterExitModShop(playerid, enterexit, interiorid)
{
    Kick(playerid);
	new vehicleid = GetPlayerVehicleID(playerid);
	if(vehicleid)SetVehicleToRespawn_R(vehicleid);
    return 1;
}
