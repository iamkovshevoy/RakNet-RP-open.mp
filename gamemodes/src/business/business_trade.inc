#if defined _business_business_trade_included
	#endinput
#endif
#define _business_business_trade_included

// Farm stock: selling crates, loading and unloading vehicles.


// Loading, unloading and selling have a common pause
static stock bool:TradeIsPaused(playerid)
{
	if(g_unix >= g_flood_unload_items[playerid])
		return false;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Подождите %i сек", g_flood_unload_items[playerid] - g_unix);


	return true;
}


static stock FarmSaveStock(bizid)
{
	new query[101];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES"` SET `Cash` = '%i', `Weed` = '%i' WHERE `ID` = '%i'",
		g_business_info[bizid][bi_cash],
		g_business_info[bizid][bi_farm_stock],
		g_business_info[bizid][bi_id]
	);
	mysql_tquery(g_sql, query, "", "");
}


// The chosen harvest goes to the farm, the owner is not paid for it
stock SellItems(playerid, amount, bizid)
{
	new
		id = g_id_slot[playerid],
		list = g_old_list[playerid],
		cell = id - INV_TD_FIRST_SLOT;

	if(TradeIsPaused(playerid))
		return 1;


	if(id == -1)
		return 1;


	if(ITEM_INFO[g_inventory_slot_object[playerid][list][isl_item][cell]][ii_type_used] != ITEM_TYPE_HARVEST)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] [Покупатель] Я тут это не приму");


	g_flood_unload_items[playerid] = g_unix + 2;

	if(bizid != g_player_info[playerid][pi_business])
	{
		new const money = amount * g_business_info[bizid][bi_entrance_cost];

		g_business_info[bizid][bi_cash] -= money;
		MoneyGiveCash(playerid, money);
		SendClientMessage(playerid, -1, "Вы заработали {55AAFF}%i$", money);
	}
	else
		SendClientMessage(playerid, -1, "Вы положили на склад {55AAFF}%i ящ.", amount);


	UpdateInventorySlot(playerid, InventoryTakeFromCell(playerid, list, cell, amount), id, list);
	g_id_slot[playerid] = -1;
	g_business_info[bizid][bi_farm_stock] += amount;
	UpdateBusinessText(bizid);
	FarmSaveStock(bizid);


	return 1;
}


const CRATES_IN_CELL = 10;
const ITEM_FARM_CRATE = 701;

// From the stock of the farm to the empty cells of the truck, as much as there is room for.
stock DbLoadItems(playerid, bizid, vehicleid)
{
	if(TradeIsPaused(playerid))
		return 0;


	if(g_business_info[bizid][bi_farm_stock] < CRATES_IN_CELL)
	{
		SendClientMessage(playerid, -1, "Для загрузки в транспорт нужно иметь минимум %i ящ. плодов на складе", CRATES_IN_CELL);

		return 0;
	}


	HidePlayerInventory(playerid, .sound = false);
	VehicleCloseBootWindows(vehicleid); // an open window does not see the new crates

	new loaded;

	for(new i = 0; i < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots] && g_business_info[bizid][bi_farm_stock] > 0; i++)
	{
		if(g_vehicle_info[vehicleid][vi_items][i] != 0)
			continue;


		new const crates = min(CRATES_IN_CELL, g_business_info[bizid][bi_farm_stock]);

		g_vehicle_info[vehicleid][vi_items][i] = ITEM_FARM_CRATE;
		g_vehicle_info[vehicleid][vi_amounts][i] = crates;
		g_business_info[bizid][bi_farm_stock] -= crates;
		loaded += crates;
	}


	if(loaded == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] В кузове нет свободного места");

		return 0;
	}


	g_flood_unload_items[playerid] = g_unix + 130;
	SendClientMessage(playerid, -1, "Загружено: {55AAFF}%i ящ.", loaded);
	FarmSaveStock(bizid);


	return 1;
}


// Sells all the cargo of this kind from the vehicle: 5% to the driver, the rest to the farm. Returns the amount.
stock DbUnloadItems(playerid, vehicleid, price, item)
{
	if(TradeIsPaused(playerid))
		return 0;


	g_flood_unload_items[playerid] = g_unix + 130;

	new amount;

	for(new cell = 0; cell < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; cell++)
	{
		if(g_vehicle_info[vehicleid][vi_items][cell] != item)
			continue;


		amount += g_vehicle_info[vehicleid][vi_amounts][cell];
		g_vehicle_info[vehicleid][vi_items][cell] = g_vehicle_info[vehicleid][vi_amounts][cell] = 0;
	}


	HidePlayerBuy(playerid);
	VehicleCloseBootWindows(vehicleid);

	if(amount <= 0)
		return amount;


	new const
		wage = price * amount * 5 / 100,
		profit = price * amount - wage;
	new const
		class = g_vehicle_info[vehicleid][vi_faction],
		bizid = g_player_info[playerid][pi_business] != -1 ? g_player_info[playerid][pi_business] : g_player_info[playerid][pi_job];

	MoneyGiveCash(playerid, wage);
	InventorySaveBoot(vehicleid); // the money is saved at once too

	if(5 <= class <= 10 && bizid != 0 && g_business_info[bizid][bi_class] == class)
	{
		g_business_info[bizid][bi_cash] += profit;
		FarmSaveStock(bizid);
	}


	SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i | Вы получили: %i$ | Прибыль бизнеса: %i$", amount, wage, profit);


	return amount;
}


// How many crates of the harvest are in the vehicle
static stock HarvestCount(vehicleid, bool:remove = false)
{
	new value;

	if(remove)
		VehicleCloseBootWindows(vehicleid);


	for(new i = 0; i < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; i++)
	{
		if(ITEM_INFO[g_vehicle_info[vehicleid][vi_items][i]][ii_type_used] != ITEM_TYPE_HARVEST)
			continue;


		value += g_vehicle_info[vehicleid][vi_amounts][i];

		if(remove)
			g_vehicle_info[vehicleid][vi_items][i] = g_vehicle_info[vehicleid][vi_amounts][i] = 0;
	}

	return value;
}


// From the harvester to the stock of the farm. A worker is paid for it from the money of the business.
stock DbUnloadHarvesterItems(playerid, bizid, vehicleid)
{
	if(TradeIsPaused(playerid))
		return 1;


	g_flood_unload_items[playerid] = g_unix + 10;
	HidePlayerInventory(playerid, .sound = false);

	new const value = HarvestCount(vehicleid);

	if(value <= 0)
		return 1;


	if(g_business_info[bizid][bi_farm_stock] + value > g_business_info[bizid][bi_max_products2])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно места на складе бизнеса");


	new const
		bool:worker = (g_player_info[playerid][pi_job] == bizid),
		payment = g_business_info[bizid][bi_entrance_cost] * value;

	if(worker && g_business_info[bizid][bi_cash] < payment)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно средств на счету бизнеса");


	HarvestCount(vehicleid, .remove = true);
	g_business_info[bizid][bi_farm_stock] += value;

	if(worker)
	{
		g_business_info[bizid][bi_cash] -= payment;
		MoneyGiveCash(playerid, payment);
		SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i | Вы получили: %i$", value, payment);
	}
	else
		SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i", value);


	FarmSaveStock(bizid);


	return 1;
}
