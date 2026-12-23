#if defined _house_house_commands_included
	#endinput
#endif
#define _house_house_commands_included

// Commands: owner first, administrator after them.

// The house in whose menu area the player stands, -1 - none
stock House_FindMenu(playerid)
{
	new const os = g_PlayerAreaID[playerid];
	if(os == -1 || (g_AreaType[os] != D_GUN_AREA_TYPE_32 && g_AreaType[os] != D_GUN_AREA_TYPE_27)) return -1;
	return g_AreaId[os];
}

CMD:hm(playerid)
{
	new const house = House_FindMenu(playerid);
	if(house == -1 || !IsPlayerInRangeOfPoint(playerid, 50, g_HouseInfo[house][hExitx], g_HouseInfo[house][hExity], g_HouseInfo[house][hExitz])) return 1;

	new const bool:garage = (g_HouseInfo[house][hGarage] == 1);
	if(house != g_PlayerInfo[playerid][pHouse1])
	{
		if(garage) Dialog_Open(playerid, Dialog:HouseGuestGarage, DIALOG_STYLE_LIST, "Дом", "- Гараж\n- Принять ванну", "Выбрать", "Отмена");
		else Dialog_Open(playerid, Dialog:HouseGuest, DIALOG_STYLE_LIST, "Дом", "- Принять ванну", "Выбрать", "Отмена");
		return 1;
	}

	new title[56], list[110];
	format(title, sizeof(title), "Налог %i$ в день", g_HouseInfo[house][hTakings]);
	format(list, sizeof(list), "- Дверь | %s\n%s- Принять ванну\n- Продать квартиру", g_HouseInfo[house][hLock] ? "Закрыто" : "Открыто", garage ? "- Гараж\n" : "");
	if(garage) Dialog_Open(playerid, Dialog:HouseOwnerGarage, DIALOG_STYLE_LIST, title, list, "Выбрать", "Отмена");
	else Dialog_Open(playerid, Dialog:HouseOwner, DIALOG_STYLE_LIST, title, list, "Выбрать", "Отмена");
	return 1;
}

CMD:hlock(playerid)
{
	new const os = g_PlayerAreaID[playerid], house = g_PlayerInfo[playerid][pHouse1];
	if(os == -1 || g_AreaId[os] != house) return 1;
	switch(g_AreaType[os])
	{
		case D_GUN_AREA_TYPE_7, D_GUN_AREA_TYPE_25, D_GUN_AREA_TYPE_26, D_GUN_AREA_TYPE_27: House_SetLock(playerid, house, g_HouseInfo[house][hLock] != 1);
	}
	return 1;
}

CMD:sellhouse(playerid,params[])
{
	new const h = g_PlayerInfo[playerid][pHouse1];
	if(h == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");
	if(!IsPlayerInRangeOfPoint(playerid, 5, g_HouseInfo[h][hEntrancex], g_HouseInfo[h][hEntrancey], g_HouseInfo[h][hEntrancez])) return SendClientMessage(playerid, COLOR_WARNING, "[!] Встаньте возле иконки дома и введите /sellhouse");

	new targetid, price;
	if(sscanf(params, "ui", targetid, price)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /sellhouse [id] [Цена]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[targetid][pHouse1] != -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У него уже есть дом");

	new const lowest = g_HouseInfo[h][hValue] / 2, highest = g_HouseInfo[h][hValue] * 3 / 2;
	if(!(lowest <= price <= highest)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена дома не может быть менее %i$ и более %i$", lowest, highest);
	if(g_PlayerInfo[targetid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У него нет столько денег с собой");

	new text[200], line[48];
	format(line, sizeof(line), "Цена: %i$ | Гос: %i$", price, g_HouseInfo[h][hValue]);
	House_Describe(h, line, text, sizeof(text));
	if(!Dialog_OpenPartner(targetid, playerid, Dialog:HouseBuy, DIALOG_STYLE_MSGBOX, "Покупка дома", text, "Купить", "Отмена")) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");
	g_HouseSellId[targetid] = h;
	g_HouseSellPrice[targetid] = price;

	format(text, sizeof(text), "%s предложил(а) %s купить дом", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
	return 1;
}

CMD:house(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	else if(sscanf(params,"i",params[0])) return SendClientMessage(playerid, COLOR_WARNING,"[!] Использование: /house [housenumber]");
	else if(params[0] <= 0 || params[0] >= MAX_HOUSE) return SendClientMessage(playerid, COLOR_WARNING,"[!] В базе нет такого дома");
	else SetPlayerPos_R(playerid,g_HouseInfo[params[0]][hEntrancex],g_HouseInfo[params[0]][hEntrancey],g_HouseInfo[params[0]][hEntrancez]);
	return 1;
}
