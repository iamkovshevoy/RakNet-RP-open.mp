#if defined _vehicle_vehicle_included
	#endinput
#endif
#define _vehicle_vehicle_included

// Position, health, locks, trunk space and tuning checks.

const BE_MIN_HEALTH = 0;
const Float:BE_MAX_SPD = 0.395999;

forward VehicleCloseBoot(vehicleid); // Timer
forward VehicleEjectTimer(playerid, vehicleid); // Timer

stock SetVehicleToRespawnEx(vehicleid)
{
	if(vehicleid != INVALID_VEHICLE_ID)
	{
		SetVehicleToRespawn(vehicleid);

		foreach(new i: Player)
		{
			if(vehicleid == GetPlayerVehicleID(i))
				GetPlayerPos(i, g_old_pos[i][0], g_old_pos[i][1], g_old_pos[i][2]);
		}
	}

	return 1;
}


stock SetVehiclePosition(vehicleid, Float:X, Float:Y, Float:Z)
{
	SetVehiclePos(vehicleid, X, Y, Z);

	new us;

	foreach(new i: Player)
	{
		if(us >= 8)
			break;


		if(g_player_info[i][pi_online] == 0)
			continue;


		if(vehicleid == GetPlayerVehicleID(i))
		{
			g_airbreak_wait[i] = g_unix + 4;
			g_old_pos[i][0] = X, g_old_pos[i][1] = Y, g_old_pos[i][2] = Z;
			us++;
		}
	}

	return 1;
}


stock SetVehicleHealthEx(vehicleid, Float:H) // устанавливаем жизни
{
	RepairVehicle(vehicleid); // sets the health to 1000, so it goes first

	if(SetVehicleHealth(vehicleid, H))
		g_vehicle_info[vehicleid][vi_vehicle_health] = H;


	return 1;
}


// Sends the engine, the lights and the lock to the players
stock VehicleApplyParams(vehicleid)
{
	SetVehicleParamsEx(vehicleid, g_vehicle_info[vehicleid][vi_engine], g_vehicle_info[vehicleid][vi_lights], 0, g_vehicle_info[vehicleid][vi_locked], 0, 0, 0);
}


// The boot is emptied or the vehicle is removed: the windows keep copies of the items, so they are closed
stock VehicleCloseBootWindows(vehicleid)
{
	foreach(new i: Player)
	{
		if(g_id_vehicle_inventory[i] != vehicleid)
			continue;


		if(g_inventory_open[i] == 1)
		{
			HidePlayerInventory(i);
			SendClientMessage(i, COLOR_WARNING, "[!] Багажник больше недоступен");
		}

		else if(g_shop_open[i] == 1)
			HidePlayerBuy(i);
	}
}


// The vehicle is destroyed. The model stays, the one who calls sets it to 0.
stock VehicleClearData(vehicleid)
{
	VehicleCloseBootWindows(vehicleid);

	g_driver_vehicle[vehicleid] = g_driver_vehicle_old[vehicleid] = -1;
	g_admin_vehicle[vehicleid] = g_car_wrecked[vehicleid] = g_rent_car_tf[vehicleid] = false;

	g_vehicle_info[vehicleid][vi_owned] = g_vehicle_info[vehicleid][vi_base_type] = -1;
	g_vehicle_info[vehicleid][vi_id] = g_vehicle_info[vehicleid][vi_date] = g_vehicle_info[vehicleid][vi_faction] = 0;
	g_vehicle_info[vehicleid][vi_interior] = g_vehicle_info[vehicleid][vi_world] = 0;
	g_vehicle_info[vehicleid][vi_key] = g_vehicle_info[vehicleid][vi_locked] = g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
	g_vehicle_info[vehicleid][vi_color][0] = g_vehicle_info[vehicleid][vi_color][1] = g_vehicle_info[vehicleid][vi_paint_job] = 0;
	g_vehicle_info[vehicleid][vi_mileage] = g_vehicle_info[vehicleid][vi_fuel] = g_vehicle_info[vehicleid][vi_vehicle_health] = 0.0;

	for(new i = 0; i < MAX_COORDS_ANGLE; i++)
		g_vehicle_info[vehicleid][vi_current_pos][i] = 0.0;


	for(new i = 0; i < MAX_VEHICLE_OBJECTS; i++)
		g_vehicle_info[vehicleid][vi_objects][i] = 0;


	for(new i = 0; i < VEHICLE_COMPONENTS; i++)
		g_vehicle_info[vehicleid][vi_components][i] = 0;


	for(new i = 0; i < INV_CELLS; i++)
		g_vehicle_info[vehicleid][vi_items][i] = g_vehicle_info[vehicleid][vi_amounts][i] = 0;
}


stock HideVeh(vehicleid)
{
	if(!GetVehicleModel(vehicleid))
		return 0;


	if(!DestroyVehicle(vehicleid))
		return 0;


	VehicleClearData(vehicleid);
	g_vehicle_info[vehicleid][vi_model] = 0;


	return 1;
}


// The engine stops too
stock VehicleEjectAndStop(playerid)
{
	new const vehicleid = GetPlayerVehicleID(playerid);

	g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
	VehicleApplyParams(vehicleid);

	return VehicleEjectPlayer(playerid);
}


stock VehicleEjectPlayer(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	RemovePlayerFromVehicle(playerid);
	g_eject_check[playerid] = 1;
	TimerStop(g_eject_timer[playerid]);
	g_eject_timer[playerid] = SetTimerEx("VehicleEjectTimer", 2300, false, "ii", playerid, vehicleid);
	SetPlayerVelocity(playerid, 0.0, 0.0, 0.0);

	return 1;
}

public VehicleEjectTimer(playerid, vehicleid)
{
	if(g_eject_timer[playerid] != -1)
	{
		if(vehicleid == GetPlayerVehicleID(playerid) && g_eject_check[playerid] > 0 && g_kick_timer[playerid] == -1)
			KickPlayer(playerid, KICK_VEHICLE_REMOVED);


		g_eject_timer[playerid] = -1;
	}

	return 1;
}


stock BadEngine(playerid)
{
	new
		veh1,
		Float:velocity[MAX_COORDS],
		Float:veh_health;

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	veh1 = GetPlayerVehicleID(playerid);

	if(veh1 == 0)
		return 1;


	GetVehicleHealth(veh1, veh_health);

	if((veh_health > BE_MIN_HEALTH) && g_speed_limiter[playerid] == false)
		return 1;


	GetVehicleVelocity(veh1, velocity[0], velocity[1], velocity[2]);

	if(floatabs(velocity[0]) > floatabs(velocity[1]))
	{
		if(floatabs(velocity[0]) > BE_MAX_SPD)
		{
			veh_health = BE_MAX_SPD / floatabs(velocity[0]);
			SetVehicleVelocity(veh1, velocity[0] * veh_health, velocity[1] * veh_health, velocity[2]);
		}
	}
	else
	{
		if(floatabs(velocity[1]) > BE_MAX_SPD)
		{
			veh_health = BE_MAX_SPD / floatabs(velocity[1]);
			SetVehicleVelocity(veh1, velocity[0] * veh_health, velocity[1] * veh_health, velocity[2]);
		}
	}


	return 1;
}


stock CarSetLocked(playerid, vehicleid, bool:locked)
{
	g_vehicle_info[vehicleid][vi_locked] = locked ? 1 : 0;
	VehicleApplyParams(vehicleid);

	if(SPEEDOMETER_SHOWN[g_vehicle_info[vehicleid][vi_model]] && GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SpeedometerToggle(playerid, 13, 14, locked);


	SetPlayerChatBubble(playerid, "%s транспорт", COLOR_PURPLE, RADIUS_TAG, 10000, locked ? "закрыл(а)" : "открыл(а)");
	ShowMessageTd(playerid, locked ? "~w~Car ~r~Locked" : "~w~Car ~y~UnLocked", 0, 0, 0);


	return 1;
}


// Shows or hides the signs of the speedometer from first to last
stock SpeedometerToggle(playerid, first, last, bool:show)
{
	for(new i = first; i <= last; i++)
	{
		if(show)
			PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][i]);
		else
			PlayerTextDrawHide(playerid, g_gui_speedometer[playerid][i]);
	}
}


public VehicleCloseBoot(vehicleid)
{
	if(g_close_boot_time[vehicleid] > -1)
	{
		if(vehicleid != INVALID_VEHICLE_ID)
			VehicleApplyParams(vehicleid);


		g_close_boot_time[vehicleid] = -1;
	}

	return 1;
}


stock HasVehicleSpace(vehicleid) // помещается ли предмет в авто true да | false нет
{
	for(new c = 0; c < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; c++)
	{
		if(g_vehicle_info[vehicleid][vi_items][c] == 0)
			return 1;
	}

	return 0;
}


stock VehicleLoadItem(vehicleid, item, value) // закидывает предмет в авто без учёта вместимости.
{
	for(new c = 0; c < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; c++)
	{
		if(g_vehicle_info[vehicleid][vi_items][c] == 0)
		{
			g_vehicle_info[vehicleid][vi_items][c] = item;
			g_vehicle_info[vehicleid][vi_amounts][c] = value;

			return 1;
		}
	}

	return 0;
}


// Whose vehicle it is and what only a private one has
static stock VehicleStatsAddOwner(vehicleid, body[], size = sizeof body)
{
	new
		owned = g_vehicle_info[vehicleid][vi_owned],
		line[160],
		buy_date[LEN_DATE];

	if(owned <= 0)
		strcat(body, "\tВладелец: неизвестен\n\n", size);
	else
	{
		new ownerid = FindPlayerByAccount(owned);

		if(ownerid != INVALID_PLAYER_ID)
			format(line, sizeof line, "\tВладелец:\t\t\t\t%s\n\n", g_player_info[ownerid][pi_name]);
		else
			format(line, sizeof line, "\tВладелец:\t\t\t\t%i | offline\n\n", owned);


		strcat(body, line, size);
	}


	FormatDate(g_vehicle_info[vehicleid][vi_date], buy_date);
	format(
		line,
		sizeof line,
		"\tПробег:\t\t\t\t%0.0f км\n\tДата покупки:\t\t\t\t%s\n",
		g_vehicle_info[vehicleid][vi_mileage],
		buy_date
	);
	strcat(body, line, size);
}


static stock VehicleStatsAddModel(vehicleid, body[], size = sizeof body)
{
	new
		model = g_vehicle_info[vehicleid][vi_model],
		class = CAR_DATA[model][vm_class],
		text[480]; // 255 is a class that nobody can buy

	format(text, sizeof text, "\tМаксимальная скорость:\t\t%i км/ч\n\
		\tТопливо:\t\t\t\t%0.0f/%0.0f литров\n\
		\tПривод:\t\t\t\t%s\n\
		\tКоличество дверей:\t\t\t%i\n\
		\tКоличество мест для посадки:\t%i\n\
		\tБагажник:\t\t\t\t%i ячеек\n\
		\tКласс:\t\t\t\t\t%s\n\
		\tРасход топлива:\t\t\t%0.3f литров\n",
		CAR_DATA[model][vm_max_speed], g_vehicle_info[vehicleid][vi_fuel], CAR_DATA[model][vm_max_fuel], VEHICLE_DRIVE_NAMES[CAR_DATA[model][vm_drive_type]],
		CAR_DATA[model][vm_doors], CAR_DATA[model][vm_capacity], CAR_DATA[model][vm_trunk_slots], class < sizeof VEHICLE_CLASS_NAMES ? VEHICLE_CLASS_NAMES[class] : "специальный", CAR_DATA[model][vm_fuel_drop]);
	strcat(body, text, size);
}


stock ShowStatsCar(playerid, vehicleid)
{
	if(vehicleid == INVALID_VEHICLE_ID)
		return 1;


	new const TYPES[][] = {"Фантомный", "Городской", "Организация", "Личный"}; // by vi_base_type
	new
		model = g_vehicle_info[vehicleid][vi_model],
		type = g_vehicle_info[vehicleid][vi_base_type],
		bool:private = type == 3;
	new
		body[LEN_STATISTICS],
		line[128],
		caption[64];

	if(private)
		VehicleStatsAddOwner(vehicleid, body);


	VehicleStatsAddModel(vehicleid, body);

	if(private)
	{
		format(line, sizeof line, "\tЦена:\t\t\t\t\t%i$\n", CAR_DATA[model][vm_price]);
		strcat(body, line);
	}


	format(line, sizeof line, "\tТип:\t\t\t\t\t%s\n\tДвигатель:\t\t\t\t%s\n\tСвет:\t\t\t\t\t%s\n", TYPES[(0 <= type < sizeof TYPES) ? type : 0],
		g_vehicle_info[vehicleid][vi_engine] == 1 ? "включён" : "отключён", g_vehicle_info[vehicleid][vi_lights] == 1 ? "включён" : "отключён");
	strcat(body, line);

	if(private)
		strcat(body, g_vehicle_info[vehicleid][vi_locked] == 0 ? "\tЗамки:\t\t\t\t\tоткрыты\n" : "\tЗамки:\t\t\t\t\tзакрыты\n");


	format(caption, sizeof caption, "Статистика: %s (M:%i|I:%i)", CAR_DATA[model][vm_name], model, vehicleid);

	if(private && g_player_info[playerid][pi_vehicleid] == vehicleid)
		Dialog_Open(playerid, Dialog:VehMenu, DIALOG_STYLE_MSGBOX, caption, body, "Продать", "Отмена");
	else
		Dialog_Message(playerid, caption, body, "Отмена");


	return 1;
}


// The numbers on the screen now: the text is sent to the player only when the number changes.
static g_speed_shown[MAX_PLAYERS];
static g_fuel_shown[MAX_PLAYERS];

// Call when the textdraws are created: both of them start with "0".
stock SpeedometerReset(playerid)
{
	g_speed_shown[playerid] = g_fuel_shown[playerid] = 0;
}


stock SpeedometerSetSpeed(playerid, speed)
{
	if(g_speed_shown[playerid] == speed)
		return;


	g_speed_shown[playerid] = speed;
	PlayerTextDrawSetString(playerid, g_gui_speedometer[playerid][1], "%i", speed);
}


stock SpeedometerSetFuel(playerid, Float:fuel)
{
	new litres = floatround(fuel);

	if(g_fuel_shown[playerid] == litres)
		return;


	g_fuel_shown[playerid] = litres;
	PlayerTextDrawSetString(playerid, g_gui_speedometer[playerid][4], "%i", litres);
}


stock SpeedometerShow(playerid, vehicleid)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_speedometer[playerid][6], g_vehicle_info[vehicleid][vi_model]);
	PlayerTextDrawSetPreviewVehicleColours(
		playerid,
		g_gui_speedometer[playerid][6],
		g_vehicle_info[vehicleid][vi_color][0],
		g_vehicle_info[vehicleid][vi_color][1]
	);

	for(new i = 0; i <= 6; i++)
		PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][i]);


	PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][12]);

	if(g_vehicle_info[vehicleid][vi_lights] == 1)
		PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][7]);


	if(g_vehicle_info[vehicleid][vi_locked] == 1)
	{
		PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][13]);
		PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][14]);
	}


	if(g_speed_limiter[playerid])
	{
		for(new i = 8; i <= 11; i++)
			PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][i]);
	}
}


stock HideSpeedometer(playerid)
{
	for(new i = 0; i < MAX_SPEEDOMETER_TD; i++)
		PlayerTextDrawHide(playerid, g_gui_speedometer[playerid][i]);

	return 1;
}


stock ResetCarInfo(playerid)
{
	g_id_veh[playerid] = -1;
	g_use_enter[playerid] = false;

	return 1;
}
