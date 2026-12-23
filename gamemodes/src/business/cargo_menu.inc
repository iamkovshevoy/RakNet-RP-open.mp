#if defined _business_cargo_menu_included
	#endinput
#endif
#define _business_cargo_menu_included

// The LOAD / UNLOAD menu: fuel stations, the trucker's warehouses, unloading at a business and at the docks.

enum
{
	CARGO_LIST_LOAD = 1, // values of g_LoadList
	CARGO_LIST_UNLOAD
};

const CARGO_MAX_LOAD = 10; // of one item at a time

enum // the buttons in g_GuiLoadmenu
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
};

static const GAS_STATION_ITEMS[] = {502, 201, 504}; // fuel for the tank, canister, item 504
static const GAS_STATION_ITEMS_ON_FOOT[] = {201, 504};

enum CargoPlaceEnum
{
	cAreaType,
	cLoadItem, // 0 - nothing to load
	cLoadPrice,
	cLoadStock, // index in g_LoadingStock, -1 - endless
	cLoadStockName[16],
	cUnloadBox, // 0 - nothing to unload
	cUnloadLoose, // the same cargo not packed by a trucker, 0 - none
	cUnloadName[24]
};

static const CARGO_PLACES[][CargoPlaceEnum] =
{
	// fuel station: what it sells and the prices are in Cargo_GetLoadItem, Cargo_GetLoadPrice, Cargo_GetUnloadPrice
	{D_GUN_AREA_TYPE_6, 0, 0, -1, "", 502, 0, "Бочек с Бензином"},
	{D_GUN_AREA_TYPE_10, 0, 0, -1, "", 567, 35, "Коробок с Продуктами"}, // business
	{D_GUN_AREA_TYPE_35, 502, 2, -1, "", 0, 0, ""}, // oil refinery
	{D_GUN_AREA_TYPE_36, 567, 2, STOCK_FOOD, "продуктов", 0, 0, ""}, // food factory
	{D_GUN_AREA_TYPE_37, 0, 0, -1, "", 568, 22, "Древесины"}, // timber warehouse
	{D_GUN_AREA_TYPE_38, 503, 2, -1, "", 569, 23, "Руды"}, // metal warehouse
	{D_GUN_AREA_TYPE_39, 0, 0, -1, "", 503, 0, "Детали оружия"}, // arms warehouse
	{D_GUN_AREA_TYPE_40, 569, ORE_LOAD_PRICE, STOCK_ORE, "руды", 0, 0, ""}, // mine
	{D_GUN_AREA_TYPE_41, 568, WOOD_LOAD_PRICE, STOCK_WOOD, "древесины", 0, 0, ""} // sawmill
};

// Changes the stock of a warehouse and the sign that shows it.
stock Stock_Change(stockIndex, amount)
{
	g_LoadingStock[stockIndex] += amount;
	if(g_LoadingStock[stockIndex] < 0) g_LoadingStock[stockIndex] = 0;

	new text[150], left = g_LoadingStock[stockIndex], object;
	switch(stockIndex)
	{
		case STOCK_ORE:
		{
			format(text,sizeof(text),"{92000a}Переработанная руда:\nНа складе:\n %i кг\nЦена за 1кг: %i$",left,ORE_LOAD_PRICE);
			UpdateDynamic3DTextLabelText(g_MetalLabel, COLOR_NEON_STAGE_2, text);
			return;
		}
		case STOCK_WOOD:
		{
			object = g_ObjectsText[0];
			format(text,sizeof(text),"ПОКУПКА/ПРОДАЖА ДРЕВЕСИНЫ\nДров на складе: %i кг\nВывоз: цена 1кг: %i$\nЦена за 10 древесины: %i$",left,WOOD_LOAD_PRICE,10 * ORE_PRICE);
		}
		case STOCK_FOOD:
		{
			object = g_ObjectsText[4];
			format(text,sizeof(text),"Упаковано: {e5e5ff}%i коробок",left);
		}
		case STOCK_WEAPON_PARTS:
		{
			object = g_ObjectsText[5];
			format(text,sizeof(text),"Деталей для сборки: {e5e5ff}%i",left);
		}
		case STOCK_BARGE_WEAPONS:
		{
			object = g_ObjectsText[6];
			format(text,sizeof(text),"{000000}Оружия на борту\n{e5e5ff}%i",left);
		}
	}
	SetDynamicObjectMaterialText(object,0,text,OBJECT_MATERIAL_SIZE_512x256,"Tahoma",24,1,COLOR_WHITE,0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
}

// The signs of the warehouses. Stock_Change writes the texts that depend on the stock.
stock Stock_CreateSigns()
{
	g_ObjectsText[0] = CreateDynamicObject(19371, -439.5039978, -59.87200165, 60.2179985, 0.0, 0.0, 10.0, -1, -1, -1, 600.0, 600.0);
	g_ObjectsText[1] = CreateDynamicObject(19371, 335.0570068, 1124.4399414, 1085.1290283, 0.0, 0.0, 0.0, -1, -1, -1, 600.0, 600.0);
	g_ObjectsText[2] = CreateDynamicObject(19371, 581.0499878, 865.6069946, -42.8329999, 0.0, 0.0, 270.0, -1, -1, -1, 600.0, 600.0);
	g_ObjectsText[3] = CreateDynamicObject(19371, -123.84375, -312.6748047, 3.6150001, 0.0, 0.0, 270.0, -1, -1, -1, 600.0, 600.0);
	g_ObjectsText[4] = CreateDynamicObject(19371, 2568.727539, -1290.234741, 1045.155151, 0.0, 0.0, 29.800006, 2, 2, -1, 600.0, 600.0);
	g_ObjectsText[5] = CreateDynamicObject(19371, 2568.727539, -1290.234741, 1045.155151, 0.0, 0.0, 29.800006, 3, 2, -1, 600.0, 600.0);
	g_ObjectsText[6] = CreateDynamicObject(19374, -1377.9820557, 1486.0889893, 12.1140003, 0.0, 0.0, 270.0);
	g_MetalLabel = CreateDynamic3DTextLabel(" ",COLOR_NEON_STAGE_2,373.4055,850.4127,19.9617,30.0,INVALID_PLAYER_ID,INVALID_VEHICLE_ID,0,0,0,-1,30.0);

	new text[150];
	format(text,sizeof(text),"ПОКУПКА\nТравка лёгкая: %i$\nТравка тяжёлая %i$",5,10);
	SetDynamicObjectMaterialText(g_ObjectsText[1],0,text,OBJECT_MATERIAL_SIZE_512x256,"Tahoma",24,1,COLOR_WHITE,0,OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	format(text,sizeof(text),"ПОКУПКА РУДЫ\n\nЦена за 10 руды: %i$",10 * ORE_PRICE);
	SetDynamicObjectMaterialText(g_ObjectsText[2],0,text,OBJECT_MATERIAL_SIZE_512x256,"Tahoma",20,1,COLOR_WHITE,0,OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	format(text,sizeof(text),"ПОКУПКА ПРОДУКТОВ\n\nЦена за 10 упаковок: %i$",10 * ORE_PRICE);
	SetDynamicObjectMaterialText(g_ObjectsText[3],0,text,OBJECT_MATERIAL_SIZE_512x256,"Tahoma",20,1,COLOR_WHITE,0,OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
}

// The stock starts anew with the server.
stock Stock_Init()
{
	Stock_CreateSigns();
	Stock_Change(STOCK_FOOD, 10000);
	Stock_Change(STOCK_BARGE_WEAPONS, 20);
	Stock_Change(STOCK_WEAPON_PARTS, 20);
	Stock_Change(STOCK_WOOD, 10000);
	Stock_Change(STOCK_ORE, 10000);

	print("Результат загрузки РАБОЧИХ СКЛАДОВ:");
	printf("[Продуктовый завод] Упаковано: %i кг",g_LoadingStock[STOCK_FOOD]);
	printf("[Баржа] Оружия на борту: %i шт",g_LoadingStock[STOCK_BARGE_WEAPONS]);
	printf("[КАСС] На складе: %i шт",g_LoadingStock[STOCK_WEAPON_PARTS]);
	printf("[Лесопилка] На складе: %i кг",g_LoadingStock[STOCK_WOOD]);
	printf("[Шахта] На складе: %i кг",g_LoadingStock[STOCK_ORE]);
}

stock ShowMinMenuBuy(playerid,shopItem,price,value,listid)
{
	new bool:loading = (listid == CARGO_LIST_LOAD);
	g_IdVehicleinv[playerid] = GetPlayerVehicleID(playerid);
	g_LoadIndex[playerid] = 0;
	g_LoadList[playerid] = listid;

	Cargo_SetValue(playerid, value, price);
	Cargo_SetPreview(playerid, shopItem);

	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD], loading ? PRESS_BUTTON : BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD],"LOAD");
	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD], loading ? BOX_COLOR_ON_OVER_GLOBAL : PRESS_BUTTON);
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD],"UNLOAD");
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_ACCEPT], loading ? "LOAD" : "UNLOAD");
	for(new i; i < sizeof(g_GuiLoadmenu[]); i++) PlayerTextDrawShow(playerid,g_GuiLoadmenu[playerid][i]);

	Dialog_Hide(playerid);
	g_Showerbuy[playerid] = 1;
	SelectTextDraw(playerid,SLOT_HIGHLIGHT);
	return 1;
}

stock HidePlayerBuy(playerid, bool:cancel_select = true)
{
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_PRICE],"amount: 0~n~price: 0$");
	for(new i; i < sizeof(g_GuiLoadmenu[]); i++) PlayerTextDrawHide(playerid,g_GuiLoadmenu[playerid][i]);

	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD], BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD], BOX_COLOR_ON_OVER_GLOBAL);

	if(cancel_select) CancelSelectTextDraw(playerid);
	g_LoadValue[playerid] = g_LoadIndex[playerid] = g_LoadList[playerid] = g_Showerbuy[playerid] = 0;
	g_IdVehicleinv[playerid] = -1;
	Dialog_Hide(playerid);
	return 1;
}

// Unloading at the docks: all that there is of the item, the amount is not chosen
stock ShowPlayerUnloadMenu_GET(playerid, vehicleid, item)
{
	new const BUTTONS[] = {0, CARGO_TD_ITEM, CARGO_TD_ACCEPT, CARGO_TD_CLOSE, CARGO_TD_PRICE, 9, CARGO_TD_TAB_UNLOAD, CARGO_TD_TAB_LOAD};
	new value;
	for(new c; c < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; c++)
	{
		if(g_VehicleInfo[vehicleid][Inventory_Car][c] == item) value += g_VehicleInfo[vehicleid][Inventory_Car_Value][c];
	}
	if(value == 0) return SendClientMessage(playerid, COLOR_WHITE, "[Разгрузка] '%s' не найдено в багажнике", ITEM_NAMES[item][itemName]);

	Cargo_SetValue(playerid, value, ITEM_INFO[item][sellPrice]);
	Cargo_SetPreview(playerid, item);
	PlayerTextDrawSetString(playerid, g_GuiLoadmenu[playerid][CARGO_TD_ACCEPT], "UNLOAD");
	PlayerTextDrawBoxColour(playerid, g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD], PRESS_BUTTON);
	PlayerTextDrawBoxColour(playerid, g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD], BOX_COLOR_ON_OVER_GLOBAL);
	for(new i; i < sizeof(BUTTONS); i++) PlayerTextDrawShow(playerid, g_GuiLoadmenu[playerid][BUTTONS[i]]);

	g_IdVehicleinv[playerid] = vehicleid;
	g_LoadList[playerid] = CARGO_LIST_UNLOAD;
	g_LoadIndex[playerid] = g_LoadValue[playerid] = -1;
	g_Showerbuy[playerid] = 1;
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);
	return 1;
}

// The key that opens the menu in a loading area. Returns 0 if there is nothing to open here.
stock Cargo_Open(playerid)
{
	new place = Cargo_FindPlace(playerid);
	if(place == -1) return 0;

	new PLAYER_STATE:playerState = GetPlayerState(playerid), vehicleid = GetPlayerVehicleID(playerid), id = g_AreaId[g_PlayerAreaID[playerid]];
	if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_6)
	{
		if(playerState != PLAYER_STATE_ONFOOT && playerState != PLAYER_STATE_DRIVER) return 0;
		if(g_GasStationInfo[id][b2Owned] == -1)
		{
			callcmd::buybizf(playerid);
			return 1;
		}
		if(playerState == PLAYER_STATE_DRIVER && Cargo_IsTrunkBusy(playerid, vehicleid)) return 1;
		g_LoadIndex[playerid] = 0;
		return ShowMinMenuBuy(playerid,Cargo_GetLoadItem(playerid, place),0,0,CARGO_LIST_LOAD);
	}
	if(CARGO_PLACES[place][cLoadItem] != 0)
	{
		if(Cargo_IsTrucker(playerid, vehicleid) && !Cargo_IsTrunkBusy(playerid, vehicleid)) ShowMinMenuBuy(playerid,CARGO_PLACES[place][cLoadItem],0,0,CARGO_LIST_LOAD);
		return 1;
	}
	if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_10 && g_BusinessInfo[id][bOwned] == -1) return SendClientMessage(playerid, COLOR_WARNING,"[!] Бизнес не работает");
	if(playerState != PLAYER_STATE_DRIVER) return 0;
	if(!Cargo_IsTrunkBusy(playerid, vehicleid)) Cargo_OpenUnload(playerid, place, vehicleid);
	return 1;
}

// Returns 0 if the textdraw is not a button of this menu.
stock Cargo_OnClick(playerid, PlayerText:playertextid)
{
	new button = CARGO_TD_ITEM;
	while(g_GuiLoadmenu[playerid][button] != playertextid)
	{
		if(++button >= sizeof(g_GuiLoadmenu[])) return 0;
	}
	if(button == CARGO_TD_CLOSE) return HidePlayerBuy(playerid);

	if(g_PlayerAreaID[playerid] == -1) return 1;
	if(button == CARGO_TD_ACCEPT && g_LoadList[playerid] == CARGO_LIST_UNLOAD && g_AreaType[g_PlayerAreaID[playerid]] == D_GUN_AREA_TYPE_42)
	{
		DB_UnloadItems(playerid,GetPlayerVehicleID(playerid),ITEM_INFO[701][sellPrice],701);
		return 1;
	}
	new place = Cargo_FindPlace(playerid);
	if(place == -1) return 1;

	new bool:loading = (g_LoadList[playerid] == CARGO_LIST_LOAD);
	if(!loading && g_LoadList[playerid] != CARGO_LIST_UNLOAD) return 1;
	switch(button)
	{
		case CARGO_TD_PLUS: Cargo_ChangeValue(playerid, place, 1);
		case CARGO_TD_MINUS: Cargo_ChangeValue(playerid, place, -1);
		case CARGO_TD_NEXT: Cargo_ChangeItem(playerid, place, 1);
		case CARGO_TD_PREVIOUS: Cargo_ChangeItem(playerid, place, -1);
		case CARGO_TD_ACCEPT:
		{
			if(g_LoadValue[playerid] <= 0) return 1;
			if(!loading) Cargo_Unload(playerid, place);
			else if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_6) Cargo_BuyAtGasStation(playerid, place);
			else Cargo_Load(playerid, place);
		}
		case CARGO_TD_TAB_UNLOAD:
		{
			new vehicleid = GetPlayerVehicleID(playerid);
			if(!loading || CARGO_PLACES[place][cUnloadBox] == 0 || !Cargo_IsTrucker(playerid, vehicleid)) return 1;
			if(!Cargo_IsTrunkBusy(playerid, vehicleid)) Cargo_OpenUnload(playerid, place, vehicleid);
		}
		case CARGO_TD_TAB_LOAD:
		{
			if(!loading) Cargo_OpenLoad(playerid, place);
		}
	}
	return 1;
}

static stock Cargo_FindPlace(playerid)
{
	if(g_PlayerAreaID[playerid] == -1) return -1;
	new areaType = g_AreaType[g_PlayerAreaID[playerid]];
	for(new i; i < sizeof(CARGO_PLACES); i++)
	{
		if(CARGO_PLACES[i][cAreaType] == areaType) return i;
	}
	return -1;
}

static stock Cargo_IsTrucker(playerid, vehicleid)
{
	return GetPlayerState(playerid) == PLAYER_STATE_DRIVER && g_VehicleInfo[vehicleid][Faction] == 38 && g_PlayerInfo[playerid][pJob] == 4;
}

static stock Cargo_IsTrunkBusy(playerid, vehicleid)
{
	foreach(new i: Player)
	{
		if(i != playerid && g_IdVehicleinv[i] == vehicleid)
		{
			SendClientMessage(playerid, COLOR_WARNING,"[!] Один из игроков уже использует багажник транспорта");
			return 1;
		}
	}
	return 0;
}

static stock Cargo_CanUnload(place, item)
{
	return item != 0 && (item == CARGO_PLACES[place][cUnloadBox] || item == CARGO_PLACES[place][cUnloadLoose]);
}

static stock Cargo_GetLoadItem(playerid, place)
{
	if(CARGO_PLACES[place][cAreaType] != D_GUN_AREA_TYPE_6) return CARGO_PLACES[place][cLoadItem];
	return GetPlayerState(playerid) == PLAYER_STATE_DRIVER ? GAS_STATION_ITEMS[g_LoadIndex[playerid]] : GAS_STATION_ITEMS_ON_FOOT[g_LoadIndex[playerid]];
}

static stock Cargo_GetLoadPrice(playerid, place)
{
	if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_6) return g_GasStationInfo[g_AreaId[g_PlayerAreaID[playerid]]][b2FuelPrice];
	return CARGO_PLACES[place][cLoadPrice];
}

static stock Cargo_GetUnloadPrice(playerid, place, item)
{
	switch(CARGO_PLACES[place][cAreaType])
	{
		case D_GUN_AREA_TYPE_6: return g_GasStationInfo[g_AreaId[g_PlayerAreaID[playerid]]][b2PurchasePrice];
		case D_GUN_AREA_TYPE_10: return g_BusinessInfo[g_AreaId[g_PlayerAreaID[playerid]]][bEnterProdPrice];
	}
	return ITEM_INFO[item][sellPrice];
}

static stock Cargo_SetValue(playerid, value, price)
{
	g_LoadValue[playerid] = value;
	new priceText[50];
	format(priceText, sizeof(priceText),"amount: %i~n~price: %i$",value,value*price);
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_PRICE], "%s", priceText);
}

static stock Cargo_SetPreview(playerid, item)
{
	PlayerTextDrawSetPreviewModel(playerid,g_GuiLoadmenu[playerid][CARGO_TD_ITEM], ITEM_INFO[item][Objectid]);
	PlayerTextDrawSetPreviewRot(playerid,g_GuiLoadmenu[playerid][CARGO_TD_ITEM], ITEM_INFO[item][coords_x],ITEM_INFO[item][coords_y],ITEM_INFO[item][coords_z],ITEM_INFO[item][coords_r]);
	PlayerTextDrawShow(playerid, g_GuiLoadmenu[playerid][CARGO_TD_ITEM]);
}

// The amount goes round: after the greatest comes 0 and back.
static stock Cargo_ChangeValue(playerid, place, step)
{
	new maxValue = CARGO_MAX_LOAD, price;
	if(g_LoadList[playerid] == CARGO_LIST_LOAD) price = Cargo_GetLoadPrice(playerid, place);
	else
	{
		new vehicleid = GetPlayerVehicleID(playerid), slot = g_LoadIndex[playerid];
		maxValue = g_VehicleInfo[vehicleid][Inventory_Car_Value][slot];
		price = Cargo_GetUnloadPrice(playerid, place, g_VehicleInfo[vehicleid][Inventory_Car][slot]);
	}

	new value = g_LoadValue[playerid] + step;
	if(value > maxValue) value = 0;
	else if(value < 0) value = maxValue;
	Cargo_SetValue(playerid, value, price);
}

static stock Cargo_ChangeItem(playerid, place, step)
{
	if(g_LoadList[playerid] == CARGO_LIST_LOAD)
	{
		new count = 1;
		if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_6) count = GetPlayerState(playerid) == PLAYER_STATE_DRIVER ? sizeof(GAS_STATION_ITEMS) : sizeof(GAS_STATION_ITEMS_ON_FOOT);
		g_LoadIndex[playerid] = (g_LoadIndex[playerid] + step + count) % count;
		Cargo_SetValue(playerid, 0, 0);
		Cargo_SetPreview(playerid, Cargo_GetLoadItem(playerid, place));
		return;
	}

	new vehicleid = GetPlayerVehicleID(playerid);
	for(new c = g_LoadIndex[playerid] + step; 0 <= c < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; c += step)
	{
		if(!Cargo_CanUnload(place, g_VehicleInfo[vehicleid][Inventory_Car][c])) continue;
		g_LoadIndex[playerid] = c;
		Cargo_SetValue(playerid, 0, 0);
		Cargo_SetPreview(playerid, g_VehicleInfo[vehicleid][Inventory_Car][c]);
		return;
	}
}

static stock Cargo_OpenLoad(playerid, place)
{
	if(CARGO_PLACES[place][cAreaType] == D_GUN_AREA_TYPE_6)
	{
		if(g_GasStationInfo[g_AreaId[g_PlayerAreaID[playerid]]][b2Owned] == -1)
		{
			callcmd::buybizf(playerid);
			return;
		}
	}
	else if(CARGO_PLACES[place][cLoadItem] == 0) return;

	g_LoadList[playerid] = CARGO_LIST_LOAD;
	g_LoadIndex[playerid] = 0;
	Cargo_SetValue(playerid, 0, 0);
	Cargo_SetPreview(playerid, Cargo_GetLoadItem(playerid, place));
	PlayerTextDrawSetString(playerid,g_GuiLoadmenu[playerid][CARGO_TD_ACCEPT],"LOAD");
	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD], PRESS_BUTTON);
	PlayerTextDrawBoxColour(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD], BOX_COLOR_ON_OVER_GLOBAL);
	PlayerTextDrawShow(playerid,g_GuiLoadmenu[playerid][CARGO_TD_ACCEPT]);
	PlayerTextDrawShow(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_UNLOAD]);
	PlayerTextDrawShow(playerid,g_GuiLoadmenu[playerid][CARGO_TD_TAB_LOAD]);
}

// Shows the first slot of the trunk with the cargo of this place.
static stock Cargo_ShowUnload(playerid, place, vehicleid)
{
	for(new c; c < CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots]; c++)
	{
		new item = g_VehicleInfo[vehicleid][Inventory_Car][c];
		if(!Cargo_CanUnload(place, item)) continue;
		ShowMinMenuBuy(playerid,CARGO_PLACES[place][cUnloadBox],Cargo_GetUnloadPrice(playerid, place, item),g_VehicleInfo[vehicleid][Inventory_Car_Value][c],CARGO_LIST_UNLOAD);
		g_LoadIndex[playerid] = c; // after ShowMinMenuBuy, it resets the slot
		return 1;
	}
	return 0;
}

static stock Cargo_OpenUnload(playerid, place, vehicleid)
{
	if(!Cargo_ShowUnload(playerid, place, vehicleid)) SendClientMessage(playerid, COLOR_WHITE, "[Разгрузка] В багажнике нет '%s'", CARGO_PLACES[place][cUnloadName]);
}

static stock Cargo_Load(playerid, place)
{
	new value = g_LoadValue[playerid], item = CARGO_PLACES[place][cLoadItem], cost = value * CARGO_PLACES[place][cLoadPrice], stockIndex = CARGO_PLACES[place][cLoadStock];
	if(item == 0) return 1;
	if(g_PlayerInfo[playerid][pRCash] < cost) return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас не достаточно денег");

	new vehicleid = GetPlayerVehicleID(playerid);
	if(!HasVehicleSpace(vehicleid))
	{
		HidePlayerBuy(playerid);
		return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Столько не поместится в транспорт");
	}
	if(stockIndex != -1 && g_LoadingStock[stockIndex] < value) return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "На складе нет столько %s", CARGO_PLACES[place][cLoadStockName]);
	if(!LOAD_Vehicle(vehicleid,item,value)) return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Нет свободного места в багажнике");
	ShowMessageTD(playerid,"+",1,item,value);
	GivePlayerMoney_J(playerid, -cost);
	if(stockIndex != -1) Stock_Change(stockIndex, -value);
	return 1;
}

static stock Cargo_BuyAtGasStation(playerid, place)
{
	new id = g_AreaId[g_PlayerAreaID[playerid]], value = g_LoadValue[playerid], item = Cargo_GetLoadItem(playerid, place), cost = value * g_GasStationInfo[id][b2FuelPrice];
	new bool:usesFuel = (item != 504);
	if(g_GasStationInfo[id][b2Owned] == -1) return SendClientMessage(playerid, COLOR_WARNING,"[!] Автозаправка не работает");
	if(g_PlayerInfo[playerid][pRCash] < cost) return SendClientMessage(playerid, COLOR_WARNING,"[!] У вас не достаточно денег");
	if(usesFuel && g_GasStationInfo[id][b2FuelAmount] < value) return SendClientMessage(playerid, COLOR_WARNING,"[!] На этой азс нет столько бензина");

	if(item == 502) // straight into the tank
	{
		new vehicleid = GetPlayerVehicleID(playerid), model = g_VehicleInfo[vehicleid][Model];
		if(CAR_DATA[model][vFuelDrop] == 0) return SendClientMessage(playerid, COLOR_WARNING,"[!] Это транспортное средство не имеет бензобака");
		if(g_VehicleInfo[vehicleid][Fuel] + value > CAR_DATA[model][vMaxFuel]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Столько не поместится, вместимость бака %0.0f л", CAR_DATA[model][vMaxFuel]);

		g_VehicleInfo[vehicleid][Engine] = g_VehicleInfo[vehicleid][Lights] = 0;
		Vehicle_ApplyParams(vehicleid);
		ShowMessageTD(playerid,"~w~Re-Fueling Vehicle, please wait",0,0,0);
		g_VehicleInfo[vehicleid][Fuel] += value;
	}
	else
	{
		if(!GiveInventory(playerid,value,item)) return 1;
		ShowMessageTD(playerid,"+",1,item,value);
	}

	if(usesFuel) g_GasStationInfo[id][b2FuelAmount] -= value;
	g_GasStationInfo[id][b2Cash] += cost;
	GivePlayerMoney_J(playerid,-cost);
	Cargo_SaveGasStation(id);
	return 1;
}

static stock Cargo_SaveGasStation(id)
{
	new stationQuery[120];
	format(stationQuery,sizeof(stationQuery),"UPDATE bizzes_zapravki SET Cash=%i,b2ObKolicestvo=%i WHERE id=%i",g_GasStationInfo[id][b2Cash],g_GasStationInfo[id][b2FuelAmount],g_GasStationInfo[id][b2id]);
	mysql_tquery(g_SQL, stationQuery, "", "");
}

static stock Cargo_Unload(playerid, place)
{
	new vehicleid = GetPlayerVehicleID(playerid), slot = g_LoadIndex[playerid], value = g_LoadValue[playerid], id = g_AreaId[g_PlayerAreaID[playerid]];
	new item = g_VehicleInfo[vehicleid][Inventory_Car][slot];
	if(!Cargo_CanUnload(place, item) || value > g_VehicleInfo[vehicleid][Inventory_Car_Value][slot]) return 1;

	new cost = value * Cargo_GetUnloadPrice(playerid, place, item);
	switch(CARGO_PLACES[place][cAreaType])
	{
		case D_GUN_AREA_TYPE_6:
		{
			if(g_GasStationInfo[id][b2FuelAmount] + value > g_GasStationInfo[id][b2MaxFuel]) return SendClientMessage(playerid, COLOR_WARNING,"[!] Столько не поместится в АЗС");
			if(g_GasStationInfo[id][b2Cash] - cost < 2000) return SendClientMessage(playerid, COLOR_WARNING,"[!] Недостаточно средств на счету бизнеса");
			g_GasStationInfo[id][b2FuelAmount] += value;
			g_GasStationInfo[id][b2Cash] -= cost;
			Cargo_SaveGasStation(id);
		}
		case D_GUN_AREA_TYPE_10:
		{
			if(g_BusinessInfo[id][bProducts] + value > g_BusinessInfo[id][bMaxProducts]) return SendClientMessage(playerid, COLOR_WARNING,"[!] Столько не поместится в Бизнес");
			if(g_BusinessInfo[id][bCash] - cost < 2000) return SendClientMessage(playerid, COLOR_WARNING,"[!] Недостаточно средств на счету бизнеса");
			g_BusinessInfo[id][bProducts] += value;
			g_BusinessInfo[id][bCash] -= cost;
			Business_SaveStock(id);
		}
		case D_GUN_AREA_TYPE_39: Stock_Change(STOCK_WEAPON_PARTS, value);
	}

	g_VehicleInfo[vehicleid][Inventory_Car_Value][slot] -= value;
	if(g_VehicleInfo[vehicleid][Inventory_Car_Value][slot] <= 0) g_VehicleInfo[vehicleid][Inventory_Car][slot] = 0;
	GivePlayerMoney_J(playerid,cost);

	if(!Cargo_ShowUnload(playerid, place, vehicleid)) HidePlayerBuy(playerid);
	return 1;
}
