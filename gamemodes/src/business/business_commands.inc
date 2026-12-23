#if defined _business_business_commands_included
	#endinput
#endif
#define _business_business_commands_included

// Commands: owner first, administrator after them.

CMD:bm(playerid)
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не владеете бизнесом");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[b][bExitX], g_BusinessInfo[b][bExitY], g_BusinessInfo[b][bExitZ]) || g_PlayerInfo[playerid][pVirtualWorld] != g_BusinessInfo[b][bVirtual])
	{
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с бизнесом");
	}
	return Dialog_Open(playerid, Dialog:BizMenu, DIALOG_STYLE_LIST, "Меню Бизнеса", "Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес", "Выбрать", "Отмена");
}

CMD:am(playerid)
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не владеете бизнесом");
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_GasStationInfo[station][b2Fill_X], g_GasStationInfo[station][b2Fill_Y], g_GasStationInfo[station][b2Fill_Z]))
	{
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с бизнесом");
	}
	return Dialog_Open(playerid, Dialog:FuelMenu, DIALOG_STYLE_LIST, "Меню Бизнеса", "Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес", "Выбрать", "Отмена");
}

static stock Business_FormatOffer(b, price, text[], size)
{
	new class[13], mafia[26], exported[60];
	Business_FormatClass(g_BusinessInfo[b][bClass], class, sizeof(class));
	Business_FormatMafia(g_BusinessInfo[b][bMafia], mafia, sizeof(mafia));
	if(Business_IsFarm(b))
	{
		format(exported, sizeof(exported), "Общее количество товара на экспорт: %i/%i\n", g_BusinessInfo[b][bFarmStock], g_BusinessInfo[b][bMaxProducts2]);
	}
	format(text, size, "Цена: %i$ | Гос: %i$\n\
	\n\
	Класс: %s\n\
	Общее количество продуктов на складе: %i/%i\n\
	%s\
	\n\
	Налог: %i$ (Каждый день)\n\
	%s",
	price, g_BusinessInfo[b][bBuyPrice],
	class,
	g_BusinessInfo[b][bProducts], g_BusinessInfo[b][bMaxProducts],
	exported,
	g_BusinessInfo[b][bTakings],
	mafia);
}

static stock GasStation_FormatOffer(b, price, text[], size)
{
	new info[400];
	GasStation_FormatInfo(b, info, sizeof(info));
	format(text, size, "Цена: %i$ | Гос: %i$\n\n%s", price, g_GasStationInfo[b][b2Price], info);
}

// Offers the business or the petrol station to a player nearby, the answer is in Dialog:BizBuy
CMD:sellbiz(playerid,params[])
{
	new b = g_PlayerInfo[playerid][pBiz], station = g_PlayerInfo[playerid][pBiz2];
	new Float:x, Float:y, Float:z, statePrice;
	if(b != -1)
	{
		x = g_BusinessInfo[b][bEntranceX], y = g_BusinessInfo[b][bEntranceY], z = g_BusinessInfo[b][bEntranceZ];
		statePrice = g_BusinessInfo[b][bBuyPrice];
	}
	else if(station != -1)
	{
		x = g_GasStationInfo[station][b2Fill_X], y = g_GasStationInfo[station][b2Fill_Y], z = g_GasStationInfo[station][b2Fill_Z];
		statePrice = g_GasStationInfo[station][b2Price];
	}
	else return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас нет бизнеса");

	new buyerid, price;
	if(!IsPlayerInRangeOfPoint(playerid, 10, x, y, z)) return SendClientMessage(playerid, COLOR_WARNING,"[!] Встаньте возле иконки бизнеса и введите /sellbiz");
	if(sscanf(params, "ui", buyerid, price)) return SendClientMessage(playerid, COLOR_WARNING,"[!] Использование: /sellbiz [id] [Цена]");
	if(buyerid == INVALID_PLAYER_ID) return 1;
	if(!ProxDetectorS(8.0, playerid, buyerid)) return SendClientMessage(playerid, COLOR_WARNING,"[!] Игрок не рядом с вами");
	if(Faction_IsState(g_PlayerInfo[buyerid][pMember])) return SendClientMessage(playerid, COLOR_WARNING,"[!] Игрок состоит в гос службе");
	if(g_PlayerInfo[buyerid][pBiz2] != -1 || g_PlayerInfo[buyerid][pBiz] != -1) return SendClientMessage(playerid, COLOR_WARNING,"[!] У игрока уже есть бизнес");
	if(price < statePrice/2 || price > statePrice*3/2)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Цена бизнеса не может быть менее %i$ и более %i$", statePrice/2, statePrice*3/2);
		return 1;
	}
	if(g_PlayerInfo[buyerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING,"[!] У него нет столько денег с собой");

	new text[450], class[13] = "АЗС";
	if(b != -1)
	{
		Business_FormatOffer(b, price, text, sizeof(text));
		Business_FormatClass(g_BusinessInfo[b][bClass], class, sizeof(class));
	}
	else GasStation_FormatOffer(station, price, text, sizeof(text));

	if(!Dialog_OpenPartner(buyerid,playerid,Dialog:BizBuy,DIALOG_STYLE_MSGBOX,"Покупка бизнеса",text,"Купить","Отмена")) return SendClientMessage(playerid, COLOR_WARNING,"[!] Игрок занят, повторите позже");
	g_SellPrice[buyerid] = price;
	g_NumberBiz[buyerid] = (b != -1) ? OFFER_BUSINESS : OFFER_STATION;
	format(text, sizeof(text), "%s предложил(а) %s купить %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[buyerid][pName], class);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
	return 1;
}

CMD:buybizf(playerid)
{
	if(g_PlayerInfo[playerid][pMember] > 0) return SendClientMessage(playerid, COLOR_WARNING,"[!] Покупать бизнес могут только гражданские");
	else if(Business_IsOwner(playerid))return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас уже есть бизнес, сначала продайте его");
	else if(g_PlayerAreaID[playerid] != -1)
	{
		if(g_AreaType[g_PlayerAreaID[playerid]] == D_GUN_AREA_TYPE_6)
		{
			if(g_GasStationInfo[g_AreaId[g_PlayerAreaID[playerid]]][b2Owned] > -1) return SendClientMessage(playerid,COLOR_WARNING,"[!] Бизнес не продается");
			else if(g_PlayerInfo[playerid][pRCash] < g_GasStationInfo[g_AreaId[g_PlayerAreaID[playerid]]][b2Price]) return SendClientMessage(playerid,COLOR_WARNING,"[!] Недостаточно денег для покупки");
			Dialog_Open(playerid,Dialog:BizForSale,DIALOG_STYLE_MSGBOX,"Бизнес продаётся", "Желаете купить данный бизнес?", "Да", "Нет");
		}
	}
 	return 1;
}

CMD:biz(playerid, params[])
{
	new b;
	if(!Admin_HasLevel(playerid, 3)) return 1;
	if(sscanf(params, "i", b)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /biz [biznumber]");
	if(!(0 < b < MAX_BUSINESSES)) return SendClientMessage(playerid, COLOR_WARNING, "[!] В базе нет такого бизнеса");
	Business_ToEntrance(playerid, b);
	return 1;
}

CMD:bizf(playerid, params[])
{
	new station;
	if(!Admin_HasLevel(playerid, 2)) return 1;
	if(sscanf(params, "i", station)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /bizf [biznumber]");
	if(!(0 < station < MAX_GAS_STATIONS)) return SendClientMessage(playerid, COLOR_WARNING, "[!] В базе нет такого бизнеса");

	SetPlayerVirtualWorld_R(playerid, 0);
	SetPlayerPos_R(playerid, g_GasStationInfo[station][b2Fill_X], g_GasStationInfo[station][b2Fill_Y], g_GasStationInfo[station][b2Fill_Z]);
	SetPlayerInterior_R(playerid, 0);
	return 1;
}
