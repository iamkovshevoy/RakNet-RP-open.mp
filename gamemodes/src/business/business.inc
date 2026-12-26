#if defined _business_business_included
	#endinput
#endif
#define _business_business_included

// Doors, the label over the entrance and the statistics window.

const LEN_PUMPS_TEXT = 150;

const LEN_BUSINESS_CLASS = 11;

// A player may have one business or one gas station
stock BusinessIsOwner(playerid)
{
	return g_player_info[playerid][pi_business] != -1 || g_player_info[playerid][pi_gas_station] != -1;
}


stock bool:BusinessIsFarm(b)
{
	return 5 <= g_business_info[b][bi_class] <= 10;
}


stock BusinessGoInside(playerid, b)
{
	SetPlayerVirtualWorldEx(playerid, g_business_info[b][bi_virtual]);
	SetPlayerPosEx(playerid, g_business_info[b][bi_exit_x], g_business_info[b][bi_exit_y], g_business_info[b][bi_exit_z]);
	SetPlayerInteriorEx(playerid, g_business_info[b][bi_interior]);
}


stock BusinessEnter(playerid, id)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	if(g_business_info[id][bi_owned] == -1)
	{
		if(BusinessIsOwner(playerid))
			return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть бизнес, сначала продайте его");

		return Dialog_Open(playerid, Dialog:BizForSale, DIALOG_STYLE_MSGBOX, "Бизнес продаётся", "Желаете купить данный бизнес?", "Да", "Нет");
	}


	if(g_business_info[id][bi_class] == 4) // only a club can be locked and takes money for the entrance
	{
		if(g_business_info[id][bi_locked] == 1)
			return ShowMessageTd(playerid, "~w~Biznes ~r~Locked", 0, 0, 0);


		if(g_business_info[id][bi_entrance_cost] != 0)
		{
			new text[50];

			g_player_temp[playerid][pt_enter_price] = g_business_info[id][bi_entrance_cost];
			format(text, sizeof text, "Желаете войти за %i$?", g_business_info[id][bi_entrance_cost]);

			return Dialog_Open(playerid, Dialog:BizEnter, DIALOG_STYLE_MSGBOX, "Вход", text, "Да", "Нет");
		}
	}


	BusinessGoInside(playerid, id);


	return 1;
}


stock BusinessExit(playerid, id)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	BusinessToEntrance(playerid, id);


	return 1;
}


// The label of a business with an owner. Classes 5-10 are farms.
stock BusinessFormatText(bizid, text[], size)
{
	if(BusinessIsFarm(bizid))
	{
		format(text, size, "%s\nСемена на складе: %i/%i\nТовара на экспорт %i/%i\nЗакупка семян: %i$\nПродажа урожая на ферму: %i$",
			g_business_info[bizid][bi_message], g_business_info[bizid][bi_products], g_business_info[bizid][bi_max_products], g_business_info[bizid][bi_farm_stock], g_business_info[bizid][bi_max_products2], g_business_info[bizid][bi_enter_prod_price], g_business_info[bizid][bi_entrance_cost]);
	}
	else
	{
		format(
			text,
			size,
			"%s\nПродукты: %i/%i\nЗакупка продуктов: %i$",
			g_business_info[bizid][bi_message],
			g_business_info[bizid][bi_products],
			g_business_info[bizid][bi_max_products],
			g_business_info[bizid][bi_enter_prod_price]
		);
	}
}


stock BusinessToEntrance(playerid, b)
{
	SetPlayerVirtualWorldEx(playerid, 0);
	SetPlayerPosEx(playerid, g_business_info[b][bi_entrance_x], g_business_info[b][bi_entrance_y], g_business_info[b][bi_entrance_z]);
	SetPlayerInteriorEx(playerid, 0);
}


// Goes back to the state: no owner, the money and the improvements of the warehouse are gone
stock BusinessRelease(b)
{
	g_business_info[b][bi_owned] = -1;
	g_business_info[b][bi_locked] = 0;
	g_business_info[b][bi_cash] = 0;
	g_business_info[b][bi_products] = 10;
	g_business_info[b][bi_max_products] = 100;
	g_business_info[b][bi_farm_stock] = 100;
	g_business_info[b][bi_max_products2] = 1000;

	new query[206];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES"` \
			SET `Locked` = '0', `Owned` = '-1', `Cash` = '0', `Products` = '10', `MaxProducts` = '100', \
			`Weed` = '100', `MaxProducts2` = '1000' \
			WHERE `ID` = '%i'",
		g_business_info[b][bi_id]
	);
	mysql_tquery(g_sql, query, "", "");
}


// One number of the business
stock BusinessSaveValue(b, const column[], value)
{
	new query[94];

	format(query, sizeof query, "UPDATE `"TBL_BIZZES"` SET `%s` = '%i' WHERE `ID` = '%i'", column, value, g_business_info[b][bi_id]);
	mysql_tquery(g_sql, query, "", "");
}


stock UpdateBusinessText(bizid)
{
	new text[LEN_LABEL];

	BusinessFormatText(bizid, text, sizeof text);
	UpdateDynamic3DTextLabelText(g_business_info[bizid][bi_label], COLOR_WHITE, text);

	return 1;
}


// The money and the products of the business after a sale or a delivery
stock BusinessSaveStock(business)
{
	new query[111];

	format(query, sizeof query, "UPDATE `"TBL_BIZZES"` SET `Cash` = '%i', `Products` = '%i' WHERE `ID` = '%i'",
		g_business_info[business][bi_cash], g_business_info[business][bi_products], g_business_info[business][bi_id]);
	mysql_tquery(g_sql, query, "", "");
	UpdateBusinessText(business);
}


static const BUSINESS_NAMES[][LEN_BUSINESS_CLASS] = {"Бургершот", "Пиццерия", "Закусочная", "Магазин", "Клуб - Бар"};

stock BusinessFormatMafia(mafia, text[], size)
{
	switch(mafia)
	{
		case 0:
			format(text, size, "Крыша: нет");

		case 17:
			format(text, size, "Крыша: Русская мафия");

		case 18:
			format(text, size, "Крыша: Итальянская мафия");

		case 19:
			format(text, size, "Крыша: Якудза");

		case 20:
			format(text, size, "Крыша: Триада");

		default:
			text[0] = EOS;
	}
}


static stock BusinessFormatLock(locked, text[], size)
{
	switch(locked)
	{
		case 0:
			format(text, size, "Открыт");

		case 1:
			format(text, size, "Закрыт");

		default:
			text[0] = EOS;
	}
}


stock BusinessFormatClass(class, text[], size)
{
	if(class >= 0 && class < sizeof BUSINESS_NAMES)
		format(text, size, "%s", BUSINESS_NAMES[class]);

	else if(class >= 5 && class <= 10)
		format(text, size, "Сады - Ферма");

	else
		text[0] = EOS;
}


static stock ShowFarmStats(playerid, b, const locked[], const mafia[])
{
	new text[575];

	format(text, sizeof text, "Сад - Ферма: %s\n\
	Статус бизнеса: %s\n\
	\n\
	Банк: %i$\n\
	Цена за 1 ящик/мешок урожая: %i$\n\
	Наценка на семена: %i$\n\
	Цена за ввоз семян на ферму: %i$\n\
	Общее количество семян на складе: %i/%i упаковок\n\
	Количество товара на экспорт: %i/%i упаковок\n\
	\n\
	%s\n\
	Налог: %i$ (Каждый день)",
	g_business_info[b][bi_message],
	locked,
	g_business_info[b][bi_cash],
	g_business_info[b][bi_entrance_cost],
	g_business_info[b][bi_price_prod],
	g_business_info[b][bi_enter_prod_price],
	g_business_info[b][bi_products], g_business_info[b][bi_max_products],
	g_business_info[b][bi_farm_stock], g_business_info[b][bi_max_products2],
	mafia,
	g_business_info[b][bi_takings]);
	Dialog_Message(playerid, "Состояние бизнеса", text, "Отмена");
}


stock ShowBizStatsProd(playerid, b)
{
	new
		class = g_business_info[b][bi_class],
		locked[LEN_LOCK_TEXT],
		mafia[LEN_MAFIA_TEXT];

	if(class < 0 || class > 10)
		return 1;


	BusinessFormatLock(g_business_info[b][bi_locked], locked, sizeof locked);
	BusinessFormatMafia(g_business_info[b][bi_mafia], mafia, sizeof mafia);

	if(class >= 5)
	{
		ShowFarmStats(playerid, b, locked, mafia);

		return 1;
	}


	new
		entrance[35],
		text[575];

	if(class == 4) // only a club takes money for this
		format(entrance, sizeof entrance, "Цена за вход: %i$", g_business_info[b][bi_entrance_cost]);


	format(text, sizeof text, "%s: %s\n\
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
	BUSINESS_NAMES[class], g_business_info[b][bi_message],
	locked,
	entrance,
	g_business_info[b][bi_price_prod],
	g_business_info[b][bi_cash],
	g_business_info[b][bi_enter_prod_price],
	g_business_info[b][bi_products], g_business_info[b][bi_max_products],
	mafia,
	g_business_info[b][bi_takings]);
	Dialog_Message(playerid, "Состояние бизнеса", text, "Отмена");


	return 1;
}


// The lines "Колонка №1: Люкс"
static stock GasStationFormatPumps(b, text[], size)
{
	new name[LEN_PUMP_NAME];

	text[0] = EOS;

	for(new i, count = (g_gas_station_info[b][gs_class] == 4) ? 4 : 6; i < count; i++)
	{
		name = (g_gas_station_info[b][gs_pump][i] == 0) ? "Отсутствует" : "";

		for(new class = 0; class < sizeof PUMP_CLASSES; class++)
		{
			if(PUMP_CLASSES[class][pc_model] == g_gas_station_info[b][gs_pump][i])
				strcopy(name, PUMP_CLASSES[class][pc_name]);
		}


		format(text, size, "%sКолонка №%i: %s\n", text, i + 1, name);
	}
}


stock GasStationFormatInfo(b, text[], size)
{
	new
		pumps[LEN_PUMPS_TEXT],
		mafia[LEN_MAFIA_TEXT];

	GasStationFormatPumps(b, pumps, sizeof pumps);
	BusinessFormatMafia(g_gas_station_info[b][gs_mafia], mafia, sizeof mafia);
	format(text, size, "На счету бизнеса: %i$\n\
	Цена продажи бензина: %i\n\
	Цена закупки бензина: %i\n\
	Общее количество бензина на заправке: %i/%i\n\
	\n\
	%s\n\
	%s\n\
	Налог: %i$ (Каждый день)",
	g_gas_station_info[b][gs_cash],
	g_gas_station_info[b][gs_fuel_price],
	g_gas_station_info[b][gs_purchase_price],
	g_gas_station_info[b][gs_fuel_amount], g_gas_station_info[b][gs_max_fuel],
	pumps,
	mafia,
	g_gas_station_info[b][gs_takings]);
}


stock ShowBizStats(playerid, b)
{
	new
		locked[LEN_LOCK_TEXT],
		info[LEN_STATION_INFO],
		text[450];

	BusinessFormatLock(g_gas_station_info[b][gs_lock], locked, sizeof locked);
	GasStationFormatInfo(b, info, sizeof info);
	format(text, sizeof text, "Автозаправка: %s\nСтатус бизнеса: %s\n\n%s", g_gas_station_info[b][gs_message], locked, info);
	Dialog_Message(playerid, "Состояние бизнеса", text, "Отмена");

	return 1;
}
