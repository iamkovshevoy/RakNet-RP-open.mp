#if defined _business_business_included
	#endinput
#endif
#define _business_business_included

// Doors, the label over the entrance and the statistics window.

// A player may have one business or one gas station
stock Business_IsOwner(playerid)
{
	return g_PlayerInfo[playerid][pBiz] != -1 || g_PlayerInfo[playerid][pBiz2] != -1;
}

stock bool:Business_IsFarm(b)
{
	return 5 <= g_BusinessInfo[b][bClass] <= 10;
}

stock Business_GoInside(playerid, b)
{
	SetPlayerVirtualWorld_R(playerid, g_BusinessInfo[b][bVirtual]);
	SetPlayerPos_R(playerid, g_BusinessInfo[b][bExitX], g_BusinessInfo[b][bExitY], g_BusinessInfo[b][bExitZ]);
	SetPlayerInterior_R(playerid, g_BusinessInfo[b][bInterior]);
}

stock enter_business(playerid,id)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	if(g_BusinessInfo[id][bOwned] == -1)
	{
		if(Business_IsOwner(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть бизнес, сначала продайте его");
		return Dialog_Open(playerid, Dialog:BizForSale, DIALOG_STYLE_MSGBOX, "Бизнес продаётся", "Желаете купить данный бизнес?", "Да", "Нет");
	}
	if(g_BusinessInfo[id][bClass] == 4) // only a club can be locked and takes money for the entrance
	{
		if(g_BusinessInfo[id][bLocked] == 1) return ShowMessageTD(playerid, "~w~Biznes ~r~Locked", 0, 0, 0);
		if(g_BusinessInfo[id][bEntranceCost] != 0)
		{
			new text[50];
			format(text, sizeof(text), "Желаете войти за %i$?", g_BusinessInfo[id][bEntranceCost]);
			return Dialog_Open(playerid, Dialog:BizEnter, DIALOG_STYLE_MSGBOX, "Вход", text, "Да", "Нет");
		}
	}
	Business_GoInside(playerid, id);
	return 1;
}

stock exit_business(playerid,id)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;
	
	Business_ToEntrance(playerid, id);
	return 1;
}

// The label of a business with an owner. Classes 5-10 are farms.
stock Business_FormatText(bizid, text[], size)
{
	if(Business_IsFarm(bizid))
	{
		format(text, size, "%s\nСемена на складе: %i/%i\nТовара на экспорт %i/%i\nЗакупка семян: %i$\nПродажа урожая на ферму: %i$",
		g_BusinessInfo[bizid][bMessage], g_BusinessInfo[bizid][bProducts], g_BusinessInfo[bizid][bMaxProducts], g_BusinessInfo[bizid][bFarmStock], g_BusinessInfo[bizid][bMaxProducts2], g_BusinessInfo[bizid][bEnterProdPrice], g_BusinessInfo[bizid][bEntranceCost]);
	}
	else format(text, size, "%s\nПродукты: %i/%i\nЗакупка продуктов: %i$", g_BusinessInfo[bizid][bMessage], g_BusinessInfo[bizid][bProducts], g_BusinessInfo[bizid][bMaxProducts], g_BusinessInfo[bizid][bEnterProdPrice]);
}

stock Business_ToEntrance(playerid, b)
{
	SetPlayerVirtualWorld_R(playerid, 0);
	SetPlayerPos_R(playerid, g_BusinessInfo[b][bEntranceX], g_BusinessInfo[b][bEntranceY], g_BusinessInfo[b][bEntranceZ]);
	SetPlayerInterior_R(playerid, 0);
}

// Goes back to the state: no owner, the money and the improvements of the warehouse are gone
stock Business_Release(b)
{
	g_BusinessInfo[b][bOwned] = -1;
	g_BusinessInfo[b][bLocked] = 0;
	g_BusinessInfo[b][bCash] = 0;
	g_BusinessInfo[b][bProducts] = 10;
	g_BusinessInfo[b][bMaxProducts] = 100;
	g_BusinessInfo[b][bFarmStock] = 100;
	g_BusinessInfo[b][bMaxProducts2] = 1000;

	new query[150];
	format(query, sizeof(query), "UPDATE bizzes SET Locked=0,Owned=-1,Cash=0,Products=10,MaxProducts=100,Weed=100,MaxProducts2=1000 WHERE ID=%i", g_BusinessInfo[b][bID]);
	mysql_tquery(g_SQL, query, "", "");
}

// One number of the business
stock Business_SaveValue(b, const column[], value)
{
	new query[80];
	format(query, sizeof(query), "UPDATE bizzes SET %s=%i WHERE ID=%i", column, value, g_BusinessInfo[b][bID]);
	mysql_tquery(g_SQL, query, "", "");
}

stock UpdateBusinessText(bizid)
{
	new text[160];
	Business_FormatText(bizid, text, sizeof(text));
	UpdateDynamic3DTextLabelText(g_BusinessInfo[bizid][b3Dtext], COLOR_WHITE, text);
	return 1;
}

// The money and the products of the business after a sale or a delivery
stock Business_SaveStock(business)
{
	new query[90];
	format(query, sizeof(query), "UPDATE bizzes SET Cash=%i,Products=%i WHERE ID=%i",
		g_BusinessInfo[business][bCash], g_BusinessInfo[business][bProducts], g_BusinessInfo[business][bID]);
	mysql_tquery(g_SQL, query, "", "");
	UpdateBusinessText(business);
}

static const BUSINESS_NAMES[5][11] = {"Бургершот", "Пиццерия", "Закусочная", "Магазин", "Клуб - Бар"};

stock Business_FormatMafia(mafia, text[], size)
{
	switch(mafia)
	{
		case 0: format(text, size, "Крыша: Свободная");
		case 17: format(text, size, "Крыша: Русская мафия");
		case 18: format(text, size, "Крыша: Итальянская мафия");
		case 19: format(text, size, "Крыша: Якудза");
		case 20: format(text, size, "Крыша: Триада");
		default: text[0] = EOS;
	}
}

static stock Business_FormatLock(locked, text[], size)
{
	switch(locked)
	{
		case 0: format(text, size, "Открыт");
		case 1: format(text, size, "Закрыт");
		default: text[0] = EOS;
	}
}

stock Business_FormatClass(class, text[], size)
{
	if(class >= 0 && class < sizeof(BUSINESS_NAMES)) format(text, size, "%s", BUSINESS_NAMES[class]);
	else if(class >= 5 && class <= 10) format(text, size, "Сады - Ферма");
	else text[0] = EOS;
}

static stock ShowFarmStats(playerid, b, const locked[], const mafia[])
{
	new text[575];
	format(text,sizeof(text),"Сад - Ферма: %s\n\
	Статус бизнеса: %s\n\
	\n\
	Банк: %i$\n\
	Цена за 1 ящик/мешок урожая: %i$\n\
	Наценка на семена: %i$\n\
	Цена за ввоз семян на ферму: %i$\n\
	Общее количество семян на складе: %i/%i упаковок\n\
	Количество товара на экспорт: %i/%i упаковок \n\
	\n\
	%s\n\
	Налог: %i$ (Каждый день)",
	g_BusinessInfo[b][bMessage],
	locked,
	g_BusinessInfo[b][bCash],
	g_BusinessInfo[b][bEntranceCost],
	g_BusinessInfo[b][bPriceProd],
	g_BusinessInfo[b][bEnterProdPrice],
	g_BusinessInfo[b][bProducts], g_BusinessInfo[b][bMaxProducts],
	g_BusinessInfo[b][bFarmStock], g_BusinessInfo[b][bMaxProducts2],
	mafia,
	g_BusinessInfo[b][bTakings]);
	Dialog_Message(playerid,"Состояние бизнеса",text,"Отмена");
}

stock ShowBizStatsProd(playerid,b)
{
	new class = g_BusinessInfo[b][bClass], locked[7], mafia[26];
	if(class < 0 || class > 10) return 1;
	Business_FormatLock(g_BusinessInfo[b][bLocked], locked, sizeof(locked));
	Business_FormatMafia(g_BusinessInfo[b][bMafia], mafia, sizeof(mafia));
	if(class >= 5)
	{
		ShowFarmStats(playerid, b, locked, mafia);
		return 1;
	}

	new entrance[35], text[575];
	if(class == 4) format(entrance, sizeof(entrance), "Цена за вход: %i$", g_BusinessInfo[b][bEntranceCost]); // only a club takes money for this
	format(text,sizeof(text),"%s: %s\n\
	Статус бизнеса: %s\n\
	\n\
	%s\n\
	Наценка на товар: %i$\n\
	На счету бизнеса: %i$\n\
	Цена за ввоз продовольствия: %i$\n\
	Общее количество продовольствия на складе: %i/%i\n\
	\n\
	%s\n\
	Налог: %i$ (Каждый день)",
	BUSINESS_NAMES[class], g_BusinessInfo[b][bMessage],
	locked,
	entrance,
	g_BusinessInfo[b][bPriceProd],
	g_BusinessInfo[b][bCash],
	g_BusinessInfo[b][bEnterProdPrice],
	g_BusinessInfo[b][bProducts], g_BusinessInfo[b][bMaxProducts],
	mafia,
	g_BusinessInfo[b][bTakings]);
	Dialog_Message(playerid,"Состояние бизнеса",text,"Отмена");
	return 1;
}

// The lines "Колонка №1: Люкс"
static stock GasStation_FormatPumps(b, text[], size)
{
	new name[12];
	text[0] = EOS;
	for(new i, count = (g_GasStationInfo[b][b2Class] == 4) ? 4 : 6; i < count; i++)
	{
		name = (g_GasStationInfo[b][b2Pump][i] == 0) ? "Отсутствует" : "";
		for(new class; class < sizeof(PUMP_CLASSES); class++)
		{
			if(PUMP_CLASSES[class][pcModel] == g_GasStationInfo[b][b2Pump][i]) strcopy(name, PUMP_CLASSES[class][pcName]);
		}
		format(text, size, "%sКолонка №%i: %s\n", text, i + 1, name);
	}
}

stock GasStation_FormatInfo(b, text[], size)
{
	new pumps[150], mafia[26];
	GasStation_FormatPumps(b, pumps, sizeof(pumps));
	Business_FormatMafia(g_GasStationInfo[b][b2Mafia], mafia, sizeof(mafia));
	format(text, size, "На счету бизнеса: %i$\n\
	Цена за продажу бензина: %i\n\
	Цена за покупку бензина: %i\n\
	Общее количество бензина на заправке: %i/%i\n\
	\n\
	%s\n\
	%s\n\
	Налог: %i$ (Каждый день)",
	g_GasStationInfo[b][b2Cash],
	g_GasStationInfo[b][b2FuelPrice],
	g_GasStationInfo[b][b2PurchasePrice],
	g_GasStationInfo[b][b2FuelAmount], g_GasStationInfo[b][b2MaxFuel],
	pumps,
	mafia,
	g_GasStationInfo[b][b2Takings]);
}

stock ShowBizStats(playerid,b)
{
	new locked[7], info[400], text[450];
	Business_FormatLock(g_GasStationInfo[b][b2Lock], locked, sizeof(locked));
	GasStation_FormatInfo(b, info, sizeof(info));
	format(text, sizeof(text), "Автозаправка: %s\nСтатус бизнеса: %s\n\n%s", g_GasStationInfo[b][b2Message], locked, info);
	Dialog_Message(playerid,"Состояние бизнеса",text,"Отмена");
	return 1;
}
