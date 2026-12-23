#if defined _vehicle_vehicle_service_included
	#endinput
#endif
#define _vehicle_vehicle_service_included

// Refuelling, repairing, repainting and picking the lock.

forward REFILLTIMER(playerid,vehicleid);// Timer
forward REPAIRTIMER(playerid,vehicleid);// Timer
forward RESPRAYTIMER(playerid,vehicleid,color,time);// Timer
forward DOROPENTIMER(playerid,vehicleid,time);// Timer

// The vehicle is still chosen and near, and what is needed for the work is in the hands
static stock bool:Service_IsReady(playerid, vehicleid, item)
{
	return g_Targetcar[playerid] == vehicleid
		&& GetVehicleDistanceFromPoint(vehicleid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) < 5
		&& g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] == item;
}

static stock bool:Service_CanStart(playerid, &timer)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return false;
	g_FloodEnterExit[playerid] = g_Unix + 2;
	Timer_Stop(timer);
	return true;
}

static stock Service_End(playerid, &timer)
{
	ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(timer);
	return 1;
}

stock car_refill_func(playerid, vehicleid)
{
	if(!Service_CanStart(playerid, g_CarRefillTimer[playerid])) return 1;
	ApplyAnimation_R(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_CarRefillTimer[playerid] = SetTimerEx("REFILLTIMER", 500, true, "ii", playerid, vehicleid);
	return 1;
}

public REFILLTIMER(playerid,vehicleid)
{
	if(Service_IsReady(playerid, vehicleid, ITEM_CANISTER))
	{
		new const Float:capacity = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
		if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] <= 0) ResetPlayerGun(playerid);
		else if(g_VehicleInfo[vehicleid][Fuel] < capacity)
		{
			g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1]--;
			g_VehicleInfo[vehicleid][Fuel]++;
			PlayerPlaySound(playerid, 14200, 0.0, 0.0, 0.0);
			ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.0, 1, 0, 0, 0, 0, 1);
			return 1;
		}
		else
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Бак полон, вместимость бака %0.0f л", capacity);
			SetPlayerChatBubble(playerid, "заправил(a) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
		}
	}
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	return Service_End(playerid, g_CarRefillTimer[playerid]);
}

stock car_repair_func(playerid, vehicleid)
{
	if(!Service_CanStart(playerid, g_CarRepairTimer[playerid])) return 1;
	ApplyAnimation_R(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_CarRepairTimer[playerid] = SetTimerEx("REPAIRTIMER", 2000, true, "ii", playerid, vehicleid);
	return 1;
}

static stock Repair_Finish(playerid, vehicleid)
{
	g_VehicleInfo[vehicleid][Key] = g_Unix; // the lock is repaired too
	g_VehicleInfo[vehicleid][vehicleHealth] = 1000;
	SetVehicleHealth(vehicleid, g_VehicleInfo[vehicleid][vehicleHealth]);
	RepairVehicle(vehicleid);
	g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
	SetVehicleParamsEx(vehicleid, 0, 0, 0, g_VehicleInfo[vehicleid][Locked], 0, 0, 0);

	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "отремонтировал(a) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
}

public REPAIRTIMER(playerid,vehicleid)
{
	if(Service_IsReady(playerid, vehicleid, ITEM_TOOLS))
	{
		if(g_VehicleInfo[vehicleid][vehicleHealth] < 1000)
		{
			g_VehicleInfo[vehicleid][vehicleHealth] += 10.0;
			SetVehicleHealth(vehicleid, g_VehicleInfo[vehicleid][vehicleHealth]);
			PlayerPlaySound(playerid, 32000, 0.0, 0.0, 0.0);
			ApplyAnimation_R(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
			return 1;
		}
		Repair_Finish(playerid, vehicleid);
	}
	if(random(2)) brokeninstrument(playerid, ITEM_TOOLS, "сломал(а) инструменты");
	return Service_End(playerid, g_CarRepairTimer[playerid]);
}

stock car_respray_func(playerid, vehicleid, time, layer)
{
	if(!Service_CanStart(playerid, g_CarResprayTimer[playerid])) return 1;
	ApplyAnimation_R(playerid, "SPRAYCAN", "spraycan_fire", 4.0, 1, 0, 0, 0, 0, 1);
	g_CarResprayTimer[playerid] = SetTimerEx("RESPRAYTIMER", 2000, true, "iiii", playerid, vehicleid, layer, g_Unix + time);
	return 1;
}

static stock Respray_Finish(playerid, vehicleid, layer)
{
	new const TABLES[][] = {"", "vehicles", "vehicles_frac", "vehicles_player"}; // by BASE_TYPE
	new const colour = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1], type = g_VehicleInfo[vehicleid][BASE_TYPE];

	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "перекрасил(a) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
	ResetPlayerGun(playerid);
	g_VehicleInfo[vehicleid][vColor][layer] = colour;
	ChangeVehicleColours(vehicleid, g_VehicleInfo[vehicleid][vColor][0], g_VehicleInfo[vehicleid][vColor][1]);

	if(!(1 <= type < sizeof(TABLES))) return;
	new query[100];
	format(query, sizeof(query), "UPDATE %s SET vColor%i=%i WHERE ID=%i", TABLES[type], layer + 1, colour, g_VehicleInfo[vehicleid][vID]);
	mysql_tquery(g_SQL, query, "", "");
}

// color is the layer: 0 or 1
public RESPRAYTIMER(playerid,vehicleid,color,time)
{
	if(Service_IsReady(playerid, vehicleid, PAINT_CAN))
	{
		if(g_Unix < time)
		{
			PlayerPlaySound(playerid, 1134, 0.0, 0.0, 0.0);
			ApplyAnimation_R(playerid, "SPRAYCAN", "spraycan_fire", 4.0, 1, 0, 0, 0, 0, 1);
			return 1;
		}
		Respray_Finish(playerid, vehicleid, color);
	}
	return Service_End(playerid, g_CarResprayTimer[playerid]);
}

stock start_doropen(playerid, vehicleid, time)
{
	if(!Service_CanStart(playerid, g_DoropenTimer[playerid])) return 1;
	ApplyAnimation_R(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_DoropenTimer[playerid] = SetTimerEx("DOROPENTIMER", 2000, true, "iii", playerid, vehicleid, g_Unix + time);

	if(g_PlayerInfo[playerid][pInterior] == 0) DGun_Object(737,g_PlayerInfo[playerid][pID],1,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2],g_PlayerInfo[playerid][pInterior],g_PlayerInfo[playerid][pVirtualWorld]);
	return 1;
}

stock stop_doropen(playerid)
{
	brokeninstrument(playerid, ITEM_LOCKPICK, "сломал(а) отмычку");
	Player_Try_No(playerid, "взломал замок");
	return Service_End(playerid, g_DoropenTimer[playerid]);
}

public DOROPENTIMER(playerid,vehicleid,time)
{
	if(g_VehicleInfo[vehicleid][Locked] == 1 && Service_IsReady(playerid, vehicleid, ITEM_LOCKPICK))
	{
		if(g_Unix < time)
		{
			ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.0, 0, 0, 0, 0, 0, 1);
			PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);
			return 1;
		}
		if(random(2))
		{
			Car_SetLocked(playerid, vehicleid, false);
			Player_Try_Yes(playerid, "взломал замок");
			return Service_End(playerid, g_DoropenTimer[playerid]);
		}
	}
	g_VehicleInfo[vehicleid][Key] = g_Unix + 86400; // the lock is broken for a day
	return stop_doropen(playerid);
}
