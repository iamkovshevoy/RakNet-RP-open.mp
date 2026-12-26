#if defined _business_business_commands_included
	#endinput
#endif
#define _business_business_commands_included

// Commands: owner first, administrator after them.

CMD:bm(playerid)
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не владеете бизнесом");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_business_info[b][bi_exit_x], g_business_info[b][bi_exit_y], g_business_info[b][bi_exit_z]) || g_player_info[playerid][pi_virtual_world] != g_business_info[b][bi_virtual])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с бизнесом");


	return Dialog_Open(
		playerid,
		Dialog:BizMenu,
		DIALOG_STYLE_LIST,
		"Меню бизнеса",
		"Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес",
		"Выбрать",
		"Отмена"
	);
}


CMD:am(playerid)
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не владеете бизнесом");


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_gas_station_info[station][gs_fill_x], g_gas_station_info[station][gs_fill_y], g_gas_station_info[station][gs_fill_z]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с бизнесом");


	return Dialog_Open(
		playerid,
		Dialog:FuelMenu,
		DIALOG_STYLE_LIST,
		"Меню бизнеса",
		"Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес",
		"Выбрать",
		"Отмена"
	);
}


static stock BusinessFormatOffer(b, price, text[], size)
{
	new
		class[LEN_CLASS_TEXT],
		mafia[LEN_MAFIA_TEXT],
		exported[60];

	BusinessFormatClass(g_business_info[b][bi_class], class, sizeof class);
	BusinessFormatMafia(g_business_info[b][bi_mafia], mafia, sizeof mafia);

	if(BusinessIsFarm(b))
	{
		format(
			exported,
			sizeof exported,
			"Общее количество товара на экспорт: %i/%i\n",
			g_business_info[b][bi_farm_stock],
			g_business_info[b][bi_max_products2]
		);
	}


	format(text, size, "Цена: %i$ | Гос: %i$\n\
	\n\
	Класс: %s\n\
	Общее количество продуктов на складе: %i/%i\n\
	%s\
	\n\
	Налог: %i$ (Каждый день)\n\
	%s",
	price, g_business_info[b][bi_buy_price],
	class,
	g_business_info[b][bi_products], g_business_info[b][bi_max_products],
	exported,
	g_business_info[b][bi_takings],
	mafia);
}


static stock GasStationFormatOffer(b, price, text[], size)
{
	new info[LEN_STATION_INFO];

	GasStationFormatInfo(b, info, sizeof info);
	format(text, size, "Цена: %i$ | Гос: %i$\n\n%s", price, g_gas_station_info[b][gs_price], info);
}


// Offers the business or the petrol station to a player nearby, the answer is in Dialog:BizBuy
CMD:sellbiz(playerid, params[])
{
	new
		b = g_player_info[playerid][pi_business],
		station = g_player_info[playerid][pi_gas_station];
	new
		Float:x,
		Float:y,
		Float:z,
		state_price;

	if(b != -1)
	{
		x = g_business_info[b][bi_entrance_x], y = g_business_info[b][bi_entrance_y], z = g_business_info[b][bi_entrance_z];
		state_price = g_business_info[b][bi_buy_price];
	}

	else if(station != -1)
	{
		x = g_gas_station_info[station][gs_fill_x], y = g_gas_station_info[station][gs_fill_y], z = g_gas_station_info[station][gs_fill_z];
		state_price = g_gas_station_info[station][gs_price];
	}

	else
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет бизнеса");


	new
		buyerid,
		price;

	if(!IsPlayerInRangeOfPoint(playerid, 10, x, y, z))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Встаньте возле иконки бизнеса и введите /sellbiz");


	if(sscanf(params, "ui", buyerid, price))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /sellbiz [id] [цена]");


	if(buyerid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!IsPlayerNearPlayer(8.0, playerid, buyerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(FactionIsState(g_player_info[buyerid][pi_member]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок состоит на госслужбе");


	if(g_player_info[buyerid][pi_gas_station] != -1 || g_player_info[buyerid][pi_business] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока уже есть бизнес");


	if(price < state_price / 2 || price > state_price * 3 / 2)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Цена бизнеса не может быть менее %i$ и более %i$", state_price / 2, state_price * 3 / 2);

		return 1;
	}


	if(g_player_info[buyerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У него нет столько денег с собой");


	new
		text[LEN_OFFER],
		class[LEN_CLASS_TEXT] = "АЗС";

	if(b != -1)
	{
		BusinessFormatOffer(b, price, text, sizeof text);
		BusinessFormatClass(g_business_info[b][bi_class], class, sizeof class);
	}
	else
		GasStationFormatOffer(station, price, text, sizeof text);


	if(!DialogOpenPartner(buyerid, playerid, Dialog:BizBuy, DIALOG_STYLE_MSGBOX, "Покупка бизнеса", text, "Купить", "Отмена"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	g_sell_price[buyerid] = price;
	g_number_biz[buyerid] = (b != -1) ? OFFER_BUSINESS : OFFER_STATION;
	format(text, sizeof text, "%s предложил(а) %s купить %s", g_player_info[playerid][pi_name], g_player_info[buyerid][pi_name], class);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);


	return 1;
}


CMD:buybizf(playerid)
{
	if(g_player_info[playerid][pi_member] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Покупать бизнес могут только гражданские");

	else if(BusinessIsOwner(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть бизнес, сначала продайте его");

	else if(g_player_area_id[playerid] != -1)
	{
		if(g_area_type[g_player_area_id[playerid]] == AREA_TYPE_GAS_STATION)
		{
			if(g_gas_station_info[g_area_id[g_player_area_id[playerid]]][gs_owned] > -1)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не продаётся");

			else if(g_player_info[playerid][pi_cash] < g_gas_station_info[g_area_id[g_player_area_id[playerid]]][gs_price])
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");


			Dialog_Open(playerid, Dialog:BizForSale, DIALOG_STYLE_MSGBOX, "Бизнес продаётся", "Желаете купить данный бизнес?", "Да", "Нет");
		}
	}

	return 1;
}


CMD:biz(playerid, params[])
{
	new b;

	if(!AdminHasLevel(playerid, 3))
		return 1;


	if(sscanf(params, "i", b))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /biz [biznumber]");


	if(!(0 < b < MAX_BUSINESSES))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В базе нет такого бизнеса");


	BusinessToEntrance(playerid, b);


	return 1;
}


CMD:bizf(playerid, params[])
{
	new station;

	if(!AdminHasLevel(playerid, 2))
		return 1;


	if(sscanf(params, "i", station))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /bizf [biznumber]");


	if(!(0 < station < MAX_GAS_STATIONS))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В базе нет такого бизнеса");


	SetPlayerVirtualWorldEx(playerid, 0);
	SetPlayerPosEx(playerid, g_gas_station_info[station][gs_fill_x], g_gas_station_info[station][gs_fill_y], g_gas_station_info[station][gs_fill_z]);
	SetPlayerInteriorEx(playerid, 0);


	return 1;
}
