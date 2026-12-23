#if defined _vehicle_vehicle_included
	#endinput
#endif
#define _vehicle_vehicle_included

// Position, health, locks, trunk space and tuning checks.

forward Close_Boot(vehicleid);// Timer
forward Antiremovecar(playerid,vehicleid);// Timer

stock SetVehicleToRespawn_R(vehicleid)
{
	if(vehicleid != INVALID_VEHICLE_ID)
	{
		SetVehicleToRespawn(vehicleid);
		foreach(new i: Player)
		{
			if(vehicleid == GetPlayerVehicleID(i)) GetPlayerPos(i,g_OldPos[i][0],g_OldPos[i][1],g_OldPos[i][2]);
		}
	}
	return 1;
}

stock SetVehiclePosition(vehicleid, Float:X, Float:Y, Float:Z)
{
    SetVehiclePos(vehicleid ,X,Y,Z);
	new us;
	foreach(new i: Player)
	{
		if(us >= 8) break;
		if(!g_PlayerInfo[i][pOnline])continue;
		if(vehicleid == GetPlayerVehicleID(i))
		{
			g_AirbreakWait[i] = g_Unix+4;
			g_OldPos[i][0] = X,g_OldPos[i][1] = Y,g_OldPos[i][2] = Z;
			us++;
		}
	}
	return 1;
}

stock SetVehicleHealth_R(vehicleid, Float:H)//устанавливаем жизни
{
	if(SetVehicleHealth(vehicleid, H))
	{
		g_VehicleInfo[vehicleid][vehicleHealth] = H;
		RepairVehicle(vehicleid);
	}
	return 1;
}

// Sends the engine, the lights and the lock to the players
stock Vehicle_ApplyParams(vehicleid)
{
	SetVehicleParamsEx(vehicleid, g_VehicleInfo[vehicleid][Engine], g_VehicleInfo[vehicleid][Lights], 0, g_VehicleInfo[vehicleid][Locked], 0, 0, 0);
}

// The vehicle is destroyed. The model stays, the one who calls sets it to 0.
stock Vehicle_ClearData(vehicleid)
{
	g_DriverVehicle[vehicleid] = g_DriverVehicleOld[vehicleid] = -1;
	g_AdminVehicle[vehicleid] = g_CarWrecked[vehicleid] = g_RentCarTF[vehicleid] = false;

	g_VehicleInfo[vehicleid][Owned] = g_VehicleInfo[vehicleid][BASE_TYPE] = -1;
	g_VehicleInfo[vehicleid][vID] = g_VehicleInfo[vehicleid][vDate] = g_VehicleInfo[vehicleid][Faction] = 0;
	g_VehicleInfo[vehicleid][vInt] = g_VehicleInfo[vehicleid][vVirt] = 0;
	g_VehicleInfo[vehicleid][Key] = g_VehicleInfo[vehicleid][Locked] = g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
	g_VehicleInfo[vehicleid][vColor][0] = g_VehicleInfo[vehicleid][vColor][1] = g_VehicleInfo[vehicleid][vPaintJob] = 0;
	g_VehicleInfo[vehicleid][Mileage] = g_VehicleInfo[vehicleid][Fuel] = g_VehicleInfo[vehicleid][vehicleHealth] = 0.0;
	for(new i; i < 4; i++) g_VehicleInfo[vehicleid][vCurrentPos][i] = 0.0;
	for(new i; i < 3; i++) g_VehicleInfo[vehicleid][Car_Objects][i] = 0;
	for(new i; i < 14; i++) g_VehicleInfo[vehicleid][Car_Component][i] = 0;
	for(new i; i < INV_CELLS; i++) g_VehicleInfo[vehicleid][Inventory_Car][i] = g_VehicleInfo[vehicleid][Inventory_Car_Value][i] = 0;
}

stock HideVeh(vehicleid)
{
	if(!GetVehicleModel(vehicleid) || !DestroyVehicle(vehicleid)) return 0;
	Vehicle_ClearData(vehicleid);
	g_VehicleInfo[vehicleid][Model] = 0;
	return 1;
}

// The engine stops too
stock RemovePlayerFromVehicle_R(playerid)
{
	new const vehicleid = GetPlayerVehicleID(playerid);
	g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
	Vehicle_ApplyParams(vehicleid);
	return RemovePlayerFromVehicle_RJ(playerid);
}

stock RemovePlayerFromVehicle_RJ(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	RemovePlayerFromVehicle(playerid);
	g_AntiRemoveCar[playerid] = 1;
	Timer_Stop(g_Removecartime[playerid]);
	g_Removecartime[playerid] = SetTimerEx("Antiremovecar", 2300, false, "ii",playerid,vehicleid);
	SetPlayerVelocity(playerid,0.0,0.0,0.0);
	return 1;
}

public Antiremovecar(playerid,vehicleid)
{
	if(g_Removecartime[playerid] != -1)
	{
		if(vehicleid == GetPlayerVehicleID(playerid) && g_AntiRemoveCar[playerid] > 0 && g_Kicktime[playerid] == -1)
		{
			Kick_R(playerid, KICK_VEHICLE_REMOVED);
		}
		g_Removecartime[playerid] = -1;
	}
	return 1;
}

stock BadEngine(playerid)
{
    new veh1, Float:velocity[3], Float:vehHealth;
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 1;
	veh1 = GetPlayerVehicleID(playerid);
	if(!veh1) return 1;
	GetVehicleHealth( veh1, vehHealth );
	if((vehHealth > BE_MIN_HEALTH) && g_SpeedLimiter[playerid] == false) return 1;
	GetVehicleVelocity( veh1, velocity[0], velocity[1], velocity[2] );

	if( floatabs(velocity[0]) > floatabs(velocity[1]) )
	{
		if( floatabs(velocity[ 0 ]) > BE_MAX_SPD )
		{
			vehHealth = BE_MAX_SPD / floatabs(velocity[ 0 ]);
			SetVehicleVelocity( veh1, velocity[0]*vehHealth, velocity[1]*vehHealth, velocity[2] );
		}
	}
	else
	{
		if( floatabs(velocity[ 1 ]) > BE_MAX_SPD )
		{
			vehHealth = BE_MAX_SPD / floatabs(velocity[ 1 ]);
			SetVehicleVelocity( veh1, velocity[0]*vehHealth, velocity[1]*vehHealth, velocity[2] );
		}
	}
    return 1;
}

stock Car_SetLocked(playerid, vehicleid, bool:locked)
{
	g_VehicleInfo[vehicleid][Locked] = locked ? 1 : 0;
	Vehicle_ApplyParams(vehicleid);
	if(SPEEDOMETER_SHOWN[g_VehicleInfo[vehicleid][Model]] && GetPlayerState(playerid) == PLAYER_STATE_DRIVER) Speedometer_Toggle(playerid, 13, 14, locked);

	SetPlayerChatBubble(playerid, "%s транспорт", COLOR_PURPLE, RADIUS_TAG, 10000, locked ? "закрыл(а)" : "открыл(а)");
	ShowMessageTD(playerid, locked ? "~w~Car ~r~Locked" : "~w~Car ~y~UnLocked", 0, 0, 0);
	return 1;
}

// Shows or hides the signs of the speedometer from first to last
stock Speedometer_Toggle(playerid, first, last, bool:show)
{
	for(new i = first; i <= last; i++)
	{
		if(show) PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][i]);
		else PlayerTextDrawHide(playerid, g_GuiSpeedometer[playerid][i]);
	}
}

public Close_Boot(vehicleid)
{
	if(g_CloseBootTime[vehicleid] > -1)
	{
		if(vehicleid != INVALID_VEHICLE_ID)
		{
			Vehicle_ApplyParams(vehicleid);
		}
		g_CloseBootTime[vehicleid] = -1;
	}
	return 1;
}

stock HasVehicleSpace(vehicleid) // помещается ли предмет в авто true да | false нет
{
	for(new c; c < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; c++)
	{
		if(g_VehicleInfo[vehicleid][Inventory_Car][c] == 0)return 1;
	}
	return 0;
}

stock LOAD_Vehicle(vehicleid,item,value) // закидывает предмет в авто без учёта вместимости.
{
	for(new c; c < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; c++)
	{
		if(g_VehicleInfo[vehicleid][Inventory_Car][c] == 0)
		{
			g_VehicleInfo[vehicleid][Inventory_Car][c] = item;
			g_VehicleInfo[vehicleid][Inventory_Car_Value][c] = value;
			return 1;
		}
	}
	return 0;
}

stock iswheelmodel(modelid)
{
    new wheelmodels[17] = {1025,1073,1074,1075,1076,1077,1078,1079,1080,1081,1082,1083,1084,1085,1096,1097,1098};
    for(new i=0;i<17;i++)
	{
		if (modelid == wheelmodels[i])
		return 1;
    }
    return 0;
}

stock IllegalCarNitroIde(carmodel)
{
    new illegalVehicles[29] = { 581, 523, 462, 521, 463, 522, 461, 448, 468, 586, 509, 481, 510, 472, 473, 493, 595, 484, 430, 453, 452, 446, 454, 590, 569, 537, 538, 570, 449 };
    for(new i=0;i<29;i++)
	{
		if (carmodel == illegalVehicles[i])
		return 1;
    }
    return 0;
}

stock islegalcarmod(vehicleid, componentid)
{
	new isLegal = false;
	if ( (iswheelmodel(componentid)) || (componentid == 1086) || (componentid == 1087) || ((componentid >= 1008) && (componentid <= 1010)))
	{
		new isNitroIllegal = IllegalCarNitroIde(vehicleid);
		if (!isNitroIllegal)
		isLegal = true;
	}
	else
	{
		for(new I=0;I<48;I++)
		{
			if (LEGAL_MODS[I][0] == vehicleid)
			{
				for(new J = 1; J < 22; J++)
				{
					if (LEGAL_MODS[I][J] == componentid)
					isLegal = true;
				}
			}
		}
	}
	return isLegal;
}

// Whose vehicle it is and what only a private one has
static stock VehicleStats_AddOwner(vehicleid, body[], size = sizeof(body))
{
	new owned = g_VehicleInfo[vehicleid][Owned], line[160];
	if(owned <= 0) strcat(body, "\tВладелец: не известно\n\n", size);
	else
	{
		new ownerid = GetPlayerID_MID(owned);
		if(ownerid != INVALID_PLAYER_ID) format(line, sizeof(line), "\tВладелец:\t\t\t\t%s\n\n", g_PlayerInfo[ownerid][pName]);
		else format(line, sizeof(line), "\tВладелец:\t\t\t\t%i | offline\n\n", owned);
		strcat(body, line, size);
	}
	format(line, sizeof(line), "\tПробег:\t\t\t\t%0.0fкм\n\tДата покупки:\t\t\t\t%s\n", g_VehicleInfo[vehicleid][Mileage], timestamp_to_date(g_VehicleInfo[vehicleid][vDate]));
	strcat(body, line, size);
}

static stock VehicleStats_AddModel(vehicleid, body[], size = sizeof(body))
{
	new model = g_VehicleInfo[vehicleid][Model], class = CAR_DATA[model][vClass], text[480]; // 255 is a class that nobody can buy
	format(text, sizeof(text), "\tМаксимальная скорость:\t\t%i км/час\n\
		\tТопливо:\t\t\t\t%0.0f/%0.0f литров\n\
		\tПривод:\t\t\t\t%s\n\
		\tКоличество дверей:\t\t\t%i\n\
		\tКоличество мест для посадки:\t%i\n\
		\tБагажник:\t\t\t\t%i ячеек\n\
		\tКласс:\t\t\t\t\t%s\n\
		\tРасход топлива:\t\t\t%0.3f литров\n",
		CAR_DATA[model][vMaxSpeed], g_VehicleInfo[vehicleid][Fuel], CAR_DATA[model][vMaxFuel], VEHICLE_DRIVE_NAMES[CAR_DATA[model][vDriveType]],
		CAR_DATA[model][vDoors], CAR_DATA[model][vCapacity], CAR_DATA[model][vTrunkSlots], class < sizeof(VEHICLE_CLASS_NAMES) ? VEHICLE_CLASS_NAMES[class] : "специальный", CAR_DATA[model][vFuelDrop]);
	strcat(body, text, size);
}

stock ShowStatsCar(playerid, vehicleid)
{
	if(vehicleid == INVALID_VEHICLE_ID) return 1;

	new const TYPES[][] = {"Фантомный", "Городской", "Организация", "Личный"}; // by BASE_TYPE
	new model = g_VehicleInfo[vehicleid][Model], type = g_VehicleInfo[vehicleid][BASE_TYPE], bool:private = type == 3;
	new body[1024], line[128], caption[64];
	if(private) VehicleStats_AddOwner(vehicleid, body);
	VehicleStats_AddModel(vehicleid, body);
	if(private)
	{
		format(line, sizeof(line), "\tЦена:\t\t\t\t\t%i$\n", CAR_DATA[model][vPrice]);
		strcat(body, line);
	}
	format(line, sizeof(line), "\tТип:\t\t\t\t\t%s\n\tДвигатель:\t\t\t\t%s\n\tСвет:\t\t\t\t\t%s\n", TYPES[(0 <= type < sizeof(TYPES)) ? type : 0],
		g_VehicleInfo[vehicleid][Engine] == 1 ? "включен" : "отключен", g_VehicleInfo[vehicleid][Lights] == 1 ? "включен" : "отключен");
	strcat(body, line);
	if(private) strcat(body, g_VehicleInfo[vehicleid][Locked] == 0 ? "\tЗамки:\t\t\t\t\tоткрыты\n" : "\tЗамки:\t\t\t\t\tзакрыты\n");

	format(caption, sizeof(caption), "Статистика: %s (M:%i|I:%i)", CAR_DATA[model][vName], model, vehicleid);
	if(private && g_PlayerInfo[playerid][pPLAYER_CAR] == vehicleid) Dialog_Open(playerid, Dialog:VehMenu, DIALOG_STYLE_MSGBOX, caption, body, "Продать", "Отмена");
	else Dialog_Message(playerid, caption, body, "Отмена");
	return 1;
}

// The numbers on the screen now: the text is sent to the player only when the number changes.
static g_SpeedShown[MAX_PLAYERS], g_FuelShown[MAX_PLAYERS];

// Call when the textdraws are created: both of them start with "0".
stock Speedometer_Reset(playerid)
{
	g_SpeedShown[playerid] = g_FuelShown[playerid] = 0;
}

stock Speedometer_SetSpeed(playerid, speed)
{
	if(g_SpeedShown[playerid] == speed) return;
	g_SpeedShown[playerid] = speed;
	PlayerTextDrawSetString(playerid, g_GuiSpeedometer[playerid][1], "%i", speed);
}

stock Speedometer_SetFuel(playerid, Float:fuel)
{
	new litres = floatround(fuel);
	if(g_FuelShown[playerid] == litres) return;
	g_FuelShown[playerid] = litres;
	PlayerTextDrawSetString(playerid, g_GuiSpeedometer[playerid][4], "%i", litres);
}

stock Speedometer_Show(playerid, vehicleid)
{
	PlayerTextDrawSetPreviewModel(playerid, g_GuiSpeedometer[playerid][6], g_VehicleInfo[vehicleid][Model]);
	PlayerTextDrawSetPreviewVehicleColours(playerid, g_GuiSpeedometer[playerid][6], g_VehicleInfo[vehicleid][vColor][0], g_VehicleInfo[vehicleid][vColor][1]);

	for(new i; i <= 6; i++) PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][i]);
	PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][12]);
	if(g_VehicleInfo[vehicleid][Lights] == 1) PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][7]);
	if(g_VehicleInfo[vehicleid][Locked] == 1)
	{
		PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][13]);
		PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][14]);
	}
	if(g_SpeedLimiter[playerid])
	{
		for(new i = 8; i <= 11; i++) PlayerTextDrawShow(playerid, g_GuiSpeedometer[playerid][i]);
	}
}

stock HideSpeedometer(playerid)
{
	for(new i; i < 15; i++)
	{
		PlayerTextDrawHide(playerid,g_GuiSpeedometer[playerid][i]);
	}
	return 1;
}

stock ResetCarInfo(playerid)
{
    g_IdVeh[playerid] = -1;
    g_UseEnter[playerid] = false;
	return 1;
}
