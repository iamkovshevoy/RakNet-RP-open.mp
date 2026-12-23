#if defined _house_house_included
	#endinput
#endif
#define _house_house_included

// Doors, the garage, the bathroom and the rent indicator.

forward WASHROOMTIMER(playerid);// Timer

// The text of the dialogs that offer a house, the first line is about its price
stock House_Describe(houseid, const price[], text[], size)
{
	format(text, size, "%s\n\nКласс: %s\nКомнат: %i\nГараж: %s\nЭтажей: %i\n\nНомер дома: %i\nГород: %s",
		price, HOUSE_CLASS[g_HouseInfo[houseid][hClass]], g_HouseInfo[houseid][hRooms], HOUSE_GARAGE[g_HouseInfo[houseid][hGarage]],
		g_HouseInfo[houseid][hFloors], houseid, CITY_NAMES[g_HouseInfo[houseid][hCity] - 1]);
}

stock enter_house(playerid,areaid)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;
	
	if(g_HouseInfo[areaid][hOwned] == -1)
	{
		new string[200], price[24];
		format(price, sizeof(price), "Цена: %i$", g_HouseInfo[areaid][hValue]);
		House_Describe(areaid, price, string, sizeof(string));
		Dialog_Open(playerid,Dialog:HouseForSale,DIALOG_STYLE_MSGBOX,"Продаётся",string,"Купить","Отмена");
	}
	else if(g_HouseInfo[areaid][hLock] == 0)
	{
		SetPlayerVirtualWorld_R(playerid,areaid);
		SetPlayerPos_R(playerid,g_HouseInfo[areaid][hExitx],g_HouseInfo[areaid][hExity],g_HouseInfo[areaid][hExitz]);
		SetPlayerInterior_R(playerid,g_HouseInfo[areaid][hInt]);
	}
	else ShowMessageTD(playerid,"~w~House ~r~Locked",0,0,0);
	return 1;
}

stock exit_house(playerid,id)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	new const bool:owner = (g_PlayerInfo[playerid][pID] == g_HouseInfo[id][hOwned]);
	if(owner) g_HouseInfo[id][hLock] = 0;
	else if(g_HouseInfo[id][hLock] == 1) return ShowMessageTD(playerid, "~w~House ~r~Locked", 0, 0, 0);

	SetPlayerVirtualWorld_R(playerid, 0);
	SetPlayerPos_R(playerid, g_HouseInfo[id][hEntrancex], g_HouseInfo[id][hEntrancey], g_HouseInfo[id][hEntrancez]);
	SetPlayerInterior_R(playerid, 0);
	if(owner) ShowMessageTD(playerid, "~w~House ~y~Unlock", 0, 0, 0);
	return 1;
}

stock House_SetLock(playerid, houseid, bool:lock)
{
	g_HouseInfo[houseid][hLock] = lock;
	new query[80];
	format(query, sizeof(query), "UPDATE house SET `Lock`=%i WHERE ID=%i", g_HouseInfo[houseid][hLock], g_HouseInfo[houseid][hID]);
	mysql_tquery(g_SQL, query, "", "");

	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, lock ? "закрыл(а) дом" : "открыл(а) дом", COLOR_PURPLE, RADIUS_TAG, 10000);
	ShowMessageTD(playerid, lock ? "~w~House ~r~Lock" : "~w~House ~y~Unlock", 0, 0, 0);
}

// The player goes through the gate of the garage on foot or in the own vehicle with everyone inside
static stock Garage_Pass(playerid, const Float:pos[], interior, world)
{
	new const vehicleid = GetPlayerVehicleID(playerid);
	if(!vehicleid)
	{
		SetPlayerInterior_R(playerid, interior);
		SetPlayerVirtualWorld_R(playerid, world);
		SetPlayerPos_R(playerid, pos[0], pos[1], pos[2]);
		SetPlayerFacingAngle(playerid, pos[3]);
		return 1;
	}
	if(g_PlayerInfo[playerid][pPLAYER_CAR] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет транспорта");
	if(g_PlayerInfo[playerid][pPLAYER_CAR] != vehicleid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулём транспорта");

	for(new i; i < 4; i++) g_VehicleInfo[vehicleid][vCurrentPos][i] = pos[i];
	g_VehicleInfo[vehicleid][vInt] = interior;
	g_VehicleInfo[vehicleid][vVirt] = world;
	g_VehicleInfo[vehicleid][Lights] = 0;

	LinkVehicleToInterior(vehicleid, interior);
	SetVehicleVirtualWorld(vehicleid, world);
	SetVehiclePosition(vehicleid, pos[0], pos[1], pos[2]);
	SetVehicleZAngle(vehicleid, pos[3]);
	SetVehicleParamsEx(vehicleid, g_VehicleInfo[vehicleid][Engine], 0, 0, g_VehicleInfo[vehicleid][Locked], 0, 0, 0);
	foreach(new i: Player)
	{
		if(GetPlayerVehicleID(i) != vehicleid) continue;
		SetPlayerVirtualWorld_R(i, world);
		SetPlayerInterior_R(i, interior);
	}
	return ShowMessageTD(playerid, "~w~Parked ~y~Car~n~", 0, 0, 0);
}

stock car_enter_garage(playerid,houseid)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	if(g_HouseInfo[houseid][hGarage] != 1) return 1;
	if(g_HouseInfo[houseid][hLock] == 1 || g_HouseInfo[houseid][hOwned] == -1) return ShowMessageTD(playerid, "~w~House ~r~Locked", 0, 0, 0);
	return Garage_Pass(playerid, g_HouseInfo[houseid][hGarageCarPos], g_HouseInfo[houseid][hInt], houseid);
}

stock car_exit_garage(playerid,houseid)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;
	return Garage_Pass(playerid, g_HouseInfo[houseid][hCarPos], 0, 0);
}

stock exit_house_garage(playerid,houseid)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;
	
	if(GetPlayerVehicleID(playerid)) return 1;
	else if(g_PlayerInfo[playerid][pVirtualWorld] == houseid)
	{
		SetPlayerInterior_R(playerid,g_HouseInfo[houseid][hInt]);
		SetPlayerPos_R(playerid,g_HouseInfo[houseid][hExitx],g_HouseInfo[houseid][hExity],g_HouseInfo[houseid][hExitz]);
	}
	return 1;
}

stock start_wash(playerid)
{
	if(g_PlayerInfo[playerid][pHygiene] >= 80) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы чисты");
	g_PlayerInfo[playerid][pHygiene] += 1;
	
	SetPlayerPos_R(playerid, 215.0075,436.9210,2220.2681); // Warp the player
	start_wash_if_enter_area(playerid);
	return 1;
}

stock start_wash_if_enter_area(playerid)
{
	SetPlayerCameraPos(playerid, 213.7358,439.9858,2220.2769);
	SetPlayerCameraLookAt(playerid, 214.7818,442.2412,2220.2769);
	washroom(playerid);
	
	if(SKIN_DATA[g_PlayerInfo[playerid][pSkin]][sWear] == 2) // если в скине бомжа
	{
		Skin_TakeOff(playerid);
		SetPlayerSkin(playerid,g_PlayerInfo[playerid][pSkin]);
		PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	}
	
	TogglePlayerControllable_R(playerid, 0);
	return 1;
}

stock washroom(playerid)
{
	Timer_Stop(g_WashroomTimer[playerid]);
	g_WashroomTimer[playerid] = SetTimerEx("WASHROOMTIMER", 5000, true, "i", playerid);
	return 1;
}

public WASHROOMTIMER(playerid)
{
	if(g_PlayerInfo[playerid][pHygiene] + 10 < 100)
	{
		g_PlayerInfo[playerid][pHygiene] += 10;
		Need_ShowHygiene(playerid);
		return 1;
	}
	g_PlayerInfo[playerid][pHygiene] = 100;

	new const areaid = g_PlayerAreaID[playerid];
	if(g_PlayerInfo[playerid][pAFK] < 1 && areaid != -1 && g_AreaType[areaid] == D_GUN_AREA_TYPE_29) cancel_wash(playerid, g_AreaId[areaid]);
	Timer_Stop(g_WashroomTimer[playerid]);
	return 1;
}

stock cancel_wash(playerid,houseid)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 0;
	Timer_Stop(g_WashroomTimer[playerid]);
	
	if(g_PlayerInfo[playerid][pHygiene] > 0)
	{
		TogglePlayerControllable_R(playerid,1);
		SetPlayerVirtualWorld_R(playerid, houseid);
		SetPlayerPos_R(playerid, g_HouseInfo[houseid][hExitx], g_HouseInfo[houseid][hExity],g_HouseInfo[houseid][hExitz]); // Warp the player
		SetPlayerInterior_R(playerid,g_HouseInfo[houseid][hInt]);
		SetCameraBehindPlayer(playerid);
		g_FloodEnterExit[playerid] = g_Unix+2;
	}
	return 1;
}

