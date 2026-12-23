#if defined _player_player_state_included
	#endinput
#endif
#define _player_player_state_included

#include <YSI_Coding\y_hooks>

// OnPlayerStateChange: getting in and out of vehicles, spawning.
// The functions that return bool stop the callback with false: the player was refused, kicked or needs nothing more.

static stock Player_HoldPhone(playerid)
{
	SetPlayerSpecialAction_R(playerid,SPECIAL_ACTION_USECELLPHONE);
	SetPlayerAttachedObject_R(playerid, 9, 330, 6);
}

static stock bool:Player_IsOnPhone(playerid)
{
	return g_CalledStudio[playerid] != 0 || g_Mobile[playerid] != INVALID_PLAYER_ID;
}

static stock bool:Player_OnFoot(playerid)
{
	if(Auth_IsPending(playerid))
	{
		Kick_S(playerid,"[KICK_S] S14");
		return false;
	}
	if(g_AntiRemoveCar[playerid] > 0)
	{
		g_AntiRemoveCar[playerid] = 0;
		Timer_Stop(g_Removecartime[playerid]);
	}
	if(g_TransportDuty[playerid] == 1)
	{
		g_TransportDuty[playerid] = 0;
		SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы закончили смену");
	}
	if(g_CalledStudio[playerid] == 3)
	{
		new string[46];
		format(string, sizeof(string), "%s покинул прямой эфир",g_PlayerInfo[playerid][pName]);
		FMessage(23,COLOR_NEWS,string);
		g_CalledStudio[playerid] = 0;
	}
	if(g_WantedMission[playerid] != -1)
	{
		GPS_OFF(playerid);
		g_WantedMission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING,"[!] Связь потеряна");
	}
	if(g_CarryAnim[playerid]) SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_CARRY);
	return true;
}

// The player must be in the vehicle that OnPlayerEnterVehicle let them into.
static stock bool:Vehicle_ConfirmEntry(playerid, vehicleid)
{
	if(g_Kicktime[playerid] != -1) return false;
	if(g_IdVeh[playerid] != vehicleid || !g_UseEnter[playerid])
	{
		Kick_R(playerid, KICK_VEHICLE_JUMP);
		return false;
	}
	g_UseEnter[playerid] = false;
	return true;
}

static stock bool:Vehicle_RefuseDriver(playerid, const text[])
{
	RemovePlayerFromVehicle_R(playerid);
	SendClientMessage(playerid, COLOR_WARNING, "%s", text);
	return false;
}

// Business transport: the owner drives the one of their business, a worker the one of the business they work for.
static stock bool:Vehicle_CheckBusiness(playerid, vehicleid)
{
	new business = g_PlayerInfo[playerid][pBiz], bool:worker = (business == -1);
	if(worker) business = g_PlayerInfo[playerid][pJob];

	if(worker && business == 0 || g_VehicleInfo[vehicleid][Faction] != g_BusinessInfo[business][bClass])
	{
		return Vehicle_RefuseDriver(playerid, "[!] Вы не можете управлять этим транспортом");
	}
	return !worker;
}

static stock bool:Vehicle_CheckFaction(playerid, vehicleid)
{
	for(new i; i < sizeof(VEHICLE_ACCESS); i++)
	{
		if(VEHICLE_ACCESS[i][vaFaction] != g_VehicleInfo[vehicleid][Faction]) continue;
		if(VEHICLE_ACCESS[i][vaMember] == g_PlayerInfo[playerid][pMember]) return true;
		if(VEHICLE_ACCESS[i][vaFreeModel] == g_VehicleInfo[vehicleid][Model]) return true;
		return Vehicle_RefuseDriver(playerid, VEHICLE_ACCESS[i][vaText]);
	}
	return true;
}

// The player is back in the vehicle of the work or of the practice in time.
static stock Exit_StopCountdown(playerid)
{
	Timer_Stop(g_TimerOnPlayer2[playerid]);
	g_PlayerExitCount[playerid] = -1;
	g_DeathReason[playerid] = 0;
}

// The one who rents it may be far away.
stock Vehicle_IsRented(vehicleid)
{
	foreach(new i: Player)
	{
		if(g_PlayerRentCar[i] == vehicleid) return true;
	}
	return false;
}

static stock Vehicle_OfferRent(playerid, vehicleid)
{
	new string[108];
	format(string, sizeof(string), "У вас нет ключей от этого транспорта, вам нужно его арендовать\nЦена аренды: %i$",CAR_DATA[g_VehicleInfo[vehicleid][Model]][vPrice]/1000);
	Dialog_Open(playerid, Dialog:RentOffer, DIALOG_STYLE_MSGBOX, "Аренда авто", string, "Да", "Нет");
	g_Rentid[playerid] = vehicleid;
}

// The job that the driver must have, 0 if any
static stock Vehicle_GetJob(vehicleid)
{
	if(Transport_IsBus(vehicleid)) return 1;
	if(Transport_IsTaxi(vehicleid)) return 2;
	return g_VehicleInfo[vehicleid][Faction] == 34 ? 3 : 0;
}

static stock bool:Bus_OnDriver(playerid, vehicleid)
{
	SendClientMessage(playerid,COLOR_NEON_STAGE_1,"{26931c}Чтобы начать работу нажмите кнопку 2");
	if(g_TransportDuty[playerid] != 2 || g_PlayerExitCount[playerid] == -1) return true;

	// back to the bus in time, or into another one: then the route is over
	if(g_LastBUS[playerid] != vehicleid) Bus_EndRoute(playerid);
	else
	{
		Exit_StopCountdown(playerid);
		if(IsPlayerInRaceCheckpoint(playerid)) Bus_OnRaceCheckpoint(playerid); // it was not counted on foot
	}
	return false;
}

// The practice of the driving school begins or goes on.
static stock School_OnDriver(playerid)
{
	if(g_PracticeCheckPoint[playerid] != 0) Exit_StopCountdown(playerid);
	else Dialog_Open(playerid, Dialog:PracticeStart, DIALOG_STYLE_MSGBOX, "Практика", "Следуйте по маркерам\nНе разбивая транспорт и не превышая\nположенную скорость в городе\n\n(кнопка H - поднять шлагбаум)\n(NUM 6 - ограничитель скорости)", "Выбрать", "");
}

// Bicycles and the like have no speedometer, their engine always works. Returns false for them.
static stock bool:Vehicle_ShowDashboard(playerid, vehicleid)
{
	if(!SPEEDOMETER_SHOWN[g_VehicleInfo[vehicleid][Model]])
	{
		g_VehicleInfo[vehicleid][Engine] = 1;
		SetVehicleParamsEx(vehicleid, 1, g_VehicleInfo[vehicleid][Lights], 0, g_VehicleInfo[vehicleid][Locked], 0, 0, 0);
		return false;
	}
	if(g_VehicleInfo[vehicleid][Fuel] <= 0) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "В транспорте нет бензина");
	else if(g_VehicleInfo[vehicleid][Engine] == 0) SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Чтобы завести двигатель нажмите 'Num2'{26931c} или введите '/en'");
	Speedometer_SetSpeed(playerid, 0);
	Speedometer_SetFuel(playerid, g_VehicleInfo[vehicleid][Fuel]);
	Speedometer_Show(playerid, vehicleid);
	return true;
}

static stock bool:Player_OnDriver(playerid, vehicleid)
{
	if(g_Unix == g_TicksFlood[playerid][6])
	{
		Kick(playerid);
		return false;
	}
	if(!Vehicle_ConfirmEntry(playerid, vehicleid)) return false;

	g_DriverVehicleOld[vehicleid] = g_DriverVehicle[vehicleid] = playerid;
	g_CarId[playerid] = vehicleid;
	if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1) Kick_S(playerid,"[KICK_S] S13");

	GetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	g_LegalDistance[playerid] = ON_DRIVER_DISTANCE;

	new bool:rented = (g_RentCarTF[vehicleid] && g_PlayerRentCar[playerid] != vehicleid);
	if(rented && Vehicle_IsRented(vehicleid)) return Vehicle_RefuseDriver(playerid, "[!] У вас нет ключей от этого транспорта");

	new faction = g_VehicleInfo[vehicleid][Faction];
	if(faction == 31 && g_Practice[playerid] == 1) School_OnDriver(playerid);
	if(!Vehicle_ShowDashboard(playerid, vehicleid)) return false;

	new job = Vehicle_GetJob(vehicleid);
	if(job != 0 && g_PlayerInfo[playerid][pJob] != job)
	{
		return Vehicle_RefuseDriver(playerid, "[!] Вы не можете сесть в транспорт, для устройства на работу введите /gps - город - бюро");
	}
	if(rented) Vehicle_OfferRent(playerid, vehicleid);

	if(faction == 31 && g_PracticeCheckPoint[playerid] > 0 && IsPlayerInRaceCheckpoint(playerid)) School_OnRaceCheckpoint(playerid); // it was not counted on foot
	if(job == 1) return Bus_OnDriver(playerid, vehicleid);
	if(5 <= faction <= 10) return Vehicle_CheckBusiness(playerid, vehicleid);
	if(faction == 38 || faction == 34)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_1,"{26931c}Чтобы начать работу нажмите кнопку `2`");
		return true;
	}
	return Vehicle_CheckFaction(playerid, vehicleid);
}

// Taxi and bus: the driver on duty is told, a bus is paid at once, a taxi on the way out.
static stock bool:Transport_Board(playerid, vehicleid)
{
	foreach(new i: g_OnPlayersStream[playerid])
	{
		if(!IsPlayerInVehicle(i, vehicleid) || GetPlayerState(i) != PLAYER_STATE_DRIVER) continue;

		new bool:taxi = (g_TransportDuty[i] == 1);
		if(!taxi && g_TransportDuty[i] != 2) continue;

		if(!taxi && g_PlayerInfo[playerid][pLevel] == 1)
		{
			SendClientMessage(i, COLOR_NEON_STAGE_4, "Пассажир садится в автобус,он показал вам проездной");
			SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы показали водителю проездной");
			return false;
		}
		if(g_PlayerInfo[playerid][pRCash] < (taxi ? g_TaxiFare : g_TransportFare[i]))
		{
			SendClientMessage(playerid, COLOR_WARNING,"[!] У вас нет денег на проезд,отправляйтесь на работу ((/gps - по работе))");
			RemovePlayerFromVehicle_R(playerid);
			return false;
		}
		if(taxi)
		{
			SendClientMessage(i, COLOR_NEON_STAGE_4, "%s садится в ваше такси", g_PlayerInfo[playerid][pName]);
			Taxi_StartRide(playerid, i, vehicleid);
		}
		else
		{
			SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы заплатили %i$ водителю автобуса", g_TransportFare[i]);
			GivePlayerMoney_J(playerid, -g_TransportFare[i]);
			GivePlayerMoney_J(i, g_TransportFare[i]);
		}
		return false;
	}
	return true;
}

static stock bool:Player_OnPassenger(playerid, vehicleid)
{
	if(!Vehicle_ConfirmEntry(playerid, vehicleid)) return false;

	SetPlayerArmedWeapon(playerid,WEAPON_FIST);
	GetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	g_LegalDistance[playerid] = ON_PASSENGER_DISTANCE;

	if(Transport_IsBus(vehicleid) || Transport_IsTaxi(vehicleid)) return Transport_Board(playerid, vehicleid);
	return true;
}

stock const PRELOADED_ANIM_LIBS[][] = {
	"INT_SHOP", "RAPPING", "SHOP", "BEACH", "SMOKING", "FOOD", "ON_LOOKERS", "DEALER",
	"CRACK", "COP_AMBIENT", "PARK", "INT_HOUSE", "GANGS", "KISSING", "CAR_CHAT", "DODGE",
	"MD_END", "MUSCULAR", "MD_CHASE", "FAT", "SCRATCHING", "BAR", "JST_BUISNESS", "CRIB",
	"BASEBALL", "CHAINSAW", "PED", "DAM_JUMP", "OTB", "Attractors", "TATTOOS", "RYDER",
	"BOMBER", "CASINO", "BD_FIRE", "benchpress", "Freeweights", "CLOTHES", "GHANDS", "HEIST9",
	"LOWRIDER", "MEDIC", "MISC", "PARACHUTE", "PAULNMAC", "PLAYIDLES", "POLICE", "RIOT",
	"ROB_BANK", "SUNBATHE", "SWAT", "WUZI", "SWEET", "CARRY", "PYTHON", "BUDDY",
	"UZI"
};

static stock Player_OnSpawned(playerid)
{
	g_AirbreakWait[playerid] = g_Unix+50;
	if(g_PlayerInfo[playerid][pReg] != 1) return;

	g_Tazer[playerid] = 0;
	if(GetPVarInt(playerid,"Preloaded") == 0)
	{
		for(new i; i < sizeof(PRELOADED_ANIM_LIBS); i++) PreloadAnimLib(playerid, PRELOADED_ANIM_LIBS[i]);

		SetPlayerSkills(playerid);
		SetPlayerScore(playerid, g_PlayerInfo[playerid][pLevel]);
		SetPlayerColor(playerid, PLAYER_TEAM_COLORS[g_PlayerInfo[playerid][pMember]]);
		SetPVarInt(playerid,"Preloaded",1);
	}
	GPS_OFF(playerid);
	g_PlayerFree[playerid] = g_MoneyFree[playerid] = g_PlayerSell[playerid] = g_MoneySell[playerid] = g_ZoneSellId[playerid] = g_TutState[playerid] = -1;
	g_BusRouteNumber[playerid] = 0;
	Job_ClearOnFoot(playerid);

	if(g_PlayerRentCar[playerid] != -1) SetVehicleToRespawn_R(g_PlayerRentCar[playerid]);
	if(g_CarryAnim[playerid]) SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_CARRY);
	Need_UpdateSkin(playerid);

	SetPlayerHealth_R(playerid, (g_PlayerInfo[playerid][pHealth] < 10.0) ? 10.0 : g_PlayerInfo[playerid][pHealth]);
	SetPlayerArmour_R(playerid, g_PlayerInfo[playerid][pArmour]);

	Timer_Stop(g_TimerOnPlayer2[playerid]);
	g_PlayerExitCount[playerid] = -1;
}

// The driver has this long to come back, see OnPlayerExitCar.
static stock Vehicle_StartReturnTimer(playerid, count, reason, const text[])
{
	if(g_TimerOnPlayer2[playerid] != -1) return;

	g_PlayerExitCount[playerid] = count;
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "%s", text);
	g_DeathReason[playerid] = reason;
	g_TimerOnPlayer2[playerid] = SetTimerEx("OnPlayerExitCar",500,true,"i",playerid);
}

static stock Player_OnLeaveDriver(playerid)
{
	g_TicksFlood[playerid][6] = g_Unix;
	g_DriverVehicle[g_CarId[playerid]] = -1;

	if(g_Showerbuy[playerid] == 1) HidePlayerBuy(playerid);
	HideSpeedometer(playerid);

	if(Player_IsOnPhone(playerid)) Player_HoldPhone(playerid);
	if(g_WantedMission[playerid] != -1)
	{
		GPS_OFF(playerid);
		g_WantedMission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING,"[!] Вы покинули транспорт, поиск завершён");
	}
	if(g_Practice[playerid] == 1 && g_PracticeCheckPoint[playerid] != 0) Vehicle_StartReturnTimer(playerid, 10, 2, "{E63030}Вернись обратно в транспорт");
	else if(g_TransportDuty[playerid] == 2) Vehicle_StartReturnTimer(playerid, 100, 3, "{E63030}Вернись обратно в автобус");
}

static stock Player_OnLeavePassenger(playerid)
{
	if(g_Showerbuy[playerid] == 1) HidePlayerBuy(playerid);

	Taxi_EndRide(playerid);
	if(Player_IsOnPhone(playerid)) Player_HoldPhone(playerid);
	else if(g_PlayerInfo[playerid][pCuffed] == 1) SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_CUFFED);
}

// Shows the item that was in the hands when the player left the game.
static stock Hands_Restore(playerid)
{
	new const item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1], value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
	switch(value > 0 ? ITEM_INFO[item][hands_gun] : -1)
	{
		case 1, 2: Hands_GiveWeapon(playerid, item, value);
		case 0, 4:
		{
			g_PlayerInfo[playerid][PlayerWeapon_R] = WEAPON_FIST;
			g_PlayerInfo[playerid][PlayerWeaponAmmo_R] = 0;
			Hands_PlayTake(playerid, item);
		}
		default:
		{
			ClearAnimations(playerid, SYNC_ALL);
			ApplyAnimation_R(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
			ResetPlayerGun(playerid);
			return;
		}
	}
	Hands_Attach(playerid, item);
}

// The first spawn after the login.
static stock Player_OnFirstSpawn(playerid)
{
	Jimmy_Greet(playerid);

	new query[58];
	format(query,sizeof(query),"UPDATE members SET Online=1 WHERE member_id=%i",g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");

	Hands_Restore(playerid);
	g_PlayerInfo[playerid][pOnline] = 1;
}

static stock Player_OnLeaveSpawned(playerid)
{
	if(g_PlayerInfo[playerid][pReg] != 1) return;

	g_AirbreakWait[playerid] = g_Unix+10;
	if(GetPVarInt(playerid,"deathVAR") == 1)
	{
		SetPlayerInterior_R(playerid,g_PlayerInfo[playerid][pInterior]);
		SetPlayerVirtualWorld_R(playerid,g_PlayerInfo[playerid][pVirtualWorld]);
		if(SetPlayerPos_R(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2])) start_death_func(playerid,300);
		return;
	}
	TogglePlayerControllable_R(playerid, 2);
	g_PlayerInfo[playerid][pAFK] = -1;
	if(!g_PlayerInfo[playerid][pOnline]) Player_OnFirstSpawn(playerid);

	Cuffs_TakeOff(playerid);
	if(g_PlayerInfo[playerid][pRope] == 1)
	{
		SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
		RemovePlayerAttachedObject_R(playerid, 8);
		g_PlayerInfo[playerid][pRope] = 0;
	}
	if(g_TransportDuty[playerid] == 1) g_TransportDuty[playerid] = 0;
	else if(g_TransportDuty[playerid] == 2) Bus_EndRoute(playerid);
}

hook OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(oldstate == PLAYER_STATE_DRIVER && newstate == PLAYER_STATE_PASSENGER || oldstate == PLAYER_STATE_PASSENGER && newstate == PLAYER_STATE_DRIVER)
	{
		Kick(playerid);
		return 1;
	}

	// Before the rest: it may stop the callback, and it opens dialogs that closing a window would hide.
	if(oldstate == PLAYER_STATE_ONFOOT)
	{
		if(g_Shower[playerid] == 1) HidePlayerInventory(playerid);
		if(g_Showerbuy[playerid] == 1) HidePlayerBuy(playerid);
	}

	switch(newstate)
	{
		case PLAYER_STATE_ONFOOT: if(!Player_OnFoot(playerid)) return 1;
		case PLAYER_STATE_DRIVER: if(!Player_OnDriver(playerid, GetPlayerVehicleID(playerid))) return 1;
		case PLAYER_STATE_PASSENGER: if(!Player_OnPassenger(playerid, GetPlayerVehicleID(playerid))) return 1;
		case PLAYER_STATE_SPAWNED: Player_OnSpawned(playerid);
		case PLAYER_STATE_SPECTATING:
		{
			if(!g_PlayerInfo[playerid][pAdminLevel] && g_PlayerInfo[playerid][pOnline])
			{
				Kick_S(playerid,"[KICK_S] S10");
				return 1;
			}
		}
	}

	switch(oldstate)
	{
		case PLAYER_STATE_DRIVER: Player_OnLeaveDriver(playerid);
		case PLAYER_STATE_PASSENGER: Player_OnLeavePassenger(playerid);
		case PLAYER_STATE_SPAWNED: Player_OnLeaveSpawned(playerid);
	}
	return 1;
}

// The policemen who follow the phone of this player lose him
static stock Player_HideFromWanted(playerid)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || g_WantedMission[i] != playerid) continue;
		GPS_OFF(i);
		g_WantedMission[i] = -1;
		SendClientMessage(i, COLOR_WARNING, "[!] Человек вошёл в здание, связь с телефоном потеряна");
	}
}

hook OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
	if(Job_IsOnFoot(playerid))
	{
		RemovePlayerAttachedObject_R(playerid, 7);
		DisablePlayerCheckpoint(playerid);
		Job_ClearOnFoot(playerid);
	}
	if(oldinteriorid == 0) Player_HideFromWanted(playerid);
	Streamer_Update(playerid);
	return 1;
}

// Called many times in a second for every player, so it is not a hook
public OnPlayerUpdate(playerid)
{
	if(g_PlayerInfo[playerid][pOnline] && g_PlayerInfo[playerid][pAFK] > -2) g_PlayerInfo[playerid][pAFK] = 0;
	return 1;
}
