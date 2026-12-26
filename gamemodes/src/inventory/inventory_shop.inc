#if defined _inventory_inventory_shop_included
	#endinput
#endif
#define _inventory_inventory_shop_included

// Shops in the inventory window: the BUY button, the pages of goods and the offers for what was clicked.

const LEN_SHOP_OFFER = 180;


static stock ShopNameTab(playerid, button, const name[])
{
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][button], "%s", name);

	if(name[0] == '_')
		PlayerTextDrawHide(playerid, g_gui_inventory[playerid][button]);
	else
		PlayerTextDrawShow(playerid, g_gui_inventory[playerid][button]);
}


// The names of the six tabs of a shop, "_" hides a tab.
stock ShopNameTabs(playerid, const use[] = "_", const give[] = "_", const drop[] = "_", const info[] = "_", const park[] = "_", const remove[] = "_")
{
	ShopNameTab(playerid, INV_TD_USE, use);
	ShopNameTab(playerid, INV_TD_GIVE, give);
	ShopNameTab(playerid, INV_TD_DROP, drop);
	ShopNameTab(playerid, INV_TD_INFO, info);
	ShopNameTab(playerid, INV_TD_PARK, park);
	ShopNameTab(playerid, INV_TD_DELETE, remove);
}


// Without an item the cell becomes empty, so that goods of the previous shop do not stay in it.
static stock ShopSetCell(playerid, cell, item = 0, price = 0)
{
	new
		list = g_id_list[playerid],
		id = INV_TD_FIRST_SLOT + cell;

	g_inventory_slot_object[playerid][list][isl_item][cell] = item;
	g_inventory_slot_object[playerid][list][isl_amount][cell] = item ? price : 0;

	PlayerTextDrawFont(playerid, g_gui_inventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
	PlayerTextDrawColour(playerid, g_gui_inventory[playerid][id], -1);

	if(item != 0)
		InventoryShowItem(playerid, id, item);
	else
		InventoryFreeSlot(playerid, id);
}


// Goods with their own prices: weapons, drugs, tuning.
static stock ShopShowGoods(playerid, const goods[][2], count)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		if(i < count)
			ShopSetCell(playerid, i, goods[i][0], goods[i][1]);
		else
			ShopSetCell(playerid, i);
	}
}


// Goods at the price from the item list.
static stock ShopShowItems(playerid, const goods[], count, markup = 0)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		if(i < count)
			ShopSetCell(playerid, i, goods[i], ITEM_INFO[goods[i]][ii_buy_price] + markup);
		else
			ShopSetCell(playerid, i);
	}
}


static stock ShopShowSkins(playerid, const goods[], count)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		if(i < count && goods[i] != 0)
			ShopSetCell(playerid, i, goods[i], SKIN_DATA[GetItemSkin(goods[i])][sk_price]);
		else
			ShopSetCell(playerid, i);
	}
}


static stock ShopOpenPage(playerid, list)
{
	InventoryOpenPage(playerid, list, INV_TD_BUY);
	InventoryShowPlayerLook(playerid);
}


// Clothes for the sex of the player
static stock ShopOpenClothes(playerid, shop)
{
	if(g_id_list[playerid] == INV_LIST_GOODS)
		return;


	ShopOpenPage(playerid, INV_LIST_GOODS);
	ShopNameTabs(playerid);

	for(new i = 0; i < INV_CELLS; i++)
	{
		new const skin = g_player_info[playerid][pi_sex] == 1 ? g_skin_shop_list_m[shop][i] : g_skin_shop_list_f[shop][i];

		if(skin > 0)
			ShopSetCell(playerid, i, GetSkinItem(skin), SKIN_DATA[skin][sk_price]);
		else
			ShopSetCell(playerid, i);
	}
}


// All the colours. With the item the cell sells a can of the paint, without it the colour itself is the goods.
static stock ShopShowColours(playerid, item = 0)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		new
			id = INV_TD_FIRST_SLOT + i,
			colour = VEHICLE_COLOURS_TABLE_RGBA[i][0];

		PlayerTextDrawFont(playerid, g_gui_inventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
		PlayerTextDrawColour(playerid, g_gui_inventory[playerid][id], -1);
		PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], VEHICLE_COLOURS_TABLE_RGBA[i][1]);
		PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][id], 365);
		PlayerTextDrawSetPreviewRot(playerid, g_gui_inventory[playerid][id], 0.0, 0.0, 0.0, 0.4);
		PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);

		g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][i] = item ? item : colour;
		g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_amount][i] = colour;
	}
}


static stock ShopOpenBusiness(playerid, business)
{
	if(g_business_info[business][bi_owned] <= -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Магазин не работает: у него нет владельца");

		return;
	}


	g_id_biz[playerid] = business;
	ShopOpenPage(playerid, INV_LIST_SHOP);
	ShopNameTabs(playerid);

	new markup = g_business_info[business][bi_price_prod];

	switch(g_business_info[business][bi_class])
	{
		case 0:
			ShopShowItems(playerid, BUY_BURGER, sizeof BUY_BURGER, markup);

		case 1:
			ShopShowItems(playerid, BUY_PIZZA, sizeof BUY_PIZZA, markup);

		case 2:
			ShopShowItems(playerid, BUY_SALAD, sizeof BUY_SALAD, markup);

		case 3:
			ShopShowItems(playerid, BUY_24ON7, sizeof BUY_24ON7, markup);

		case 4:
			ShopShowItems(playerid, BUY_BAR, sizeof BUY_BAR, markup);

		case 5..10:
			ShopShowItems(playerid, BUY_FARM, sizeof BUY_FARM, markup);
	}
}


// The BUY button.
stock ShopOnBuyButton(playerid)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_slot[playerid] != -1)
	{
		InventoryShowColour(playerid, g_id_slot[playerid], BOX_BACKGROUND_COLOR);
		g_id_slot[playerid] = -1;
	}


	new os = AreaFindPlace(playerid);

	switch(os == -1 ? 0 : g_area_type[os])
	{
		case AREA_TYPE_SHOP_GUNS:
		{
			ShopOpenPage(playerid, INV_LIST_GOODS);
			ShopNameTabs(playerid, "OTHER", "PISTOLS", "MP5", "SHOTGUN", "MACHINE", "ARMOUR");
			ShopShowGoods(playerid, GUN_MAG_HANDS, sizeof GUN_MAG_HANDS);
		}

		case AREA_TYPE_DRUG_DEN:
		{
			ShopOpenPage(playerid, INV_LIST_GOODS);
			ShopNameTabs(playerid);
			ShopShowGoods(playerid, DRUG_DEN, sizeof DRUG_DEN);
		}

		case AREA_TYPE_SHOP_CASINO:
		{
			ShopOpenPage(playerid, INV_LIST_SHOP);
			ShopNameTabs(playerid);
			ShopShowItems(playerid, BUY_CASINO, sizeof BUY_CASINO, 50);
		}

		case AREA_TYPE_STATE_WAREHOUSE, AREA_TYPE_GANG_WAREHOUSE: // the state warehouse
		{
			ShopOpenPage(playerid, INV_LIST_GOODS);
			ShopNameTabs(playerid, "SKINS", "ITEMS");
			ShopShowGoods(playerid, STATE_WAREHOUSE, sizeof STATE_WAREHOUSE);
		}

		case AREA_TYPE_BUSINESS, AREA_TYPE_BUSINESS_EXIT:
			ShopOpenBusiness(playerid, g_area_id[os]);

		case AREA_TYPE_SHOP_BINCO:
			ShopOpenClothes(playerid, 0);

		case AREA_TYPE_SHOP_UNDERGROUND:
			ShopOpenClothes(playerid, 1);

		case AREA_TYPE_SHOP_VICTIM:
			ShopOpenClothes(playerid, 2);

		case AREA_TYPE_SHOP_DS:
			ShopOpenClothes(playerid, 3);

		default:
		{
			new dealer = DealerGet(playerid);

			if(dealer != -1)
				DealerShowGoods(playerid, dealer);
			else
				SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле места покупки, для поиска используйте /gps - по работе");
		}
	}
}


static stock ShopOpenWeapons(playerid, button)
{
	InventoryOpenPage(playerid, INV_LIST_GOODS, button);

	switch(button)
	{
		case INV_TD_USE:
			ShopShowGoods(playerid, GUN_MAG_RECIPE, sizeof GUN_MAG_RECIPE);

		case INV_TD_GIVE:
			ShopShowGoods(playerid, GUN_MAG_PISTOL, sizeof GUN_MAG_PISTOL);

		case INV_TD_DROP:
			ShopShowGoods(playerid, GUN_MAG_MP5, sizeof GUN_MAG_MP5);

		case INV_TD_INFO:
			ShopShowGoods(playerid, GUN_MAG_SHOTGUN, sizeof GUN_MAG_SHOTGUN);

		case INV_TD_PARK:
			ShopShowGoods(playerid, GUN_MAG_RIFLE, sizeof GUN_MAG_RIFLE);

		case INV_TD_DELETE:
			ShopShowGoods(playerid, GUN_MAG_ARMOUR, sizeof GUN_MAG_ARMOUR);
	}
}


// g_dealership_page tells the click on a slot that parts or paint are on the page.
static stock ShopOpenTuning(playerid, button)
{
	InventoryOpenPage(playerid, INV_LIST_GOODS, button);

	switch(button)
	{
		case INV_TD_INFO:
		{
			g_dealership_page[playerid] = 99;
			ShopShowGoods(playerid, WHEELS, sizeof WHEELS);
		}

		case INV_TD_PARK:
		{
			g_dealership_page[playerid] = 98;
			ShopShowGoods(playerid, SIDESKIRT, sizeof SIDESKIRT);
		}

		case INV_TD_USE:
		{
			g_dealership_page[playerid] = 97;
			ShopShowGoods(playerid, FRONT_BUMPER, sizeof FRONT_BUMPER);
		}

		case INV_TD_GIVE:
		{
			g_dealership_page[playerid] = 96;
			ShopShowGoods(playerid, SPOILER_MODS, sizeof SPOILER_MODS);
		}

		case INV_TD_DROP:
		{
			g_dealership_page[playerid] = 95;
			ShopShowGoods(playerid, ROOF, sizeof ROOF);
		}

		case INV_TD_DELETE:
		{
			g_dealership_page[playerid] = 94;
			ShopShowColours(playerid, PAINT_CAN);
		}
	}
}


// The clothes or the equipment that the main warehouse gives to the faction.
static stock FactionGetGoods(faction, bool:parts, goods[INV_CELLS])
{
	switch(faction)
	{
		case 1..3:
			if(parts)
				goods = CITY_HALL_PARTS;
			else
				goods = CITY_HALL_SKINS;

		case 4..6:
			if(parts)
				goods = POLICE_PARTS;
			else
				goods = POLICE_SKINS;

		case 7, 8:
			if(parts)
				goods = HOSPITAL_PARTS;
			else
				goods = HOSPITAL_SKINS;

		case 9, 10:
			if(parts)
				goods = ARMY_PARTS;
			else
				goods = ARMY_SKINS;

		case 11:
			if(parts)
				goods = FBI_PARTS;
			else
				goods = FBI_SKINS;

		case 12:
			if(parts)
				goods = GROVE_PARTS;
			else
				goods = GROVE_SKINS;

		case 13:
			if(parts)
				goods = BALLAS_PARTS;
			else
				goods = BALLAS_SKINS;

		case 14:
			if(parts)
				goods = AZTEC_PARTS;
			else
				goods = AZTEC_SKINS;

		case 15:
			if(parts)
				goods = VAGOS_PARTS;
			else
				goods = VAGOS_SKINS;

		case 16:
			if(parts)
				goods = RIFA_PARTS;
			else
				goods = RIFA_SKINS;

		case 17:
			if(parts)
				goods = RM_PARTS;
			else
				goods = RM_SKINS;

		case 18:
			if(parts)
				goods = LCN_PARTS;
			else
				goods = LCN_SKINS;

		case 19:
			if(parts)
				goods = YAKUZA_PARTS;
			else
				goods = YAKUZA_SKINS;

		case 20:
			if(parts)
				goods = TRIAD_PARTS;
			else
				goods = TRIAD_SKINS;

		case 21, 22:
			if(parts)
				goods = BIKERS_PARTS;
			else
				goods = BIKERS_SKINS;

		case 23:
			if(parts)
				goods = NEWS_PARTS;
			else
				goods = NEWS_SKINS;
	}
}


const WAREHOUSE_MIN_RANK = 3;

// The warehouse of the state (52) and the one of the gangs and mafias (64).
static stock ShopOpenFaction(playerid, button, area_type)
{
	new faction = g_player_info[playerid][pi_member];

	if(faction == 0 || area_type != (12 <= faction <= 22 ? AREA_TYPE_GANG_WAREHOUSE : AREA_TYPE_STATE_WAREHOUSE))
	{
		if(area_type == AREA_TYPE_GANG_WAREHOUSE)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Одежда и предметы этого склада только для банд, мафий и байкеров с %i ранга", WAREHOUSE_MIN_RANK);
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Одежда и предметы этого склада только для государственных фракций с %i ранга", WAREHOUSE_MIN_RANK);

		return;
	}


	if(g_player_info[playerid][pi_rank] < WAREHOUSE_MIN_RANK)
	{
		SendClientMessage(
			playerid,
			COLOR_WARNING,
			"[!] Одежда и предметы вашей фракции доступны с %i ранга, у вас %i",
			WAREHOUSE_MIN_RANK,
			g_player_info[playerid][pi_rank]
		);

		return;
	}


	new
		bool:parts = (button == INV_TD_GIVE),
		goods[INV_CELLS],
		cell;

	FactionGetGoods(faction, parts, goods);

	while(cell < INV_CELLS && goods[cell] == 0)
		cell++;


	if(cell == INV_CELLS)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Для вашей фракции здесь ничего нет в этом разделе");

		return;
	}


	InventoryOpenPage(playerid, INV_LIST_GOODS, button);

	if(parts)
		ShopShowItems(playerid, goods, sizeof goods);
	else
		ShopShowSkins(playerid, goods, sizeof goods);
}


// The buttons USE, GIVE, DROP, INFO, PARK and DELETE while the window shows goods.
stock ShopOnTab(playerid, button)
{
	new os = AreaFindPlace(playerid);

	if(os == -1)
		return;


	switch(g_area_type[os])
	{
		case AREA_TYPE_SHOP_GUNS:
			ShopOpenWeapons(playerid, button);

		case AREA_TYPE_STATE_WAREHOUSE, AREA_TYPE_GANG_WAREHOUSE:
		{
			if(button == INV_TD_USE || button == INV_TD_GIVE)
				ShopOpenFaction(playerid, button, g_area_type[os]);
		}

		// these shops have only one page
		case AREA_TYPE_SHOP_BINCO, AREA_TYPE_SHOP_VICTIM, AREA_TYPE_DRUG_DEN, AREA_TYPE_SHOP_UNDERGROUND,
			AREA_TYPE_SHOP_DS, AREA_TYPE_AIRPORT_LS_SMALL, AREA_TYPE_AIRPORT_SF_SMALL, AREA_TYPE_AIRPORT_LV_SMALL,
			AREA_TYPE_AIRPORT_LS_BIG, AREA_TYPE_AIRPORT_SF_BIG, AREA_TYPE_AIRPORT_LV_BIG,
			AREA_TYPE_AIRPORT_LS_HELI, AREA_TYPE_AIRPORT_SF_HELI, AREA_TYPE_AIRPORT_LV_HELI:
			return;

		default:
			if(DealerGet(playerid) != -1)
				ShopOpenTuning(playerid, button);
	}
}


static stock ShopOfferTuning(playerid, cell)
{
	new component = ITEM_INFO[g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][cell]][ii_objectid];
	new message[LEN_OFFER];

	format(message, sizeof message, "Вы уверены, что хотите купить:\n %s?\n\nЦена: %i$\n\nСовместимость: \n",
		GetComponentName(component), g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_amount][cell]);

	for(new i = 1; i < sizeof CAR_TUNING[]; i++)
	{
		new model = CAR_TUNING[component - 1000][i];

		if(model == 0)
			break;


		if(model == 1)
		{
			strcat(message, "Для всех авто\n");
			break;
		}


		if(model > 399)
		{
			strcat(message, CAR_DATA[model][vm_name]);
			strcat(message, "\n");
		}
	}


	Dialog_Open(playerid, Dialog:TuningBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
}


// For single things the amount is their condition, it is not shown as a number of pieces
stock ShopShowsAmount(item, amount) return ITEM_INFO[item][ii_type] == 0 && amount > 1;


static stock ShopFormatOffer(playerid, cell, amount, message[], size = sizeof message)
{
	new
		list = g_id_list[playerid],
		number[24];
	new item = g_inventory_slot_object[playerid][list][isl_item][cell];

	if(ShopShowsAmount(item, amount))
		format(number, sizeof number, "Количество: %i\n", amount);


	format(message, size, "Вы уверены, что хотите купить '%s'?\n\n%sЦена: %i$", ITEM_NAMES[item][in_name], number, g_inventory_slot_object[playerid][list][isl_amount][cell]);
}


static stock ShopFormatVehicle(modelid, const action[], message[], size = sizeof message)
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
	CAR_DATA[modelid][vm_name],
	CAR_DATA[modelid][vm_price],
	CAR_DATA[modelid][vm_max_speed],
	CAR_DATA[modelid][vm_max_fuel],
	CAR_DATA[modelid][vm_fuel_drop],
	VEHICLE_DRIVE_NAMES[CAR_DATA[modelid][vm_drive_type]],
	CAR_DATA[modelid][vm_doors],
	CAR_DATA[modelid][vm_capacity],
	CAR_DATA[modelid][vm_trunk_slots],
	VEHICLE_CLASS_NAMES[CAR_DATA[modelid][vm_class]]);
}


static stock ShopShowVehicle(playerid, modelid, colour)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][INV_TD_BIG_SLOT], modelid);
	PlayerTextDrawSetPreviewVehicleColours(playerid, g_gui_inventory[playerid][INV_TD_BIG_SLOT], colour, colour);
	PlayerTextDrawSetPreviewRot(playerid, g_gui_inventory[playerid][INV_TD_BIG_SLOT], -10.0, 10.0, 30.0, 0.8);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_BIG_SLOT]);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "%s", CAR_DATA[modelid][vm_name]);
}


// The first click chooses the vehicle, the second one its colour.
static stock ShopOnVehicleSlot(playerid, cell)
{
	new modelid = g_player_temp[playerid][pt_shop_model];

	if(modelid > 0)
	{
		new
			colour = VEHICLE_COLOURS_TABLE_RGBA[cell][0],
			message[LEN_OFFER];

		g_player_temp[playerid][pt_shop_colour] = colour;
		ShopShowVehicle(playerid, modelid, colour);
		ShopFormatVehicle(modelid, "купить", message);
		Dialog_Open(playerid, Dialog:VehBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");

		return;
	}


	modelid = g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][cell];

	if(modelid <= 0)
		return;


	g_player_temp[playerid][pt_shop_model] = modelid;
	ShopShowColours(playerid);
	ShopShowVehicle(playerid, modelid, 1);
}


// Food and other small goods: a business or the casino.
stock ShopOnShopSlot(playerid, cell)
{
	InventoryUnselectLeft(playerid);

	new os = AreaFindPlace(playerid);

	if(os == -1)
		return;


	if(g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_item][cell] == 0)
		return;


	new message[LEN_SHOP_OFFER];

	g_dialog_slot[playerid] = cell;
	ShopFormatOffer(
		playerid,
		cell,
		g_area_type[os] == AREA_TYPE_SHOP_CASINO ? 1 : BusinessGetAmount(g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_item][cell]),
		message
	);

	if(g_area_type[os] == AREA_TYPE_SHOP_CASINO)
		Dialog_Open(playerid, Dialog:ShopBuyOther, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
	else
		Dialog_Open(playerid, Dialog:ShopBuy, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
}


stock ShopOnGoodsSlot(playerid, cell)
{
	InventoryUnselectLeft(playerid);

	new item = g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][cell];

	if(item == 0)
		return;


	if(95 <= g_dealership_page[playerid] <= 99)
	{
		g_dialog_slot[playerid] = cell;
		ShopOfferTuning(playerid, cell);

		return;
	}


	if(g_dealership_page[playerid] == 94)
	{
		g_dialog_slot[playerid] = cell;
		Dialog_Open(playerid, Dialog:PaintBuy, DIALOG_STYLE_MSGBOX, "Покупка", "Вы уверены, что хотите купить эту краску?\n\nЦена: 1000$", "Да", "Нет");

		return;
	}


	new os = AreaFindPlace(playerid);

	switch(os == -1 ? 0 : g_area_type[os])
	{
		case AREA_TYPE_DEALER_CARS..AREA_TYPE_DEALER_BIKES, AREA_TYPE_DEALER_VANS..AREA_TYPE_DEALER_OFFROAD, AREA_TYPE_AIRPORT_LS_SMALL, AREA_TYPE_AIRPORT_LS_BIG, AREA_TYPE_AIRPORT_SF_SMALL..AREA_TYPE_AIRPORT_LV_HELI:
		{
			ShopOnVehicleSlot(playerid, cell);

			return;
		}

		case AREA_TYPE_SHOP_GUNS, AREA_TYPE_SHOP_BINCO..AREA_TYPE_STATE_WAREHOUSE, AREA_TYPE_SHOP_UNDERGROUND, AREA_TYPE_SHOP_DS, AREA_TYPE_GANG_WAREHOUSE:
		{
			new message[LEN_SHOP_OFFER];

			g_dialog_slot[playerid] = cell;
			ShopFormatOffer(playerid, cell, GoodsGetAmount(item), message);
			Dialog_Open(playerid, Dialog:ShopBuyItem, DIALOG_STYLE_MSGBOX, "Покупка", message, "Да", "Нет");
		}
	}


	// only clothes are tried on, with any other goods the player sees their own skin
	if(GetItemSkin(item) != -1)
		InventoryShowPreview(playerid, INV_TD_BIG_SLOT, item);
	else
		InventorySetBigSlot(playerid, g_player_info[playerid][pi_skin]);
}


// The vehicles of the player in the garage: the value of the slot is the id in the database.
stock ShopOnParkingSlot(playerid, cell)
{
	if(g_unix < g_flood_enter_exit[playerid])
		return;


	InventoryUnselectLeft(playerid);

	new
		list = g_id_list[playerid],
		modelid = g_inventory_slot_object[playerid][list][isl_item][cell];

	if(modelid <= 0)
		return;


	new message[LEN_OFFER];

	g_player_temp[playerid][pt_deliver_id] = g_inventory_slot_object[playerid][list][isl_amount][cell];
	g_player_temp[playerid][pt_deliver_model] = modelid;
	ShopFormatVehicle(modelid, "припарковать", message);
	Dialog_Open(playerid, Dialog:VehDeliver, DIALOG_STYLE_MSGBOX, "Загрузка", message, "Да", "Нет");
}
