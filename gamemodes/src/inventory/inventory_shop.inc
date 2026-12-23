#if defined _inventory_inventory_shop_included
	#endinput
#endif
#define _inventory_inventory_shop_included

// Shops in the inventory window: the BUY button, the pages of goods and the offers for what was clicked.

// The names of the six tabs of a shop, "_" hides a tab.
stock Shop_NameTabs(playerid, const use[] = "_", const give[] = "_", const drop[] = "_", const info[] = "_", const park[] = "_", const remove[] = "_")
{
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_USE], "%s", use);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_GIVE], "%s", give);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_DROP], "%s", drop);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_INFO], "%s", info);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_PARK], "%s", park);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_DELETE], "%s", remove);
}

// Without an item the cell becomes empty, so that goods of the previous shop do not stay in it.
static stock Shop_SetCell(playerid, cell, item = 0, price = 0)
{
	new list = g_IdList[playerid], id = INV_TD_FIRST_SLOT + cell;
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] = item;
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] = item ? price : 0;

	PlayerTextDrawFont(playerid, g_GuiInventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
	PlayerTextDrawColour(playerid, g_GuiInventory[playerid][id], -1);
	if(item) Inventory_ShowItem(playerid, id, item);
	else freeslot(playerid, id);
}

// Goods with their own prices: weapons, drugs, tuning.
static stock Shop_ShowGoods(playerid, const goods[][2], count)
{
	for(new i; i < INV_CELLS; i++)
	{
		if(i < count) Shop_SetCell(playerid, i, goods[i][0], goods[i][1]);
		else Shop_SetCell(playerid, i);
	}
}

// Goods at the price from the item list.
static stock Shop_ShowItems(playerid, const goods[], count, markup = 0)
{
	for(new i; i < INV_CELLS; i++)
	{
		if(i < count) Shop_SetCell(playerid, i, goods[i], ITEM_INFO[goods[i]][buyPrice] + markup);
		else Shop_SetCell(playerid, i);
	}
}

static stock Shop_ShowSkins(playerid, const goods[], count)
{
	for(new i; i < INV_CELLS; i++)
	{
		if(i < count && goods[i]) Shop_SetCell(playerid, i, goods[i], SKIN_DATA[GetItemSkin(goods[i])][sPrice]);
		else Shop_SetCell(playerid, i);
	}
}

// Clothes for the sex of the player
static stock Shop_OpenClothes(playerid, shop)
{
	if(g_IdList[playerid] == INV_LIST_GOODS) return;

	Inventory_OpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
	Shop_NameTabs(playerid);
	for(new i; i < INV_CELLS; i++)
	{
		new const skin = g_PlayerInfo[playerid][pSex] == 1 ? g_SkinShopListM[shop][i] : g_SkinShopListF[shop][i];
		if(skin > 0) Shop_SetCell(playerid, i, GetSkinItem(skin), SKIN_DATA[skin][sPrice]);
		else Shop_SetCell(playerid, i);
	}
}

// All the colours. With the item the cell sells a can of the paint, without it the colour itself is the goods.
static stock Shop_ShowColours(playerid, item = 0)
{
	for(new i; i < INV_CELLS; i++)
	{
		new id = INV_TD_FIRST_SLOT + i, colour = VEHICLE_COLOURS_TABLE_RGBA[i][0];
		PlayerTextDrawFont(playerid, g_GuiInventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
		PlayerTextDrawColour(playerid, g_GuiInventory[playerid][id], -1);
		PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][id], VEHICLE_COLOURS_TABLE_RGBA[i][1]);
		PlayerTextDrawSetPreviewModel(playerid, g_GuiInventory[playerid][id], 365);
		PlayerTextDrawSetPreviewRot(playerid, g_GuiInventory[playerid][id], 0.0, 0.0, 0.0, 0.4);
		PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);

		g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][i] = item ? item : colour;
		g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY_VALUE][i] = colour;
	}
}

static stock Shop_OpenBusiness(playerid, business)
{
	if(g_BusinessInfo[business][bOwned] <= -1) return;

	g_IdBiz[playerid] = business;
	Inventory_OpenPage(playerid, INV_LIST_SHOP, INV_TD_BUY);
	Shop_NameTabs(playerid);

	new markup = g_BusinessInfo[business][bPriceProd];
	switch(g_BusinessInfo[business][bClass])
	{
		case 0: Shop_ShowItems(playerid, BUY_BURGER, sizeof(BUY_BURGER), markup);
		case 1: Shop_ShowItems(playerid, BUY_PIZZA, sizeof(BUY_PIZZA), markup);
		case 2: Shop_ShowItems(playerid, BUY_SALAD, sizeof(BUY_SALAD), markup);
		case 3: Shop_ShowItems(playerid, BUY_24ON7, sizeof(BUY_24ON7), markup);
		case 4: Shop_ShowItems(playerid, BUY_BAR, sizeof(BUY_BAR), markup);
		case 5..10: Shop_ShowItems(playerid, BUY_FARM, sizeof(BUY_FARM), markup);
	}
}

// The BUY button.
stock Shop_OnBuyButton(playerid)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] >= INV_LIST_SHOP) return;
	if(g_IdSlot[playerid] != -1)
	{
		Inventory_ShowColour(playerid, g_IdSlot[playerid], BOX_BACKGROUND_COLOR);
		g_IdSlot[playerid] = -1;
	}

	new os = g_PlayerAreaID[playerid];
	switch(os == -1 ? 0 : g_AreaType[os])
	{
		case D_GUN_AREA_TYPE_43:
		{
			Inventory_OpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
			Shop_NameTabs(playerid, "OTHER", "PISTOLS", "MP5", "SHOTGUN", "MACHINE", "ARMOUR");
			Shop_ShowGoods(playerid, GUN_MAG_HANDS, sizeof(GUN_MAG_HANDS));
		}
		case D_GUN_AREA_TYPE_51:
		{
			Inventory_OpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
			Shop_NameTabs(playerid);
			Shop_ShowGoods(playerid, DRUG_DEN, sizeof(DRUG_DEN));
		}
		case D_GUN_AREA_TYPE_48:
		{
			Inventory_OpenPage(playerid, INV_LIST_SHOP, INV_TD_BUY);
			Shop_NameTabs(playerid);
			Shop_ShowItems(playerid, BUY_CASINO, sizeof(BUY_CASINO), 50);
		}
		case D_GUN_AREA_TYPE_52, D_GUN_AREA_TYPE_64: // the state warehouse
		{
			Inventory_OpenPage(playerid, INV_LIST_GOODS, INV_TD_BUY);
			Shop_NameTabs(playerid, "SKINS", "ITEMS");
			Shop_ShowGoods(playerid, STATE_WAREHOUSE, sizeof(STATE_WAREHOUSE));
		}
		case D_GUN_AREA_TYPE_33, D_GUN_AREA_TYPE_9: Shop_OpenBusiness(playerid, g_AreaId[os]);

		case D_GUN_AREA_TYPE_49: Shop_OpenClothes(playerid, 0);
		case D_GUN_AREA_TYPE_56: Shop_OpenClothes(playerid, 1);
		case D_GUN_AREA_TYPE_50: Shop_OpenClothes(playerid, 2);
		case D_GUN_AREA_TYPE_57: Shop_OpenClothes(playerid, 3);

		default:
		{
			new dealer = Dealer_Get(playerid);
			if(dealer != -1) Dealer_ShowGoods(playerid, dealer);
			else SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле места покупки, для поиска используйте /gps - по работе");
		}
	}
}

static stock Shop_OpenWeapons(playerid, button)
{
	Inventory_OpenPage(playerid, INV_LIST_GOODS, button);
	switch(button)
	{
		case INV_TD_USE: Shop_ShowGoods(playerid, GUN_MAG_RECIPE, sizeof(GUN_MAG_RECIPE));
		case INV_TD_GIVE: Shop_ShowGoods(playerid, GUN_MAG_PISTOL, sizeof(GUN_MAG_PISTOL));
		case INV_TD_DROP: Shop_ShowGoods(playerid, GUN_MAG_MP5, sizeof(GUN_MAG_MP5));
		case INV_TD_INFO: Shop_ShowGoods(playerid, GUN_MAG_SHOTGUN, sizeof(GUN_MAG_SHOTGUN));
		case INV_TD_PARK: Shop_ShowGoods(playerid, GUN_MAG_RIFLE, sizeof(GUN_MAG_RIFLE));
		case INV_TD_DELETE: Shop_ShowGoods(playerid, GUN_MAG_ARMOUR, sizeof(GUN_MAG_ARMOUR));
	}
}

// g_DealershipPage tells the click on a slot that parts or paint are on the page.
static stock Shop_OpenTuning(playerid, button)
{
	Inventory_OpenPage(playerid, INV_LIST_GOODS, button);
	switch(button)
	{
		case INV_TD_INFO:
		{
			g_DealershipPage[playerid] = 99;
			Shop_ShowGoods(playerid, WHEELS, sizeof(WHEELS));
		}
		case INV_TD_PARK:
		{
			g_DealershipPage[playerid] = 98;
			Shop_ShowGoods(playerid, SIDESKIRT, sizeof(SIDESKIRT));
		}
		case INV_TD_USE:
		{
			g_DealershipPage[playerid] = 97;
			Shop_ShowGoods(playerid, FRONT_BUMPER, sizeof(FRONT_BUMPER));
		}
		case INV_TD_GIVE:
		{
			g_DealershipPage[playerid] = 96;
			Shop_ShowGoods(playerid, SPOILER_MODS, sizeof(SPOILER_MODS));
		}
		case INV_TD_DROP:
		{
			g_DealershipPage[playerid] = 95;
			Shop_ShowGoods(playerid, ROOF, sizeof(ROOF));
		}
		case INV_TD_DELETE:
		{
			g_DealershipPage[playerid] = 94;
			Shop_ShowColours(playerid, PAINT_CAN);
		}
	}
}

// The clothes or the equipment that the main warehouse gives to the faction.
static stock Faction_GetGoods(faction, bool:parts, goods[INV_CELLS])
{
	switch(faction)
	{
		case 1..3: if(parts) goods = CITY_HALL_PARTS; else goods = CITY_HALL_SKINS;
		case 4..6: if(parts) goods = POLICE_PARTS; else goods = POLICE_SKINS;
		case 7, 8: if(parts) goods = HOSPITAL_PARTS; else goods = HOSPITAL_SKINS;
		case 9, 10: if(parts) goods = ARMY_PARTS; else goods = ARMY_SKINS;
		case 11: if(parts) goods = FBI_PARTS; else goods = FBI_SKINS;
		case 12: if(parts) goods = GROVE_PARTS; else goods = GROVE_SKINS;
		case 13: if(parts) goods = BALLAS_PARTS; else goods = BALLAS_SKINS;
		case 14: if(parts) goods = AZTEC_PARTS; else goods = AZTEC_SKINS;
		case 15: if(parts) goods = VAGOS_PARTS; else goods = VAGOS_SKINS;
		case 16: if(parts) goods = RIFA_PARTS; else goods = RIFA_SKINS;
		case 17: if(parts) goods = RM_PARTS; else goods = RM_SKINS;
		case 18: if(parts) goods = LCN_PARTS; else goods = LCN_SKINS;
		case 19: if(parts) goods = YAKUZA_PARTS; else goods = YAKUZA_SKINS;
		case 20: if(parts) goods = TRIAD_PARTS; else goods = TRIAD_SKINS;
		case 21, 22: if(parts) goods = BIKERS_PARTS; else goods = BIKERS_SKINS;
		case 23: if(parts) goods = NEWS_PARTS; else goods = NEWS_SKINS;
	}
}

const WAREHOUSE_MIN_RANK = 3;

// The warehouse of the state (52) and the one of the gangs and mafias (64).
static stock Shop_OpenFaction(playerid, button, areaType)
{
	new faction = g_PlayerInfo[playerid][pMember];
	if(faction == 0 || areaType != (12 <= faction <= 22 ? D_GUN_AREA_TYPE_64 : D_GUN_AREA_TYPE_52))
	{
		if(areaType == D_GUN_AREA_TYPE_64) SendClientMessage(playerid, COLOR_WARNING, "[!] Одежда и предметы этого склада только для банд, мафий и байкеров с %i ранга", WAREHOUSE_MIN_RANK);
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Одежда и предметы этого склада только для государственных фракций с %i ранга", WAREHOUSE_MIN_RANK);
		return;
	}
	if(g_PlayerInfo[playerid][pRank] < WAREHOUSE_MIN_RANK)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Одежда и предметы вашей фракции доступны с %i ранга, у вас %i", WAREHOUSE_MIN_RANK, g_PlayerInfo[playerid][pRank]);
		return;
	}

	new bool:parts = (button == INV_TD_GIVE), goods[INV_CELLS], cell;
	Faction_GetGoods(faction, parts, goods);
	while(cell < INV_CELLS && goods[cell] == 0) cell++;
	if(cell == INV_CELLS)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Для вашей фракции здесь ничего нет в этом разделе");
		return;
	}
	Inventory_OpenPage(playerid, INV_LIST_GOODS, button);
	if(parts) Shop_ShowItems(playerid, goods, sizeof(goods));
	else Shop_ShowSkins(playerid, goods, sizeof(goods));
}

// The buttons USE, GIVE, DROP, INFO, PARK and DELETE while the window shows goods.
stock Shop_OnTab(playerid, button)
{
	new os = g_PlayerAreaID[playerid];
	if(os == -1) return;

	switch(g_AreaType[os])
	{
		case D_GUN_AREA_TYPE_43: Shop_OpenWeapons(playerid, button);
		case D_GUN_AREA_TYPE_52, D_GUN_AREA_TYPE_64:
		{
			if(button == INV_TD_USE || button == INV_TD_GIVE) Shop_OpenFaction(playerid, button, g_AreaType[os]);
		}
		// these shops have only one page
		case D_GUN_AREA_TYPE_49, D_GUN_AREA_TYPE_50, D_GUN_AREA_TYPE_51, D_GUN_AREA_TYPE_56, D_GUN_AREA_TYPE_57, D_GUN_AREA_TYPE_58,
			D_GUN_AREA_TYPE_66, D_GUN_AREA_TYPE_68, D_GUN_AREA_TYPE_70, D_GUN_AREA_TYPE_71, D_GUN_AREA_TYPE_72: return;
		default: Shop_OpenTuning(playerid, button);
	}
}

static stock Shop_OfferTuning(playerid, cell)
{
	new component = ITEM_INFO[g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][cell]][Objectid];
	new message[450];
	format(message, sizeof(message), "Вы уверены, что хотите купить:\n %s?\n\nЦена: %i$\n\nСовместимость: \n",
		GetComponentName(component), g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY_VALUE][cell]);

	for(new i = 1; i < sizeof(CAR_TUNING[]); i++)
	{
		new model = CAR_TUNING[component - 1000][i];
		if(model == 0) break;
		if(model == 1)
		{
			strcat(message, "Для всех авто\n");
			break;
		}
		if(model > 399)
		{
			strcat(message, CAR_DATA[model][vName]);
			strcat(message, "\n");
		}
	}
	Dialog_Open(playerid, Dialog:TuningBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
}

static stock Shop_FormatOffer(playerid, cell, message[], size = sizeof(message))
{
	new list = g_IdList[playerid];
	format(message, size, "Вы уверены, что хотите купить '%s'?\n\nЦена: %i$",
		ITEM_NAMES[g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell]][itemName], g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell]);
}

static stock Shop_FormatVehicle(modelid, const action[], message[], size = sizeof(message))
{
	format(message, size, "Вы уверены, что хотите %s %s?\n\
	\n\
	Цена: %i$\n\
	\n\
	Максимальная скорость: %i км/час\n\
	Максимальная вместимость топлива: %0.0f л\n\
	Расход топлива: %0.3f л\n\
	Привод: %s\n\
	Количество дверей: %i\n\
	Количество мест для посадки: %i\n\
	Багажник: %i ячеек\n\
	Класс: %s",
	action,
	CAR_DATA[modelid][vName],
	CAR_DATA[modelid][vPrice],
	CAR_DATA[modelid][vMaxSpeed],
	CAR_DATA[modelid][vMaxFuel],
	CAR_DATA[modelid][vFuelDrop],
	VEHICLE_DRIVE_NAMES[CAR_DATA[modelid][vDriveType]],
	CAR_DATA[modelid][vDoors],
	CAR_DATA[modelid][vCapacity],
	CAR_DATA[modelid][vTrunkSlots],
	VEHICLE_CLASS_NAMES[CAR_DATA[modelid][vClass]]);
}

static stock Shop_ShowVehicle(playerid, modelid, colour)
{
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInventory[playerid][INV_TD_BIG_SLOT], modelid);
	PlayerTextDrawSetPreviewVehicleColours(playerid, g_GuiInventory[playerid][INV_TD_BIG_SLOT], colour, colour);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInventory[playerid][INV_TD_BIG_SLOT], -10.0, 10.0, 30.0, 0.8);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_BIG_SLOT]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "%s", CAR_DATA[modelid][vName]);
}

// The first click chooses the vehicle, the second one its colour.
static stock Shop_OnVehicleSlot(playerid, cell)
{
	new modelid = GetPVarInt(playerid, "mmodelid");
	if(modelid > 0)
	{
		new colour = VEHICLE_COLOURS_TABLE_RGBA[cell][0], message[450];
		SetPVarInt(playerid, "ccolorid", colour);
		Shop_ShowVehicle(playerid, modelid, colour);
		Shop_FormatVehicle(modelid, "купить", message);
		Dialog_Open(playerid, Dialog:VehBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
		return;
	}

	modelid = g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][cell];
	if(modelid <= 0) return;

	SetPVarInt(playerid, "mmodelid", modelid);
	Shop_ShowColours(playerid);
	Shop_ShowVehicle(playerid, modelid, 1);
}

// Food and other small goods: a business or the casino.
stock Shop_OnShopSlot(playerid, cell)
{
	Inventory_UnselectLeft(playerid);

	new os = g_PlayerAreaID[playerid];
	if(os == -1 || g_InventorySlotObject[playerid][INV_LIST_SHOP][SLOT_INVENTORY][cell] == 0) return;

	new message[150];
	g_DialogSlot[playerid] = cell;
	Shop_FormatOffer(playerid, cell, message);
	if(g_AreaType[os] == D_GUN_AREA_TYPE_48) Dialog_Open(playerid, Dialog:ShopBuyOther, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
	else Dialog_Open(playerid, Dialog:ShopBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
}

stock Shop_OnGoodsSlot(playerid, cell)
{
	Inventory_UnselectLeft(playerid);

	new item = g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][cell];
	if(item == 0) return;

	if(95 <= g_DealershipPage[playerid] <= 99)
	{
		g_DialogSlot[playerid] = cell;
		Shop_OfferTuning(playerid, cell);
		return;
	}
	if(g_DealershipPage[playerid] == 94)
	{
		g_DialogSlot[playerid] = cell;
		Dialog_Open(playerid, Dialog:PaintBuy, DIALOG_STYLE_MSGBOX, "Покупка", "Вы уверены, что хотите купить эту краску?\n\nЦена: 1000$", "Да", "Нет");
		return;
	}

	new os = g_PlayerAreaID[playerid];
	switch(os == -1 ? 0 : g_AreaType[os])
	{
		case D_GUN_AREA_TYPE_44..D_GUN_AREA_TYPE_47, D_GUN_AREA_TYPE_53..D_GUN_AREA_TYPE_55, D_GUN_AREA_TYPE_58, D_GUN_AREA_TYPE_60, D_GUN_AREA_TYPE_66..D_GUN_AREA_TYPE_72:
		{
			Shop_OnVehicleSlot(playerid, cell);
			return;
		}
		case D_GUN_AREA_TYPE_43, D_GUN_AREA_TYPE_49..D_GUN_AREA_TYPE_52, D_GUN_AREA_TYPE_56, D_GUN_AREA_TYPE_57, D_GUN_AREA_TYPE_64:
		{
			new message[150];
			g_DialogSlot[playerid] = cell;
			Shop_FormatOffer(playerid, cell, message);
			Dialog_Open(playerid, Dialog:ShopBuyItem, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
		}
	}
	// only clothes are tried on, with any other goods the player sees their own skin
	if(GetItemSkin(item) != -1) Inventory_ShowPreview(playerid, INV_TD_BIG_SLOT, item);
	else changebigslot(playerid, g_PlayerInfo[playerid][pSkin]);
}

// The vehicles of the player in the garage: the value of the slot is the id in the database.
stock Shop_OnParkingSlot(playerid, cell)
{
	if(g_Unix < g_FloodEnterExit[playerid]) return;
	Inventory_UnselectLeft(playerid);

	new list = g_IdList[playerid], modelid = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell];
	if(modelid <= 0) return;

	new message[450];
	SetPVarInt(playerid, "LoadID", g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell]);
	SetPVarInt(playerid, "ModelID", modelid);
	Shop_FormatVehicle(modelid, "припарковать", message);
	Dialog_Open(playerid, Dialog:VehDeliver, DIALOG_STYLE_MSGBOX, "Загрузка", message, "Да", "Нет");
}
