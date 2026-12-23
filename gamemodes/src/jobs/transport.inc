#if defined _jobs_transport_included
	#endinput
#endif
#define _jobs_transport_included

// Bus, taxi, mechanic and trucker: route checkpoints, leaving the vehicle, /job and /dr.

forward OnPlayerExitCar(playerid);// Timer

// By the number of a route 1-9: how many points it has, the point it goes on from after the last one, dollars for a point.
static const BUS_ROUTE_SIZES[] = {0, sizeof(BUS_ROUTE_1), sizeof(BUS_ROUTE_2), sizeof(BUS_ROUTE_3), sizeof(BUS_ROUTE_4), sizeof(BUS_ROUTE_5), sizeof(BUS_ROUTE_6), sizeof(BUS_ROUTE_7), sizeof(BUS_ROUTE_8), sizeof(BUS_ROUTE_9)};
static const BUS_ROUTE_RESTARTS[] = {0, 2, 1, 1, 0, 0, 0, 0, 0, 0}; // in LS the bus does not go into the depot again
static const BUS_ROUTE_PAY[] = {0, 5, 4, 3, 5, 4, 3, 5, 4, 3};
static const BUS_CITIES[][] = {"LS", "SF", "LV"}; // three routes in each

static stock Bus_GetPoint(route, index, Float:point[4])
{
	switch(route)
	{
		case 1: point = BUS_ROUTE_1[index];
		case 2: point = BUS_ROUTE_2[index];
		case 3: point = BUS_ROUTE_3[index];
		case 4: point = BUS_ROUTE_4[index];
		case 5: point = BUS_ROUTE_5[index];
		case 6: point = BUS_ROUTE_6[index];
		case 7: point = BUS_ROUTE_7[index];
		case 8: point = BUS_ROUTE_8[index];
		case 9: point = BUS_ROUTE_9[index];
	}
}

// The first route of the depot the bus belongs to: a city one is alone, after it go two between the cities. 0 if it is not a bus.
stock Bus_GetFirstRoute(vehicleid)
{
	switch(g_VehicleInfo[vehicleid][Faction])
	{
		case 32: return 1;
		case 33: return 2;
		case 332: return 4;
		case 333: return 5;
		case 322: return 7;
		case 334: return 8;
	}
	return 0;
}

stock bool:Bus_IsCityRoute(route)
{
	return route % 3 == 1;
}

// Goes on to the next point, the arrow shows the one after it
static stock Bus_ShowNextPoint(playerid, route)
{
	new Float:point[4], Float:after[4];
	if(++g_BusPoint[playerid] >= BUS_ROUTE_SIZES[route] - 1) g_BusPoint[playerid] = BUS_ROUTE_RESTARTS[route];
	Bus_GetPoint(route, g_BusPoint[playerid], point);
	Bus_GetPoint(route, g_BusPoint[playerid] + 1, after);
	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_NORMAL, point[0], point[1], point[2], after[0], after[1], after[2], 5.0);
}

stock Bus_OnRaceCheckpoint(playerid)
{
	new model = g_VehicleInfo[GetPlayerVehicleID(playerid)][Model], route = g_BusRouteNumber[playerid];
	if(model != 431 && model != 437)
	{
		if(g_PlayerExitCount[playerid] != -1) return 1; // out of the bus, there is still time to come back

		g_BusPoint[playerid] = -1;
		g_AtBusStop[playerid] = false;
		g_PaydayValue[playerid] = g_TransportDuty[playerid] = g_BusStopTime[playerid] = g_BusStop[playerid] = g_LastBUS[playerid] = 0;
		DisablePlayerRaceCheckpoint(playerid);
		return 1;
	}
	if(g_BusStopTime[playerid] > 0 || route < 1 || route >= sizeof(BUS_ROUTE_SIZES)) return 1;

	if(g_AtBusStop[playerid])
	{
		new text[39];
		format(text, sizeof(text), "Маршрут № %i отъезжает через 10 секунд", route + 31);
		g_BusStopTime[playerid] = 10;
		SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Остановите автобус и подождите пассажиров");
		ProxDetector(30.0, playerid, text, COLOR_NEON_STAGE_1);
		ShowMessageTD(playerid, "~r~Stop", 0);
		return 1;
	}

	new Float:point[4];
	Bus_GetPoint(route, g_BusPoint[playerid], point);
	if(point[3] == 0.0)
	{
		g_PaydayValue[playerid]++;
		Bus_ShowNextPoint(playerid, route);
	}
	else // the next point is a stop
	{
		g_AtBusStop[playerid] = true;
		Bus_GetPoint(route, ++g_BusPoint[playerid], point);
		SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, point[0], point[1], point[2], 0.0, 0.0, 0.0, 7.0);
	}
	return 1;
}

// 10 seconds at a stop are over
stock Bus_Depart(playerid)
{
	new route = g_BusRouteNumber[playerid];
	if(route >= 1 && route < sizeof(BUS_ROUTE_SIZES))
	{
		g_AtBusStop[playerid] = false;
		Bus_ShowNextPoint(playerid, route);
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы можете ехать дальше");
}

// Pays for the points passed, less the fine for the damage of the bus
stock Bus_Pay(playerid, vehicleid)
{
	new text[56], fine, Float:health = g_VehicleInfo[vehicleid][vehicleHealth], route = g_BusRouteNumber[playerid];
	if(health < 300.0) fine = 300;
	else if(health < 600.0) fine = 200;
	else if(health < 800.0) fine = 100;
	format(text, sizeof(text), "Штраф за порчу общественного транспорта: -%i$", fine);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s", text);
	if(route < 1 || route >= sizeof(BUS_ROUTE_PAY)) return;

	new pay = g_PaydayValue[playerid] * BUS_ROUTE_PAY[route] - fine;
	GivePlayerMoney_J(playerid, pay);
	format(text, sizeof(text), "Вами заработано: %i$", pay);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s", text);
}

// Every passenger pays for their own way, counted from the place where they got in.
stock Taxi_StartRide(playerid, driverid, vehicleid)
{
	g_TransportDriver[playerid] = driverid;
	g_DriveDistance[playerid] = 0.0;
	g_TaxiCash[playerid] = 0;
	GetVehiclePos(vehicleid, g_TaxiPos[playerid][0], g_TaxiPos[playerid][1], g_TaxiPos[playerid][2]);
}

// Called every second of the ride.
stock Taxi_CountRide(playerid, vehicleid)
{
	g_DriveDistance[playerid] += GetVehicleDistanceFromPoint(vehicleid, g_TaxiPos[playerid][0], g_TaxiPos[playerid][1], g_TaxiPos[playerid][2]);
	GetVehiclePos(vehicleid, g_TaxiPos[playerid][0], g_TaxiPos[playerid][1], g_TaxiPos[playerid][2]);
	g_TaxiCash[playerid] = g_TaxiFare * (floatround(g_DriveDistance[playerid], floatround_round) / 1000);
}

// What the passenger pays for the ride: not more than they have.
stock Taxi_GetFare(playerid)
{
	return min(g_TaxiCash[playerid], max(g_PlayerInfo[playerid][pRCash], 0));
}

// The driver gets this from all the passengers. The flag tells that somebody has run out of money.
stock Taxi_GetTotal(driverid, &bool:ranOut)
{
	new total;
	ranOut = false;
	foreach(new i: Player)
	{
		if(g_TransportDriver[i] != driverid) continue;

		total += Taxi_GetFare(i);
		if(g_PlayerInfo[i][pRCash] <= g_TaxiCash[i]) ranOut = true;
	}
	return total;
}

stock Taxi_ShowFare(playerid)
{
	if(g_PlayerInfo[playerid][pRCash] > g_TaxiCash[playerid]) GameTextForPlayer(playerid, "~w~cash ~y~ %i$", 2200, 1, g_TaxiCash[playerid]);
	else GameTextForPlayer(playerid, "~w~cash ~r~ end", 2200, 1);

	new driverid = g_TransportDriver[playerid], bool:ranOut;
	new total = Taxi_GetTotal(driverid, ranOut);
	GameTextForPlayer(driverid, "~w~cash ~y~ %i$%s", 2200, 1, total, ranOut ? " ~r~ end" : "");
}

// The passenger pays for the ride.
stock Taxi_EndRide(playerid)
{
	new driverid = g_TransportDriver[playerid];
	if(driverid == -1) return;

	new fare = Taxi_GetFare(playerid);
	g_PlayerInfo[playerid][pRCash] -= fare;
	g_PlayerInfo[driverid][pRCash] += fare;
	GivePlayerMoney(playerid, -fare);
	GivePlayerMoney(driverid, fare);

	g_TaxiCash[playerid] = 0;
	g_TransportDriver[playerid] = -1;
}

// The driver left the game: the rides end without payment, the id may go to another player.
stock Taxi_OnDriverDisconnect(driverid)
{
	foreach(new i: Player)
	{
		if(g_TransportDriver[i] != driverid) continue;

		g_TransportDriver[i] = -1;
		g_TaxiCash[i] = 0;
		if(i != driverid) SendClientMessage(i, COLOR_NEON_STAGE_4, "Таксист вышел из игры, поездка закончена без оплаты");
	}
}

// The plates with the number of the route: in front, on the side by the door, behind. City buses are of another model.
static stock Bus_CreatePlates(vehicleid, route, fare)
{
	new plate[7], black[15], priced[22], objects[3];
	format(plate, sizeof(plate), " %s %i", BUS_CITIES[(route - 1) / 3], route + 31);
	format(black, sizeof(black), "{000000}%s", plate);
	format(priced, sizeof(priced), "%s| %i$", plate, fare);
	for(new i; i < 3; i++) g_VehicleInfo[vehicleid][Car_Objects][i] = objects[i] = CreateDynamicObject(19477, 0.0, 0.0, -10.0, -50.0, 0.0, 0.0);

	SetDynamicObjectMaterialText(objects[0], 0, plate);
	if(Bus_IsCityRoute(route))
	{
		AttachDynamicObjectToVehicle(objects[0], vehicleid, -1.500000, 5.399997, 1.200000, 0.000000, 1.500000, 90.000000);
		AttachDynamicObjectToVehicle(objects[1], vehicleid, 1.500000, -5.399996, -0.199999, 0.000000, -0.300000, -89.500000);
		AttachDynamicObjectToVehicle(objects[2], vehicleid, 1.299999, 1.900000, 0.500000, 0.000000, 0.000000, -2.000000);
		SetDynamicObjectMaterialText(objects[1], 0, black);
		SetDynamicObjectMaterialText(objects[2], 0, priced);
	}
	else
	{
		AttachDynamicObjectToVehicle(objects[0], vehicleid, -0.099999, 5.799996, 1.100000, 0.000000, 0.300000, 86.500000);
		AttachDynamicObjectToVehicle(objects[1], vehicleid, 1.300000, 4.699997, 1.100000, -0.200000, -0.300000, -1.000000);
		AttachDynamicObjectToVehicle(objects[2], vehicleid, 0.299999, -5.699996, 0.599999, -0.200000, -3.599999, -91.000000);
		SetDynamicObjectMaterialText(objects[1], 0, priced);
		SetDynamicObjectMaterialText(objects[2], 0, plate);
	}
}

stock Bus_StartRoute(playerid, vehicleid, route)
{
	new text[82], Float:point[4];
	GPS_OFF(playerid);
	g_LastBUS[playerid] = vehicleid;
	g_TransportDuty[playerid] = 2;
	g_BusPoint[playerid] = 0;
	g_AtBusStop[playerid] = false;
	g_BusRouteNumber[playerid] = route;
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы выбрали маршрут № %i", route + 31);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Задание: Езжайте по красным маркерам, по пути подбирая пассажиров");

	Bus_GetPoint(route, 0, point);
	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, point[0], point[1], point[2], 0.0, 0.0, 0.0, 5.0);
	Bus_CreatePlates(vehicleid, route, g_TransportFare[playerid]);

	format(text, sizeof(text), "Водитель автобуса %s начал маршрут № %i. Проезд:$%i", g_PlayerInfo[playerid][pName], route + 31, g_TransportFare[playerid]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
}

// The bus goes back to its place, the driver is off duty.
stock Bus_EndRoute(playerid)
{
	new vehicleid = g_LastBUS[playerid];
	Timer_Stop(g_TimerOnPlayer2[playerid]);
	g_PlayerExitCount[playerid] = g_BusPoint[playerid] = -1;
	g_AtBusStop[playerid] = false;
	g_PaydayValue[playerid] = g_BusStopTime[playerid] = g_BusStop[playerid] = g_TransportDuty[playerid] = 0;
	DisablePlayerRaceCheckpoint(playerid);

	for(new i; i < 3; i++) DestroyDynamicObject(g_VehicleInfo[vehicleid][Car_Objects][i]);
	SetVehicleToRespawn_R(vehicleid);
	g_LastBUS[playerid] = g_DeathReason[playerid] = 0;
}

// Counts the time to come back to the vehicle of the exam or of the route
public OnPlayerExitCar(playerid)
{
	if(g_TimerOnPlayer2[playerid] <= -1) return 0;

	new const left = g_PlayerExitCount[playerid];
	if(1 <= left <= 100) GameTextForPlayer(playerid, left > 3 ? "~w~%i" : "~r~%i", 900, 6, left);
	if(left != 0)
	{
		g_PlayerExitCount[playerid]--;
		return 1;
	}
	switch(g_DeathReason[playerid])
	{
		case 2: Practice_Cancel(playerid);
		case 3:
		{
			Bus_Pay(playerid, g_LastBUS[playerid]);
			Bus_EndRoute(playerid);
		}
	}
	return 1;
}

// Whether the player may work on this vehicle: the job from the vacancies, a rented vehicle is their own
static stock bool:Job_CanWorkOn(playerid, vehicleid, job)
{
	if(g_PlayerInfo[playerid][pJob] != job) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны устроиться в бюро вакансий");
	else if(g_RentCarTF[vehicleid] && g_PlayerRentCar[playerid] != vehicleid) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не арендовали этот транспорт");
	else return true;
	return false;
}

static stock Job_OnBus(playerid)
{
	if(g_PlayerExitCount[playerid] != -1) SendClientMessage(playerid, COLOR_WARNING, "[!] Вернитесь в автобус");
	else if(g_PlayerInfo[playerid][pJob] != 1) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны устроиться в бюро вакансий");
	else if(g_TransportDuty[playerid] == 2) Dialog_Open(playerid, Dialog:BusStart, DIALOG_STYLE_MSGBOX, "Водитель Автобуса", "Вы уверены, что хотите закончить этот рейс?", "Да", "Отмена");
	else Dialog_Open(playerid, Dialog:BusFare, DIALOG_STYLE_INPUT, "Плата за проезд", "Введите плату за проезд\nот 5$ до 15$", "Готово", "Отмена");
}

static stock Job_ToggleTaxi(playerid)
{
	if(g_TransportDuty[playerid] > 0)
	{
		g_TransportDuty[playerid] = 0;
		SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы закончили дежурство");
		return;
	}
	new text[96];
	g_TransportDuty[playerid] = 1;
	format(text, sizeof(text), "Таксист %s на дежурстве. Проезд:$%i", g_PlayerInfo[playerid][pName], g_TaxiFare);
	ProxDetector(30.0, playerid, text, COLOR_NEON_STAGE_4);
}

static stock Job_ToggleMechanic(playerid)
{
	new bool:starts = g_JobDuty[playerid] != 1, text[70];
	g_JobDuty[playerid] = starts;
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, starts ? "Вы заступили на дежурство. Теперь вы принимаете заказы на ремонт" : "Вы закончили дежурство");
	format(text, sizeof(text), "Автомеханик %s %s дежурство", g_PlayerInfo[playerid][pName], starts ? "заступает на" : "заканчивает");
	ProxDetector(30.0, playerid, text, COLOR_NEON_STAGE_4);
}

static stock Job_ToggleTrucker(playerid)
{
	if(g_TransportDuty[playerid] == 4)
	{
		g_TransportDuty[playerid] = 0;
		SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Команда не доступна: /dr - рация дальнобойщиков");
		return;
	}
	g_TransportDuty[playerid] = 4;
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Рация] Здравствуй %s если захочешь поделиться обстановкой на дороге..", g_PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Рация] Или спросить что нибудь у других дальнобойщиков, в транспорте есть рация");
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Доступна новая команда: /dr - рация дальнобойщиков");
}

CMD:job(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return 1;

	new vehicleid = GetPlayerVehicleID(playerid);
	if(Transport_IsBus(vehicleid)) Job_OnBus(playerid);
	else if(Transport_IsTaxi(vehicleid))
	{
		if(Job_CanWorkOn(playerid, vehicleid, 2)) Job_ToggleTaxi(playerid);
	}
	else if(g_VehicleInfo[vehicleid][Faction] == 34)
	{
		if(Job_CanWorkOn(playerid, vehicleid, 3)) Job_ToggleMechanic(playerid);
	}
	else if(g_VehicleInfo[vehicleid][Faction] == 38)
	{
		if(Job_CanWorkOn(playerid, vehicleid, 4)) Job_ToggleTrucker(playerid);
	}
	return 1;
}

// The radio of the truckers
CMD:dr(playerid, params[])
{
	new text[RADIO_MAX], message[180];
	if(g_TransportDuty[playerid] != 4 || Speech_IsBlocked(playerid)) return 1;
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || g_VehicleInfo[GetPlayerVehicleID(playerid)][Faction] != 38) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулем транспорта");
	if(!Radio_Read(playerid, params, "/dr [текст]", text)) return 1;

	g_FloodTick2[playerid] = g_Unix + 3;
	format(message, sizeof(message), "[Рация] %s: %s", g_PlayerInfo[playerid][pName], text);
	SendAllMessage(message, 0x9F9DFFC8);
	return 1;
}
