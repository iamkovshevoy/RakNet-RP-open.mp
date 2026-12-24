#if defined _jobs_transport_included
	#endinput
#endif
#define _jobs_transport_included

// Bus, taxi, mechanic and trucker: route checkpoints, leaving the vehicle, /job and /dr.

forward OnPlayerExitCar(playerid); // Timer

// By the number of a route 1-9: how many points it has, the point it goes on from after the last one, dollars for a point.
static const BUS_ROUTE_SIZES[] = {0, sizeof BUS_ROUTE_1, sizeof BUS_ROUTE_2, sizeof BUS_ROUTE_3, sizeof BUS_ROUTE_4, sizeof BUS_ROUTE_5, sizeof BUS_ROUTE_6, sizeof BUS_ROUTE_7, sizeof BUS_ROUTE_8, sizeof BUS_ROUTE_9};
static const BUS_ROUTE_RESTARTS[] = {0, 2, 1, 1, 0, 0, 0, 0, 0, 0}; // in LS the bus does not go into the depot again
static const BUS_ROUTE_PAY[] = {0, 5, 4, 3, 5, 4, 3, 5, 4, 3};
static const BUS_CITIES[][] = {"LS", "SF", "LV"}; // three routes in each

static stock BusGetPoint(route, index, Float:point[4])
{
	switch(route)
	{
		case 1:
			point = BUS_ROUTE_1[index];

		case 2:
			point = BUS_ROUTE_2[index];

		case 3:
			point = BUS_ROUTE_3[index];

		case 4:
			point = BUS_ROUTE_4[index];

		case 5:
			point = BUS_ROUTE_5[index];

		case 6:
			point = BUS_ROUTE_6[index];

		case 7:
			point = BUS_ROUTE_7[index];

		case 8:
			point = BUS_ROUTE_8[index];

		case 9:
			point = BUS_ROUTE_9[index];
	}
}


// The first route of the depot the bus belongs to: a city one is alone, after it go two between the cities. 0 if it is not a bus.
stock BusGetFirstRoute(vehicleid)
{
	switch(g_vehicle_info[vehicleid][vi_faction])
	{
		case 32:
			return 1;

		case 33:
			return 2;

		case 332:
			return 4;

		case 333:
			return 5;

		case 322:
			return 7;

		case 334:
			return 8;
	}

	return 0;
}


stock bool:BusIsCityRoute(route)
{
	return route % 3 == 1;
}


// Goes on to the next point, the arrow shows the one after it
static stock BusShowNextPoint(playerid, route)
{
	new
		Float:point[BUS_POINT_SIZE],
		Float:after[BUS_POINT_SIZE];

	if(++g_bus_point[playerid] >= BUS_ROUTE_SIZES[route] - 1)
		g_bus_point[playerid] = BUS_ROUTE_RESTARTS[route];


	BusGetPoint(route, g_bus_point[playerid], point);
	BusGetPoint(route, g_bus_point[playerid] + 1, after);
	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_NORMAL, point[0], point[1], point[2], after[0], after[1], after[2], 5.0);
}


stock BusOnRaceCheckpoint(playerid)
{
	new
		model = g_vehicle_info[GetPlayerVehicleID(playerid)][vi_model],
		route = g_bus_route_number[playerid];

	if(model != 431 && model != 437)
	{
		if(g_player_exit_count[playerid] != -1) // out of the bus, there is still time to come back
			return 1;


		g_bus_point[playerid] = -1;
		g_at_bus_stop[playerid] = false;
		g_payday_value[playerid] = g_transport_duty[playerid] = g_bus_stop_time[playerid] = g_bus_stop[playerid] = g_last_bus[playerid] = 0;
		DisablePlayerRaceCheckpoint(playerid);


		return 1;
	}


	if(g_bus_stop_time[playerid] > 0)
		return 1;


	if(route < 1 || route >= sizeof BUS_ROUTE_SIZES)
		return 1;


	if(g_at_bus_stop[playerid])
	{
		new text[39];

		format(text, sizeof text, "Маршрут № %i отъезжает через 10 секунд", route + 31);
		g_bus_stop_time[playerid] = 10;
		SendClientMessage(playerid, COLOR_SUCCESS, "Остановите автобус и подождите пассажиров");
		SendNearbyMessage(30.0, playerid, text, COLOR_SUCCESS);
		ShowMessageTd(playerid, "~r~Stop", 0);

		return 1;
	}


	new Float:point[BUS_POINT_SIZE];

	BusGetPoint(route, g_bus_point[playerid], point);

	if(point[3] == 0.0)
	{
		g_payday_value[playerid]++;
		BusShowNextPoint(playerid, route);
	}
	else // the next point is a stop
	{
		g_at_bus_stop[playerid] = true;
		BusGetPoint(route, ++g_bus_point[playerid], point);
		SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, point[0], point[1], point[2], 0.0, 0.0, 0.0, 7.0);
	}


	return 1;
}


// 10 seconds at a stop are over
stock BusDepart(playerid)
{
	new route = g_bus_route_number[playerid];

	if(route >= 1 && route < sizeof BUS_ROUTE_SIZES)
	{
		g_at_bus_stop[playerid] = false;
		BusShowNextPoint(playerid, route);
	}


	SendClientMessage(playerid, COLOR_SUCCESS, "Вы можете ехать дальше");
}


// Pays for the points passed, less the fine for the damage of the bus
stock BusPay(playerid, vehicleid)
{
	new
		text[56],
		fine,
		Float:health = g_vehicle_info[vehicleid][vi_vehicle_health],
		route = g_bus_route_number[playerid];

	if(health < 300.0)
		fine = 300;

	else if(health < 600.0)
		fine = 200;

	else if(health < 800.0)
		fine = 100;


	format(text, sizeof text, "Штраф за порчу общественного транспорта: -%i$", fine);
	SendClientMessage(playerid, COLOR_SUCCESS, "%s", text);

	if(route < 1 || route >= sizeof BUS_ROUTE_PAY)
		return;


	new pay = g_payday_value[playerid] * BUS_ROUTE_PAY[route] - fine;

	MoneyGiveCash(playerid, pay);
	format(text, sizeof text, "Вами заработано: %i$", pay);
	SendClientMessage(playerid, COLOR_SUCCESS, "%s", text);
}


// Every passenger pays for their own way, counted from the place where they got in.
stock TaxiStartRide(playerid, driverid, vehicleid)
{
	g_transport_driver[playerid] = driverid;
	g_drive_distance[playerid] = 0.0;
	g_taxi_cash[playerid] = 0;
	GetVehiclePos(vehicleid, g_taxi_pos[playerid][0], g_taxi_pos[playerid][1], g_taxi_pos[playerid][2]);
}


// Called every second of the ride.
stock TaxiCountRide(playerid, vehicleid)
{
	g_drive_distance[playerid] += GetVehicleDistanceFromPoint(vehicleid, g_taxi_pos[playerid][0], g_taxi_pos[playerid][1], g_taxi_pos[playerid][2]);
	GetVehiclePos(vehicleid, g_taxi_pos[playerid][0], g_taxi_pos[playerid][1], g_taxi_pos[playerid][2]);
	g_taxi_cash[playerid] = g_taxi_fare * (floatround(g_drive_distance[playerid], floatround_round) / 1000);
}


// What the passenger pays for the ride: not more than they have.
static stock TaxiGetFare(playerid)
{
	return min(g_taxi_cash[playerid], max(g_player_info[playerid][pi_cash], 0));
}


// The driver gets this from all the passengers. The flag tells that somebody has run out of money.
static stock TaxiGetTotal(driverid, &bool:ran_out)
{
	new total;

	ran_out = false;

	foreach(new i: Player)
	{
		if(g_transport_driver[i] != driverid)
			continue;


		total += TaxiGetFare(i);

		if(g_player_info[i][pi_cash] <= g_taxi_cash[i])
			ran_out = true;
	}

	return total;
}


stock TaxiShowFare(playerid)
{
	if(g_player_info[playerid][pi_cash] > g_taxi_cash[playerid])
		GameTextForPlayer(playerid, "~w~cash ~y~ %i$", 2200, 1, g_taxi_cash[playerid]);
	else
		GameTextForPlayer(playerid, "~w~cash ~r~ end", 2200, 1);


	new
		driverid = g_transport_driver[playerid],
		bool:ran_out;
	new total = TaxiGetTotal(driverid, ran_out);

	GameTextForPlayer(driverid, "~w~cash ~y~ %i$%s", 2200, 1, total, ran_out ? " ~r~ end" : "");
}


// The passenger pays for the ride.
stock TaxiEndRide(playerid)
{
	new driverid = g_transport_driver[playerid];

	if(driverid == -1)
		return;


	new fare = TaxiGetFare(playerid);

	g_player_info[playerid][pi_cash] -= fare;
	g_player_info[driverid][pi_cash] += fare;
	GivePlayerMoney(playerid, -fare);
	GivePlayerMoney(driverid, fare);

	g_taxi_cash[playerid] = 0;
	g_transport_driver[playerid] = -1;
}


// The driver left the game: the rides end without payment, the id may go to another player.
stock TaxiOnDriverDisconnect(driverid)
{
	foreach(new i: Player)
	{
		if(g_transport_driver[i] != driverid)
			continue;


		g_transport_driver[i] = -1;
		g_taxi_cash[i] = 0;

		if(i != driverid)
			SendClientMessage(i, COLOR_INFO, "Таксист вышел из игры, поездка закончена без оплаты");
	}
}


// The plates with the number of the route: in front, on the side by the door, behind. City buses are of another model.
static stock BusCreatePlates(vehicleid, route, fare)
{
	new
		plate[7],
		black[15],
		priced[22],
		objects[MAX_VEHICLE_OBJECTS];

	format(plate, sizeof plate, " %s %i", BUS_CITIES[(route - 1) / 3], route + 31);
	format(black, sizeof black, "{000000}%s", plate);
	format(priced, sizeof priced, "%s| %i$", plate, fare);

	for(new i = 0; i < MAX_VEHICLE_OBJECTS; i++)
		g_vehicle_info[vehicleid][vi_objects][i] = objects[i] = CreateDynamicObject(19477, 0.0, 0.0, -10.0, -50.0, 0.0, 0.0);


	SetDynamicObjectMaterialText(objects[0], 0, plate);

	if(BusIsCityRoute(route))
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


stock BusStartRoute(playerid, vehicleid, route)
{
	new
		text[82],
		Float:point[BUS_POINT_SIZE];

	GpsStop(playerid);
	g_last_bus[playerid] = vehicleid;
	g_transport_duty[playerid] = 2;
	g_bus_point[playerid] = 0;
	g_at_bus_stop[playerid] = false;
	g_bus_route_number[playerid] = route;
	SendClientMessage(playerid, COLOR_INFO, "Вы выбрали маршрут № %i", route + 31);
	SendClientMessage(playerid, COLOR_INFO, "Задание: Езжайте по красным маркерам, по пути подбирая пассажиров");

	BusGetPoint(route, 0, point);
	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, point[0], point[1], point[2], 0.0, 0.0, 0.0, 5.0);
	BusCreatePlates(vehicleid, route, g_transport_fare[playerid]);

	format(text, sizeof text, "Водитель автобуса %s начал маршрут № %i. Проезд:$%i", g_player_info[playerid][pi_name], route + 31, g_transport_fare[playerid]);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);
}


// The bus goes back to its place, the driver is off duty.
stock BusEndRoute(playerid)
{
	new vehicleid = g_last_bus[playerid];

	TimerStop(g_player_timer[playerid]);
	g_player_exit_count[playerid] = g_bus_point[playerid] = -1;
	g_at_bus_stop[playerid] = false;
	g_payday_value[playerid] = g_bus_stop_time[playerid] = g_bus_stop[playerid] = g_transport_duty[playerid] = 0;
	DisablePlayerRaceCheckpoint(playerid);

	for(new i = 0; i < MAX_VEHICLE_OBJECTS; i++)
		DestroyDynamicObject(g_vehicle_info[vehicleid][vi_objects][i]);


	SetVehicleToRespawnEx(vehicleid);
	g_last_bus[playerid] = g_death_reason[playerid] = 0;
}


// Counts the time to come back to the vehicle of the exam or of the route
public OnPlayerExitCar(playerid)
{
	if(g_player_timer[playerid] <= -1)
		return 0;


	new const left = g_player_exit_count[playerid];

	if(1 <= left <= 100)
		GameTextForPlayer(playerid, left > 3 ? "~w~%i" : "~r~%i", 900, 6, left);


	if(left != 0)
	{
		g_player_exit_count[playerid]--;

		return 1;
	}


	switch(g_death_reason[playerid])
	{
		case 2:
			PracticeAbort(playerid);

		case 3:
		{
			BusPay(playerid, g_last_bus[playerid]);
			BusEndRoute(playerid);
		}
	}


	return 1;
}


// Whether the player may work on this vehicle: the job from the vacancies, a rented vehicle is their own
static stock bool:JobCanWorkOn(playerid, vehicleid, job)
{
	if(g_player_info[playerid][pi_job] != job)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны устроиться в бюро вакансий");

	else if(g_rent_car_tf[vehicleid] && g_player_rent_car[playerid] != vehicleid)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не арендовали этот транспорт");

	else
		return true;

	return false;
}


static stock JobOnBus(playerid)
{
	if(g_player_exit_count[playerid] != -1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вернитесь в автобус");

	else if(g_player_info[playerid][pi_job] != 1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны устроиться в бюро вакансий");

	else if(g_transport_duty[playerid] == 2)
		Dialog_Open(playerid, Dialog:BusStart, DIALOG_STYLE_MSGBOX, "Водитель Автобуса", "Вы уверены, что хотите закончить этот рейс?", "Да", "Отмена");

	else
		Dialog_Open(playerid, Dialog:BusFare, DIALOG_STYLE_INPUT, "Плата за проезд", "Введите плату за проезд\nот 5$ до 15$", "Готово", "Отмена");
}


static stock JobToggleTaxi(playerid)
{
	if(g_transport_duty[playerid] > 0)
	{
		g_transport_duty[playerid] = 0;
		SendClientMessage(playerid, COLOR_INFO, "Вы закончили дежурство");

		return;
	}


	new text[96];

	g_transport_duty[playerid] = 1;
	format(text, sizeof text, "Таксист %s на дежурстве. Проезд:$%i", g_player_info[playerid][pi_name], g_taxi_fare);
	SendNearbyMessage(30.0, playerid, text, COLOR_INFO);
}


static stock JobToggleMechanic(playerid)
{
	new
		bool:starts = g_job_duty[playerid] != 1,
		text[70];

	g_job_duty[playerid] = starts;
	SendClientMessage(playerid, COLOR_INFO, starts ? "Вы заступили на дежурство. Теперь вы принимаете заказы на ремонт" : "Вы закончили дежурство");
	format(text, sizeof text, "Автомеханик %s %s дежурство", g_player_info[playerid][pi_name], starts ? "заступает на" : "заканчивает");
	SendNearbyMessage(30.0, playerid, text, COLOR_INFO);
}


static stock JobToggleTrucker(playerid)
{
	if(g_transport_duty[playerid] == 4)
	{
		g_transport_duty[playerid] = 0;
		SendClientMessage(playerid, COLOR_INFO, "Команда не доступна: /dr - рация дальнобойщиков");

		return;
	}


	g_transport_duty[playerid] = 4;
	SendClientMessage(playerid, COLOR_INFO, "[Рация] Здравствуй %s если захочешь поделиться обстановкой на дороге..", g_player_info[playerid][pi_name]);
	SendClientMessage(playerid, COLOR_INFO, "[Рация] Или спросить что нибудь у других дальнобойщиков, в транспорте есть рация");
	SendClientMessage(playerid, COLOR_INFO, "Доступна новая команда: /dr - рация дальнобойщиков");
}


CMD:job(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return 1;


	new vehicleid = GetPlayerVehicleID(playerid);

	if(TransportIsBus(vehicleid))
		JobOnBus(playerid);

	else if(TransportIsTaxi(vehicleid))
	{
		if(JobCanWorkOn(playerid, vehicleid, 2))
			JobToggleTaxi(playerid);
	}

	else if(g_vehicle_info[vehicleid][vi_faction] == 34)
	{
		if(JobCanWorkOn(playerid, vehicleid, 3))
			JobToggleMechanic(playerid);
	}

	else if(g_vehicle_info[vehicleid][vi_faction] == 38)
	{
		if(JobCanWorkOn(playerid, vehicleid, 4))
			JobToggleTrucker(playerid);
	}


	return 1;
}


// The radio of the truckers
CMD:dr(playerid, params[])
{
	new
		text[RADIO_MAX],
		message[LEN_LONG_MESSAGE];

	if(g_transport_duty[playerid] != 4)
		return 1;


	if(SpeechIsBlocked(playerid))
		return 1;


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || g_vehicle_info[GetPlayerVehicleID(playerid)][vi_faction] != 38)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулем транспорта");


	if(!RadioRead(playerid, params, "/dr [текст]", text))
		return 1;


	g_flood_tick2[playerid] = g_unix + 3;
	format(message, sizeof message, "[Рация] %s: %s", g_player_info[playerid][pi_name], text);
	SendAllMessage(message, 0x9F9DFFC8);


	return 1;
}
