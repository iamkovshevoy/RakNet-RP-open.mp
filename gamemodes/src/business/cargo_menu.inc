#if defined _business_cargo_menu_included
	#endinput
#endif
#define _business_cargo_menu_included

// The LOAD / UNLOAD menu: fuel stations, the trucker's warehouses, unloading at a business and at the docks.

const MAX_STOCK_SIGNS = 7;
const LEN_LOAD_STOCK_NAME = 16;
const LEN_UNLOAD_NAME = 24;

const WOOD_LOAD_PRICE = 2; // цена 1 кг для дальнобойщика на лесопилке
const ORE_LOAD_PRICE = 2; // цена 1 кг для дальнобойщика на шахте

static g_objects_text[MAX_STOCK_SIGNS];
static g_load_price[MAX_PLAYERS]; // of one piece, as the menu shows it

static Text3D:g_metal_label;

static enum
{
	CARGO_LIST_LOAD = 1, // values of g_load_list
	CARGO_LIST_UNLOAD
}

const CARGO_MAX_LOAD = 10; // of one item at a time

static enum // the buttons in g_gui_loadmenu
{
	CARGO_TD_ITEM = 1,
	CARGO_TD_PLUS,
	CARGO_TD_MINUS,
	CARGO_TD_ACCEPT,
	CARGO_TD_NEXT,
	CARGO_TD_PREVIOUS,
	CARGO_TD_CLOSE,
	CARGO_TD_PRICE,
	CARGO_TD_TAB_UNLOAD = 10,
	CARGO_TD_TAB_LOAD
}

static const GAS_STATION_ITEMS[] = {502, 201, 504}; // fuel for the tank, canister, item 504
static const GAS_STATION_ITEMS_ON_FOOT[] = {201, 504};

static enum E_CARGO_PLACE
{
	cp_area_type,
	cp_load_item, // 0 - nothing to load
	cp_load_price,
	cp_load_stock, // index in g_loading_stock, -1 - endless
	cp_load_stock_name[LEN_LOAD_STOCK_NAME],
	cp_unload_box, // 0 - nothing to unload
	cp_unload_loose, // the same cargo not packed by a trucker, 0 - none
	cp_unload_name[LEN_UNLOAD_NAME]
}

static const CARGO_PLACES[][E_CARGO_PLACE] =
{
	// fuel station: what it sells and the prices are in CargoGetLoadItem, CargoGetLoadPrice, CargoGetUnloadPrice
	{AREA_TYPE_GAS_STATION, 0, 0, -1, "", 502, 0, "Бочек с бензином"},
	{AREA_TYPE_BUSINESS_UNLOAD, 0, 0, -1, "", 567, 35, "Коробок с продуктами"}, // business
	{AREA_TYPE_OIL_REFINERY, 502, 2, -1, "", 0, 0, ""}, // oil refinery
	{AREA_TYPE_FOOD_FACTORY, 567, 2, STOCK_FOOD, "продуктов", 0, 0, ""}, // food factory
	{AREA_TYPE_WOOD_STOCK, 0, 0, -1, "", 568, 22, "Древесины"}, // timber warehouse
	{AREA_TYPE_METAL_STOCK, 503, 2, -1, "", 569, 23, "Руды"}, // metal warehouse
	{AREA_TYPE_WEAPON_STOCK, 0, 0, -1, "", 503, 0, "Детали оружия"}, // arms warehouse
	{AREA_TYPE_MINE, 569, ORE_LOAD_PRICE, STOCK_ORE, "руды", 0, 0, ""}, // mine
	{AREA_TYPE_SAWMILL, 568, WOOD_LOAD_PRICE, STOCK_WOOD, "древесины", 0, 0, ""} // sawmill
};

// Changes the stock of a warehouse and the sign that shows it.
stock StockChange(stock_index, amount)
{
	g_loading_stock[stock_index] += amount;

	if(g_loading_stock[stock_index] < 0)
		g_loading_stock[stock_index] = 0;


	new
		text[150],
		left = g_loading_stock[stock_index],
		object;

	switch(stock_index)
	{
		case STOCK_ORE:
		{
			format(text, sizeof text, "{92000a}Переработанная руда:\nНа складе:\n %i кг\nЦена за 1 кг: %i$", left, ORE_LOAD_PRICE);
			UpdateDynamic3DTextLabelText(g_metal_label, COLOR_NOTICE, text);

			return;
		}

		case STOCK_WOOD:
		{
			object = g_objects_text[0];
			format(
				text,
				sizeof text,
				"ПОКУПКА/ПРОДАЖА ДРЕВЕСИНЫ\nДров на складе: %i кг\nВывоз: цена за 1 кг: %i$\nЦена за 10 кг древесины: %i$",
				left,
				WOOD_LOAD_PRICE,
				10 * ORE_PRICE
			);
		}

		case STOCK_FOOD:
		{
			object = g_objects_text[4];
			format(text, sizeof text, "Упаковано: {e5e5ff}%i коробок", left);
		}

		case STOCK_WEAPON_PARTS:
		{
			object = g_objects_text[5];
			format(text, sizeof text, "Деталей для сборки: {e5e5ff}%i", left);
		}

		case STOCK_BARGE_WEAPONS:
		{
			object = g_objects_text[6];
			format(text, sizeof text, "{000000}Оружия на борту\n{e5e5ff}%i", left);
		}
	}


	SetDynamicObjectMaterialText(object, 0, text, OBJECT_MATERIAL_SIZE_512x256, "Tahoma", 24, 1, COLOR_WHITE, 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
}


// The signs of the warehouses. StockChange writes the texts that depend on the stock.
static stock StockCreateSigns()
{
	g_objects_text[0] = CreateDynamicObject(19371, -439.5039978, -59.87200165, 60.2179985, 0.0, 0.0, 10.0, -1, -1, -1, 600.0, 600.0);
	g_objects_text[1] = CreateDynamicObject(19371, 335.0570068, 1124.4399414, 1085.1290283, 0.0, 0.0, 0.0, -1, -1, -1, 600.0, 600.0);
	g_objects_text[2] = CreateDynamicObject(19371, 581.0499878, 865.6069946, -42.8329999, 0.0, 0.0, 270.0, -1, -1, -1, 600.0, 600.0);
	g_objects_text[3] = CreateDynamicObject(19371, -123.84375, -312.6748047, 3.6150001, 0.0, 0.0, 270.0, -1, -1, -1, 600.0, 600.0);
	g_objects_text[4] = CreateDynamicObject(19371, 2568.727539, -1290.234741, 1045.155151, 0.0, 0.0, 29.800006, 2, 2, -1, 600.0, 600.0);
	g_objects_text[5] = CreateDynamicObject(19371, 2568.727539, -1290.234741, 1045.155151, 0.0, 0.0, 29.800006, 3, 2, -1, 600.0, 600.0);
	g_objects_text[6] = CreateDynamicObject(19374, -1377.9820557, 1486.0889893, 12.1140003, 0.0, 0.0, 270.0);
	g_metal_label = CreateDynamic3DTextLabel(" ", COLOR_NOTICE, 373.4055, 850.4127, 19.9617, 30.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 30.0);

	new text[150];

	format(text, sizeof text, "ПОКУПКА\nТравка лёгкая: %i$\nТравка тяжёлая: %i$", 5, 10);
	SetDynamicObjectMaterialText(g_objects_text[1], 0, text, OBJECT_MATERIAL_SIZE_512x256, "Tahoma", 24, 1, COLOR_WHITE, 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	format(text, sizeof text, "ПОКУПКА РУДЫ\n\nЦена за 10 кг руды: %i$", 10 * ORE_PRICE);
	SetDynamicObjectMaterialText(g_objects_text[2], 0, text, OBJECT_MATERIAL_SIZE_512x256, "Tahoma", 20, 1, COLOR_WHITE, 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	format(text, sizeof text, "ПОКУПКА ПРОДУКТОВ\n\nЦена за 10 упаковок: %i$", 10 * ORE_PRICE);
	SetDynamicObjectMaterialText(g_objects_text[3], 0, text, OBJECT_MATERIAL_SIZE_512x256, "Tahoma", 20, 1, COLOR_WHITE, 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
}


// The stock starts anew with the server.
stock StockInit()
{
	StockCreateSigns();
	StockChange(STOCK_FOOD, 10000);
	StockChange(STOCK_BARGE_WEAPONS, 20);
	StockChange(STOCK_WEAPON_PARTS, 20);
	StockChange(STOCK_WOOD, 10000);
	StockChange(STOCK_ORE, 10000);

	print("Результат загрузки РАБОЧИХ СКЛАДОВ:");
	printf("[Продуктовый завод] Упаковано: %i кг", g_loading_stock[STOCK_FOOD]);
	printf("[Баржа] Оружия на борту: %i шт", g_loading_stock[STOCK_BARGE_WEAPONS]);
	printf("[КАСС] На складе: %i шт", g_loading_stock[STOCK_WEAPON_PARTS]);
	printf("[Лесопилка] На складе: %i кг", g_loading_stock[STOCK_WOOD]);
	printf("[Шахта] На складе: %i кг", g_loading_stock[STOCK_ORE]);
}


static stock ShowMinMenuBuy(playerid, shop_item, price, value, listid)
{
	new bool:loading = (listid == CARGO_LIST_LOAD);

	g_id_vehicle_inventory[playerid] = GetPlayerVehicleID(playerid);
	g_load_index[playerid] = 0;
	g_load_list[playerid] = listid;

	CargoSetValue(playerid, value, price);
	CargoSetPreview(playerid, shop_item);

	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD], loading ? PRESS_BUTTON : BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD], "LOAD");
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD], loading ? BOX_COLOR_ON_OVER_GLOBAL : PRESS_BUTTON);
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD], "UNLOAD");
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_ACCEPT], loading ? "LOAD" : "UNLOAD");

	for(new i = 0; i < sizeof g_gui_loadmenu[]; i++)
		PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][i]);


	Dialog_Hide(playerid);
	g_shop_open[playerid] = 1;
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);


	return 1;
}


stock HidePlayerBuy(playerid, bool:cancel_select = true)
{
	InventoryStoreSave(playerid);
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_PRICE], "amount: 0~n~price: 0$");

	for(new i = 0; i < sizeof g_gui_loadmenu[]; i++)
		PlayerTextDrawHide(playerid, g_gui_loadmenu[playerid][i]);


	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD], BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD], BOX_COLOR_ON_OVER_GLOBAL);

	if(cancel_select)
		CancelSelectTextDraw(playerid);


	g_load_value[playerid] = g_load_index[playerid] = g_load_list[playerid] = g_shop_open[playerid] = 0;
	g_id_vehicle_inventory[playerid] = -1;
	Dialog_Hide(playerid);


	return 1;
}


// Unloading at the docks: all that there is of the item, the amount is not chosen
stock CargoShowUnloadAll(playerid, vehicleid, item)
{
	new const BUTTONS[] = {0, CARGO_TD_ITEM, CARGO_TD_ACCEPT, CARGO_TD_CLOSE, CARGO_TD_PRICE, 9, CARGO_TD_TAB_UNLOAD, CARGO_TD_TAB_LOAD};
	new value;

	for(new c = 0; c < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; c++)
	{
		if(g_vehicle_info[vehicleid][vi_items][c] == item)
			value += g_vehicle_info[vehicleid][vi_amounts][c];
	}


	if(value == 0)
		return SendClientMessage(playerid, COLOR_WHITE, "[Разгрузка] '%s' не найдено в багажнике", ITEM_NAMES[item][in_name]);


	CargoSetValue(playerid, value, ITEM_INFO[item][ii_sell_price]);
	CargoSetPreview(playerid, item);
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_ACCEPT], "UNLOAD");
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD], PRESS_BUTTON);
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD], BOX_COLOR_ON_OVER_GLOBAL);

	for(new i = 0; i < sizeof BUTTONS; i++)
		PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][BUTTONS[i]]);


	g_id_vehicle_inventory[playerid] = vehicleid;
	g_load_list[playerid] = CARGO_LIST_UNLOAD;
	g_load_index[playerid] = g_load_value[playerid] = -1;
	g_shop_open[playerid] = 1;
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);


	return 1;
}


// The key that opens the menu in a loading area. Returns 0 if there is nothing to open here.
stock CargoOpen(playerid)
{
	new place = CargoFindPlace(playerid);

	if(place == -1)
		return 0;


	new
		PLAYER_STATE:player_state = GetPlayerState(playerid),
		vehicleid = GetPlayerVehicleID(playerid),
		id = g_area_id[g_player_area_id[playerid]];

	if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
	{
		if(player_state != PLAYER_STATE_ONFOOT && player_state != PLAYER_STATE_DRIVER)
			return 0;


		if(g_gas_station_info[id][gs_owned] == -1)
		{
			callcmd::buybizf(playerid);

			return 1;
		}


		if(player_state == PLAYER_STATE_DRIVER && !BootTakeOver(playerid, vehicleid))
			return 1;


		g_load_index[playerid] = 0;


		return ShowMinMenuBuy(playerid, CargoGetLoadItem(playerid, place), 0, 0, CARGO_LIST_LOAD);
	}


	if(CARGO_PLACES[place][cp_load_item] != 0)
	{
		if(CargoIsTrucker(playerid, vehicleid) && BootTakeOver(playerid, vehicleid))
			ShowMinMenuBuy(playerid, CARGO_PLACES[place][cp_load_item], 0, 0, CARGO_LIST_LOAD);

		return 1;
	}


	if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_BUSINESS_UNLOAD && g_business_info[id][bi_owned] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не работает");


	if(player_state != PLAYER_STATE_DRIVER)
		return 0;


	if(BootTakeOver(playerid, vehicleid))
		CargoOpenUnload(playerid, place, vehicleid);


	return 1;
}


// Returns 0 if the textdraw is not a button of this menu.
stock CargoOnClick(playerid, PlayerText:playertextid)
{
	new button = CARGO_TD_ITEM;

	while(g_gui_loadmenu[playerid][button] != playertextid)
	{
		if(++button >= sizeof g_gui_loadmenu[])
			return 0;
	}


	if(button == CARGO_TD_CLOSE)
		return HidePlayerBuy(playerid);


	if(g_player_area_id[playerid] == -1)
		return 1;


	if(button == CARGO_TD_ACCEPT && g_load_list[playerid] == CARGO_LIST_UNLOAD && g_area_type[g_player_area_id[playerid]] == AREA_TYPE_DOCKS)
	{
		DbUnloadItems(playerid, GetPlayerVehicleID(playerid), ITEM_INFO[701][ii_sell_price], 701);

		return 1;
	}


	new place = CargoFindPlace(playerid);

	if(place == -1)
		return 1;


	new bool:loading = (g_load_list[playerid] == CARGO_LIST_LOAD);

	if(!loading && g_load_list[playerid] != CARGO_LIST_UNLOAD)
		return 1;


	switch(button)
	{
		case CARGO_TD_PLUS:
			CargoChangeValue(playerid, place, 1);

		case CARGO_TD_MINUS:
			CargoChangeValue(playerid, place, -1);

		case CARGO_TD_NEXT:
			CargoChangeItem(playerid, place, 1);

		case CARGO_TD_PREVIOUS:
			CargoChangeItem(playerid, place, -1);

		case CARGO_TD_ACCEPT:
		{
			if(g_load_value[playerid] <= 0)
				return 1;


			if(!loading)
				CargoUnload(playerid, place);

			else if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
				CargoBuyAtGasStation(playerid, place);

			else
				CargoLoad(playerid, place);
		}

		case CARGO_TD_TAB_UNLOAD:
		{
			new vehicleid = GetPlayerVehicleID(playerid);

			if(!loading)
				return 1;


			if(CARGO_PLACES[place][cp_unload_box] == 0)
				return 1;


			if(!CargoIsTrucker(playerid, vehicleid))
				return 1;


			if(BootTakeOver(playerid, vehicleid))
				CargoOpenUnload(playerid, place, vehicleid);
		}

		case CARGO_TD_TAB_LOAD:
		{
			if(!loading)
				CargoOpenLoad(playerid, place);
		}
	}


	return 1;
}


static stock CargoFindPlace(playerid)
{
	if(g_player_area_id[playerid] == -1)
		return -1;


	new area_type = g_area_type[g_player_area_id[playerid]];

	for(new i = 0; i < sizeof CARGO_PLACES; i++)
	{
		if(CARGO_PLACES[i][cp_area_type] == area_type)
			return i;
	}


	return -1;
}


static stock CargoIsTrucker(playerid, vehicleid)
{
	return GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_vehicle_info[vehicleid][vi_faction] == 38 && g_player_info[playerid][pi_job] == 4;
}


// The menu could be opened at another place, so this is checked at every step
static stock bool:CargoCanLoad(playerid, place)
{
	if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
		return true;


	if(CargoIsTrucker(playerid, GetPlayerVehicleID(playerid)))
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Грузить товар может только дальнобойщик на рабочем транспорте");


	return false;
}


static stock CargoCanUnload(place, item)
{
	return item != 0 && (item == CARGO_PLACES[place][cp_unload_box] || item == CARGO_PLACES[place][cp_unload_loose]);
}


static stock CargoGetLoadItem(playerid, place)
{
	if(CARGO_PLACES[place][cp_area_type] != AREA_TYPE_GAS_STATION)
		return CARGO_PLACES[place][cp_load_item];

	return GetPlayerState(playerid) == PLAYER_STATE_DRIVER ? GAS_STATION_ITEMS[g_load_index[playerid]] : GAS_STATION_ITEMS_ON_FOOT[g_load_index[playerid]];
}


static stock CargoGetLoadPrice(playerid, place)
{
	if(CargoGetLoadItem(playerid, place) == ITEM_TOOLS) // not fuel, so not at the price of a litre
		return ITEM_INFO[ITEM_TOOLS][ii_buy_price];


	if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
		return g_gas_station_info[g_area_id[g_player_area_id[playerid]]][gs_fuel_price];

	return CARGO_PLACES[place][cp_load_price];
}


static stock CargoGetUnloadPrice(playerid, place, item)
{
	switch(CARGO_PLACES[place][cp_area_type])
	{
		case AREA_TYPE_GAS_STATION:
			return g_gas_station_info[g_area_id[g_player_area_id[playerid]]][gs_purchase_price];

		case AREA_TYPE_BUSINESS_UNLOAD:
			return g_business_info[g_area_id[g_player_area_id[playerid]]][bi_enter_prod_price];
	}

	return ITEM_INFO[item][ii_sell_price];
}


static stock CargoSetValue(playerid, value, price)
{
	g_load_value[playerid] = value;
	g_load_price[playerid] = price;

	new price_text[50];

	format(price_text, sizeof price_text, "amount: %i~n~price: %i$", value, value * price);
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_PRICE], "%s", price_text);
}


// The owner may change the price while the menu is open: then the player sees the new one and decides again
static stock bool:CargoPriceIsShown(playerid, price)
{
	if(g_load_price[playerid] == price)
		return true;


	CargoSetValue(playerid, g_load_value[playerid], price);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Цена изменилась, проверьте сумму и нажмите ещё раз");


	return false;
}


static stock CargoSetPreview(playerid, item)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_loadmenu[playerid][CARGO_TD_ITEM], ITEM_INFO[item][ii_objectid]);
	PlayerTextDrawSetPreviewRot(
		playerid,
		g_gui_loadmenu[playerid][CARGO_TD_ITEM],
		ITEM_INFO[item][ii_coords_x],
		ITEM_INFO[item][ii_coords_y],
		ITEM_INFO[item][ii_coords_z],
		ITEM_INFO[item][ii_coords_r]
	);
	PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][CARGO_TD_ITEM]);
}


// The amount goes round: after the greatest comes 0 and back.
static stock CargoChangeValue(playerid, place, step)
{
	new
		max_value = CARGO_MAX_LOAD,
		price;

	if(g_load_list[playerid] == CARGO_LIST_LOAD)
		price = CargoGetLoadPrice(playerid, place);
	else
	{
		new
			vehicleid = GetPlayerVehicleID(playerid),
			slot = g_load_index[playerid];

		max_value = g_vehicle_info[vehicleid][vi_amounts][slot];
		price = CargoGetUnloadPrice(playerid, place, g_vehicle_info[vehicleid][vi_items][slot]);
	}


	new value = g_load_value[playerid] + step;

	if(value > max_value)
		value = 0;

	else if(value < 0)
		value = max_value;


	CargoSetValue(playerid, value, price);
}


static stock CargoChangeItem(playerid, place, step)
{
	if(g_load_list[playerid] == CARGO_LIST_LOAD)
	{
		new count = 1;

		if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
			count = GetPlayerState(playerid) == PLAYER_STATE_DRIVER ? sizeof GAS_STATION_ITEMS : sizeof GAS_STATION_ITEMS_ON_FOOT;


		g_load_index[playerid] = (g_load_index[playerid] + step + count) % count;
		CargoSetValue(playerid, 0, 0);
		CargoSetPreview(playerid, CargoGetLoadItem(playerid, place));


		return;
	}


	new vehicleid = GetPlayerVehicleID(playerid);

	for(new c = g_load_index[playerid] + step; 0 <= c < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; c += step)
	{
		if(!CargoCanUnload(place, g_vehicle_info[vehicleid][vi_items][c]))
			continue;


		g_load_index[playerid] = c;
		CargoSetValue(playerid, 0, 0);
		CargoSetPreview(playerid, g_vehicle_info[vehicleid][vi_items][c]);


		return;
	}
}


static stock CargoOpenLoad(playerid, place)
{
	if(CARGO_PLACES[place][cp_area_type] == AREA_TYPE_GAS_STATION)
	{
		if(g_gas_station_info[g_area_id[g_player_area_id[playerid]]][gs_owned] == -1)
		{
			callcmd::buybizf(playerid);

			return;
		}
	}

	else if(CARGO_PLACES[place][cp_load_item] == 0)
		return;


	if(!CargoCanLoad(playerid, place))
		return;


	g_load_list[playerid] = CARGO_LIST_LOAD;
	g_load_index[playerid] = 0;
	CargoSetValue(playerid, 0, 0);
	CargoSetPreview(playerid, CargoGetLoadItem(playerid, place));
	PlayerTextDrawSetString(playerid, g_gui_loadmenu[playerid][CARGO_TD_ACCEPT], "LOAD");
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD], PRESS_BUTTON);
	PlayerTextDrawBoxColour(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD], BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][CARGO_TD_ACCEPT]);
	PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_UNLOAD]);
	PlayerTextDrawShow(playerid, g_gui_loadmenu[playerid][CARGO_TD_TAB_LOAD]);
}


// Shows the first slot of the trunk with the cargo of this place.
static stock CargoShowUnload(playerid, place, vehicleid)
{
	for(new c = 0; c < CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots]; c++)
	{
		new item = g_vehicle_info[vehicleid][vi_items][c];

		if(!CargoCanUnload(place, item))
			continue;


		ShowMinMenuBuy(
			playerid,
			CARGO_PLACES[place][cp_unload_box],
			CargoGetUnloadPrice(playerid, place, item),
			g_vehicle_info[vehicleid][vi_amounts][c],
			CARGO_LIST_UNLOAD
		);
		g_load_index[playerid] = c; // after ShowMinMenuBuy, it resets the slot


		return 1;
	}

	return 0;
}


static stock CargoOpenUnload(playerid, place, vehicleid)
{
	if(!CargoShowUnload(playerid, place, vehicleid))
		SendClientMessage(playerid, COLOR_WHITE, "[Разгрузка] В багажнике нет '%s'", CARGO_PLACES[place][cp_unload_name]);
}


static stock CargoLoad(playerid, place)
{
	new
		value = g_load_value[playerid],
		item = CARGO_PLACES[place][cp_load_item],
		cost = value * CARGO_PLACES[place][cp_load_price],
		stock_index = CARGO_PLACES[place][cp_load_stock];

	if(item == 0)
		return 1;


	if(!CargoCanLoad(playerid, place))
		return 1;


	if(g_player_info[playerid][pi_cash] < cost)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег");


	new vehicleid = GetPlayerVehicleID(playerid);

	if(!HasVehicleSpace(vehicleid))
	{
		HidePlayerBuy(playerid);

		return SendClientMessage(playerid, COLOR_SUCCESS, "Столько не поместится в транспорт");
	}


	if(stock_index != -1 && g_loading_stock[stock_index] < value)
		return SendClientMessage(playerid, COLOR_SUCCESS, "На складе нет столько %s", CARGO_PLACES[place][cp_load_stock_name]);


	if(!VehicleLoadItem(vehicleid, item, value))
		return SendClientMessage(playerid, COLOR_SUCCESS, "Нет свободного места в багажнике");


	ShowMessageTd(playerid, "+", 1, item, value);
	MoneyGiveCash(playerid, -cost);
	InventorySaveBoot(vehicleid); // the money is saved at once too

	if(stock_index != -1)
		StockChange(stock_index, -value);


	return 1;
}


static stock CargoBuyAtGasStation(playerid, place)
{
	new
		id = g_area_id[g_player_area_id[playerid]],
		value = g_load_value[playerid],
		item = CargoGetLoadItem(playerid, place),
		cost = value * CargoGetLoadPrice(playerid, place);
	new bool:uses_fuel = (item != ITEM_TOOLS);

	if(g_gas_station_info[id][gs_owned] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Автозаправка не работает");


	if(!CargoPriceIsShown(playerid, CargoGetLoadPrice(playerid, place)))
		return 1;


	if(g_player_info[playerid][pi_cash] < cost)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег");


	if(uses_fuel && g_gas_station_info[id][gs_fuel_amount] < value)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] На этой АЗС нет столько бензина");


	if(item == 502) // straight into the tank
	{
		new
			vehicleid = GetPlayerVehicleID(playerid),
			model = g_vehicle_info[vehicleid][vi_model];

		if(CAR_DATA[model][vm_fuel_drop] == 0)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Это транспортное средство не имеет бензобака");


		if(g_vehicle_info[vehicleid][vi_fuel] + value > CAR_DATA[model][vm_max_fuel])
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Столько не поместится, вместимость бака %0.0f л", CAR_DATA[model][vm_max_fuel]);


		g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
		VehicleApplyParams(vehicleid);
		ShowMessageTd(playerid, "~w~Re-Fueling Vehicle, please wait", 0, 0, 0);
		g_vehicle_info[vehicleid][vi_fuel] += value;
	}
	else
	{
		if(!GiveInventory(playerid, value, item))
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");


		ShowMessageTd(playerid, "+", 1, item, value);
	}


	if(uses_fuel)
		g_gas_station_info[id][gs_fuel_amount] -= value;


	g_gas_station_info[id][gs_cash] += cost;
	MoneyGiveCash(playerid, -cost);
	CargoSaveGasStation(id);


	return 1;
}


static stock CargoSaveGasStation(id)
{
	new station_query[141];

	format(
		station_query,
		sizeof station_query,
		"UPDATE `"TBL_BIZZES_ZAPRAVKI"` SET `Cash` = '%i', `b2ObKolicestvo` = '%i' WHERE `id` = '%i'",
		g_gas_station_info[id][gs_cash],
		g_gas_station_info[id][gs_fuel_amount],
		g_gas_station_info[id][gs_id]
	);
	mysql_tquery(g_sql, station_query, "", "");
}


static stock CargoUnload(playerid, place)
{
	new
		vehicleid = GetPlayerVehicleID(playerid),
		slot = g_load_index[playerid],
		value = g_load_value[playerid],
		id = g_area_id[g_player_area_id[playerid]];
	new item = g_vehicle_info[vehicleid][vi_items][slot];

	if(!CargoCanUnload(place, item))
		return 1;


	if(value > g_vehicle_info[vehicleid][vi_amounts][slot])
		return 1;


	if(!CargoPriceIsShown(playerid, CargoGetUnloadPrice(playerid, place, item)))
		return 1;


	new cost = value * CargoGetUnloadPrice(playerid, place, item);

	switch(CARGO_PLACES[place][cp_area_type])
	{
		case AREA_TYPE_GAS_STATION:
		{
			if(g_gas_station_info[id][gs_fuel_amount] + value > g_gas_station_info[id][gs_max_fuel])
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Столько не поместится на АЗС");


			if(g_gas_station_info[id][gs_cash] - cost < 2000)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно средств на счету бизнеса");


			g_gas_station_info[id][gs_fuel_amount] += value;
			g_gas_station_info[id][gs_cash] -= cost;
			CargoSaveGasStation(id);
		}

		case AREA_TYPE_BUSINESS_UNLOAD:
		{
			if(g_business_info[id][bi_products] + value > g_business_info[id][bi_max_products])
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Столько не поместится на складе бизнеса");


			if(g_business_info[id][bi_cash] - cost < 2000)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно средств на счету бизнеса");


			g_business_info[id][bi_products] += value;
			g_business_info[id][bi_cash] -= cost;
			BusinessSaveStock(id);
		}

		case AREA_TYPE_WEAPON_STOCK:
			StockChange(STOCK_WEAPON_PARTS, value);
	}


	g_vehicle_info[vehicleid][vi_amounts][slot] -= value;

	if(g_vehicle_info[vehicleid][vi_amounts][slot] <= 0)
		g_vehicle_info[vehicleid][vi_items][slot] = 0;


	MoneyGiveCash(playerid, cost);
	InventorySaveBoot(vehicleid); // the money is saved at once too

	if(!CargoShowUnload(playerid, place, vehicleid))
		HidePlayerBuy(playerid);


	return 1;
}
