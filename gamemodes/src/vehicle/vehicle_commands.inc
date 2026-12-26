#if defined _vehicle_vehicle_commands_included
	#endinput
#endif
#define _vehicle_vehicle_commands_included

// Commands: driver first, administrator after them.

CMD:light(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	if(g_player_info[playerid][pi_interior] != 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете включить тут фары");


	new const vehicleid = GetPlayerVehicleID(playerid);

	if(!SPEEDOMETER_SHOWN[g_vehicle_info[vehicleid][vi_model]])
		return 1;


	g_vehicle_info[vehicleid][vi_lights] = g_vehicle_info[vehicleid][vi_lights] == 0 ? 1 : 0;
	VehicleApplyParams(vehicleid);
	SpeedometerToggle(playerid, 7, 7, g_vehicle_info[vehicleid][vi_lights] == 1);
	PlayerPlaySound(playerid, 6400, 0.0, 0.0, 0.0);


	return 1;
}


CMD:limiter(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	if(!SPEEDOMETER_SHOWN[g_vehicle_info[GetPlayerVehicleID(playerid)][vi_model]])
		return 1;


	g_speed_limiter[playerid] = !g_speed_limiter[playerid];
	SpeedometerToggle(playerid, 8, 11, g_speed_limiter[playerid]);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Ограничитель скорости %s", g_speed_limiter[playerid] ? "включён" : "отключён");
}


CMD:en(playerid)
{
	new const vehicleid = GetPlayerVehicleID(playerid);

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	if(g_vehicle_info[vehicleid][vi_fuel] <= 0 || g_car_wrecked[vehicleid])
		return SendClientMessage(playerid, COLOR_DANGER, "Вызовите механика, у вас проблемы с транспортом");


	if(!SPEEDOMETER_SHOWN[g_vehicle_info[vehicleid][vi_model]])
		return 1;


	g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_engine] == 0 ? 1 : 0;
	VehicleApplyParams(vehicleid);


	return 1;
}


CMD:lock(playerid)
{
	new const vehicleid = g_player_info[playerid][pi_vehicleid];

	if(vehicleid <= 0)
		return 1;


	if(GetVehicleDistanceFromPoint(vehicleid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) >= 5)
		return 1;


	if(g_vehicle_info[vehicleid][vi_key] > g_unix)
		return SendClientMessage(playerid, COLOR_DANGER, "Замок сломан, вызовите механика, у вас проблемы с транспортом");


	return CarSetLocked(playerid, vehicleid, g_vehicle_info[vehicleid][vi_locked] == 0);
}


CMD:eject(playerid, params[])
{
	new targetid;

	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть за рулём");


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /eject [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(targetid == playerid)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в АФК");


	if(!IsPlayerInVehicle(targetid, GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок должен быть в транспорте");


	SendClientMessage(playerid, COLOR_SUCCESS, "Вы выкинули из транспорта %s", g_player_info[targetid][pi_name]);
	SendClientMessage(targetid, COLOR_SUCCESS, "Вас выкинул из транспорта %s", g_player_info[playerid][pi_name]);
	ClearAnimations(targetid, SYNC_ALL);
	VehicleEjectPlayer(targetid);


	return 1;
}


CMD:gocar(playerid, params[])
{
	new vehicleid;

	if(!AdminHasLevel(playerid, 3))
		return 1;


	if(sscanf(params, "i", vehicleid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gocar [id авто]");


	if(GetVehicleModel(vehicleid) == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорта с таким номером нет");


	new
		Float:x,
		Float:y,
		Float:z;
	new const world = GetVehicleVirtualWorld(vehicleid);

	GetVehiclePos(vehicleid, x, y, z);
	SetPlayerVirtualWorldEx(playerid, world);
	SetPlayerPosEx(playerid, x, y + 2, z);


	return SendClientMessage(playerid, COLOR_DANGER, "Вы возле авто № %i, вирт. мир: %i", vehicleid, world);
}


CMD:setfuel(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");


	new const vehicleid = GetPlayerVehicleID(playerid);

	g_vehicle_info[vehicleid][vi_fuel] = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];


	return SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт заправлен");
}


CMD:setcarhp(playerid, params[])
{
	new
		targetid,
		health;

	if(!AdminHasLevel(playerid, 9))
		return 1;


	if(sscanf(params, "ui", targetid, health))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /setcarhp [id] [количество]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!IsPlayerInAnyVehicle(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в транспорте");


	return SetVehicleHealthEx(GetPlayerVehicleID(targetid), health);
}


CMD:veh(playerid, params[])
{
	new
		model,
		colour1,
		colour2;

	if(!AdminHasLevel(playerid, 4))
		return 1;


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не должны быть в транспорте");


	if(sscanf(params, "iii", model, colour1, colour2))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /veh [id car] [цвет 1] [цвет 2]");


	switch(model)
	{
		case 537, 538, 569, 570:
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя создать это авто"); // trains
	}


	if(!(400 <= model <= 611))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Номер транспорта не может быть меньше 400 и больше 611");


	if(!(0 <= colour1 <= 255) || !(0 <= colour2 <= 255))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Номер цвета не может быть меньше 0 и больше 255");


	new
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);

	new vehicleid = CreateVehicle(model, x + 2, y, z + 0.2, angle, colour1, colour2, 1200);

	if(vehicleid == INVALID_VEHICLE_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не создан: на сервере слишком много транспорта");


	VehicleClearData(vehicleid);
	g_admin_vehicle[vehicleid] = true;
	g_vehicle_info[vehicleid][vi_model] = model;
	g_vehicle_info[vehicleid][vi_fuel] = CAR_DATA[model][vm_max_fuel];
	g_vehicle_info[vehicleid][vi_color][0] = colour1;
	g_vehicle_info[vehicleid][vi_color][1] = colour2;
	g_vehicle_info[vehicleid][vi_vehicle_health] = 1000;
	SetVehicleHealth(vehicleid, 1000);
	SetVehicleVirtualWorld(vehicleid, g_player_info[playerid][pi_virtual_world]);
	LinkVehicleToInterior(vehicleid, g_player_info[playerid][pi_interior]);

	new text[90];

	format(text, sizeof text, "Администратор %s создал транспорт (/veh), ID: %i", g_player_info[playerid][pi_name], model);
	AdminMessage(text, COLOR_DANGER);


	return SendClientMessage(playerid, COLOR_DANGER, "Точка для транспорта ID %i установлена", model);
}


CMD:dveh(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;

	else if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте");

	else if(g_admin_vehicle[GetPlayerVehicleID(playerid)] == true)
	{
		HideVeh(GetPlayerVehicleID(playerid));

		new message[80];

		format(message, sizeof message, "Администратор %s удалил транспорт (/veh)", g_player_info[playerid][pi_name]);
		AdminMessage(message, COLOR_DANGER);

		return 1;
	}

	else
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот транспорт нельзя удалить");
}


CMD:daveh(playerid)
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	for(new i = 1; i < MAX_VEHICLES; i++)
	{
		if(!GetVehicleModel(i))
			continue;


		if(g_admin_vehicle[i] != true)
			continue;


		HideVeh(i);
	}


	new message[80];

	format(message, sizeof message, "Администратор %s очистил сервер от машин (/veh)", g_player_info[playerid][pi_name]);
	AdminMessage(message, COLOR_DANGER);


	return 1;
}


// ------------------------------ rented car ------------------------------

stock RentOpenMenu(playerid)
{
	new const model = g_vehicle_info[g_player_rent_car[playerid]][vi_model];
	new message[100];

	format(message, sizeof message, "%s | Цена аренды: %i$", CAR_DATA[model][vm_name], CAR_DATA[model][vm_price] / 1000);

	return Dialog_Open(playerid, Dialog:RentMenu, DIALOG_STYLE_LIST, "Меню аренды", message, "Выбрать", "Отмена");
}


CMD:rm(playerid, params[])
{
	if(g_player_rent_car[playerid] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет арендованного транспорта");


	RentOpenMenu(playerid);


	return 1;
}
