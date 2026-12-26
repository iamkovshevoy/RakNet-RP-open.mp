#if defined _inventory_inventory_click_included
	#endinput
#endif
#define _inventory_inventory_click_included

// Clicks on the inventory window. The slots are in inventory_slots.inc and inventory_equip.inc, the shops in inventory_shop.inc.

const LEN_REFUSAL = 72;

const ITEM_PRODUCT = 35; // - коробка с продуктами  продажа завод

enum E_SELL_POINT
{
	Float:sp_x,
	Float:sp_y,
	Float:sp_z,
	sp_item,
	sp_stock, // the warehouse that gets the things, -1 - none
	sp_refusal[LEN_REFUSAL]
}

// Where things are sold besides the farms.
stock const SELL_POINTS[][E_SELL_POINT] =
{
	{-440.5298, -60.5438, 59.0165, ITEM_WOODEN, STOCK_WOOD, "[Покупатель] Я тут это не приму, если есть древесина приходи"},
	{-123.8001, -315.5641, 2.7646, ITEM_PRODUCT, STOCK_FOOD, "[Покупатель] Я тут это не приму, если есть продукты приходи"},
	{581.1123, 864.0746, -43.4024, ITEM_ROCK, STOCK_ORE, "[Покупатель] Я тут это не приму, если есть руда приходи"},
	{333.6918, 1124.5635, 1083.8903, ITEM_DRUG_FLORA_LIGHT, -1, "[Покупатель] Я тут это не приму, если есть трава приходи"} // and ITEM_DRUG_FLORA_HARD
};

// What the four indicators mean: the player, the vehicle.
static const NEED_TITLES[][PAIR_SIZE][] =
{
	{"Потребность: Голод", "Потребность: Ремонт"},
	{"Потребность: Жажда", "Потребность: Бензин"},
	{"Потребность: Чистота тела", "Цветовой слой"},
	{"Потребность: Наркозависимость", "Цветовой слой"}
};

static const PLAYER_NEED_TEXTS[][] =
{
	"Если индикатор потребности 'Голод' станет красным\nто вы в ближайшие минуты начнёте терять здоровье\n\nЧтобы пополнить голод\nвам нужно съесть что нибудь\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Жажда' станет красным\nто вы в ближайшие минуты начнёте терять здоровье\n\nЧтобы пополнить потребность в воде\nвам нужно выпить что нибудь\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Чистота тела' станет красным\nто в ближайшие минуты ваш персонаж будет выглядеть ужасно\n\nЧтобы пополнить потребность нужно\nвам нужно чаще мыться\nВ любом открытом доме введите /hm\nдалее выберите 'принять ванну'\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Наркозависимость' станет красным\nто в ближайшие минуты у вас начнётся ломка\n\nЧтобы пополнить потребность 'Наркозависимость'\nвам нужно больше употреблять лекарства 'Метадоксил'\nтак же ломку можно сбить обычными наркотиками\n\nНе дайте индикатору стать красным"
};

static const VEHICLE_NEED_TEXTS[][] = // the last one is for the two indicators of the colour
{
	"Если индикатор потребности 'Ремонт' станет красным\nвызовите механика по телефону",
	"Если индикатор потребности 'Бензин' станет красным\nто в ближайшие минуты ваш транспорт заглохнет\nи вы не сможете его использовать\nЧтобы пополнить потребность вызовите механика по телефону\nили вы можете доехать к ближайшей автозаправке\nНе дайте индикатору стать красным",
	"Чтобы перекрасить транспорт нужна краска\nКраску можно приобрести в автосалоне\nИли вы можете воспользоваться услугами механика\nесли вы хотите самостоятельно\nперекрасить свой транспорт\nвозьмите краску в руки\nдалее выделите авто и нажмите H"
};

// The index in SELL_POINTS or -1
stock SellFindPoint(playerid, Float:range)
{
	for(new i = 0; i < sizeof SELL_POINTS; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, range, SELL_POINTS[i][sp_x], SELL_POINTS[i][sp_y], SELL_POINTS[i][sp_z]))
			return i;
	}

	return -1;
}


stock bool:SellPointTakes(point, item)
{
	if(item == ITEM_DRUG_FLORA_HARD && SELL_POINTS[point][sp_item] == ITEM_DRUG_FLORA_LIGHT)
		return true;


	return item == SELL_POINTS[point][sp_item];
}


stock SellAskAmount(playerid, bool:farm)
{
	new const TEXT[] = "Вы уверены, что хотите продать предмет?\nВведите количество";

	if(farm)
		Dialog_Open(playerid, Dialog:ItemSellArea, DIALOG_STYLE_INPUT, "Продажа", TEXT, "Да", "Отмена");
	else
		Dialog_Open(playerid, Dialog:ItemSell, DIALOG_STYLE_INPUT, "Продажа", TEXT, "Да", "Отмена");

	return 1;
}


static stock ClickSell(playerid)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_slot[playerid] == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выберите предмет из инвентаря");

		return;
	}


	new const
		item = InventoryGetChosen(playerid),
		point = SellFindPoint(playerid, 20.0);

	if(point != -1)
	{
		if(SellPointTakes(point, item))
			SellAskAmount(playerid, false);
		else
			SendClientMessage(playerid, COLOR_WARNING, SELL_POINTS[point][sp_refusal]);


		return;
	}


	new os = AreaFindPlace(playerid);

	if(os == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле места продажи, для поиска используйте /gps - по работе");

		return;
	}


	if(g_area_type[os] != AREA_TYPE_BUSINESS && g_area_type[os] != AREA_TYPE_BUSINESS_EXIT)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Здесь нельзя продать предмет, для поиска используйте /gps - по работе");

		return;
	}


	if(!(5 <= g_business_info[g_area_id[os]][bi_class] <= 10))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот бизнес не покупает предметы");

	else if(ITEM_INFO[item][ii_type_used] != ITEM_TYPE_HARVEST)
		SendClientMessage(playerid, COLOR_WARNING, "[!] [Покупатель] Я тут это не приму");

	else
		SellAskAmount(playerid, true);
}


static stock ClickVehicle(playerid)
{
	if(g_id_list[playerid] == INV_LIST_VEHICLE)
		return;


	new vehicleid = VehicleFindToOpen(playerid);

	if(vehicleid == INVALID_VEHICLE_ID)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с транспортом");

		return;
	}


	if(!BootTakeOver(playerid, vehicleid))
	{
		InventoryForgetStorage(playerid, INV_LIST_VEHICLE);

		return;
	}


	new const bool:locked = !BootIsOpenFor(playerid, vehicleid);

	// an item chosen in the boot of another vehicle would be taken from this one, and stay there as well
	if(locked || g_id_vehicle_inventory[playerid] != vehicleid)
		InventoryForgetStorage(playerid, INV_LIST_VEHICLE);


	g_id_vehicle_inventory[playerid] = vehicleid;

	if(!IsPlayerInAnyVehicle(playerid))
		VehicleSetTarget(playerid, vehicleid);


	VehicleInventoryShow(playerid, vehicleid, locked);
}


// The house or the garage where the player stands, -1 - none
static stock HouseFindInside(playerid)
{
	new const area = AreaFindPlace(playerid);

	if(area == -1)
		return -1;


	switch(g_area_type[area])
	{
		case AREA_TYPE_GARAGE_EXIT, AREA_TYPE_HOUSE_EXIT, AREA_TYPE_GARAGE_TO_HOUSE, AREA_TYPE_HOUSE, AREA_TYPE_HOUSE_GARAGE, AREA_TYPE_WASHROOM:
			return g_area_id[area];
	}


	return -1;
}


static stock ClickHouse(playerid)
{
	if(g_id_list[playerid] == INV_LIST_HOUSE)
		return;


	new const houseid = HouseFindInside(playerid);

	if(houseid == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в доме");

		return;
	}


	foreach(new i: Player)
	{
		if(i == playerid)
			continue;


		if(g_id_house[i] != houseid)
			continue;


		SendClientMessage(playerid, COLOR_WARNING, "[!] Один из игроков уже использует склад дома");
		InventoryForgetStorage(playerid, INV_LIST_HOUSE);


		return;
	}


	new const bool:locked = (g_house_info[houseid][hi_lock] == 1);

	// an item chosen in the storage of another house would be taken from this one, and stay there as well
	if(locked || g_id_house[playerid] != houseid)
		InventoryForgetStorage(playerid, INV_LIST_HOUSE);


	if(!locked)
		g_id_house[playerid] = houseid;


	HouseInventoryShow(playerid, houseid, locked);

	if(locked)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома закрыт");
}


static stock ClickMenu(playerid)
{
	switch(g_id_list[playerid])
	{
		case INV_LIST_PLAYER:
			callcmd::menu(playerid);

		case INV_LIST_VEHICLE:
			if(g_id_vehicle_inventory[playerid] > -1)
				ShowStatsCar(playerid, g_id_vehicle_inventory[playerid]);

		case INV_LIST_HOUSE:
			callcmd::hm(playerid);

		case INV_LIST_FACTION:
			callcmd::lm(playerid);
	}
}


static stock ClickInfo(playerid)
{
	new
		amount,
		item = InventoryGetChosen(playerid, amount);

	if(item > 0)
		ShowPlayerInventoryDialog(playerid, item, amount, g_id_slot[playerid] != -1);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выберите предмет");
}


// See UseItemOnPlayer. Only a medic treats others, the rest use a first aid kit on themselves.
static stock bool:ItemIsForPlayers(playerid, item)
{
	switch(item)
	{
		case ITEM_HANDCUFFS, ITEM_ROPE, ITEM_HANDCUFFS_KEY, ITEM_ROPE_KNIFE:
			return true;

		case ITEM_MEDIC_BAG:
			return g_player_info[playerid][pi_member] == 7 || g_player_info[playerid][pi_member] == 8;
	}

	return false;
}


// Food and other things of the player are used on the player even if there is a target
static stock ClickUse(playerid)
{
	if(IsPlayerInAnyVehicle(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выйдите из транспорта, чтобы использовать предмет");

		return;
	}


	new
		target = g_target_player[playerid],
		amount,
		item = InventoryGetChosen(playerid, amount);

	if(target != -1 && ItemIsForPlayers(playerid, item))
	{
		new
			title[LEN_ITEM_TITLE],
			string[80 + LEN_ITEM_TITLE];

		ItemFormatTitle(item, amount, title, sizeof title);
		format(string, sizeof string, "Использовать этот предмет на игрока %s?\n\n%s", g_player_info[target][pi_name], title);
		DialogOpenPartner(playerid, target, Dialog:ItemUseOn, DIALOG_STYLE_MSGBOX, "Использование", string, "ОК", "Отмена");
	}

	else if(g_target_vehicle[playerid] != -1 && ItemIsForVehicles(item))
		UseItemOnVehicle(g_target_vehicle[playerid], playerid);

	else if(ItemIsForVehicles(item))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать этот предмет, выделите автомобиль (ПКМ)");

	else if(ItemIsForPlayers(playerid, item) && item != ITEM_MEDIC_BAG) // a medic can treat themselves too
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать этот предмет, выделите игрока (ПКМ)");

	else
		UseItemOnMyself(playerid);
}


static stock bool:TargetIsNear(playerid, target)
{
	return GetPlayerDistanceFromPoint(target, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) < 5.0;
}


static stock ClickGive(playerid)
{
	new target = g_target_player[playerid];

	if(target <= -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы передать предмет нужно выделить игрока/автомобиль (ПКМ)");

		return;
	}


	new
		amount,
		item = InventoryGetChosen(playerid, amount);

	if(item <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы передать предмет вам нужно выбрать его");

		return;
	}


	if(!TargetIsNear(playerid, target))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок слишком далеко");

		return;
	}


	if(g_player_info[playerid][pi_cuffed] == 1 || g_player_info[playerid][pi_rope] == 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас связаны руки");

		return;
	}


	new
		title[LEN_ITEM_TITLE],
		string[80 + LEN_ITEM_TITLE];

	ItemFormatTitle(item, amount, title, sizeof title);
	format(string, sizeof string, "Вы хотите передать этот предмет игроку:\n- %s?\n\n%s", g_player_info[target][pi_name], title);
	DialogOpenPartner(playerid, target, Dialog:ItemGive, DIALOG_STYLE_MSGBOX, "Передача", string, "Да", "Нет");
}


static stock ClickDrop(playerid)
{
	new
		amount,
		item = InventoryGetChosen(playerid, amount);

	if(item <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы выбросить предмет вам нужно выбрать его");

		return;
	}


	new
		title[LEN_ITEM_TITLE],
		string[60 + LEN_ITEM_TITLE];

	ItemFormatTitle(item, amount, title, sizeof title);
	format(string, sizeof string, "Вы хотите положить этот предмет на землю?\n\n%s", title);
	Dialog_Open(playerid, Dialog:ItemDrop, DIALOG_STYLE_MSGBOX, "Выбросить", string, "Да", "Нет");
}


static stock ClickDelete(playerid)
{
	new
		amount,
		item = InventoryGetChosen(playerid, amount);

	if(item <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы уничтожить предмет вам нужно выбрать его");

		return;
	}


	new
		title[LEN_ITEM_TITLE],
		string[60 + LEN_ITEM_TITLE];

	ItemFormatTitle(item, amount, title, sizeof title);
	format(string, sizeof string, "Уничтожить этот предмет? Вернуть его нельзя.\n\n%s", title);
	Dialog_Open(playerid, Dialog:ItemDestroy, DIALOG_STYLE_MSGBOX, "Уничтожить", string, "Да", "Нет");
}


// These six buttons are the tabs of a shop, otherwise they work with the items of the player.
static stock ClickAction(playerid, button)
{
	if(g_old_list_over[playerid] == INV_LIST_GOODS)
	{
		ShopOnTab(playerid, button);

		return;
	}


	if(g_id_list[playerid] != INV_LIST_PLAYER)
		return;


	switch(button)
	{
		case INV_TD_INFO:
			ClickInfo(playerid);

		case INV_TD_PARK:
			LoadParkingMenu(playerid);

		case INV_TD_USE:
			ClickUse(playerid);

		case INV_TD_GIVE:
			ClickGive(playerid);

		case INV_TD_DROP:
			ClickDrop(playerid);

		case INV_TD_DELETE:
			ClickDelete(playerid);
	}
}


static stock ClickDocuments(playerid)
{
	new
		faction = g_player_info[playerid][pi_member],
		string[100];

	if(faction > 0)
		format(string, sizeof string, "%s\n%s\n\n", ITEM_NAMES[faction + 514][in_description], FACTION_RANKS[faction][g_player_info[playerid][pi_rank]]);
	else
	{
		new const JOBS[][] = {"Безработный", "Водитель автобуса", "Таксист", "Авто механик", "Дальнобойщик"};
		new job = g_player_info[playerid][pi_job];

		format(string, sizeof string, "Прожил в штате: %i\n%s\n\n", g_player_info[playerid][pi_level], JOBS[(1 <= job < sizeof JOBS) ? job : 0]);
	}


	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, string);

	GestureShowCard(playerid);
	ApplyAnimationEx(playerid, "GHANDS", "gsign5LH", 4.1, 0, 0, 0, 0, 0, 1);
}


static stock ClickPhone(playerid)
{
	if(g_player_info[playerid][pi_phone_number] <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет телефона");

		return;
	}


	new string[100];

	g_dialog_slot[playerid] = INV_TD_PHONE;
	format(string, sizeof string, "Номер: %i | Баланс телефона: %i$", g_player_info[playerid][pi_phone_number], g_player_info[playerid][pi_mobile]);

	if(g_phone_off[playerid] == 0)
		Dialog_Open(playerid, Dialog:PhoneMenu, DIALOG_STYLE_LIST, string, "- Набрать номер\n- Отправить сообщение\n- Включить телефон", "Выбрать", "Отмена");
	else
		Dialog_Open(playerid, Dialog:PhoneMenu, DIALOG_STYLE_LIST, string, "- Позвонить\n- Отправить сообщение\n- Выключить телефон", "Выбрать", "Отмена");
}


static stock ClickMoney(playerid)
{
	new target = g_target_player[playerid];

	if(target <= -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выделите персонажа для перевода");

		return;
	}


	if(!TargetIsNear(playerid, target))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок слишком далеко");

		return;
	}


	if(g_player_info[playerid][pi_cuffed] == 1)
		return;


	if(g_player_info[playerid][pi_rope] == 1)
		return;


	if(g_death_timer[playerid] != -1)
		return;


	if(g_player_info[target][pi_cuffed] == 1)
		return;


	if(g_player_info[target][pi_rope] == 1)
		return;


	if(g_death_timer[target] != -1)
		return;


	g_dialog_slot[playerid] = INV_TD_MONEY;
	DialogOpenPartner(playerid, target, Dialog:GiveMoney, DIALOG_STYLE_INPUT, "Передача денег", "Введите сумму для передачи:", "Выбрать", "Отмена");
	SetPlayerChatBubble(playerid, "Достал бумажник", COLOR_PURPLE, RADIUS_TAG, 10000);
}


// The things that the player always has with them, or the parts of the vehicle whose boot is open.
static stock ClickPocket(playerid, button)
{
	new list = g_id_list[playerid];

	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(list >= INV_LIST_SHOP)
		return;


	if(list == INV_LIST_VEHICLE)
	{
		TuningOnClick(playerid, button - INV_TD_GPS);

		return;
	}


	if(button == INV_TD_ARMOUR)
	{
		ArmourOnClick(playerid);

		return;
	}


	if(list != INV_LIST_PLAYER)
		return;


	switch(button)
	{
		case INV_TD_GPS:
			callcmd::gps(playerid);

		case INV_TD_DOCUMENTS:
			ClickDocuments(playerid);

		case INV_TD_PHONE:
			ClickPhone(playerid);

		case INV_TD_MONEY:
			ClickMoney(playerid);

		case INV_TD_CLOCK:
			if(g_player_info[playerid][pi_clock] > 0)
				callcmd::time(playerid);
			else
				SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет часов");
	}
}


static stock ClickNeed(playerid, need)
{
	switch(g_id_list[playerid])
	{
		case INV_LIST_PLAYER:
			Dialog_Message(playerid, NEED_TITLES[need][0], PLAYER_NEED_TEXTS[need], "Отмена");

		case INV_LIST_VEHICLE:
			Dialog_Message(playerid, NEED_TITLES[need][1], VEHICLE_NEED_TEXTS[min(need, 2)], "Отмена");

		case INV_LIST_HOUSE:
		{
			if(need == 0)
			{
				Dialog_Message(
					playerid,
					"Потребность: Квартплата",
					"Если индикатор потребности 'Квартплата' станет красным\nто в ближайший час у вас конфискуют дом\n\nЧтобы пополнить счёт дома\nвам нужно посетить Банк\n\nНе дайте индикатору стать красным",
					"Отмена"
				);
			}
		}

		case INV_LIST_FACTION:
			if(need == 0)
				callcmd::lm(playerid);
	}
}


// Returns 0 when the textdraw does not belong to the inventory.
stock InventoryOnClick(playerid, PlayerText:playertextid)
{
	new id = INV_TD_BUY;

	while(id < MAX_INVENTORY_TD && g_gui_inventory[playerid][id] != playertextid)
		id++;


	switch(id)
	{
		case INV_TD_USE, INV_TD_GIVE, INV_TD_DROP, INV_TD_DELETE, INV_TD_SELL, INV_TD_BIG_SLOT, INV_TD_GPS..INV_TD_CLOCK, INV_TD_HANDS, INV_TD_AMMO, INV_TD_CRAFT_LEFT, INV_TD_CRAFT_RIGHT:
			if(!StoreCheckChosen(playerid))
				return 1;
	}


	switch(id)
	{
		case INV_TD_FIRST_SLOT..MAX_SLOT_TD - 1:
			SlotOnClick(playerid, id);

		case INV_TD_BUY:
			ShopOnBuyButton(playerid);

		case INV_TD_INFO, INV_TD_PARK, INV_TD_USE, INV_TD_GIVE, INV_TD_DROP, INV_TD_DELETE:
			ClickAction(playerid, id);

		case INV_TD_PLAYER:
			InventoryOpenPlayer(playerid);

		case INV_TD_SELL:
			ClickSell(playerid);

		case INV_TD_FACTION:
			OpenFactionWarehouse(playerid);

		case INV_TD_VEHICLE:
			ClickVehicle(playerid);

		case INV_TD_HOUSE:
			ClickHouse(playerid);

		case INV_TD_MENU:
			ClickMenu(playerid);

		case INV_TD_CLOSE:
			HidePlayerInventory(playerid);

		case INV_TD_BIG_SLOT:
			ClothesOnClick(playerid);

		case INV_TD_GPS..INV_TD_CLOCK:
			ClickPocket(playerid, id);

		case INV_TD_HANDS:
			HandsOnClick(playerid);

		case INV_TD_AMMO:
			AmmoOnClick(playerid);

		case INV_TD_CRAFT_LEFT, INV_TD_CRAFT_RIGHT:
			CraftOnPartClick(playerid, id);

		case INV_TD_CRAFT_RESULT:
			CraftOnResultClick(playerid);

		case INV_TD_CRAFT:
			CraftOnMakeClick(playerid);

		case INV_TD_NEED..INV_TD_NEED + 3:
			ClickNeed(playerid, id - INV_TD_NEED);

		case INV_TD_TITLE:
		{
		}

		default:
			return 0;
	}


	return 1;
}
