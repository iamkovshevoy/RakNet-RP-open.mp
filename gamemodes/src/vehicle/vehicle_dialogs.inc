#if defined _vehicle_vehicle_dialogs_included
	#endinput
#endif
#define _vehicle_vehicle_dialogs_included

DialogResponse:VehBreakIn(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_Targetcar[playerid] != -1)
		{
			if(g_FloodDropPick[playerid] == g_Unix) return 1;
			else if(g_VehicleInfo[g_Targetcar[playerid]][BASE_TYPE] != 3) return SendClientMessage(playerid, COLOR_WARNING, "[!] У этого транспорта прочные замки, вы не сможете взломать");
			else if(g_VehicleInfo[g_Targetcar[playerid]][Key] > g_Unix) return SendClientMessage(playerid, COLOR_WARNING, "[!] Замок транспорта сломан, подождите пока хозяин восстановит его");
			
			g_FloodDropPick[playerid] = g_Unix;
			start_doropen(playerid,g_Targetcar[playerid],100);
		}
		return 1;
	}
	else return 1;
}

#define DELIVERY_PRICE		500 // to the player in an area without its own rule

DialogResponse:VehDeliver(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new dealer = Dealer_Get(playerid), house = g_PlayerInfo[playerid][pHouse1];
	new bool:hangar = dealer != -1 && DEALERS[dealer][dlKind] != DEALER_CARS;
	if(!hangar && house == -1) // ангар покупают отдельно, дом для него не нужен
	{
		SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет дома, приобретите дом для доставки транспорта");
		HidePlayerInventory(playerid);
		return 1;
	}

	new os = g_PlayerAreaID[playerid];
	if(os == -1)
	{
		new promptText[100];
		format(promptText,sizeof(promptText),"Хотите чтобы механник привез транспорт к вам?\nЦена доставки: %d$", CAR_DATA[GetPVarInt(playerid,"ModelID")][vPrice]/100);
		Dialog_Open(playerid,Dialog:VehDeliverStreet,DIALOG_STYLE_MSGBOX,"Доставка транспорта", promptText, "Да", "Нет");
		return 1;
	}

	new interior = g_PlayerInfo[playerid][pInterior], world = g_PlayerInfo[playerid][pVirtualWorld];
	if(hangar) Vehicle_Deliver(playerid, DEALERS[dealer][dlX], DEALERS[dealer][dlY], DEALERS[dealer][dlZ], DEALERS[dealer][dlAngle], 0, 0);
	else switch(g_AreaType[os])
	{
		case D_GUN_AREA_TYPE_25, D_GUN_AREA_TYPE_65:
			Vehicle_Deliver(playerid, g_HouseInfo[house][hCarPos][0], g_HouseInfo[house][hCarPos][1], g_HouseInfo[house][hCarPos][2], g_HouseInfo[house][hCarPos][3], interior, world);
		case D_GUN_AREA_TYPE_34:
			Vehicle_Deliver(playerid, g_HouseInfo[house][hGarageCarPos][0], g_HouseInfo[house][hGarageCarPos][1], g_HouseInfo[house][hGarageCarPos][2], g_HouseInfo[house][hGarageCarPos][3], interior, world);
		default:
		{
			if(g_PlayerInfo[playerid][pRCash] < DELIVERY_PRICE) return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас недостаточно денег");

			new Float:coords[4];
			GetPlayerPos(playerid, coords[0], coords[1], coords[2]);
			GetPlayerFacingAngle(playerid, coords[3]);
			Vehicle_Deliver(playerid, coords[0]+2, coords[1], coords[2]+0.2, coords[3], interior, world);
			GivePlayerMoney_J(playerid,-DELIVERY_PRICE);
		}
	}
	g_FloodEnterExit[playerid] = g_Unix+1;
	return 1;
}

DialogResponse:VehDeliverStreet(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	else if(g_PlayerInfo[playerid][pInterior] != 0) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы должны быть на улице");
	else if(g_PlayerInfo[playerid][pRCash] < CAR_DATA[GetPVarInt(playerid,"ModelID")][vPrice]/100)return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас недостаточно денег");
	else if(g_PlayerInfo[playerid][pHouse1] == -1)
	{
		SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет дома, приобретите дом для доставки транспорта");
		HidePlayerInventory(playerid);
		return 1;
	}
	
	new Float:roadPos[3], Float:roadAngle;
	if(Nav_GetRoadPoint(playerid, roadPos[0], roadPos[1], roadPos[2], roadAngle))
	{
		Vehicle_Deliver(playerid, roadPos[0], roadPos[1], roadPos[2]+0.3, roadAngle, g_PlayerInfo[playerid][pInterior], g_PlayerInfo[playerid][pVirtualWorld]);
		GivePlayerMoney_J(playerid,-CAR_DATA[GetPVarInt(playerid,"ModelID")][vPrice]/100);
		GPS_ON(playerid,1, roadPos[0], roadPos[1], roadPos[2],0.0,0.0,0.0,8);
	}
	else SendClientMessage(playerid, COLOR_WARNING,"[!] Вы слишком долеко от дороги, механик вас не найдет");
	g_FloodEnterExit[playerid] = g_Unix+1;
	return 1;
}

DialogResponse:VehBuy(playerid, response, listitem, inputtext[])
{
	new dealer = Dealer_Get(playerid);
	if(!response)
	{
		// back to the list of the vehicles
		g_IdList[playerid] = 0;
		if(dealer != -1) Dealer_ShowGoods(playerid, dealer);
		else if(g_PlayerAreaID[playerid] != -1) HidePlayerInventory(playerid);
		return 1;
	}

	if(g_PlayerInfo[playerid][pHouse1] == -1) SendClientMessage(playerid,COLOR_WARNING,"[!] У вас нет дома, приобретите дом для покупки транспорта");
	else
	{
		new modelid = GetPVarInt(playerid,"mmodelid"), colour = GetPVarInt(playerid,"ccolorid");
		DeletePVar(playerid,"mmodelid");
		DeletePVar(playerid,"ccolorid");
		if(dealer != -1 && modelid > 0) Dealer_Buy(playerid, dealer, modelid, colour);
	}
	HidePlayerInventory(playerid);
	return 1;
}

DialogResponse:VehMenu(playerid, response, listitem, inputtext[])
{
	if(response)
    {
		Dialog_Open(playerid,Dialog:VehSaleMenu,DIALOG_STYLE_LIST,"Продажа - Обмен","- Обменять транспорт\n- Продать транспорт игроку\n- Продать транспорт","Принять","Отмена");
	}
	return 1;
}

// To sell or to change the own vehicle the player has to stand by it
static stock bool:VehSale_IsReady(playerid)
{
	new const vehicleid = g_PlayerInfo[playerid][pPLAYER_CAR];
	if(vehicleid == 0) SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет личного транспорта");
	else if(!GetVehicleModel(vehicleid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не определён");
	else if(GetVehicleDistanceFromPoint(vehicleid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) > 5) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть рядом с вашим транспортом");
	else return true;
	return false;
}

static stock VehSale_AskTradeName(playerid)
{
	return Dialog_Open(playerid, Dialog:VehTradeName, DIALOG_STYLE_INPUT, "Обмен", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}

static stock VehSale_AskPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:VehSalePrice, DIALOG_STYLE_INPUT, "Продажа игроку", "Введите цену для продажи", "Выбрать", "Отмена");
}

static stock VehSale_AskName(playerid)
{
	return Dialog_Open(playerid, Dialog:VehSaleName, DIALOG_STYLE_INPUT, "Продажа игроку", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}

DialogResponse:VehSaleMenu(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0: VehSale_AskTradeName(playerid);
		case 1: VehSale_AskPrice(playerid);
		case 2:
		{
			if(!VehSale_IsReady(playerid)) return 1;
			new text[86];
			format(text, sizeof(text), "Вы уверены, что хотите продать личный транспорт?\nЦена продажи: %i$", CAR_DATA[g_VehicleInfo[g_PlayerInfo[playerid][pPLAYER_CAR]][Model]][vPrice] / 2);
			Dialog_Open(playerid, Dialog:VehSell, DIALOG_STYLE_MSGBOX, "Продажа транспорта", text, "Выбрать", "Отмена");
		}
	}
	return 1;
}

DialogResponse:VehTradeName(playerid, response, listitem, inputtext[])
{
	if(!response || !VehSale_IsReady(playerid)) return 1;

	new const targetid = Dialog_ReadPlayerName(playerid, inputtext);
	if(targetid == INVALID_PLAYER_ID) return VehSale_AskTradeName(playerid);
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[targetid][pPLAYER_CAR] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет личного транспорта");

	new const own = g_PlayerInfo[playerid][pPLAYER_CAR], other = g_PlayerInfo[targetid][pPLAYER_CAR];
	new text[160];
	format(text, sizeof(text), "Вам предложили обменять личный транспорт\n- Ваш транспорт: %s на транспорт %s", CAR_DATA[g_VehicleInfo[other][Model]][vName], CAR_DATA[g_VehicleInfo[own][Model]][vName]);
	if(!Dialog_OpenPartner(targetid, playerid, Dialog:VehTradeOffer, DIALOG_STYLE_MSGBOX, "Обмен", text, "Выбрать", "Отмена")) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");
	g_VehSellId[targetid] = g_VehicleInfo[own][vID];

	format(text, sizeof(text), "%s предложил(а) %s обменять транспорт", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
	return 1;
}

DialogResponse:VehSalePrice(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new price;
	if(sscanf(inputtext, "i", price)) return VehSale_AskPrice(playerid);

	new const highest = CAR_DATA[g_VehicleInfo[g_PlayerInfo[playerid][pPLAYER_CAR]][Model]][vPrice] * 3 / 2;
	if(!(1 <= price <= highest))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Цена транспорта не может быть менее %i$ и более %i$", 1, highest);
		return VehSale_AskPrice(playerid);
	}
	SetPVarInt(playerid, "VehSellPrice", price);
	return VehSale_AskName(playerid);
}

DialogResponse:VehSaleName(playerid, response, listitem, inputtext[])
{
	if(!response || !VehSale_IsReady(playerid)) return 1;

	new const targetid = Dialog_ReadPlayerName(playerid, inputtext), price = GetPVarInt(playerid, "VehSellPrice");
	if(targetid == INVALID_PLAYER_ID) return VehSale_AskName(playerid);
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[targetid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет столько денег с собой");
	if(g_PlayerInfo[targetid][pHouse1] == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет дома");
	if(g_PlayerInfo[targetid][pPLAYER_CAR] != 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока уже есть транспорт");

	new const vehicleid = g_PlayerInfo[playerid][pPLAYER_CAR];
	new text[110];
	format(text, sizeof(text), "Вам предложили купить личный транспорт\nХотите приобрести %s за %i$?", CAR_DATA[g_VehicleInfo[vehicleid][Model]][vName], price);
	if(!Dialog_OpenPartner(targetid, playerid, Dialog:VehSaleOffer, DIALOG_STYLE_MSGBOX, "Продажа транспорта", text, "Выбрать", "Отмена")) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");
	g_VehSellId[targetid] = g_VehicleInfo[vehicleid][vID];
	g_VehSellPrice[targetid] = price;

	format(text, sizeof(text), "%s предложил(а) %s купить транспорт", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
	return 1;
}

static stock Offer_ReportRefusal(playerid)
{
	new const partner = Dialog_GetPartner(playerid);
	if(partner != INVALID_PLAYER_ID) SendClientMessage(partner, COLOR_NEON_STAGE_1, "%s отказался от предложения", g_PlayerInfo[playerid][pName]);
	return 1;
}

// The partner may have changed the vehicle for another one while the dialog was open
static stock bool:Offer_IsSameVehicle(playerid, partner)
{
	if(g_VehicleInfo[g_PlayerInfo[partner][pPLAYER_CAR]][vID] == g_VehSellId[playerid]) return true;
	SendClientMessage(playerid, COLOR_WARNING, "[!] Предложенный транспорт уже не принадлежит ему");
	return false;
}

DialogResponse:VehTradeOffer(playerid, response, listitem, inputtext[])
{
	if(!response) return Offer_ReportRefusal(playerid);

	new const partner = Dialog_GetPartner(playerid);
	if(partner == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");

	new const own = g_PlayerInfo[playerid][pPLAYER_CAR], other = g_PlayerInfo[partner][pPLAYER_CAR];
	if(own == 0 || other == 0)
	{
		SendClientMessage(partner, COLOR_WARNING, "[!] Для обмена нужно два транспорта");
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Для обмена нужно два транспорта");
	}
	if(!Offer_IsSameVehicle(playerid, partner)) return 1;

	give_car(partner, own);
	give_car(playerid, other);
	HidePlayerInventory(partner);
	HidePlayerInventory(playerid);
	SendClientMessage(partner, COLOR_NEON_STAGE_1, "Вы обменялись транспортом");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы обменялись транспортом");
}

DialogResponse:VehSaleOffer(playerid, response, listitem, inputtext[])
{
	if(!response) return Offer_ReportRefusal(playerid);

	new const seller = Dialog_GetPartner(playerid), price = g_VehSellPrice[playerid];
	if(seller == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");
	if(g_PlayerInfo[playerid][pHouse1] == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");
	if(g_PlayerInfo[playerid][pPLAYER_CAR] != 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть транспорт");
	if(g_PlayerInfo[seller][pPLAYER_CAR] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для продажи нужен транспорт");
	if(!Offer_IsSameVehicle(playerid, seller)) return 1;

	give_car(playerid, g_PlayerInfo[seller][pPLAYER_CAR]);
	g_PlayerInfo[seller][pPLAYER_CAR] = 0;
	HidePlayerInventory(seller);
	HidePlayerInventory(playerid);
	GivePlayerMoney_J(playerid, -price);
	GivePlayerMoney_J(seller, price);

	SendClientMessage(seller, COLOR_NEON_STAGE_1, "- транспорт продан за %i$", price);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Поздравляем с приобретением транспорта");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Доступна новая команда: /park /lock");
}

DialogResponse:VehSell(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	DestroyVehMySQL(g_PlayerInfo[playerid][pPLAYER_CAR],playerid);
	HidePlayerInventory(playerid);
	return 1;
}

DialogResponse:RentMenu(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	if(listitem == 0)
	{
		if(g_PlayerRentCar[playerid] == -1)
		{
			new modelText[40],price;
			if(g_PlayerRentCar[playerid] == -1) modelText = "None" ;
			
			new message[72];
			format(message,sizeof(message),"%s | Цена аренды: %i$",modelText,price);
			Dialog_Open(playerid, Dialog:RentMenu, DIALOG_STYLE_LIST, "Меню аренды", message, "Выбрать", "Отмена");
			return SendClientMessage(playerid, COLOR_WARNING,"[Аренда] У вас нет контракта с арендодателем");
		}
		else
		{
			new titleText[30];
			format(titleText,sizeof(titleText), "%s",CAR_DATA[g_VehicleInfo[g_PlayerRentCar[playerid]][Model]][vName]);
			return Dialog_Open(playerid,Dialog:RentCancel,DIALOG_STYLE_LIST,titleText,"Отменить аренду","Выбрать","Отмена");
		}
	}
	return 1;
}

DialogResponse:RentCancel(playerid, response, listitem, inputtext[])
{
	if(g_PlayerRentCar[playerid] == -1) return SendClientMessage(playerid, COLOR_WARNING,"[Аренда] У вас нет контракта с арендодателем");
	if(response)
	{
		if(listitem == 0)
		{
			if(g_PlayerRentCar[playerid] == GetPlayerVehicleID(playerid)) RemovePlayerFromVehicle_R(playerid);
			SendClientMessage(playerid, COLOR_WARNING,"[Аренда] Контракт с арендодателем расторгнут");
			SetVehicleToRespawn_R(g_PlayerRentCar[playerid]);
			g_PlayerRentCar[playerid] = -1;
		}
	}
	else Rent_OpenMenu(playerid);
	return 1;
}

// The vehicle before the player to work on, INVALID_VEHICLE_ID - none
static stock Service_FindVehicle(playerid, bool:mechanicOnly)
{
	if(g_FloodDropPick[playerid] == g_Unix) return INVALID_VEHICLE_ID;
	if(mechanicOnly && g_PlayerInfo[playerid][pJob] != 3)
	{
		SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Этот предмет может использовать только Авто механик");
		return INVALID_VEHICLE_ID;
	}
	if(IsPlayerInAnyVehicle(playerid)) return INVALID_VEHICLE_ID;

	new const vehicleid = target_car(playerid);
	if(vehicleid != INVALID_VEHICLE_ID) g_FloodDropPick[playerid] = g_Unix;
	return vehicleid;
}

DialogResponse:VehRefuel(playerid, response, listitem, inputtext[])
{
	new const vehicleid = response ? Service_FindVehicle(playerid, false) : INVALID_VEHICLE_ID;
	if(vehicleid != INVALID_VEHICLE_ID) car_refill_func(playerid, vehicleid);
	return 1;
}

DialogResponse:VehRepair(playerid, response, listitem, inputtext[])
{
	new const vehicleid = response ? Service_FindVehicle(playerid, true) : INVALID_VEHICLE_ID;
	if(vehicleid != INVALID_VEHICLE_ID) car_repair_func(playerid, vehicleid);
	return 1;
}

// The buttons choose the layer
DialogResponse:VehPaint(playerid, response, listitem, inputtext[])
{
	new const vehicleid = Service_FindVehicle(playerid, true);
	if(vehicleid != INVALID_VEHICLE_ID) car_respray_func(playerid, vehicleid, 180, response ? 0 : 1);
	return 1;
}

static stock bool:Rent_Take(playerid, vehicleid)
{
	new const price = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vPrice] / 1000;
	if(GetPlayerVehicleID(playerid) != vehicleid) SendClientMessage(playerid, COLOR_WARNING, "[Аренда] Вы уже вышли из транспорта");
	else if(g_PlayerRentCar[playerid] != -1) SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У вас уже есть арендованный транспорт. (используй команду /rm чтобы отменить аренду)");
	else if(Vehicle_IsRented(vehicleid)) SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет ключей от этого транспорта"); // somebody took it while the window was open
	else if(g_PlayerInfo[playerid][pRCash] < price) SendClientMessage(playerid, COLOR_WARNING, "[Аренда] У тебя не достаточно наличных для аренды");
	else
	{
		GivePlayerMoney_J(playerid, -price);
		g_PlayerRentCar[playerid] = vehicleid;
		SendClientMessage(playerid, COLOR_WARNING, "[Аренда] Вы успешно арендовали транспорт. (используй команду /rm чтобы отменить аренду)");
		return true;
	}
	return false;
}

DialogResponse:RentOffer(playerid, response, listitem, inputtext[])
{
	if(!response || !Rent_Take(playerid, g_Rentid[playerid])) RemovePlayerFromVehicle_R(playerid);
	g_Rentid[playerid] = 0;
	return 1;
}
