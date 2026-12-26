#if defined _vehicle_vehicle_dialogs_included
	#endinput
#endif
#define _vehicle_vehicle_dialogs_included

DialogResponse:VehBreakIn(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_target_vehicle[playerid] != -1)
		{
			if(g_flood_drop_pick[playerid] == g_unix)
				return 1;

			else if(g_vehicle_info[g_target_vehicle[playerid]][vi_base_type] != 3)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] У этого транспорта прочные замки, вы не сможете взломать");

			else if(g_vehicle_info[g_target_vehicle[playerid]][vi_key] > g_unix)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Замок транспорта сломан, подождите пока хозяин восстановит его");


			g_flood_drop_pick[playerid] = g_unix;
			DoorOpenStart(playerid, g_target_vehicle[playerid], 100);
		}

		return 1;
	}
	else
		return 1;
}


const DELIVERY_PRICE = 500; // to the player in an area without its own rule

DialogResponse:VehDeliver(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new
		dealer = DealerGet(playerid),
		house = g_player_info[playerid][pi_house];
	new bool:hangar = dealer != -1 && DEALERS[dealer][dl_kind] != DEALER_CARS;

	if(!hangar && house == -1) // ангар покупают отдельно, дом для него не нужен
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома, приобретите дом для доставки транспорта");
		HidePlayerInventory(playerid);

		return 1;
	}


	new os = AreaFindPlace(playerid);

	if(os == -1)
	{
		new prompt_text[100];

		format(
			prompt_text,
			sizeof prompt_text,
			"Хотите чтобы механик привез транспорт к вам?\nЦена доставки: %i$",
			CAR_DATA[g_player_temp[playerid][pt_deliver_model]][vm_price] / 100
		);
		Dialog_Open(playerid, Dialog:VehDeliverStreet, DIALOG_STYLE_MSGBOX, "Доставка транспорта", prompt_text, "Да", "Нет");

		return 1;
	}


	new
		interior = g_player_info[playerid][pi_interior],
		world = g_player_info[playerid][pi_virtual_world];

	if(hangar)
		VehicleDeliver(playerid, DEALERS[dealer][dl_x], DEALERS[dealer][dl_y], DEALERS[dealer][dl_z], DEALERS[dealer][dl_angle], 0, 0);
	else
		switch(g_area_type[os])
		{
			case AREA_TYPE_GARAGE_ENTRANCE, AREA_TYPE_VEHICLE_LOAD:
			{
				VehicleDeliver(
					playerid,
					g_house_info[house][hi_car_pos][0],
					g_house_info[house][hi_car_pos][1],
					g_house_info[house][hi_car_pos][2],
					g_house_info[house][hi_car_pos][3],
					interior,
					world
				);
			}

			case AREA_TYPE_HOUSE_GARAGE:
			{
				VehicleDeliver(
					playerid,
					g_house_info[house][hi_garage_car_pos][0],
					g_house_info[house][hi_garage_car_pos][1],
					g_house_info[house][hi_garage_car_pos][2],
					g_house_info[house][hi_garage_car_pos][3],
					interior,
					world
				);
			}

			default:
			{
				if(g_player_info[playerid][pi_cash] < DELIVERY_PRICE)
					return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег");


				new Float:coords[MAX_COORDS_ANGLE];

				GetPlayerPos(playerid, coords[0], coords[1], coords[2]);
				GetPlayerFacingAngle(playerid, coords[3]);
				VehicleDeliver(playerid, coords[0] + 2, coords[1], coords[2] + 0.2, coords[3], interior, world);
				MoneyGiveCash(playerid, -DELIVERY_PRICE);
			}
		}


	g_flood_enter_exit[playerid] = g_unix + 1;


	return 1;
}


DialogResponse:VehDeliverStreet(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;

	else if(g_player_info[playerid][pi_interior] != 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть на улице");

	else if(g_player_info[playerid][pi_cash] < CAR_DATA[g_player_temp[playerid][pt_deliver_model]][vm_price] / 100)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег");

	else if(g_player_info[playerid][pi_house] == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома, приобретите дом для доставки транспорта");
		HidePlayerInventory(playerid);

		return 1;
	}


	new
		Float:road_pos[MAX_COORDS],
		Float:road_angle;

	if(NavGetRoadPoint(playerid, road_pos[0], road_pos[1], road_pos[2], road_angle))
	{
		VehicleDeliver(
			playerid,
			road_pos[0],
			road_pos[1],
			road_pos[2] + 0.3,
			road_angle,
			g_player_info[playerid][pi_interior],
			g_player_info[playerid][pi_virtual_world]
		);
		MoneyGiveCash(playerid, -CAR_DATA[g_player_temp[playerid][pt_deliver_model]][vm_price] / 100);
		GpsStart(playerid, 1, road_pos[0], road_pos[1], road_pos[2], 0.0, 0.0, 0.0, 8);
	}
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко от дороги, механик вас не найдет");


	g_flood_enter_exit[playerid] = g_unix + 1;


	return 1;
}


DialogResponse:VehBuy(playerid, response, listitem, inputtext[])
{
	new dealer = DealerGet(playerid);

	if(!response)
	{
		// back to the list of the vehicles
		g_id_list[playerid] = 0;

		if(dealer != -1)
			DealerShowGoods(playerid, dealer);

		else
			HidePlayerInventory(playerid);

		return 1;
	}


	if(g_player_info[playerid][pi_house] == -1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома, приобретите дом для покупки транспорта");
	else
	{
		new
			modelid = g_player_temp[playerid][pt_shop_model],
			colour = g_player_temp[playerid][pt_shop_colour];

		g_player_temp[playerid][pt_shop_model] = 0;
		g_player_temp[playerid][pt_shop_colour] = 0;

		if(dealer != -1 && modelid > 0)
			DealerBuy(playerid, dealer, modelid, colour);
	}


	HidePlayerInventory(playerid);


	return 1;
}


DialogResponse:VehMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Dialog_Open(
			playerid,
			Dialog:VehSaleMenu,
			DIALOG_STYLE_LIST,
			"Продажа - Обмен",
			"- Обменять транспорт\n- Продать транспорт игроку\n- Продать транспорт",
			"Принять",
			"Отмена"
		);
	}

	return 1;
}


// To sell or to change the own vehicle the player has to stand by it
static stock bool:VehSaleIsReady(playerid)
{
	new const vehicleid = g_player_info[playerid][pi_vehicleid];

	if(vehicleid == 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет личного транспорта");

	else if(!GetVehicleModel(vehicleid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не определён");

	else if(GetVehicleDistanceFromPoint(vehicleid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) > 5)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть рядом с вашим транспортом");

	else
		return true;

	return false;
}


// The state takes the vehicle with all that is in it, so the boot has to be empty
static stock bool:VehSellIsReady(playerid)
{
	if(!VehSaleIsReady(playerid))
		return false;


	new const vehicleid = g_player_info[playerid][pi_vehicleid];

	for(new i = 0; i < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; i++)
	{
		if(g_vehicle_info[vehicleid][vi_items][i] == 0)
			continue;


		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала заберите вещи из багажника, они пропадут вместе с транспортом");

		return false;
	}


	return true;
}


static stock VehSaleAskTradeName(playerid)
{
	return Dialog_Open(playerid, Dialog:VehTradeName, DIALOG_STYLE_INPUT, "Обмен", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}


static stock VehSaleAskPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:VehSalePrice, DIALOG_STYLE_INPUT, "Продажа игроку", "Введите цену для продажи", "Выбрать", "Отмена");
}


static stock VehSaleAskName(playerid)
{
	return Dialog_Open(playerid, Dialog:VehSaleName, DIALOG_STYLE_INPUT, "Продажа игроку", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}


DialogResponse:VehSaleMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			VehSaleAskTradeName(playerid);

		case 1:
			VehSaleAskPrice(playerid);

		case 2:
		{
			if(!VehSellIsReady(playerid))
				return 1;


			new text[150];

			format(
				text,
				sizeof text,
				"Вы уверены, что хотите продать личный транспорт?\nУстановленные детали пропадут вместе с ним\nЦена продажи: %i$",
				CAR_DATA[g_vehicle_info[g_player_info[playerid][pi_vehicleid]][vi_model]][vm_price] / 2
			);
			Dialog_Open(playerid, Dialog:VehSell, DIALOG_STYLE_MSGBOX, "Продажа транспорта", text, "Выбрать", "Отмена");
		}
	}


	return 1;
}


DialogResponse:VehTradeName(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!VehSaleIsReady(playerid))
		return 1;


	new const targetid = DialogReadPlayerName(playerid, inputtext);

	if(targetid == INVALID_PLAYER_ID)
		return VehSaleAskTradeName(playerid);


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_vehicleid] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет личного транспорта");


	new const
		own = g_player_info[playerid][pi_vehicleid],
		other = g_player_info[targetid][pi_vehicleid];
	new text[160];

	format(
		text,
		sizeof text,
		"Вам предложили обменять личный транспорт\n- Ваш транспорт: %s на транспорт %s",
		CAR_DATA[g_vehicle_info[other][vi_model]][vm_name],
		CAR_DATA[g_vehicle_info[own][vi_model]][vm_name]
	);

	if(!DialogOpenPartner(targetid, playerid, Dialog:VehTradeOffer, DIALOG_STYLE_MSGBOX, "Обмен", text, "Выбрать", "Отмена"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	g_veh_sell_id[targetid] = g_vehicle_info[own][vi_id];

	format(text, sizeof text, "%s предложил(а) %s обменять транспорт", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);


	return 1;
}


DialogResponse:VehSalePrice(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new price;

	if(sscanf(inputtext, "i", price))
		return VehSaleAskPrice(playerid);


	new const highest = CAR_DATA[g_vehicle_info[g_player_info[playerid][pi_vehicleid]][vi_model]][vm_price] * 3 / 2;

	if(!(1 <= price <= highest))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Цена транспорта не может быть менее %i$ и более %i$", 1, highest);

		return VehSaleAskPrice(playerid);
	}


	g_player_temp[playerid][pt_sell_price] = price;


	return VehSaleAskName(playerid);
}


DialogResponse:VehSaleName(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!VehSaleIsReady(playerid))
		return 1;


	new const
		targetid = DialogReadPlayerName(playerid, inputtext),
		price = g_player_temp[playerid][pt_sell_price];

	if(targetid == INVALID_PLAYER_ID)
		return VehSaleAskName(playerid);


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет столько денег с собой");


	if(g_player_info[targetid][pi_house] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет дома");


	if(g_player_info[targetid][pi_vehicleid] != 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока уже есть транспорт");


	new const vehicleid = g_player_info[playerid][pi_vehicleid];
	new text[110];

	format(
		text,
		sizeof text,
		"Вам предложили купить личный транспорт\nХотите приобрести %s за %i$?",
		CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_name],
		price
	);

	if(!DialogOpenPartner(targetid, playerid, Dialog:VehSaleOffer, DIALOG_STYLE_MSGBOX, "Продажа транспорта", text, "Выбрать", "Отмена"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	g_veh_sell_id[targetid] = g_vehicle_info[vehicleid][vi_id];
	g_veh_sell_price[targetid] = price;

	format(text, sizeof text, "%s предложил(а) %s купить транспорт", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);


	return 1;
}


static stock OfferReportRefusal(playerid)
{
	new const partner = DialogGetPartner(playerid);

	if(partner != INVALID_PLAYER_ID)
		SendClientMessage(partner, COLOR_SUCCESS, "%s отказался от предложения", g_player_info[playerid][pi_name]);

	return 1;
}


// The partner may have changed the vehicle for another one while the dialog was open
static stock bool:OfferIsSameVehicle(playerid, partner)
{
	if(g_vehicle_info[g_player_info[partner][pi_vehicleid]][vi_id] == g_veh_sell_id[playerid])
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Предложенный транспорт уже не принадлежит ему");


	return false;
}


DialogResponse:VehTradeOffer(playerid, response, listitem, inputtext[])
{
	if(!response)
		return OfferReportRefusal(playerid);


	new const partner = DialogGetPartner(playerid);

	if(partner == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");


	new const
		own = g_player_info[playerid][pi_vehicleid],
		other = g_player_info[partner][pi_vehicleid];

	if(own == 0 || other == 0)
	{
		SendClientMessage(partner, COLOR_WARNING, "[!] Для обмена нужно два транспорта");

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Для обмена нужно два транспорта");
	}


	if(!OfferIsSameVehicle(playerid, partner))
		return 1;


	VehicleGiveToPlayer(partner, own);
	VehicleGiveToPlayer(playerid, other);
	HidePlayerInventory(partner);
	HidePlayerInventory(playerid);
	SendClientMessage(partner, COLOR_SUCCESS, "Вы обменялись транспортом");


	return SendClientMessage(playerid, COLOR_SUCCESS, "Вы обменялись транспортом");
}


DialogResponse:VehSaleOffer(playerid, response, listitem, inputtext[])
{
	if(!response)
		return OfferReportRefusal(playerid);


	new const
		seller = DialogGetPartner(playerid),
		price = g_veh_sell_price[playerid];

	if(seller == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");


	if(g_player_info[playerid][pi_house] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");


	if(g_player_info[playerid][pi_vehicleid] != 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть транспорт");


	if(g_player_info[seller][pi_vehicleid] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Для продажи нужен транспорт");


	if(!OfferIsSameVehicle(playerid, seller))
		return 1;


	VehicleGiveToPlayer(playerid, g_player_info[seller][pi_vehicleid]);
	g_player_info[seller][pi_vehicleid] = 0;
	HidePlayerInventory(seller);
	HidePlayerInventory(playerid);
	MoneyGiveCash(playerid, -price);
	MoneyGiveCash(seller, price);

	SendClientMessage(seller, COLOR_SUCCESS, "- транспорт продан за %i$", price);
	SendClientMessage(playerid, COLOR_SUCCESS, "Поздравляем с приобретением транспорта");


	return SendClientMessage(playerid, COLOR_SUCCESS, "Доступна новая команда: /park /lock");
}


DialogResponse:VehSell(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!VehSellIsReady(playerid)) // something could be put in the boot while the dialog was open
		return 1;


	VehicleSellToState(g_player_info[playerid][pi_vehicleid], playerid);
	HidePlayerInventory(playerid);


	return 1;
}


DialogResponse:RentMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(listitem == 0)
	{
		if(g_player_rent_car[playerid] == -1)
		{
			new
				model_text[40],
				price;

			if(g_player_rent_car[playerid] == -1)
				model_text = "None";


			new message[72];

			format(message, sizeof message, "%s | Цена аренды: %i$", model_text, price);
			Dialog_Open(playerid, Dialog:RentMenu, DIALOG_STYLE_LIST, "Меню аренды", message, "Выбрать", "Отмена");


			return SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У вас нет контракта с арендодателем");
		}
		else
		{
			new title_text[30];

			format(title_text, sizeof title_text, "%s", CAR_DATA[g_vehicle_info[g_player_rent_car[playerid]][vi_model]][vm_name]);

			return Dialog_Open(playerid, Dialog:RentCancel, DIALOG_STYLE_LIST, title_text, "Отменить аренду", "Выбрать", "Отмена");
		}
	}


	return 1;
}


DialogResponse:RentCancel(playerid, response, listitem, inputtext[])
{
	if(g_player_rent_car[playerid] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У вас нет контракта с арендодателем");


	if(response)
	{
		if(listitem == 0)
		{
			if(g_player_rent_car[playerid] == GetPlayerVehicleID(playerid))
				VehicleEjectAndStop(playerid);


			SendClientMessage(playerid, COLOR_WARNING, "[Аренда] Контракт с арендодателем расторгнут");
			SetVehicleToRespawnEx(g_player_rent_car[playerid]);
			g_player_rent_car[playerid] = -1;
		}
	}
	else
		RentOpenMenu(playerid);


	return 1;
}


// The vehicle before the player to work on, INVALID_VEHICLE_ID - none
static stock ServiceFindVehicle(playerid, bool:mechanic_only)
{
	if(g_flood_drop_pick[playerid] == g_unix)
		return INVALID_VEHICLE_ID;


	if(mechanic_only && g_player_info[playerid][pi_job] != 3)
	{
		SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Этот предмет может использовать только Авто механик");

		return INVALID_VEHICLE_ID;
	}


	if(IsPlayerInAnyVehicle(playerid))
		return INVALID_VEHICLE_ID;


	new const vehicleid = TargetFindVehicle(playerid);

	if(vehicleid != INVALID_VEHICLE_ID)
		g_flood_drop_pick[playerid] = g_unix;


	return vehicleid;
}


DialogResponse:VehRefuel(playerid, response, listitem, inputtext[])
{
	new const vehicleid = response ? ServiceFindVehicle(playerid, false) : INVALID_VEHICLE_ID;

	if(vehicleid != INVALID_VEHICLE_ID)
		VehicleRefillStart(playerid, vehicleid);

	return 1;
}


DialogResponse:VehRepair(playerid, response, listitem, inputtext[])
{
	new const vehicleid = response ? ServiceFindVehicle(playerid, true) : INVALID_VEHICLE_ID;

	if(vehicleid != INVALID_VEHICLE_ID)
		VehicleRepairStart(playerid, vehicleid);

	return 1;
}


// The buttons choose the layer
DialogResponse:VehPaint(playerid, response, listitem, inputtext[])
{
	if(!(0 <= listitem <= 1))
		return 1;


	new const vehicleid = response ? ServiceFindVehicle(playerid, true) : INVALID_VEHICLE_ID;

	if(vehicleid != INVALID_VEHICLE_ID)
		VehicleResprayStart(playerid, vehicleid, 180, listitem);

	return 1;
}


static stock bool:RentTake(playerid, vehicleid)
{
	new const price = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_price] / 1000;

	if(GetPlayerVehicleID(playerid) != vehicleid)
		SendClientMessage(playerid, COLOR_WARNING, "[Аренда] Вы уже вышли из транспорта");

	else if(g_player_rent_car[playerid] != -1)
		SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У вас уже есть арендованный транспорт. (используй команду /rm чтобы отменить аренду)");

	else if(VehicleIsRented(vehicleid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет ключей от этого транспорта"); // somebody took it while the window was open

	else if(g_player_info[playerid][pi_cash] < price)
		SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У тебя не достаточно наличных для аренды");

	else
	{
		MoneyGiveCash(playerid, -price);
		g_player_rent_car[playerid] = vehicleid;
		SendClientMessage(playerid, COLOR_WARNING, "[Аренда] Вы успешно арендовали транспорт. (используй команду /rm чтобы отменить аренду)");

		return true;
	}

	return false;
}


DialogResponse:RentOffer(playerid, response, listitem, inputtext[])
{
	if(!response || !RentTake(playerid, g_rent_vehicle[playerid]))
		VehicleEjectAndStop(playerid);


	g_rent_vehicle[playerid] = 0;


	return 1;
}
