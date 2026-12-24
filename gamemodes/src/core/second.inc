#if defined _core_second_included
	#endinput
#endif
#define _core_second_included

// What happens to every player each second: AFK, punishments, the bus and the taxi, the vehicle.
// A function with a bool result returns true when nothing else is to be done with the player this second.

// Where a player is let out, by the place of the prison: x, y, z, angle
static const Float:JAIL_EXITS[][MAX_COORDS_ANGLE] =
{
	{1553.4962, -1675.2714, 16.1953, 95.0636},
	{-1607.1873, 721.3649, 12.2721, 2.3026},
	{2334.8467, 2454.9456, 14.9688, 115.7874}
};

// pi_afk: 0 - the player has just moved, -1 - the first second after it, more - seconds without moving
static stock bool:SecondCountAfk(playerid)
{
	if(g_player_info[playerid][pi_afk] == 0)
		g_player_info[playerid][pi_afk] = -1;

	else if(g_player_info[playerid][pi_afk] == -1)
		g_player_info[playerid][pi_afk] = 1;

	else if(g_player_info[playerid][pi_afk] > 0)
	{
		new seconds = ++g_player_info[playerid][pi_afk];

		if(seconds > 500 && g_player_info[playerid][pi_admin_level] == 0)
		{
			SendClientMessage(playerid, COLOR_DANGER, "Вы Были кикнуты с сервера! Причина: АFK. Введите '/q' что бы выйти");
			KickPlayer(playerid, KICK_SILENT);
		}

		else if(seconds > 2)
		{
			SetPlayerChatBubble(playerid, "AFK: %i", -1, RADIUS_TAG, 3000, seconds);

			if(g_inventory_open[playerid] != 0)
				HidePlayerInventory(playerid, .sound = false);

			else if(g_shop_open[playerid] != 0)
				HidePlayerBuy(playerid);

			else if(g_active_time[playerid] > -1)
				TargetClear(playerid);
		}
	}

	return g_player_info[playerid][pi_afk] >= 1;
}


static stock bool:SecondCountMute(playerid)
{
	if(g_player_info[playerid][pi_mute_time] <= 0)
		return false;


	if(--g_player_info[playerid][pi_mute_time] > 0)
		return false;


	SendClientMessage(playerid, COLOR_DANGER, "Вы снова можете говорить");


	return true;
}


static stock bool:SecondCountTazer(playerid)
{
	if(g_tazer[playerid] <= 0)
		return false;


	ApplyAnimationEx(playerid, "CRACK", "crckdeth2", 4.1, 0, 1, 1, 1, 1, 1);

	if(--g_tazer[playerid] != 0)
		return false;


	TogglePlayerControllableEx(playerid, 1);
	ClearAnimations(playerid, SYNC_ALL);
	ApplyAnimationEx(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);


	return true;
}


// The checkpoint of a policeman follows the phone of the wanted player
static stock bool:SecondFollowWanted(playerid)
{
	new target = g_wanted_mission[playerid];

	if(target == -1)
		return false;


	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, g_old_pos[target][0], g_old_pos[target][1], g_old_pos[target][2], 0.0, 0.0, 0.0, 50.0);

	if(g_phone_off[target] != 0)
		return false;


	g_wanted_mission[playerid] = -1;
	GpsStop(playerid);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Связь с телефоном потеряна");


	return true;
}


static stock SecondRelease(playerid)
{
	new place = g_player_info[playerid][pi_jail_place];

	if(place >= 1 && place <= sizeof JAIL_EXITS)
	{
		SetPlayerVirtualWorldEx(playerid, 0);
		SetPlayerInteriorEx(playerid, 0);
		SetPlayerPosEx(playerid, JAIL_EXITS[place - 1][0], JAIL_EXITS[place - 1][1], JAIL_EXITS[place - 1][2]);
		SetPlayerFacingAngle(playerid, JAIL_EXITS[place - 1][3]);
	}


	SendClientMessage(playerid, COLOR_SUCCESS, "Вы заплатили свой долг обществу, теперь вы свободны");
	g_player_info[playerid][pi_jail_place] = 0;

	if(place != 4)
		SetPlayerWantedLevelEx(playerid, 0, -1, "-1");


	ShowMessageTd(playerid, "~y~Freedom", 0, 0, 0);

	if(place != 4)
		return;


	// the prison of the administration
	g_airbreak_wait[playerid] = g_unix + 5;
	g_old_pos[playerid][0] = 1742.3113;
	g_old_pos[playerid][1] = -1860.0815;
	g_old_pos[playerid][2] = 13.5792;
	g_player_info[playerid][pi_virtual_world] = 0;
	g_player_info[playerid][pi_interior] = 0;
	SpawnPlayer(playerid);
}


// The prison, the stop of a bus and the ride in a taxi, only one of them a second
static stock bool:SecondCountPlace(playerid)
{
	if(g_player_info[playerid][pi_jailed_time] > 0 && --g_player_info[playerid][pi_jailed_time] < 1)
	{
		SecondRelease(playerid);

		return true;
	}


	if(g_bus_stop_time[playerid] > 0 && --g_bus_stop_time[playerid] < 1)
	{
		if(g_transport_duty[playerid] != 2)
			return false;


		BusDepart(playerid);


		return true;
	}


	if(g_transport_driver[playerid] == -1)
		return false;


	TaxiCountRide(playerid, GetPlayerVehicleID(playerid));
	TaxiShowFare(playerid);


	return true;
}


static stock SecondStopEngine(vehicleid)
{
	g_vehicle_info[vehicleid][vi_engine] = 0;
	VehicleApplyParams(vehicleid);
}


// The health can only go down, a wrecked vehicle stops
static stock SecondCheckHealth(vehicleid)
{
	new Float:health;

	GetVehicleHealth(vehicleid, health);

	if((health - g_vehicle_info[vehicleid][vi_vehicle_health]) > 0.0)
		SetVehicleHealth(vehicleid, g_vehicle_info[vehicleid][vi_vehicle_health]);
	else
		g_vehicle_info[vehicleid][vi_vehicle_health] = health;


	if(health > 300)
		g_car_wrecked[vehicleid] = false;

	else if(g_car_wrecked[vehicleid] == false)
	{
		g_car_wrecked[vehicleid] = true;
		g_vehicle_info[vehicleid][vi_lights] = 0;
		SecondStopEngine(vehicleid);
	}
}


static stock SecondUseFuel(playerid, vehicleid, speed)
{
	new model = g_vehicle_info[vehicleid][vi_model];

	if(g_vehicle_info[vehicleid][vi_engine] != 1)
		return;


	if(!SPEEDOMETER_SHOWN[model])
		return;


	if(g_vehicle_info[vehicleid][vi_fuel] <= 0.0)
	{
		SecondStopEngine(vehicleid);

		return;
	}


	g_vehicle_info[vehicleid][vi_fuel] -= CAR_DATA[model][vm_fuel_drop];

	if(g_speed_limiter[playerid] == true && speed >= 60)
	{
		BadEngine(playerid);
		speed = 60;
	}


	if(g_inventory_open[playerid] != 0) // the inventory hides the speedometer
		return;


	SpeedometerSetSpeed(playerid, speed);
	SpeedometerSetFuel(playerid, g_vehicle_info[vehicleid][vi_fuel]);
}


static stock SecondDrive(playerid, vehicleid)
{
	new
		Float:x,
		Float:y,
		Float:z;

	GetVehicleVelocity(vehicleid, x, y, z);

	new
		Float:speed = floatsqroot(x * x + y * y + z * z) * 160,
		speed_value = floatround(speed);

	if(speed_value == 0)
	{
		SpeedometerSetSpeed(playerid, 0);

		return;
	}


	g_vehicle_info[vehicleid][vi_mileage] += speed / 2000;

	// someone else's rented vehicle
	if(g_rent_car_tf[vehicleid] && g_player_rent_car[playerid] != vehicleid && speed_value > 5)
	{
		if(g_gateway[playerid] >= 3)
		{
			SetVehicleToRespawnEx(vehicleid);
			KickPlayer(playerid, KICK_NO_RENT);

			return;
		}


		g_gateway[playerid]++;
	}


	SecondUseFuel(playerid, vehicleid, speed_value);
}


static stock SecondInVehicle(playerid, vehicleid)
{
	if(g_id_veh[playerid] != -1 && !g_use_enter[playerid] && g_id_veh[playerid] != vehicleid)
		KickAtOnce(playerid, "IDVEH");


	SecondCheckHealth(vehicleid);

	if(GetPlayerVehicleSeat(playerid) == 0)
		SecondDrive(playerid, vehicleid);
}


// A player on the roof of a vehicle: the anticheat allows a longer distance, some models throw the player off
static stock SecondOnFoot(playerid)
{
	new vehicleid = GetPlayerSurfingVehicleID(playerid);

	if(g_legal_distance[playerid] == ON_SURFING_DISTANCE)
	{
		if(vehicleid == INVALID_VEHICLE_ID)
			g_legal_distance[playerid] = ON_FOOT_DISTANCE;
	}

	else if(vehicleid != INVALID_VEHICLE_ID)
	{
		if(CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_surfers] == 0)
			SetPlayerPosEx(playerid, g_old_pos[playerid][0] + 1, g_old_pos[playerid][1], g_old_pos[playerid][2]);
		else
			g_legal_distance[playerid] = ON_SURFING_DISTANCE;
	}
}


static stock SecondPlayer(playerid)
{
	if(SecondCountAfk(playerid))
		return;


	if(SecondCountMute(playerid))
		return;


	if(SecondCountTazer(playerid))
		return;


	if(SecondFollowWanted(playerid))
		return;


	if(SecondCountPlace(playerid))
		return;


	new vehicleid = GetPlayerVehicleID(playerid);

	if(vehicleid != 0)
		SecondInVehicle(playerid, vehicleid);
	else
		SecondOnFoot(playerid);
}


stock Second()
{
	foreach(new playerid: Player)
	{
		if(g_kick_timer[playerid] == -1 && g_player_info[playerid][pi_online] != 0)
			SecondPlayer(playerid);
	}
}
