#if defined _house_house_commands_included
	#endinput
#endif
#define _house_house_commands_included

// Commands: owner first, administrator after them.

// The house in whose menu area the player stands, -1 - none
stock HouseFindMenu(playerid)
{
	new const os = g_player_area_id[playerid];

	if(os == -1)
		return -1;


	if(g_area_type[os] != AREA_TYPE_HOUSE && g_area_type[os] != AREA_TYPE_HOUSE_EXIT)
		return -1;


	return g_area_id[os];
}


CMD:hm(playerid)
{
	new const house = HouseFindMenu(playerid);

	if(house == -1)
		return 1;


	if(!IsPlayerInRangeOfPoint(playerid, 50, g_house_info[house][hi_exitx], g_house_info[house][hi_exity], g_house_info[house][hi_exitz]))
		return 1;


	new const bool:garage = (g_house_info[house][hi_garage] == 1);

	if(house != g_player_info[playerid][pi_house])
	{
		if(garage)
			Dialog_Open(playerid, Dialog:HouseGuestGarage, DIALOG_STYLE_LIST, "Дом", "- Гараж\n- Принять ванну", "Выбрать", "Отмена");
		else
			Dialog_Open(playerid, Dialog:HouseGuest, DIALOG_STYLE_LIST, "Дом", "- Принять ванну", "Выбрать", "Отмена");

		return 1;
	}


	new
		title[56],
		list[110];

	format(title, sizeof title, "Налог %i$ в день", g_house_info[house][hi_takings]);
	format(
		list,
		sizeof list,
		"- Дверь | %s\n%s- Принять ванну\n- Продать дом",
		g_house_info[house][hi_lock] ? "Закрыто" : "Открыто",
		garage ? "- Гараж\n" : ""
	);

	if(garage)
		Dialog_Open(playerid, Dialog:HouseOwnerGarage, DIALOG_STYLE_LIST, title, list, "Выбрать", "Отмена");
	else
		Dialog_Open(playerid, Dialog:HouseOwner, DIALOG_STYLE_LIST, title, list, "Выбрать", "Отмена");


	return 1;
}


CMD:hlock(playerid)
{
	new const
		os = g_player_area_id[playerid],
		house = g_player_info[playerid][pi_house];

	if(os == -1)
		return 1;


	if(g_area_id[os] != house)
		return 1;


	switch(g_area_type[os])
	{
		case AREA_TYPE_HOUSE_ENTRANCE, AREA_TYPE_GARAGE_ENTRANCE, AREA_TYPE_GARAGE_EXIT, AREA_TYPE_HOUSE_EXIT:
			HouseSetLock(playerid, house, g_house_info[house][hi_lock] != 1);
	}


	return 1;
}


CMD:sellhouse(playerid, params[])
{
	new const h = g_player_info[playerid][pi_house];

	if(h == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");


	if(!IsPlayerInRangeOfPoint(playerid, 5, g_house_info[h][hi_entrancex], g_house_info[h][hi_entrancey], g_house_info[h][hi_entrancez]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Встаньте возле иконки дома и введите /sellhouse");


	new
		targetid,
		price;

	if(sscanf(params, "ui", targetid, price))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /sellhouse [id] [цена]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_house] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У него уже есть дом");


	new const
		lowest = g_house_info[h][hi_value] / 2,
		highest = g_house_info[h][hi_value] * 3 / 2;

	if(!(lowest <= price <= highest))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена дома не может быть менее %i$ и более %i$", lowest, highest);


	if(g_player_info[targetid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У него нет столько денег с собой");


	new
		text[LEN_HOUSE_TEXT],
		line[LEN_HOUSE_PRICE_LINE];

	format(line, sizeof line, "Цена: %i$ | Гос: %i$", price, g_house_info[h][hi_value]);
	HouseDescribe(h, line, text, sizeof text);

	if(!DialogOpenPartner(targetid, playerid, Dialog:HouseBuy, DIALOG_STYLE_MSGBOX, "Покупка дома", text, "Купить", "Отмена"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	g_house_sell_id[targetid] = h;
	g_house_sell_price[targetid] = price;

	if(HouseHasItems(h))
		SendClientMessage(playerid, COLOR_WARNING, "[!] На складе дома есть вещи: после продажи они достанутся покупателю");


	format(text, sizeof text, "%s предложил(а) %s купить дом", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);


	return 1;
}


CMD:house(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;

	else if(sscanf(params, "i", params[0]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /house [housenumber]");

	else if(params[0] <= 0 || params[0] >= MAX_HOUSE)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В базе нет такого дома");

	else
	{
		SetPlayerInteriorEx(playerid, 0);
		SetPlayerVirtualWorldEx(playerid, 0);
		SetPlayerPosEx(playerid, g_house_info[params[0]][hi_entrancex], g_house_info[params[0]][hi_entrancey], g_house_info[params[0]][hi_entrancez]);
	}


	return 1;
}
