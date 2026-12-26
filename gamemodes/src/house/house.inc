#if defined _house_house_included
	#endinput
#endif
#define _house_house_included

// Doors, the garage, the bathroom and the rent indicator.

forward WashTimer(playerid); // Timer

// The text of the dialogs that offer a house, the first line is about its price
stock HouseDescribe(houseid, const price[], text[], size)
{
	format(text, size, "%s\n\nКласс: %s\nКомнат: %i\nГараж: %s\nЭтажей: %i\n\nНомер дома: %i\nГород: %s",
		price, HOUSE_CLASS[g_house_info[houseid][hi_class]], g_house_info[houseid][hi_rooms], HOUSE_GARAGE[g_house_info[houseid][hi_garage]],
		g_house_info[houseid][hi_floors], houseid, CITY_NAMES[g_house_info[houseid][hi_city] - 1]);
}


stock HouseEnter(playerid, areaid)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	if(g_house_info[areaid][hi_owned] == -1)
	{
		new
			string[LEN_HOUSE_TEXT],
			price[LEN_HOUSE_PRICE];

		format(price, sizeof price, "Цена: %i$", g_house_info[areaid][hi_value]);
		HouseDescribe(areaid, price, string, sizeof string);
		Dialog_Open(playerid, Dialog:HouseForSale, DIALOG_STYLE_MSGBOX, "Продаётся", string, "Купить", "Отмена");
	}

	else if(g_house_info[areaid][hi_lock] == 0)
	{
		SetPlayerVirtualWorldEx(playerid, areaid);
		SetPlayerPosEx(playerid, g_house_info[areaid][hi_exitx], g_house_info[areaid][hi_exity], g_house_info[areaid][hi_exitz]);
		SetPlayerInteriorEx(playerid, g_house_info[areaid][hi_interior]);
	}

	else
		ShowMessageTd(playerid, "~w~House ~r~Locked", 0, 0, 0);


	return 1;
}


stock HouseExit(playerid, id)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	new const bool:owner = (g_player_info[playerid][pi_id] == g_house_info[id][hi_owned]);

	if(owner)
		g_house_info[id][hi_lock] = 0;

	else if(g_house_info[id][hi_lock] == 1)
		return ShowMessageTd(playerid, "~w~House ~r~Locked", 0, 0, 0);


	SetPlayerVirtualWorldEx(playerid, 0);
	SetPlayerPosEx(playerid, g_house_info[id][hi_entrancex], g_house_info[id][hi_entrancey], g_house_info[id][hi_entrancez]);
	SetPlayerInteriorEx(playerid, 0);

	if(owner)
		ShowMessageTd(playerid, "~w~House ~y~Unlock", 0, 0, 0);


	return 1;
}


stock HouseSetLock(playerid, houseid, bool:lock)
{
	g_house_info[houseid][hi_lock] = lock;

	new query[92];

	format(query, sizeof query, "UPDATE `"TBL_HOUSE"` SET `Lock` = '%i' WHERE `ID` = '%i'", g_house_info[houseid][hi_lock], g_house_info[houseid][hi_id]);
	mysql_tquery(g_sql, query, "", "");

	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, lock ? "закрыл(а) дом" : "открыл(а) дом", COLOR_PURPLE, RADIUS_TAG, 10000);
	ShowMessageTd(playerid, lock ? "~w~House ~r~Lock" : "~w~House ~y~Unlock", 0, 0, 0);
}


// The player goes through the gate of the garage on foot or in the own vehicle with everyone inside
static stock GaragePass(playerid, const Float:pos[], interior, world)
{
	new const vehicleid = GetPlayerVehicleID(playerid);

	if(vehicleid == 0)
	{
		SetPlayerInteriorEx(playerid, interior);
		SetPlayerVirtualWorldEx(playerid, world);
		SetPlayerPosEx(playerid, pos[0], pos[1], pos[2]);
		SetPlayerFacingAngle(playerid, pos[3]);

		return 1;
	}


	if(g_player_info[playerid][pi_vehicleid] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет транспорта");


	if(g_player_info[playerid][pi_vehicleid] != vehicleid)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулём транспорта");


	for(new i = 0; i < MAX_COORDS_ANGLE; i++)
		g_vehicle_info[vehicleid][vi_current_pos][i] = pos[i];


	g_vehicle_info[vehicleid][vi_interior] = interior;
	g_vehicle_info[vehicleid][vi_world] = world;
	g_vehicle_info[vehicleid][vi_lights] = 0;

	LinkVehicleToInterior(vehicleid, interior);
	SetVehicleVirtualWorld(vehicleid, world);
	SetVehiclePosition(vehicleid, pos[0], pos[1], pos[2]);
	SetVehicleZAngle(vehicleid, pos[3]);
	SetVehicleParamsEx(vehicleid, g_vehicle_info[vehicleid][vi_engine], 0, 0, g_vehicle_info[vehicleid][vi_locked], 0, 0, 0);

	foreach(new i: Player)
	{
		if(GetPlayerVehicleID(i) != vehicleid)
			continue;


		SetPlayerVirtualWorldEx(i, world);
		SetPlayerInteriorEx(i, interior);
	}


	return ShowMessageTd(playerid, "~w~Parked ~y~Car~n~", 0, 0, 0);
}


stock GarageEnterVehicle(playerid, houseid)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	if(g_house_info[houseid][hi_garage] != 1)
		return 1;


	if(g_house_info[houseid][hi_lock] == 1 || g_house_info[houseid][hi_owned] == -1)
		return ShowMessageTd(playerid, "~w~House ~r~Locked", 0, 0, 0);


	return GaragePass(playerid, g_house_info[houseid][hi_garage_car_pos], g_house_info[houseid][hi_interior], houseid);
}


stock GarageExitVehicle(playerid, houseid)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;


	return GaragePass(playerid, g_house_info[houseid][hi_car_pos], 0, 0);
}


stock HouseExitGarage(playerid, houseid)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	if(GetPlayerVehicleID(playerid))
		return 1;

	else if(g_player_info[playerid][pi_virtual_world] == houseid)
	{
		SetPlayerInteriorEx(playerid, g_house_info[houseid][hi_interior]);
		SetPlayerPosEx(playerid, g_house_info[houseid][hi_exitx], g_house_info[houseid][hi_exity], g_house_info[houseid][hi_exitz]);
	}


	return 1;
}


stock WashStart(playerid)
{
	if(g_player_info[playerid][pi_hygiene] >= 80)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы чисты");


	g_player_info[playerid][pi_hygiene] += 1;

	SetPlayerPosEx(playerid, 215.0075, 436.9210, 2220.2681); // Warp the player
	WashOnEnterArea(playerid);


	return 1;
}


stock WashOnEnterArea(playerid)
{
	SetPlayerCameraPos(playerid, 213.7358, 439.9858, 2220.2769);
	SetPlayerCameraLookAt(playerid, 214.7818, 442.2412, 2220.2769);
	WashStartTimer(playerid);

	if(SKIN_DATA[g_player_info[playerid][pi_skin]][sk_wear] == 2) // если в скине бомжа
	{
		SkinTakeOff(playerid);
		SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);
		PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	}


	TogglePlayerControllableEx(playerid, 0);


	return 1;
}


static stock WashStartTimer(playerid)
{
	TimerStop(g_washroom_timer[playerid]);
	g_washroom_timer[playerid] = SetTimerEx("WashTimer", 5000, true, "i", playerid);

	return 1;
}

public WashTimer(playerid)
{
	if(g_player_info[playerid][pi_hygiene] + 10 < 100)
	{
		g_player_info[playerid][pi_hygiene] += 10;
		NeedShowHygiene(playerid);

		return 1;
	}


	g_player_info[playerid][pi_hygiene] = 100;

	new const areaid = g_player_area_id[playerid];

	if(areaid == -1 || g_area_type[areaid] != AREA_TYPE_WASHROOM)
	{
		TimerStop(g_washroom_timer[playerid]);

		return 1;
	}


	// it stops the timer itself; while it refuses, the timer goes on, or the player stays frozen in the shower
	if(g_player_info[playerid][pi_afk] < 1)
		WashCancel(playerid, g_area_id[areaid]);


	return 1;
}


stock WashCancel(playerid, houseid)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 0;


	TimerStop(g_washroom_timer[playerid]);

	if(g_player_info[playerid][pi_hygiene] > 0)
	{
		TogglePlayerControllableEx(playerid, 1);
		SetPlayerVirtualWorldEx(playerid, houseid);
		SetPlayerPosEx(playerid, g_house_info[houseid][hi_exitx], g_house_info[houseid][hi_exity], g_house_info[houseid][hi_exitz]); // Warp the player
		SetPlayerInteriorEx(playerid, g_house_info[houseid][hi_interior]);
		SetCameraBehindPlayer(playerid);
		g_flood_enter_exit[playerid] = g_unix + 2;
	}


	return 1;
}

