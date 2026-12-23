#if defined _core_second_included
	#endinput
#endif
#define _core_second_included

// What happens to every player each second: AFK, punishments, the bus and the taxi, the vehicle.
// A function with a bool result returns true when nothing else is to be done with the player this second.

// Where a player is let out, by the place of the prison: x, y, z, angle
static const Float:JAIL_EXITS[3][4] =
{
	{1553.4962, -1675.2714, 16.1953, 95.0636},
	{-1607.1873, 721.3649, 12.2721, 2.3026},
	{2334.8467, 2454.9456, 14.9688, 115.7874}
};

// pAFK: 0 - the player has just moved, -1 - the first second after it, more - seconds without moving
static stock bool:Second_CountAfk(playerid)
{
	if(g_PlayerInfo[playerid][pAFK] == 0) g_PlayerInfo[playerid][pAFK] = -1;
	else if(g_PlayerInfo[playerid][pAFK] == -1) g_PlayerInfo[playerid][pAFK] = 1;
	else if(g_PlayerInfo[playerid][pAFK] > 0)
	{
		new seconds = ++g_PlayerInfo[playerid][pAFK];
		if(seconds > 500 && g_PlayerInfo[playerid][pAdminLevel] == 0)
		{
			SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы Были кикнуты с сервера! Причина: АFK. Введите '/q' что бы выйти");
			Kick_R(playerid, KICK_SILENT);
		}
		else if(seconds > 2)
		{
			SetPlayerChatBubble(playerid, "AFK: %i", -1, RADIUS_TAG, 3000, seconds);
			if(g_Shower[playerid] != 0) HidePlayerInventory(playerid, .sound = false);
			else if(g_Showerbuy[playerid] != 0) HidePlayerBuy(playerid);
			else if(g_ActiveTime[playerid] > -1) untarget(playerid);
		}
	}
	return g_PlayerInfo[playerid][pAFK] >= 1;
}

static stock bool:Second_CountMute(playerid)
{
	if(g_PlayerInfo[playerid][pMuteTime] <= 0 || --g_PlayerInfo[playerid][pMuteTime] > 0) return false;
	SendClientMessage(playerid, COLOR_NEON_STAGE_3,"Вы снова можете говорить");
	return true;
}

static stock bool:Second_CountTazer(playerid)
{
	if(g_Tazer[playerid] <= 0) return false;
	ApplyAnimation_R(playerid,"CRACK","crckdeth2",4.1,0,1,1,1,1,1);
	if(--g_Tazer[playerid] != 0) return false;

	TogglePlayerControllable_R(playerid, 1);
	ClearAnimations(playerid, SYNC_ALL);
	ApplyAnimation_R(playerid,"CARRY","crry_prtial",4.0,0,0,0,0,0,1);
	return true;
}

// The checkpoint of a policeman follows the phone of the wanted player
static stock bool:Second_FollowWanted(playerid)
{
	new target = g_WantedMission[playerid];
	if(target == -1) return false;

	SetPlayerRaceCheckpoint(playerid,CP_TYPE_GROUND_FINISH,g_OldPos[target][0],g_OldPos[target][1],g_OldPos[target][2],0.0,0.0,0.0,50.0);
	if(g_PhoneOff[target] != 0) return false;

	g_WantedMission[playerid] = -1;
	GPS_OFF(playerid);
	SendClientMessage(playerid, COLOR_WARNING,"[!] Связь с телефоном потеряна");
	return true;
}

static stock Second_Release(playerid)
{
	new place = g_PlayerInfo[playerid][pJailPlace];
	if(place >= 1 && place <= sizeof(JAIL_EXITS))
	{
		SetPlayerVirtualWorld_R(playerid, 0);
		SetPlayerInterior_R(playerid, 0);
		SetPlayerPos_R(playerid, JAIL_EXITS[place - 1][0], JAIL_EXITS[place - 1][1], JAIL_EXITS[place - 1][2]);
		SetPlayerFacingAngle(playerid, JAIL_EXITS[place - 1][3]);
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_1,"Вы заплатили свой долг обществу, теперь вы свободны");
	g_PlayerInfo[playerid][pJailPlace] = 0;
	if(place != 4) SetPlayerWantedLevel_R(playerid, 0,-1,"-1");
	ShowMessageTD(playerid,"~y~Freedom",0,0,0);
	if(place != 4) return;

	// the prison of the administration
	g_AirbreakWait[playerid] = g_Unix+5;
	g_OldPos[playerid][0] = 1742.3113;
	g_OldPos[playerid][1] = -1860.0815;
	g_OldPos[playerid][2] = 13.5792;
	g_PlayerInfo[playerid][pVirtualWorld] = 0;
	g_PlayerInfo[playerid][pInterior] = 0;
	SpawnPlayer(playerid);
}

// The prison, the stop of a bus and the ride in a taxi, only one of them a second
static stock bool:Second_CountPlace(playerid)
{
	if(g_PlayerInfo[playerid][pJailedTime] > 0 && --g_PlayerInfo[playerid][pJailedTime] < 1)
	{
		Second_Release(playerid);
		return true;
	}
	if(g_BusStopTime[playerid] > 0 && --g_BusStopTime[playerid] < 1)
	{
		if(g_TransportDuty[playerid] != 2) return false;
		Bus_Depart(playerid);
		return true;
	}
	if(g_TransportDriver[playerid] == -1) return false;
	Taxi_CountRide(playerid, GetPlayerVehicleID(playerid));
	Taxi_ShowFare(playerid);
	return true;
}

static stock Second_StopEngine(vehicleid)
{
	g_VehicleInfo[vehicleid][Engine] = 0;
	Vehicle_ApplyParams(vehicleid);
}

// The health can only go down, a wrecked vehicle stops
static stock Second_CheckHealth(vehicleid)
{
	new Float:health;
	GetVehicleHealth(vehicleid, health);
	if((health - g_VehicleInfo[vehicleid][vehicleHealth]) > 0.0) SetVehicleHealth(vehicleid, g_VehicleInfo[vehicleid][vehicleHealth]);
	else g_VehicleInfo[vehicleid][vehicleHealth] = health;

	if(health > 300) g_CarWrecked[vehicleid] = false;
	else if(g_CarWrecked[vehicleid] == false)
	{
		g_CarWrecked[vehicleid] = true;
		g_VehicleInfo[vehicleid][Lights] = 0;
		Second_StopEngine(vehicleid);
	}
}

static stock Second_UseFuel(playerid, vehicleid, speed)
{
	new model = g_VehicleInfo[vehicleid][Model];
	if(g_VehicleInfo[vehicleid][Engine] != 1 || !SPEEDOMETER_SHOWN[model]) return;
	if(g_VehicleInfo[vehicleid][Fuel] <= 0.0)
	{
		Second_StopEngine(vehicleid);
		return;
	}

	g_VehicleInfo[vehicleid][Fuel] -= CAR_DATA[model][vFuelDrop];
	if(g_SpeedLimiter[playerid] == true && speed >= 60)
	{
		BadEngine(playerid);
		speed = 60;
	}
	if(g_Shower[playerid] != 0) return; // the inventory hides the speedometer
	Speedometer_SetSpeed(playerid, speed);
	Speedometer_SetFuel(playerid, g_VehicleInfo[vehicleid][Fuel]);
}

static stock Second_Drive(playerid, vehicleid)
{
	new Float:x, Float:y, Float:z;
	GetVehicleVelocity(vehicleid, x, y, z);
	new Float:speed = floatsqroot(x*x + y*y + z*z) * 160, speedValue = floatround(speed);
	if(!speedValue)
	{
		Speedometer_SetSpeed(playerid, 0);
		return;
	}
	g_VehicleInfo[vehicleid][Mileage] += speed/2000;

	// someone else's rented vehicle
	if(g_RentCarTF[vehicleid] && g_PlayerRentCar[playerid] != vehicleid && speedValue > 5)
	{
		if(g_Gateway[playerid] >= 3)
		{
			SetVehicleToRespawn_R(vehicleid);
			Kick_R(playerid, KICK_NO_RENT);
			return;
		}
		g_Gateway[playerid]++;
	}
	Second_UseFuel(playerid, vehicleid, speedValue);
}

static stock Second_InVehicle(playerid, vehicleid)
{
	if(g_IdVeh[playerid] != -1 && !g_UseEnter[playerid] && g_IdVeh[playerid] != vehicleid) Kick_S(playerid,"IDVEH");
	Second_CheckHealth(vehicleid);
	if(GetPlayerVehicleSeat(playerid) == 0) Second_Drive(playerid, vehicleid);
}

// A player on the roof of a vehicle: the anticheat allows a longer distance, some models throw the player off
static stock Second_OnFoot(playerid)
{
	new vehicleid = GetPlayerSurfingVehicleID(playerid);
	if(g_LegalDistance[playerid] == ON_SURFING_DISTANCE)
	{
		if(vehicleid == INVALID_VEHICLE_ID) g_LegalDistance[playerid] = ON_FOOT_DISTANCE;
	}
	else if(vehicleid != INVALID_VEHICLE_ID)
	{
		if(CAR_DATA[g_VehicleInfo[vehicleid][Model]][vSurfers] == 0) SetPlayerPos_R(playerid,g_OldPos[playerid][0]+1,g_OldPos[playerid][1],g_OldPos[playerid][2]);
		else g_LegalDistance[playerid] = ON_SURFING_DISTANCE;
	}
}

static stock Second_Player(playerid)
{
	if(Second_CountAfk(playerid) || Second_CountMute(playerid) || Second_CountTazer(playerid)
	|| Second_FollowWanted(playerid) || Second_CountPlace(playerid)) return;

	new vehicleid = GetPlayerVehicleID(playerid);
	if(vehicleid) Second_InVehicle(playerid, vehicleid);
	else Second_OnFoot(playerid);
}

stock Second()
{
	foreach(new playerid: Player)
	{
		if(g_Kicktime[playerid] == -1 && g_PlayerInfo[playerid][pOnline]) Second_Player(playerid);
	}
}
