#if defined _vehicle_vehicle_commands_included
	#endinput
#endif
#define _vehicle_vehicle_commands_included

// Commands: driver first, administrator after them.

CMD:light(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 1;
	if(g_PlayerInfo[playerid][pInterior] != 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете включить тут фары");

	new const vehicleid = GetPlayerVehicleID(playerid);
	if(!SPEEDOMETER_SHOWN[g_VehicleInfo[vehicleid][Model]]) return 1;

	g_VehicleInfo[vehicleid][Lights] = g_VehicleInfo[vehicleid][Lights] == 0 ? 1 : 0;
	Vehicle_ApplyParams(vehicleid);
	Speedometer_Toggle(playerid, 7, 7, g_VehicleInfo[vehicleid][Lights] == 1);
	PlayerPlaySound(playerid, 6400, 0.0, 0.0, 0.0);
	return 1;
}

CMD:limiter(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !SPEEDOMETER_SHOWN[g_VehicleInfo[GetPlayerVehicleID(playerid)][Model]]) return 1;

	g_SpeedLimiter[playerid] = !g_SpeedLimiter[playerid];
	Speedometer_Toggle(playerid, 8, 11, g_SpeedLimiter[playerid]);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Ограничитель скорости %s", g_SpeedLimiter[playerid] ? "включен" : "отключен");
}

CMD:en(playerid)
{
	new const vehicleid = GetPlayerVehicleID(playerid);
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 1;
	if(g_VehicleInfo[vehicleid][Fuel] <= 0 || g_CarWrecked[vehicleid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вызовите механика у вас проблемы с транспортом");
	if(!SPEEDOMETER_SHOWN[g_VehicleInfo[vehicleid][Model]]) return 1;

	g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Engine] == 0 ? 1 : 0;
	Vehicle_ApplyParams(vehicleid);
	return 1;
}

CMD:lock(playerid)
{
	new const vehicleid = g_PlayerInfo[playerid][pPLAYER_CAR];
	if(vehicleid <= 0 || GetVehicleDistanceFromPoint(vehicleid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) >= 5) return 1;
	if(g_VehicleInfo[vehicleid][Key] > g_Unix) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Замок сломан, вызовите механика у вас проблемы с транспортом");
	return Car_SetLocked(playerid, vehicleid, g_VehicleInfo[vehicleid][Locked] == 0);
}

CMD:eject(playerid, params[])
{
	new targetid;
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть за рулем");
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /eject [id]");
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	if(g_PlayerInfo[targetid][pAFK] > 2) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в афк");
	if(!IsPlayerInVehicle(targetid, GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок должны быть в транспорте");

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы выкинули из транспорта %s", g_PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Вас выкинул из транспорта %s", g_PlayerInfo[playerid][pName]);
	ClearAnimations(targetid, SYNC_ALL);
	RemovePlayerFromVehicle_RJ(targetid);
	return 1;
}

CMD:gocar(playerid, params[])
{
	new vehicleid;
	if(!Admin_HasLevel(playerid, 3)) return 1;
	if(sscanf(params, "i", vehicleid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gocar [id авто]");
	if(GetVehicleModel(vehicleid) == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорта с таким номером нет");

	new Float:x, Float:y, Float:z;
	new const world = GetVehicleVirtualWorld(vehicleid);
	GetVehiclePos(vehicleid, x, y, z);
	SetPlayerVirtualWorld_R(playerid, world);
	SetPlayerPos_R(playerid, x, y + 2, z);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы возле авто № %i Вирт.мир: %i", vehicleid, world);
}

CMD:setfuel(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");

	new const vehicleid = GetPlayerVehicleID(playerid);
	g_VehicleInfo[vehicleid][Fuel] = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
	return SendClientMessage(playerid, COLOR_WARNING, "[!] транспорт заправлен");
}

CMD:setcarhp(playerid, params[])
{
	new targetid, health;
	if(!Admin_HasLevel(playerid, 9)) return 1;
	if(sscanf(params, "ui", targetid, health)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /setcarhp [id] [количество]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(!IsPlayerInAnyVehicle(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в транспорте");
	return SetVehicleHealth_R(GetPlayerVehicleID(targetid), health);
}

CMD:veh(playerid, params[])
{
	new model, colour1, colour2;
	if(!Admin_HasLevel(playerid, 4)) return 1;
	if(IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не должны быть в транспорте");
	if(sscanf(params, "iii", model, colour1, colour2)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /veh [id car] [цвет 1] [цвет 2]");
	switch(model)
	{
		case 537, 538, 569, 570: return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя создать это авто"); // trains
	}
	if(!(400 <= model <= 611)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Номер транспорта не может быть меньше 400 и больше чем 611");
	if(!(0 <= colour1 <= 255) || !(0 <= colour2 <= 255)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Номер цвета не может быть меньше 0 и больше 255");

	new Float:x, Float:y, Float:z, Float:angle;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	new vehicleid = CreateVehicle(model, x + 2, y, z + 0.2, angle, colour1, colour2, 1200);
	if(vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не создан: на сервере слишком много транспорта");

	Vehicle_ClearData(vehicleid);
	g_AdminVehicle[vehicleid] = true;
	g_VehicleInfo[vehicleid][Model] = model;
	g_VehicleInfo[vehicleid][Fuel] = CAR_DATA[model][vMaxFuel];
	g_VehicleInfo[vehicleid][vColor][0] = colour1;
	g_VehicleInfo[vehicleid][vColor][1] = colour2;
	g_VehicleInfo[vehicleid][vehicleHealth] = 1000;
	SetVehicleHealth(vehicleid, 1000);
	SetVehicleVirtualWorld(vehicleid, g_PlayerInfo[playerid][pVirtualWorld]);
	LinkVehicleToInterior(vehicleid, g_PlayerInfo[playerid][pInterior]);

	new text[90];
	format(text, sizeof(text), "Администратор %s создал транспорт(/veh) транспорт ID: %i", g_PlayerInfo[playerid][pName], model);
	AdminMessage(text, COLOR_NEON_STAGE_3);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "транспорт ID: %i установлена", model);
}

CMD:dveh(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	else if(!IsPlayerInAnyVehicle(playerid)) return  SendClientMessage(playerid,COLOR_WARNING,"[!] Вы должны находиться в транспорте");
	else if(g_AdminVehicle[GetPlayerVehicleID(playerid)] == true)
	{
		HideVeh(GetPlayerVehicleID(playerid));
		new message[60];
		format(message,sizeof(message),"Администратор %s удалил транспорт(/veh)",g_PlayerInfo[playerid][pName]);
		AdminMessage(message, COLOR_NEON_STAGE_3);
		return 1;
	}
	else return SendClientMessage(playerid, COLOR_WARNING,"[!] Эту транспорт нельзя удалить");
}

CMD:daveh(playerid)
{
	if(!Admin_HasLevel(playerid, 4)) return 1;

	for(new i = 1;i < MAX_VEHICLES; i++)
	{
		if(!GetVehicleModel(i)) continue;
		if(g_AdminVehicle[i] != true)continue;
		HideVeh(i);
	}
	new message[60];
	format(message,sizeof(message),"Администратор %s очистил сервер от машин(/veh)",g_PlayerInfo[playerid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_3);
	return 1;
}

// ------------------------------ rented car ------------------------------

stock Rent_OpenMenu(playerid)
{
	new const model = g_VehicleInfo[g_PlayerRentCar[playerid]][Model];
	new message[100];
	format(message, sizeof(message), "%s | Цена аренды: %i$", CAR_DATA[model][vName], CAR_DATA[model][vPrice] / 1000);
	return Dialog_Open(playerid, Dialog:RentMenu, DIALOG_STYLE_LIST, "Меню аренды", message, "Выбрать", "Отмена");
}

CMD:rm(playerid, params[])
{
	if(g_PlayerRentCar[playerid] == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет арендованного транспорта");
	Rent_OpenMenu(playerid);
	return 1;
}
