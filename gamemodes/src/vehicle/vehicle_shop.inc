#if defined _vehicle_vehicle_shop_included
	#endinput
#endif
#define _vehicle_vehicle_shop_included

// Dealer and garage tabs of the inventory window.

// What a parking window shows, the parameter type of LoadOwnerList. A hangar sells the same that it keeps.
#define PARKING_SMALL_PLANES		0
#define PARKING_BIG_PLANES			1
#define PARKING_HELICOPTERS			2
#define PARKING_GARAGE				3

// What a dealer sells
#define DEALER_CARS			-1
#define DEALER_SMALL		PARKING_SMALL_PLANES // without the two biggest ones
#define DEALER_BIG			PARKING_BIG_PLANES // only Andromada and AT-400
#define DEALER_HELI			PARKING_HELICOPTERS

enum DealerEnum
{
	dlArea, // type of the area where the vehicles are sold
	dlList, // row of g_CarListFull
	dlKind, // DEALER_*
	Float:dlX, // where the new vehicle stands, a hangar also gives the old ones there
	Float:dlY,
	Float:dlZ,
	Float:dlAngle
}

stock const DEALERS[][DealerEnum] =
{
	{D_GUN_AREA_TYPE_44, 0, DEALER_CARS, 1139.5615, -1755.1880, 13.2848, 358.5960},
	{D_GUN_AREA_TYPE_45, 8, DEALER_CARS, -2104.9814, -2404.5757, 31.2220, 231.9129},
	{D_GUN_AREA_TYPE_46, 3, DEALER_CARS, 2201.0796, 1386.6229, 10.6573, 270.4665},
	{D_GUN_AREA_TYPE_47, 14, DEALER_CARS, -2710.3784, 207.9156, 3.7492, 181.3441},
	{D_GUN_AREA_TYPE_53, 5, DEALER_CARS, 2136.4189, -1119.4972, 25.1682, 263.4294},
	{D_GUN_AREA_TYPE_54, 12, DEALER_CARS, -1977.6523, 1047.4998, 55.4796, 271.2919},
	{D_GUN_AREA_TYPE_55, 1, DEALER_CARS, 2457.9568, 1007.6469, 10.5815, 90.5336},
	{D_GUN_AREA_TYPE_58, 2, DEALER_SMALL, 2028.1556, -2260.8926, 14.2701, 94.8349},
	{D_GUN_AREA_TYPE_60, 2, DEALER_BIG, 2029.7655, -2335.0176, 13.4632, 271.7217},
	{D_GUN_AREA_TYPE_66, 2, DEALER_SMALL, -1364.6600, -490.1637, 14.8974, 207.7928},
	{D_GUN_AREA_TYPE_67, 2, DEALER_BIG, -1424.9565, -522.7190, 14.0638, 28.3973},
	{D_GUN_AREA_TYPE_68, 2, DEALER_SMALL, 1306.7141, 1516.2103, 11.5420, 272.7151},
	{D_GUN_AREA_TYPE_69, 2, DEALER_BIG, 1585.1942, 1190.4637, 10.7285, 182.0511},
	{D_GUN_AREA_TYPE_70, 9, DEALER_HELI, 1878.0488, -2285.8677, 13.6698, 270.6992},
	{D_GUN_AREA_TYPE_71, 9, DEALER_HELI, -1314.3690, -453.8960, 14.2858, 207.4053},
	{D_GUN_AREA_TYPE_72, 9, DEALER_HELI, 1337.5620, 1594.1196, 10.9478, 271.3258}
};

// Row of DEALERS for the area where the player stands, -1 when nothing is sold there.
stock Dealer_Get(playerid)
{
	new area = g_PlayerAreaID[playerid];
	if(area == -1) return -1;
	for(new i; i < sizeof(DEALERS); i++)
	{
		if(DEALERS[i][dlArea] == g_AreaType[area]) return i;
	}
	return -1;
}

static stock bool:Parking_IsFor(type, modelid)
{
	new class = CAR_DATA[modelid][vClass], bool:big = (CAR_DATA[modelid][vmID] == 577 || CAR_DATA[modelid][vmID] == 592);
	switch(type)
	{
		case PARKING_SMALL_PLANES: return class == 2 && !big;
		case PARKING_BIG_PLANES: return class == 2 && big;
		case PARKING_HELICOPTERS: return class == 9;
	}
	switch(class)
	{
		case 0, 1, 3..8, 12..15: return !big;
	}
	return false;
}

// value is the price or the row in the database
static stock Vehicle_ShowCell(playerid, list, cell, modelid, value)
{
	new PlayerText:slot = g_GuiInventory[playerid][INV_TD_FIRST_SLOT + cell];
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] = modelid;
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] = value;

	PlayerTextDrawBackgroundColour(playerid, slot, BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid, slot, modelid);
	PlayerTextDrawSetPreviewRot(playerid, slot, 0.0, 0.0, -90.0, 0.9);
	PlayerTextDrawShow(playerid, slot);
}

static stock Dealer_ShowCells(playerid, dealer)
{
	new count, list = DEALERS[dealer][dlList], kind = DEALERS[dealer][dlKind];
	for(new i; i < sizeof(g_CarListFull[]) && count < INV_CELLS; i++)
	{
		new modelid = g_CarListFull[list][i];
		if(modelid == 0 || (kind != DEALER_CARS && !Parking_IsFor(kind, modelid))) continue;
		Vehicle_ShowCell(playerid, INV_LIST_GOODS, count++, modelid, CAR_DATA[modelid][vPrice]);
	}
	for(; count < INV_CELLS; count++)
	{
		freeslot(playerid, INV_TD_FIRST_SLOT + count);
		g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][count] = g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY_VALUE][count] = 0;
	}
}

stock Dealer_ShowGoods(playerid, dealer)
{
	if(g_IdList[playerid] == INV_LIST_GOODS) return;

	DeletePVar(playerid, "mmodelid");
	DeletePVar(playerid, "ccolorid");
	Inventory_OpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
	Dealer_ShowCells(playerid, dealer);

	if(DEALERS[dealer][dlKind] == DEALER_CARS) Shop_NameTabs(playerid, "BUMPER", "SPOILER", "ROOF", "WHEEL", "SKIRT", "COLOR");
	else Shop_NameTabs(playerid);
	changebigslot(playerid, g_PlayerInfo[playerid][pSkin]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "%s", g_PlayerInfo[playerid][pName]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "_");
	Need_ShowPage(playerid);
}

// The money is taken in AddVehicleBuyCar, when the row is in the database.
stock Dealer_Buy(playerid, dealer, modelid, colour)
{
	if(g_PlayerInfo[playerid][pRCash] < CAR_DATA[modelid][vPrice])
	{
		SendClientMessage(playerid, COLOR_WARNING, "Продавец: У вас недостаточно денег для покупки");
		return;
	}
	Vehicle_PutAway(playerid);

	new query[256];
	format(query, sizeof(query), "INSERT INTO vehicles_player (Model,Owned,vColor1,vColor2,Faction,Fuel,vehicleHealth,vDate) VALUES (%i,%i,%i,%i,0,%f,%f,%i)",
		modelid, g_PlayerInfo[playerid][pID], colour, colour, CAR_DATA[modelid][vMaxFuel], 1000.0, g_Unix);
	mysql_tquery(g_SQL, query, "AddVehicleBuyCar", "iiiiiffffffii", g_PlayerInfo[playerid][pID], playerid, modelid, colour, colour,
		DEALERS[dealer][dlX], DEALERS[dealer][dlY], DEALERS[dealer][dlZ], DEALERS[dealer][dlAngle], 1000.0, CAR_DATA[modelid][vMaxFuel], g_Unix, _:Session_Get(playerid));
}

forward LoadOwnerList(playerAccountId, playerid, type, SessionToken:session);

// The kind of the parking by the type of its area, -1 if it is another area
static stock Parking_GetType(areaType)
{
	switch(areaType)
	{
		case D_GUN_AREA_TYPE_25, D_GUN_AREA_TYPE_34, D_GUN_AREA_TYPE_65: return PARKING_GARAGE;
		case D_GUN_AREA_TYPE_58, D_GUN_AREA_TYPE_66, D_GUN_AREA_TYPE_68: return PARKING_SMALL_PLANES;
		case D_GUN_AREA_TYPE_60, D_GUN_AREA_TYPE_67, D_GUN_AREA_TYPE_69: return PARKING_BIG_PLANES;
		case D_GUN_AREA_TYPE_70, D_GUN_AREA_TYPE_71, D_GUN_AREA_TYPE_72: return PARKING_HELICOPTERS;
	}
	return -1;
}

static stock Parking_GetSlots(playerid, type)
{
	new slots = g_PlayerInfo[playerid][pHangar], house = g_PlayerInfo[playerid][pHouse1];
	if(type == PARKING_GARAGE) slots = (house == -1) ? 0 : g_HouseInfo[house][hOwner_Slots]; // the house could be sold during the query
	return min(slots, INV_CELLS);
}

// The vehicles of the player that fit this parking, then its free slots; the other slots are hidden
public LoadOwnerList(playerAccountId, playerid, type, SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows, count, slots = Parking_GetSlots(playerid, type);
	cache_get_row_count(rows);
	for(new row; row < rows && count < slots; row++)
	{
		new modelid = Cache_GetInt(row, "Model");
		if(!Parking_IsFor(type, modelid)) continue;
		PlayerTextDrawSetPreviewVehicleColours(playerid, g_GuiInventory[playerid][INV_TD_FIRST_SLOT + count], Cache_GetInt(row, "vColor1"), Cache_GetInt(row, "vColor2"));
		Vehicle_ShowCell(playerid, INV_LIST_PARKING, count, modelid, Cache_GetInt(row, "ID"));
		count++;
	}
	for(new cell = count; cell < INV_CELLS; cell++)
	{
		if(cell < slots) freeslot(playerid, INV_TD_FIRST_SLOT + cell);
		else PlayerTextDrawHide(playerid, g_GuiInventory[playerid][INV_TD_FIRST_SLOT + cell]);
		g_InventorySlotObject[playerid][INV_LIST_PARKING][SLOT_INVENTORY][cell] = g_InventorySlotObject[playerid][INV_LIST_PARKING][SLOT_INVENTORY_VALUE][cell] = 0;
	}
	return 1;
}

// The button PARK of the inventory
stock LoadParkingMenu(playerid)
{
	if(g_OldListOver[playerid] == INV_LIST_PARKING || g_IdList[playerid] != INV_LIST_PLAYER) return 1;

	new areaid = g_PlayerAreaID[playerid], type = PARKING_GARAGE;
	if(areaid == -1)
	{
		if(g_PlayerInfo[playerid][pHouse1] == -1) return 1;
	}
	else
	{
		type = Parking_GetType(g_AreaType[areaid]);
		if(type == -1) return 1;
		if(type == PARKING_GARAGE)
		{
			if(g_HouseInfo[g_AreaId[areaid]][hOwned] != g_PlayerInfo[playerid][pID]) return 1;
		}
		else if(g_PlayerInfo[playerid][pHangar] <= 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] [Аэропорт] Этот ангар не пренадлежит вам, вы можете приобрести его на въезде в Аэропорт");
	}
	if(g_Unix < g_FloodEnterExit[playerid]) return 1;
	g_FloodEnterExit[playerid] = g_Unix + 1;

	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	Inventory_UnselectLeft(playerid);
	SetDefaultTD(playerid);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_USE], "_");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_GIVE], "_");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_DROP], "_");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_INFO], "_");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_DELETE], "_");
	PlayerTextDrawBoxColour(playerid, g_GuiInventory[playerid][INV_TD_PARK], PRESS_BUTTON);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_PARK]);
	g_IdList[playerid] = g_OldListOver[playerid] = INV_LIST_PARKING;

	new query[124];
	format(query, sizeof(query), "SELECT * FROM `vehicles_player` WHERE `Owned`=%d ORDER BY `vehicles_player`.`Model` DESC", g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "LoadOwnerList", "iiii", g_PlayerInfo[playerid][pID], playerid, type, _:Session_Get(playerid));
	return 1;
}

// Groups the models by class for the dealerships.
stock VehicleShop_FillLists()
{
	new count[sizeof(g_CarListFull)];
	for(new i = 400; i < sizeof(CAR_DATA); i++)
	{
		new class = CAR_DATA[i][vClass];
		if(!(0 <= class < sizeof(g_CarListFull)) || count[class] >= sizeof(g_CarListFull[])) continue;
		g_CarListFull[class][count[class]++] = i;
	}
}
