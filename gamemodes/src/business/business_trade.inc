#if defined _business_business_trade_included
	#endinput
#endif
#define _business_business_trade_included

// Farm stock: selling crates, loading and unloading vehicles.

const ITEM_TYPE_HARVEST = 6;

static stock Farm_SaveStock(bizid)
{
	new query[80];
	format(query, sizeof(query), "UPDATE bizzes SET Cash=%i,Weed=%i WHERE ID=%i", g_BusinessInfo[bizid][bCash], g_BusinessInfo[bizid][bFarmStock], g_BusinessInfo[bizid][bID]);
	mysql_tquery(g_SQL, query, "", "");
}

// The chosen harvest goes to the farm, the owner is not paid for it
stock SellItems(playerid, amount, bizid)
{
	new id = g_IdSlot[playerid], list = g_OldList[playerid], cell = id - INV_TD_FIRST_SLOT;
	if(g_Unix < g_FloodUnloadItems[playerid] || id == -1) return 1;
	if(ITEM_INFO[g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell]][type_used] != ITEM_TYPE_HARVEST) return SendClientMessage(playerid, COLOR_WARNING, "[!] [Покупатель] Я тут это не приму");
	g_FloodUnloadItems[playerid] = g_Unix + 2;

	if(bizid != g_PlayerInfo[playerid][pBiz])
	{
		new const money = amount * g_BusinessInfo[bizid][bEntranceCost];
		g_BusinessInfo[bizid][bCash] -= money;
		GivePlayerMoney_J(playerid, money);
		SendClientMessage(playerid, -1, "Вы заработали {55AAFF}%i$", money);
	}
	else SendClientMessage(playerid, -1, "Вы положили на склад {55AAFF}%i ящиков", amount);

	UpdateInventorySlot(playerid, Inventory_TakeFromCell(playerid, list, cell, amount), id, list);
	g_IdSlot[playerid] = -1;
	g_BusinessInfo[bizid][bFarmStock] += amount;
	UpdateBusinessText(bizid);
	Farm_SaveStock(bizid);
	return 1;
}

const CRATES_IN_CELL = 10;
const ITEM_FARM_CRATE = 701;

// From the stock of the farm to the empty cells of the truck, as much as there is room for.
stock DB_LoadItems(playerid, bizid, vehicleid)
{
	if(g_Unix < g_FloodUnloadItems[playerid]) return 0;
	if(g_BusinessInfo[bizid][bFarmStock] < CRATES_IN_CELL)
	{
		SendClientMessage(playerid, -1, "Для загрузки в транспорт нужно иметь минимум %i ящиков плодов на складе", CRATES_IN_CELL);
		return 0;
	}

	new loaded;
	for(new i; i < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots] && g_BusinessInfo[bizid][bFarmStock] > 0; i++)
	{
		if(g_VehicleInfo[vehicleid][Inventory_Car][i] != 0) continue;
		new const crates = min(CRATES_IN_CELL, g_BusinessInfo[bizid][bFarmStock]);
		g_VehicleInfo[vehicleid][Inventory_Car][i] = ITEM_FARM_CRATE;
		g_VehicleInfo[vehicleid][Inventory_Car_Value][i] = crates;
		g_BusinessInfo[bizid][bFarmStock] -= crates;
		loaded += crates;
	}
	if(loaded == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] В кузове нет свободного места");
		return 0;
	}

	g_FloodUnloadItems[playerid] = g_Unix + 130;
	SendClientMessage(playerid, -1, "Загружено: {55AAFF}%i ящиков", loaded);
	Farm_SaveStock(bizid);
	HidePlayerInventory(playerid, .sound = false);
	return 1;
}

// Sells all the cargo of this kind from the vehicle: 5% to the driver, the rest to the farm. Returns the amount.
stock DB_UnloadItems(playerid, vehicleid, price, item)
{
	if(g_Unix < g_FloodUnloadItems[playerid]) return 0;
	g_FloodUnloadItems[playerid] = g_Unix + 130;

	new amount;
	for(new cell; cell < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; cell++)
	{
		if(g_VehicleInfo[vehicleid][Inventory_Car][cell] != item) continue;
		amount += g_VehicleInfo[vehicleid][Inventory_Car_Value][cell];
		g_VehicleInfo[vehicleid][Inventory_Car][cell] = g_VehicleInfo[vehicleid][Inventory_Car_Value][cell] = 0;
	}
	HidePlayerBuy(playerid);
	if(amount <= 0) return amount;

	new const wage = price * amount * 5 / 100, profit = price * amount - wage;
	new const class = g_VehicleInfo[vehicleid][Faction], bizid = g_PlayerInfo[playerid][pBiz] != -1 ? g_PlayerInfo[playerid][pBiz] : g_PlayerInfo[playerid][pJob];
	GivePlayerMoney_J(playerid, wage);
	if(5 <= class <= 10 && bizid != 0 && g_BusinessInfo[bizid][bClass] == class)
	{
		g_BusinessInfo[bizid][bCash] += profit;
		Farm_SaveStock(bizid);
	}
	SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i | Вы получили: %i$ | Прибыль в Бизнес: %i$", amount, wage, profit);
	return amount;
}

// How many crates of the harvest are in the vehicle
static stock Harvest_Count(vehicleid, bool:remove = false)
{
	new value;
	for(new i; i < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; i++)
	{
		if(ITEM_INFO[g_VehicleInfo[vehicleid][Inventory_Car][i]][type_used] != ITEM_TYPE_HARVEST) continue;
		value += g_VehicleInfo[vehicleid][Inventory_Car_Value][i];
		if(remove) g_VehicleInfo[vehicleid][Inventory_Car][i] = g_VehicleInfo[vehicleid][Inventory_Car_Value][i] = 0;
	}
	return value;
}

// From the harvester to the stock of the farm. A worker is paid for it from the money of the business.
stock DB_UnloadItems_Harvester(playerid, bizid, vehicleid)
{
	if(g_Unix < g_FloodUnloadItems[playerid]) return 1;
	g_FloodUnloadItems[playerid] = g_Unix + 10;
	HidePlayerInventory(playerid, .sound = false);

	new const value = Harvest_Count(vehicleid);
	if(value <= 0) return 1;
	if(g_BusinessInfo[bizid][bFarmStock] + value > g_BusinessInfo[bizid][bMaxProducts2]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно места на складе бизнеса");

	Harvest_Count(vehicleid, .remove = true);
	g_BusinessInfo[bizid][bFarmStock] += value;
	if(g_PlayerInfo[playerid][pJob] == bizid)
	{
		new const payment = g_BusinessInfo[bizid][bEntranceCost] * value;
		g_BusinessInfo[bizid][bCash] -= payment;
		GivePlayerMoney_J(playerid, payment);
		SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i | Вы получили: %i$", value, payment);
	}
	else SendClientMessage(playerid, -1, "Выгружено: {55AAFF}%i", value);
	Farm_SaveStock(bizid);
	return 1;
}
