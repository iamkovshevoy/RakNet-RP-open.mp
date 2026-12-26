#if defined _vehicle_vehicle_shop_included
	#endinput
#endif
#define _vehicle_vehicle_shop_included

// Dealer and garage tabs of the inventory window.

// What a parking window shows, the parameter type of OnOwnedVehiclesLoaded. A hangar sells the same that it keeps.
const PARKING_SMALL_PLANES = 0;
const PARKING_BIG_PLANES = 1;
const PARKING_HELICOPTERS = 2;
const PARKING_GARAGE = 3;

// What a dealer sells
const DEALER_CARS = -1;
const DEALER_SMALL = PARKING_SMALL_PLANES; // without the two biggest ones
const DEALER_BIG = PARKING_BIG_PLANES; // only Andromada and AT-400
const DEALER_HELI = PARKING_HELICOPTERS;

enum E_DEALER
{
	dl_area, // type of the area where the vehicles are sold
	dl_list, // row of g_car_list_full
	dl_kind, // DEALER_*
	Float:dl_x, // where the new vehicle stands, a hangar also gives the old ones there
	Float:dl_y,
	Float:dl_z,
	Float:dl_angle
}

stock const DEALERS[][E_DEALER] =
{
	{AREA_TYPE_DEALER_CARS, 0, DEALER_CARS, 1139.5615, -1755.1880, 13.2848, 358.5960},
	{AREA_TYPE_DEALER_LOWRIDERS, 8, DEALER_CARS, -2104.9814, -2404.5757, 31.2220, 231.9129},
	{AREA_TYPE_DEALER_SPORT, 3, DEALER_CARS, 2201.0796, 1386.6229, 10.6573, 270.4665},
	{AREA_TYPE_DEALER_BIKES, 14, DEALER_CARS, -2710.3784, 207.9156, 3.7492, 181.3441},
	{AREA_TYPE_DEALER_VANS, 5, DEALER_CARS, 2136.4189, -1119.4972, 25.1682, 263.4294},
	{AREA_TYPE_DEALER_CABRIOLETS, 12, DEALER_CARS, -1977.6523, 1047.4998, 55.4796, 271.2919},
	{AREA_TYPE_DEALER_OFFROAD, 1, DEALER_CARS, 2457.9568, 1007.6469, 10.5815, 90.5336},
	{AREA_TYPE_AIRPORT_LS_SMALL, 2, DEALER_SMALL, 2028.1556, -2260.8926, 14.2701, 94.8349},
	{AREA_TYPE_AIRPORT_LS_BIG, 2, DEALER_BIG, 2029.7655, -2335.0176, 13.4632, 271.7217},
	{AREA_TYPE_AIRPORT_SF_SMALL, 2, DEALER_SMALL, -1364.6600, -490.1637, 14.8974, 207.7928},
	{AREA_TYPE_AIRPORT_SF_BIG, 2, DEALER_BIG, -1424.9565, -522.7190, 14.0638, 28.3973},
	{AREA_TYPE_AIRPORT_LV_SMALL, 2, DEALER_SMALL, 1306.7141, 1516.2103, 11.5420, 272.7151},
	{AREA_TYPE_AIRPORT_LV_BIG, 2, DEALER_BIG, 1585.1942, 1190.4637, 10.7285, 182.0511},
	{AREA_TYPE_AIRPORT_LS_HELI, 9, DEALER_HELI, 1878.0488, -2285.8677, 13.6698, 270.6992},
	{AREA_TYPE_AIRPORT_SF_HELI, 9, DEALER_HELI, -1314.3690, -453.8960, 14.2858, 207.4053},
	{AREA_TYPE_AIRPORT_LV_HELI, 9, DEALER_HELI, 1337.5620, 1594.1196, 10.9478, 271.3258}
};

// Row of DEALERS for the area where the player stands, -1 when nothing is sold there.
stock DealerGet(playerid)
{
	new area = AreaFindPlace(playerid);

	if(area == -1)
		return -1;


	for(new i = 0; i < sizeof DEALERS; i++)
	{
		if(DEALERS[i][dl_area] == g_area_type[area])
			return i;
	}


	return -1;
}


static stock bool:ParkingIsFor(type, modelid)
{
	new
		class = CAR_DATA[modelid][vm_class],
		bool:big = (CAR_DATA[modelid][vm_id] == 577 || CAR_DATA[modelid][vm_id] == 592);

	switch(type)
	{
		case PARKING_SMALL_PLANES:
			return class == 2 && !big;

		case PARKING_BIG_PLANES:
			return class == 2 && big;

		case PARKING_HELICOPTERS:
			return class == 9;
	}


	switch(class)
	{
		case 0, 1, 3..8, 12..15:
			return !big;
	}


	return false;
}


// value is the price or the row in the database
static stock VehicleShowCell(playerid, list, cell, modelid, value)
{
	new PlayerText:slot = g_gui_inventory[playerid][INV_TD_FIRST_SLOT + cell];

	g_inventory_slot_object[playerid][list][isl_item][cell] = modelid;
	g_inventory_slot_object[playerid][list][isl_amount][cell] = value;

	PlayerTextDrawBackgroundColour(playerid, slot, BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid, slot, modelid);
	PlayerTextDrawSetPreviewRot(playerid, slot, 0.0, 0.0, -90.0, 0.9);
	PlayerTextDrawShow(playerid, slot);
}


static stock DealerShowCells(playerid, dealer)
{
	new
		count,
		list = DEALERS[dealer][dl_list],
		kind = DEALERS[dealer][dl_kind];

	for(new i = 0; i < sizeof g_car_list_full[] && count < INV_CELLS; i++)
	{
		new modelid = g_car_list_full[list][i];

		if(modelid == 0)
			continue;


		if(kind != DEALER_CARS && !ParkingIsFor(kind, modelid))
			continue;


		VehicleShowCell(playerid, INV_LIST_GOODS, count++, modelid, CAR_DATA[modelid][vm_price]);
	}


	for(; count < INV_CELLS; count++)
	{
		InventoryFreeSlot(playerid, INV_TD_FIRST_SLOT + count);
		g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][count] = g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_amount][count] = 0;
	}
}


stock DealerShowGoods(playerid, dealer)
{
	if(g_id_list[playerid] == INV_LIST_GOODS)
		return;


	g_player_temp[playerid][pt_shop_model] = 0;
	g_player_temp[playerid][pt_shop_colour] = 0;
	InventoryOpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
	InventoryShowPlayerLook(playerid);
	DealerShowCells(playerid, dealer);

	if(DEALERS[dealer][dl_kind] == DEALER_CARS)
		ShopNameTabs(playerid, "BUMPER", "SPOILER", "ROOF", "WHEEL", "SKIRT", "COLOR");
	else
		ShopNameTabs(playerid);
}


forward OnDealerPlacesCounted(player_account_id, playerid, dealer, modelid, colour, SessionToken:session);

// The answer comes to OnDealerPlacesCounted: a vehicle without a place would never be seen in the garage
stock DealerBuy(playerid, dealer, modelid, colour)
{
	new query[96];

	format(query, sizeof query, "SELECT `Model` FROM `"TBL_VEHICLES_PLAYER"` WHERE `Owned` = '%i'", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "OnDealerPlacesCounted", "iiiiii", g_player_info[playerid][pi_id], playerid, dealer, modelid, colour, _:SessionGet(playerid));
}


public OnDealerPlacesCounted(player_account_id, playerid, dealer, modelid, colour, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new
		type = DEALERS[dealer][dl_kind] == DEALER_CARS ? PARKING_GARAGE : DEALERS[dealer][dl_kind],
		rows = cache_num_rows(),
		count;

	for(new row = 0; row < rows; row++)
	{
		if(ParkingIsFor(type, CacheGetInt(row, "Model")))
			count++;
	}


	if(count >= ParkingGetSlots(playerid, type))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: %s", type == PARKING_GARAGE ? "В вашем гараже нет места для ещё одного транспорта" : "В вашем ангаре нет места, увеличьте его на въезде в аэропорт");

		return 1;
	}


	DealerOrder(playerid, dealer, modelid, colour);


	return 1;
}


// The money is taken in OnBoughtVehicleSaved, when the row is in the database.
static stock DealerOrder(playerid, dealer, modelid, colour)
{
	if(g_player_info[playerid][pi_cash] < CAR_DATA[modelid][vm_price])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: У вас недостаточно денег для покупки");

		return;
	}


	VehiclePutAway(playerid);

	new query[304];

	format(query, sizeof query, "INSERT INTO `"TBL_VEHICLES_PLAYER"` (`Model`, `Owned`, `vColor1`, `vColor2`, `Faction`, `Fuel`, \
		`vehicleHealth`, `vDate`) \
		VALUES ('%i', '%i', '%i', '%i', '0', '%f', '%f', '%i')",
		modelid, g_player_info[playerid][pi_id], colour, colour, CAR_DATA[modelid][vm_max_fuel], 1000.0, g_unix);
	mysql_tquery(g_sql, query, "OnBoughtVehicleSaved", "iiiiiffffffii", g_player_info[playerid][pi_id], playerid, modelid, colour, colour,
		DEALERS[dealer][dl_x], DEALERS[dealer][dl_y], DEALERS[dealer][dl_z], DEALERS[dealer][dl_angle], 1000.0, CAR_DATA[modelid][vm_max_fuel], g_unix, _:SessionGet(playerid));
}


forward OnOwnedVehiclesLoaded(player_account_id, playerid, type, SessionToken:session);

// The kind of the parking by the type of its area, -1 if it is another area
static stock ParkingGetType(area_type)
{
	switch(area_type)
	{
		case AREA_TYPE_GARAGE_ENTRANCE, AREA_TYPE_HOUSE_GARAGE, AREA_TYPE_VEHICLE_LOAD:
			return PARKING_GARAGE;

		case AREA_TYPE_AIRPORT_LS_SMALL, AREA_TYPE_AIRPORT_SF_SMALL, AREA_TYPE_AIRPORT_LV_SMALL:
			return PARKING_SMALL_PLANES;

		case AREA_TYPE_AIRPORT_LS_BIG, AREA_TYPE_AIRPORT_SF_BIG, AREA_TYPE_AIRPORT_LV_BIG:
			return PARKING_BIG_PLANES;

		case AREA_TYPE_AIRPORT_LS_HELI, AREA_TYPE_AIRPORT_SF_HELI, AREA_TYPE_AIRPORT_LV_HELI:
			return PARKING_HELICOPTERS;
	}

	return -1;
}


static stock ParkingGetSlots(playerid, type)
{
	new
		slots = g_player_info[playerid][pi_hangar],
		house = g_player_info[playerid][pi_house];

	if(type == PARKING_GARAGE) // the house could be sold during the query
		slots = (house == -1) ? 0 : g_house_info[house][hi_owner_slots];

	return min(slots, INV_CELLS);
}


// The vehicles of the player that fit this parking, then its free slots; the other slots are hidden
public OnOwnedVehiclesLoaded(player_account_id, playerid, type, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(g_id_list[playerid] != INV_LIST_PARKING) // another page is open by now, or the window is closed
		return 1;


	new
		rows = cache_num_rows(),
		count,
		slots = ParkingGetSlots(playerid, type);

	for(new row = 0; row < rows && count < slots; row++)
	{
		new modelid = CacheGetInt(row, "Model");

		if(!ParkingIsFor(type, modelid))
			continue;


		PlayerTextDrawSetPreviewVehicleColours(
			playerid,
			g_gui_inventory[playerid][INV_TD_FIRST_SLOT + count],
			CacheGetInt(row, "vColor1"),
			CacheGetInt(row, "vColor2")
		);
		VehicleShowCell(playerid, INV_LIST_PARKING, count, modelid, CacheGetInt(row, "ID"));
		count++;
	}


	for(new cell = count; cell < INV_CELLS; cell++)
	{
		if(cell < slots)
			InventoryFreeSlot(playerid, INV_TD_FIRST_SLOT + cell);
		else
			PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_FIRST_SLOT + cell]);


		g_inventory_slot_object[playerid][INV_LIST_PARKING][isl_item][cell] = g_inventory_slot_object[playerid][INV_LIST_PARKING][isl_amount][cell] = 0;
	}


	return 1;
}


// The button PARK of the inventory
stock LoadParkingMenu(playerid)
{
	if(g_old_list_over[playerid] == INV_LIST_PARKING)
		return 1;


	if(g_id_list[playerid] != INV_LIST_PLAYER)
		return 1;


	new
		areaid = AreaFindPlace(playerid),
		type = PARKING_GARAGE;

	if(areaid == -1)
	{
		if(g_player_info[playerid][pi_house] == -1)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы вызвать личный транспорт, нужен свой дом или ангар");
	}
	else
	{
		type = ParkingGetType(g_area_type[areaid]);

		if(type == -1)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Здесь нельзя вызвать личный транспорт");


		if(type == PARKING_GARAGE)
		{
			if(g_house_info[g_area_id[areaid]][hi_owned] != g_player_info[playerid][pi_id])
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот гараж не принадлежит вам");
		}

		else if(g_player_info[playerid][pi_hangar] <= 0)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] [Аэропорт] Этот ангар не принадлежит вам, вы можете приобрести его на въезде в аэропорт");
	}


	if(g_unix < g_flood_enter_exit[playerid])
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 1;

	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	InventoryUnselectLeft(playerid);
	SetDefaultTd(playerid);
	ShopNameTabs(playerid, .park = "PARK");
	PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_MENU]);
	PlayerTextDrawBoxColour(playerid, g_gui_inventory[playerid][INV_TD_PARK], PRESS_BUTTON);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_PARK]);
	g_id_list[playerid] = g_old_list_over[playerid] = INV_LIST_PARKING;

	new query[124];

	format(query, sizeof query, "SELECT * FROM `"TBL_VEHICLES_PLAYER"` WHERE `Owned` = '%i' ORDER BY `Model` DESC", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "OnOwnedVehiclesLoaded", "iiii", g_player_info[playerid][pi_id], playerid, type, _:SessionGet(playerid));


	return 1;
}


// Groups the models by class for the dealerships.
stock VehicleShopFillLists()
{
	new count[sizeof g_car_list_full];

	for(new i = 400; i < sizeof CAR_DATA; i++)
	{
		new class = CAR_DATA[i][vm_class];

		if(!(0 <= class < sizeof g_car_list_full))
			continue;


		if(count[class] >= sizeof g_car_list_full[])
			continue;


		g_car_list_full[class][count[class]++] = i;
	}
}
