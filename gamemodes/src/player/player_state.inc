#if defined _player_player_state_included
	#endinput
#endif
#define _player_player_state_included

const Float:ON_DRIVER_DISTANCE = 200.0;
const Float:ON_PASSENGER_DISTANCE = 200.0;

#include <YSI_Coding\y_hooks>

// OnPlayerStateChange: getting in and out of vehicles, spawning.
// The functions that return bool stop the callback with false: the player was refused, kicked or needs nothing more.

static stock PlayerHoldPhone(playerid)
{
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_USECELLPHONE);
	SetPlayerAttachedObjectEx(playerid, 9, 330, 6);
}


static stock bool:PlayerIsOnPhone(playerid)
{
	return g_called_studio[playerid] != 0 || g_mobile[playerid] != INVALID_PLAYER_ID;
}


static stock bool:PlayerOnFoot(playerid)
{
	if(AuthIsPending(playerid))
	{
		KickAtOnce(playerid, "[KICK_S] S14");

		return false;
	}


	if(g_eject_check[playerid] > 0)
	{
		g_eject_check[playerid] = 0;
		TimerStop(g_eject_timer[playerid]);
	}


	if(g_transport_duty[playerid] == 1)
	{
		g_transport_duty[playerid] = 0;
		SendClientMessage(playerid, COLOR_INFO, "Вы закончили смену");
	}


	if(g_called_studio[playerid] == 3)
	{
		new string[46];

		format(string, sizeof string, "%s покинул прямой эфир", g_player_info[playerid][pi_name]);
		SendFactionMessage(23, COLOR_NEWS, string);
		g_called_studio[playerid] = 0;
	}


	if(g_wanted_mission[playerid] != -1)
	{
		GpsStop(playerid);
		g_wanted_mission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Связь потеряна");
	}


	if(g_carry_anim[playerid] != 0)
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_CARRY);


	return true;
}


// The player must be in the vehicle that OnPlayerEnterVehicle let them into.
static stock bool:VehicleConfirmEntry(playerid, vehicleid)
{
	if(g_kick_timer[playerid] != -1)
		return false;


	if(g_id_veh[playerid] != vehicleid || !g_use_enter[playerid])
	{
		KickPlayer(playerid, KICK_VEHICLE_JUMP);

		return false;
	}


	g_use_enter[playerid] = false;


	return true;
}


static stock bool:VehicleRefuseDriver(playerid, const text[])
{
	VehicleEjectAndStop(playerid);
	SendClientMessage(playerid, COLOR_WARNING, "%s", text);

	return false;
}


// Business transport: the owner drives the one of their business, a worker the one of the business they work for.
static stock bool:VehicleCheckBusiness(playerid, vehicleid)
{
	new
		business = g_player_info[playerid][pi_business],
		bool:worker = (business == -1);

	if(worker)
		business = g_player_info[playerid][pi_job];


	if(worker && business == 0 || g_vehicle_info[vehicleid][vi_faction] != g_business_info[business][bi_class])
		return VehicleRefuseDriver(playerid, "[!] Вы не можете управлять этим транспортом");


	return !worker;
}


static stock bool:VehicleCheckFaction(playerid, vehicleid)
{
	for(new i = 0; i < sizeof VEHICLE_ACCESS; i++)
	{
		if(VEHICLE_ACCESS[i][va_faction] != g_vehicle_info[vehicleid][vi_faction])
			continue;


		if(VEHICLE_ACCESS[i][va_member] == g_player_info[playerid][pi_member])
			return true;


		if(VEHICLE_ACCESS[i][va_free_model] == g_vehicle_info[vehicleid][vi_model])
			return true;


		return VehicleRefuseDriver(playerid, VEHICLE_ACCESS[i][va_text]);
	}

	return true;
}


// The player is back in the vehicle of the work or of the practice in time.
static stock ExitStopCountdown(playerid)
{
	TimerStop(g_player_timer[playerid]);
	g_player_exit_count[playerid] = -1;
	g_death_reason[playerid] = 0;
}


// The one who rents it may be far away.
stock VehicleIsRented(vehicleid)
{
	foreach(new i: Player)
	{
		if(g_player_rent_car[i] == vehicleid)
			return true;
	}

	return false;
}


static stock VehicleOfferRent(playerid, vehicleid)
{
	new string[108];

	format(
		string,
		sizeof string,
		"У вас нет ключей от этого транспорта, вам нужно его арендовать\nЦена аренды: %i$",
		CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_price] / 1000
	);
	Dialog_Open(playerid, Dialog:RentOffer, DIALOG_STYLE_MSGBOX, "Аренда авто", string, "Да", "Нет");
	g_rent_vehicle[playerid] = vehicleid;
}


// The job that the driver must have, 0 if any
static stock VehicleGetJob(vehicleid)
{
	if(TransportIsBus(vehicleid))
		return 1;


	if(TransportIsTaxi(vehicleid))
		return 2;


	return g_vehicle_info[vehicleid][vi_faction] == 34 ? 3 : 0;
}


static stock bool:BusOnDriver(playerid, vehicleid)
{
	SendClientMessage(playerid, COLOR_SUCCESS, "{26931c}Чтобы начать работу, нажмите кнопку 2");

	if(g_transport_duty[playerid] != 2)
		return true;


	if(g_player_exit_count[playerid] == -1)
		return true;


	// back to the bus in time, or into another one: then the route is over
	if(g_last_bus[playerid] != vehicleid)
		BusEndRoute(playerid);
	else
	{
		ExitStopCountdown(playerid);

		if(IsPlayerInRaceCheckpoint(playerid)) // it was not counted on foot
			BusOnRaceCheckpoint(playerid);
	}


	return false;
}


// The practice of the driving school begins or goes on.
static stock SchoolOnDriver(playerid)
{
	if(g_practice_check_point[playerid] != 0)
		ExitStopCountdown(playerid);
	else
	{
		Dialog_Open(
			playerid,
			Dialog:PracticeStart,
			DIALOG_STYLE_MSGBOX,
			"Практика",
			"Следуйте по маркерам\nНе разбивая транспорт и не превышая\nположенную скорость в городе\n\n(кнопка H - поднять шлагбаум)\n(NUM 6 - ограничитель скорости)",
			"Выбрать",
			""
		);
	}
}


// Bicycles and the like have no speedometer, their engine always works. Returns false for them.
static stock bool:VehicleShowDashboard(playerid, vehicleid)
{
	if(!SPEEDOMETER_SHOWN[g_vehicle_info[vehicleid][vi_model]])
	{
		g_vehicle_info[vehicleid][vi_engine] = 1;
		SetVehicleParamsEx(vehicleid, 1, g_vehicle_info[vehicleid][vi_lights], 0, g_vehicle_info[vehicleid][vi_locked], 0, 0, 0);

		return false;
	}


	if(g_vehicle_info[vehicleid][vi_fuel] <= 0)
		SendClientMessage(playerid, COLOR_DANGER, "В транспорте нет бензина");

	else if(g_vehicle_info[vehicleid][vi_engine] == 0)
		SendClientMessage(playerid, COLOR_SUCCESS, "Чтобы завести двигатель, нажмите 'Num2'{26931c} или введите '/en'");


	SpeedometerSetSpeed(playerid, 0);
	SpeedometerSetFuel(playerid, g_vehicle_info[vehicleid][vi_fuel]);
	SpeedometerShow(playerid, vehicleid);


	return true;
}


static stock bool:PlayerOnDriver(playerid, vehicleid)
{
	if(g_unix == g_ticks_flood[playerid][6])
	{
		Kick(playerid);

		return false;
	}


	if(!VehicleConfirmEntry(playerid, vehicleid))
		return false;


	g_driver_vehicle_old[vehicleid] = g_driver_vehicle[vehicleid] = playerid;
	g_car_id[playerid] = vehicleid;

	if(g_player_info[playerid][pi_cuffed] == 1 || g_player_info[playerid][pi_rope] == 1)
		KickAtOnce(playerid, "[KICK_S] S13");


	GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	g_legal_distance[playerid] = ON_DRIVER_DISTANCE;

	new bool:rented = (g_rent_car_tf[vehicleid] && g_player_rent_car[playerid] != vehicleid);

	if(rented && VehicleIsRented(vehicleid))
		return VehicleRefuseDriver(playerid, "[!] У вас нет ключей от этого транспорта");


	new faction = g_vehicle_info[vehicleid][vi_faction];

	if(faction == 31 && g_practice[playerid] == 1)
		SchoolOnDriver(playerid);


	if(!VehicleShowDashboard(playerid, vehicleid))
		return false;


	new job = VehicleGetJob(vehicleid);

	if(job != 0 && g_player_info[playerid][pi_job] != job)
		return VehicleRefuseDriver(playerid, "[!] Вы не можете сесть в транспорт, для устройства на работу введите /gps - город - бюро");


	if(rented)
		VehicleOfferRent(playerid, vehicleid);


	if(faction == 31 && g_practice_check_point[playerid] > 0 && IsPlayerInRaceCheckpoint(playerid)) // it was not counted on foot
		SchoolOnRaceCheckpoint(playerid);


	if(job == 1)
		return BusOnDriver(playerid, vehicleid);


	if(5 <= faction <= 10)
		return VehicleCheckBusiness(playerid, vehicleid);


	if(faction == 38 || faction == 34)
	{
		SendClientMessage(playerid, COLOR_SUCCESS, "{26931c}Чтобы начать работу нажмите кнопку 2");

		return true;
	}


	return VehicleCheckFaction(playerid, vehicleid);
}


// Taxi and bus: the driver on duty is told, a bus is paid at once, a taxi on the way out.
static stock bool:TransportBoard(playerid, vehicleid)
{
	foreach(new i: g_streamed_players[playerid])
	{
		if(!IsPlayerInVehicle(i, vehicleid))
			continue;


		if(GetPlayerState(i) != PLAYER_STATE_DRIVER)
			continue;


		new bool:taxi = (g_transport_duty[i] == 1);

		if(!taxi && g_transport_duty[i] != 2)
			continue;


		if(!taxi && g_player_info[playerid][pi_level] == 1)
		{
			SendClientMessage(i, COLOR_INFO, "Пассажир садится в автобус, он показал вам проездной");
			SendClientMessage(playerid, COLOR_INFO, "Вы показали водителю проездной");

			return false;
		}


		if(g_player_info[playerid][pi_cash] < (taxi ? g_taxi_fare : g_transport_fare[i]))
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет денег на проезд, отправляйтесь на работу ((/gps - по работе))");
			VehicleEjectAndStop(playerid);

			return false;
		}


		if(taxi)
		{
			SendClientMessage(i, COLOR_INFO, "%s садится в ваше такси", g_player_info[playerid][pi_name]);
			TaxiStartRide(playerid, i, vehicleid);
		}
		else
		{
			SendClientMessage(playerid, COLOR_INFO, "Вы заплатили %i$ водителю автобуса", g_transport_fare[i]);
			MoneyGiveCash(playerid, -g_transport_fare[i]);
			MoneyGiveCash(i, g_transport_fare[i]);
		}


		return false;
	}

	return true;
}


static stock bool:PlayerOnPassenger(playerid, vehicleid)
{
	if(!VehicleConfirmEntry(playerid, vehicleid))
		return false;


	SetPlayerArmedWeapon(playerid, WEAPON_FIST);
	GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	g_legal_distance[playerid] = ON_PASSENGER_DISTANCE;

	if(TransportIsBus(vehicleid) || TransportIsTaxi(vehicleid))
		return TransportBoard(playerid, vehicleid);


	return true;
}


static const PRELOADED_ANIM_LIBS[][] =
{
	"INT_SHOP", "RAPPING", "SHOP", "BEACH", "SMOKING", "FOOD", "ON_LOOKERS", "DEALER",
	"CRACK", "COP_AMBIENT", "PARK", "INT_HOUSE", "GANGS", "KISSING", "CAR_CHAT", "DODGE",
	"MD_END", "MUSCULAR", "MD_CHASE", "FAT", "SCRATCHING", "BAR", "JST_BUISNESS", "CRIB",
	"BASEBALL", "CHAINSAW", "PED", "DAM_JUMP", "OTB", "Attractors", "TATTOOS", "RYDER",
	"BOMBER", "CASINO", "BD_FIRE", "benchpress", "Freeweights", "CLOTHES", "GHANDS", "HEIST9",
	"LOWRIDER", "MEDIC", "MISC", "PARACHUTE", "PAULNMAC", "PLAYIDLES", "POLICE", "RIOT",
	"ROB_BANK", "SUNBATHE", "SWAT", "WUZI", "SWEET", "CARRY", "PYTHON", "BUDDY",
	"UZI"
};

static stock PlayerOnSpawned(playerid)
{
	g_airbreak_wait[playerid] = g_unix + 50;

	if(g_player_info[playerid][pi_registered] != 1)
		return;


	g_tazer[playerid] = 0;

	if(!g_player_temp[playerid][pt_preloaded])
	{
		for(new i = 0; i < sizeof PRELOADED_ANIM_LIBS; i++)
			PreloadAnimLib(playerid, PRELOADED_ANIM_LIBS[i]);


		SetPlayerSkills(playerid);
		SetPlayerScore(playerid, g_player_info[playerid][pi_level]);
		SetPlayerColor(playerid, PLAYER_TEAM_COLORS[g_player_info[playerid][pi_member]]);
		g_player_temp[playerid][pt_preloaded] = true;
	}


	GpsStop(playerid);
	g_player_free[playerid] = g_money_free[playerid] = g_player_sell[playerid] = g_money_sell[playerid] = g_zone_sell_id[playerid] = g_tut_state[playerid] = -1;
	g_bus_route_number[playerid] = 0;
	JobClearOnFoot(playerid);

	if(g_player_rent_car[playerid] != -1)
		SetVehicleToRespawnEx(g_player_rent_car[playerid]);


	if(g_carry_anim[playerid] != 0)
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_CARRY);


	NeedUpdateSkin(playerid);

	SetPlayerHealthEx(playerid, (g_player_info[playerid][pi_health] < 10.0) ? 10.0 : g_player_info[playerid][pi_health]);
	SetPlayerArmourEx(playerid, g_player_info[playerid][pi_armour]);

	TimerStop(g_player_timer[playerid]);
	g_player_exit_count[playerid] = -1;
}


// The driver has this long to come back, see OnPlayerExitCar.
static stock VehicleStartReturnTimer(playerid, count, reason, const text[])
{
	if(g_player_timer[playerid] != -1)
		return;


	g_player_exit_count[playerid] = count;
	SendClientMessage(playerid, COLOR_DANGER, "%s", text);
	g_death_reason[playerid] = reason;
	g_player_timer[playerid] = SetTimerEx("OnPlayerExitCar", 500, true, "i", playerid);
}


static stock PlayerOnLeaveDriver(playerid)
{
	g_ticks_flood[playerid][6] = g_unix;
	g_driver_vehicle[g_car_id[playerid]] = -1;

	if(g_shop_open[playerid] == 1)
		HidePlayerBuy(playerid);


	HideSpeedometer(playerid);

	if(PlayerIsOnPhone(playerid))
		PlayerHoldPhone(playerid);


	if(g_wanted_mission[playerid] != -1)
	{
		GpsStop(playerid);
		g_wanted_mission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы покинули транспорт, поиск завершён");
	}


	if(g_practice[playerid] == 1 && g_practice_check_point[playerid] != 0)
		VehicleStartReturnTimer(playerid, 10, 2, "{E63030}Вернись обратно в транспорт");

	else if(g_transport_duty[playerid] == 2)
		VehicleStartReturnTimer(playerid, 100, 3, "{E63030}Вернись обратно в автобус");
}


static stock PlayerOnLeavePassenger(playerid)
{
	if(g_shop_open[playerid] == 1)
		HidePlayerBuy(playerid);


	TaxiEndRide(playerid);

	if(PlayerIsOnPhone(playerid))
		PlayerHoldPhone(playerid);

	else if(g_player_info[playerid][pi_cuffed] == 1)
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_CUFFED);
}


// Shows the item that was in the hands when the player left the game or died: a spawn takes the weapon away.
stock HandsRestore(playerid)
{
	new const
		item = g_left_inventory[playerid][li_item][1],
		value = g_left_inventory[playerid][li_amount][1];

	switch(value > 0 ? ITEM_INFO[item][ii_hands_gun] : -1)
	{
		case 1, 2:
		{
			ResetPlayerWeapons(playerid); // the ammunition would add up
			HandsGiveWeapon(playerid, item, value);
		}

		case 0, 3, 4:
		{
			g_player_info[playerid][pi_weapon] = WEAPON_FIST;
			g_player_info[playerid][pi_weapon_ammo] = 0;
			HandsPlayTake(playerid, item);
			HandsGiveCamera(playerid, item);
		}

		default:
		{
			ClearAnimations(playerid, SYNC_ALL);
			ApplyAnimationEx(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
			ResetPlayerGun(playerid);

			return;
		}
	}


	HandsAttach(playerid, item);
}


// The first spawn after the login.
static stock PlayerOnFirstSpawn(playerid)
{
	JimmyGreet(playerid);
	HandsRestore(playerid);
	g_player_info[playerid][pi_online] = 1;
}


static stock PlayerOnLeaveSpawned(playerid)
{
	if(g_player_info[playerid][pi_registered] != 1)
		return;


	g_airbreak_wait[playerid] = g_unix + 10;

	if(g_player_temp[playerid][pt_wounded])
	{
		SetPlayerInteriorEx(playerid, g_player_info[playerid][pi_interior]);
		SetPlayerVirtualWorldEx(playerid, g_player_info[playerid][pi_virtual_world]);

		if(SetPlayerPosEx(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]))
			DeathStart(playerid, 300);

		return;
	}


	TogglePlayerControllableEx(playerid, 2);
	g_player_info[playerid][pi_afk] = -1;

	if(g_player_info[playerid][pi_online] == 0)
		PlayerOnFirstSpawn(playerid);

	else if(g_left_inventory[playerid][li_item][1] > 0)
		HandsRestore(playerid);


	CuffsTakeOff(playerid);

	if(g_player_info[playerid][pi_rope] == 1)
	{
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
		RemovePlayerAttachedObjectEx(playerid, 8);
		g_player_info[playerid][pi_rope] = 0;
	}


	if(g_transport_duty[playerid] == 1)
		g_transport_duty[playerid] = 0;

	else if(g_transport_duty[playerid] == 2)
		BusEndRoute(playerid);
}


hook OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if(oldstate == PLAYER_STATE_DRIVER && newstate == PLAYER_STATE_PASSENGER || oldstate == PLAYER_STATE_PASSENGER && newstate == PLAYER_STATE_DRIVER)
	{
		Kick(playerid);

		return 1;
	}


	// Before the rest: it may stop the callback, and it opens dialogs that closing a window would hide.
	if(oldstate == PLAYER_STATE_ONFOOT || newstate == PLAYER_STATE_WASTED) // the inventory opened in a vehicle too
	{
		if(g_inventory_open[playerid] == 1)
			HidePlayerInventory(playerid);


		if(g_shop_open[playerid] == 1)
			HidePlayerBuy(playerid);
	}


	switch(newstate)
	{
		case PLAYER_STATE_ONFOOT:
			if(!PlayerOnFoot(playerid))
				return 1;

		case PLAYER_STATE_DRIVER:
			if(!PlayerOnDriver(playerid, GetPlayerVehicleID(playerid)))
				return 1;

		case PLAYER_STATE_PASSENGER:
			if(!PlayerOnPassenger(playerid, GetPlayerVehicleID(playerid)))
				return 1;

		case PLAYER_STATE_SPAWNED:
			PlayerOnSpawned(playerid);

		case PLAYER_STATE_SPECTATING:
		{
			if(g_player_info[playerid][pi_admin_level] == 0 && g_player_info[playerid][pi_online] != 0)
			{
				KickAtOnce(playerid, "[KICK_S] S10");

				return 1;
			}
		}
	}


	switch(oldstate)
	{
		case PLAYER_STATE_DRIVER:
			PlayerOnLeaveDriver(playerid);

		case PLAYER_STATE_PASSENGER:
			PlayerOnLeavePassenger(playerid);

		case PLAYER_STATE_SPAWNED:
			PlayerOnLeaveSpawned(playerid);
	}


	return 1;
}


// The policemen who follow the phone of this player lose him
static stock PlayerHideFromWanted(playerid)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_wanted_mission[i] != playerid)
			continue;


		GpsStop(i);
		g_wanted_mission[i] = -1;
		SendClientMessage(i, COLOR_WARNING, "[!] Человек вошёл в здание, связь с телефоном потеряна");
	}
}


hook OnPlayerInteriorChange(playerid, newinteriorid, oldinteriorid)
{
	if(JobIsOnFoot(playerid))
	{
		RemovePlayerAttachedObjectEx(playerid, 7);
		DisablePlayerCheckpoint(playerid);
		JobClearOnFoot(playerid);
	}


	if(oldinteriorid == 0)
		PlayerHideFromWanted(playerid);


	Streamer_Update(playerid);


	return 1;
}


// Called many times in a second for every player, so it is not a hook
public OnPlayerUpdate(playerid)
{
	if(g_player_info[playerid][pi_online] != 0 && g_player_info[playerid][pi_afk] > -2)
		g_player_info[playerid][pi_afk] = 0;

	return 1;
}
