#if defined _vehicle_vehicle_service_included
	#endinput
#endif
#define _vehicle_vehicle_service_included

// Refuelling, repairing, repainting and picking the lock.

forward VehicleRefillTimer(playerid, vehicleid); // Timer
forward VehicleRepairTimer(playerid, vehicleid); // Timer
forward VehicleResprayTimer(playerid, vehicleid, color, time); // Timer
forward DoorOpenTimer(playerid, vehicleid, time); // Timer

// The vehicle is still chosen and near, and what is needed for the work is in the hands
static stock bool:ServiceIsReady(playerid, vehicleid, item)
{
	return g_target_vehicle[playerid] == vehicleid
		&& GetVehicleDistanceFromPoint(vehicleid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) < 5
		&& g_left_inventory[playerid][li_item][1] == item;
}


static stock bool:ServiceCanStart(playerid, &timer)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return false;


	g_flood_enter_exit[playerid] = g_unix + 2;
	TimerStop(timer);


	return true;
}


static stock ServiceEnd(playerid, &timer)
{
	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(timer);

	return 1;
}


stock VehicleRefillStart(playerid, vehicleid)
{
	if(!ServiceCanStart(playerid, g_car_refill_timer[playerid]))
		return 1;


	ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_car_refill_timer[playerid] = SetTimerEx("VehicleRefillTimer", 500, true, "ii", playerid, vehicleid);


	return 1;
}

public VehicleRefillTimer(playerid, vehicleid)
{
	if(ServiceIsReady(playerid, vehicleid, ITEM_CANISTER))
	{
		new const Float:capacity = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];

		if(g_left_inventory[playerid][li_amount][1] <= 0)
			ResetPlayerGun(playerid);

		else if(g_vehicle_info[vehicleid][vi_fuel] < capacity)
		{
			g_left_inventory[playerid][li_amount][1]--;
			g_vehicle_info[vehicleid][vi_fuel]++;
			PlayerPlaySound(playerid, 14200, 0.0, 0.0, 0.0);
			ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.0, 1, 0, 0, 0, 0, 1);

			return 1;
		}

		else
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Бак полон, вместимость бака %0.0f л", capacity);
			SetPlayerChatBubble(playerid, "заправил(а) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
		}
	}


	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);


	return ServiceEnd(playerid, g_car_refill_timer[playerid]);
}


stock VehicleRepairStart(playerid, vehicleid)
{
	if(!ServiceCanStart(playerid, g_car_repair_timer[playerid]))
		return 1;


	ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_car_repair_timer[playerid] = SetTimerEx("VehicleRepairTimer", 2000, true, "ii", playerid, vehicleid);


	return 1;
}


static stock RepairFinish(playerid, vehicleid)
{
	g_vehicle_info[vehicleid][vi_key] = g_unix; // the lock is repaired too
	g_vehicle_info[vehicleid][vi_vehicle_health] = 1000;
	SetVehicleHealth(vehicleid, g_vehicle_info[vehicleid][vi_vehicle_health]);
	RepairVehicle(vehicleid);
	g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
	SetVehicleParamsEx(vehicleid, 0, 0, 0, g_vehicle_info[vehicleid][vi_locked], 0, 0, 0);

	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "отремонтировал(а) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
}


public VehicleRepairTimer(playerid, vehicleid)
{
	if(ServiceIsReady(playerid, vehicleid, ITEM_TOOLS))
	{
		if(g_vehicle_info[vehicleid][vi_vehicle_health] < 1000)
		{
			g_vehicle_info[vehicleid][vi_vehicle_health] += 10.0;
			SetVehicleHealth(vehicleid, g_vehicle_info[vehicleid][vi_vehicle_health]);
			PlayerPlaySound(playerid, 32000, 0.0, 0.0, 0.0);
			ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);

			return 1;
		}


		RepairFinish(playerid, vehicleid);
	}


	if(random(2))
		ToolBreak(playerid, ITEM_TOOLS, "сломал(а) инструменты");


	return ServiceEnd(playerid, g_car_repair_timer[playerid]);
}


stock VehicleResprayStart(playerid, vehicleid, time, layer)
{
	if(!ServiceCanStart(playerid, g_car_respray_timer[playerid]))
		return 1;


	ApplyAnimationEx(playerid, "SPRAYCAN", "spraycan_fire", 4.0, 1, 0, 0, 0, 0, 1);
	g_car_respray_timer[playerid] = SetTimerEx("VehicleResprayTimer", 2000, true, "iiii", playerid, vehicleid, layer, g_unix + time);


	return 1;
}


static stock ResprayFinish(playerid, vehicleid, layer)
{
	new const TABLES[][] = {"", TBL_VEHICLES, TBL_VEHICLES_FRAC, TBL_VEHICLES_PLAYER}; // by vi_base_type
	new const
		colour = g_left_inventory[playerid][li_amount][1],
		type = g_vehicle_info[vehicleid][vi_base_type];

	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "перекрасил(а) транспорт", COLOR_PURPLE, RADIUS_TAG, 10000);
	ResetPlayerGun(playerid);
	g_vehicle_info[vehicleid][vi_color][layer] = colour;
	ChangeVehicleColours(vehicleid, g_vehicle_info[vehicleid][vi_color][0], g_vehicle_info[vehicleid][vi_color][1]);

	if(!(1 <= type < sizeof TABLES))
		return;


	new query[114];

	format(query, sizeof query, "UPDATE `%s` SET `vColor%i` = '%i' WHERE `ID` = '%i'", TABLES[type], layer + 1, colour, g_vehicle_info[vehicleid][vi_id]);
	mysql_tquery(g_sql, query, "", "");
}


// color is the layer: 0 or 1
public VehicleResprayTimer(playerid, vehicleid, color, time)
{
	if(ServiceIsReady(playerid, vehicleid, PAINT_CAN))
	{
		if(g_unix < time)
		{
			PlayerPlaySound(playerid, 1134, 0.0, 0.0, 0.0);
			ApplyAnimationEx(playerid, "SPRAYCAN", "spraycan_fire", 4.0, 1, 0, 0, 0, 0, 1);

			return 1;
		}


		ResprayFinish(playerid, vehicleid, color);
	}

	return ServiceEnd(playerid, g_car_respray_timer[playerid]);
}


stock DoorOpenStart(playerid, vehicleid, time)
{
	if(!ServiceCanStart(playerid, g_door_open_timer[playerid]))
		return 1;


	ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.0, 1, 0, 0, 0, 0, 1);
	g_door_open_timer[playerid] = SetTimerEx("DoorOpenTimer", 2000, true, "iii", playerid, vehicleid, g_unix + time);

	if(g_player_info[playerid][pi_interior] == 0)
	{
		GroundItemObject(
			737,
			g_player_info[playerid][pi_id],
			1,
			g_old_pos[playerid][0],
			g_old_pos[playerid][1],
			g_old_pos[playerid][2],
			g_player_info[playerid][pi_interior],
			g_player_info[playerid][pi_virtual_world]
		);
	}


	return 1;
}


stock DoorOpenStop(playerid)
{
	ToolBreak(playerid, ITEM_LOCKPICK, "сломал(а) отмычку");
	PlayerTryNo(playerid, "взломал замок");

	return ServiceEnd(playerid, g_door_open_timer[playerid]);
}


public DoorOpenTimer(playerid, vehicleid, time)
{
	// the thief has gone away or put the pick away, or the owner has opened the vehicle: the lock stays whole
	if(g_vehicle_info[vehicleid][vi_locked] != 1 || !ServiceIsReady(playerid, vehicleid, ITEM_LOCKPICK))
		return ServiceEnd(playerid, g_door_open_timer[playerid]);


	if(g_unix < time)
	{
		ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.0, 0, 0, 0, 0, 0, 1);
		PlayerPlaySound(playerid, 32200, 0.0, 0.0, 0.0);

		return 1;
	}


	if(random(2))
	{
		CarSetLocked(playerid, vehicleid, false);
		PlayerTryYes(playerid, "взломал замок");

		return ServiceEnd(playerid, g_door_open_timer[playerid]);
	}


	g_vehicle_info[vehicleid][vi_key] = g_unix + 86400; // the lock is broken for a day


	return DoorOpenStop(playerid);
}
