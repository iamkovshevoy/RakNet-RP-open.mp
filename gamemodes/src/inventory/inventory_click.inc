#if defined _inventory_inventory_click_included
	#endinput
#endif
#define _inventory_inventory_click_included

// Clicks on the inventory window. The slots are in inventory_slots.inc and inventory_equip.inc, the shops in inventory_shop.inc.

enum SellPointEnum
{
	Float:spX,
	Float:spY,
	Float:spZ,
	spItem,
	spStock, // the warehouse that gets the things, -1 - none
	spRefusal[72]
};

// Where things are sold besides the farms.
stock const SELL_POINTS[][SellPointEnum] =
{
	{-440.5298, -60.5438, 59.0165, D_WOODEN, STOCK_WOOD, "[Покупатель] Я тут это не приму, если есть древесина приходи"},
	{-123.8001, -315.5641, 2.7646, D_PRODUCT, STOCK_FOOD, "[Покупатель] Я тут это не приму, если есть продукты приходи"},
	{581.1123, 864.0746, -43.4024, D_ROCK, STOCK_ORE, "[Покупатель] Я тут это не приму, если есть руда приходи"},
	{333.6918, 1124.5635, 1083.8903, D_DRUG_FLORA_LIGHT, -1, "[Покупатель] Я тут это не приму, если есть трава приходи"} // and D_DRUG_FLORA_HARD
};

// What the four indicators mean: the player, the vehicle.
stock const NEED_TITLES[4][2][] =
{
	{"Потребность: Голод", "Потребность: Ремонт"},
	{"Потребность: Жажда", "Потребность: Бензин"},
	{"Потребность: Чистота тела", "Цветовой слой"},
	{"Потребность: Наркозависимость", "Цветовой слой"}
};

stock const PLAYER_NEED_TEXTS[4][] =
{
	"Если индикатор потребности 'Голод' станет красным\nто вы в ближайшие минуты начнёте терять здоровье\n\nЧтобы пополнить голод\nвам нужно съесть что нибудь\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Жажда' станет красным\nто вы в ближайшие минуты начнёте терять здоровье\n\nЧтобы пополнить потребность в воде\nвам нужно выпить что нибудь\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Чистота тела' станет красным\nто в ближайшие минуты ваш персонаж будет выглядеть ужасно\n\nЧтобы пополнить потребность нужно\nвам нужно чаще мыться\nВ любом открытом доме введите /hm\nдалее выберите 'принять ванну'\n\nНе дайте индикатору стать красным",
	"Если индикатор потребности 'Наркозависимость' станет красным\nто в ближайшие минуты у вас начнётся ломка\n\nЧтобы пополнить потребность 'Наркозависимость'\nвам нужно больше употреблять лекарства 'Метадоксил'\nтак же ломку можно сбить обычными наркотиками\n\nНе дайте индикатору стать красным"
};

stock const VEHICLE_NEED_TEXTS[3][] = // the last one is for the two indicators of the colour
{
	"Если индикатор потребности 'Ремонт' станет красным\nвызовите механика по телефону",
	"Если индикатор потребности 'Бензин' станет красным\nто в ближайшие минуты ваш транспорт заглохнет\nи вы не сможете его использовать\nЧтобы пополнить потребность вызовите механика по телефону\nили вы можете доехать к ближайшей автозаправке\nНе дайте индикатору стать красным",
	"Чтобы перекрасить транспорт нужна краска\nКраску можно приобрести в автосалоне\nИли вы можете воспользоваться услугами механника\nесли вы хотите самостоятельно\nперекрасить свой транспорт\nвозьмите краску в руки\nдалее выделите авто и нажмите H"
};

// The index in SELL_POINTS or -1
stock Sell_FindPoint(playerid, Float:range)
{
	for(new i; i < sizeof(SELL_POINTS); i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, range, SELL_POINTS[i][spX], SELL_POINTS[i][spY], SELL_POINTS[i][spZ])) return i;
	}
	return -1;
}

stock Sell_AskAmount(playerid, bool:farm)
{
	new const TEXT[] = "Вы уверены, что хотите продать предмет?\nВведите количество";
	if(farm) Dialog_Open(playerid, Dialog:ItemSellArea, DIALOG_STYLE_INPUT, "Продажа", TEXT, "Да", "Отмена");
	else Dialog_Open(playerid, Dialog:ItemSell, DIALOG_STYLE_INPUT, "Продажа", TEXT, "Да", "Отмена");
	return 1;
}

static stock Click_Sell(playerid)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] >= INV_LIST_SHOP) return;
	if(g_IdSlot[playerid] == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выберите предмет из инвентаря");
		return;
	}
	if(Sell_FindPoint(playerid, 20.0) != -1)
	{
		Sell_AskAmount(playerid, false);
		return;
	}


	new os = g_PlayerAreaID[playerid];
	if(os == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле места продажи, для поиска используйте /gps - по работе");
		return;
	}
	if(g_AreaType[os] != D_GUN_AREA_TYPE_33 && g_AreaType[os] != D_GUN_AREA_TYPE_9) return;
	if(5 <= g_BusinessInfo[g_AreaId[os]][bClass] <= 10) Sell_AskAmount(playerid, true);
}

// The boot of the transport of a faction or a business is only for its people, the lock is not asked in a business.
static stock bool:Boot_IsOpenFor(playerid, vehicleid)
{
	new owner = g_VehicleInfo[vehicleid][Faction];
	if(VEHICLE_FACTIONS[owner] != 0 && VEHICLE_FACTIONS[owner] != g_PlayerInfo[playerid][pMember]) return false;
	if(5 <= owner <= 10)
	{
		new business = g_PlayerInfo[playerid][pBiz];
		if(business == -1)
		{
			business = g_PlayerInfo[playerid][pJob];
			if(business == 0) return false;
		}
		return owner == g_BusinessInfo[business][bClass];
	}
	return g_VehicleInfo[vehicleid][Locked] != 1;
}

static stock Click_Vehicle(playerid)
{
	if(g_IdList[playerid] == INV_LIST_VEHICLE) return;

	new vehicleid = Vehicle_FindToOpen(playerid);
	if(vehicleid == INVALID_VEHICLE_ID)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться рядом с транспортом");
		return;
	}
	foreach(new i: Player)
	{
		if(i == playerid || g_IdVehicleinv[i] != vehicleid) continue;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Один из игроков уже использует багажник транспорта");
		Inventory_ForgetStorage(playerid, INV_LIST_VEHICLE);
		return;
	}
	g_IdVehicleinv[playerid] = vehicleid;
	if(!IsPlayerInAnyVehicle(playerid)) Vehicle_SetTarget(playerid, vehicleid);
	VehicleInventory_Show(playerid, vehicleid, !Boot_IsOpenFor(playerid, vehicleid));
}

// The house or the garage where the player stands, -1 - none
static stock House_FindInside(playerid)
{
	new const area = g_PlayerAreaID[playerid];
	if(area == -1) return -1;
	switch(g_AreaType[area])
	{
		case D_GUN_AREA_TYPE_26, D_GUN_AREA_TYPE_27, D_GUN_AREA_TYPE_30, D_GUN_AREA_TYPE_32, D_GUN_AREA_TYPE_34: return g_AreaId[area];
	}
	return -1;
}

static stock Click_House(playerid)
{
	if(g_IdList[playerid] == INV_LIST_HOUSE) return;

	new const houseid = House_FindInside(playerid);
	if(houseid == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в доме");
		return;
	}
	foreach(new i: Player)
	{
		if(i == playerid || g_IdHouse[i] != houseid) continue;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Один из игроков уже использует склад дома");
		Inventory_ForgetStorage(playerid, INV_LIST_HOUSE);
		return;
	}

	new const bool:locked = (g_HouseInfo[houseid][hLock] == 1);
	if(locked) Inventory_ForgetStorage(playerid, INV_LIST_HOUSE);
	else g_IdHouse[playerid] = houseid;
	HouseInventory_Show(playerid, houseid, locked);
	if(locked) SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома закрыт");
}

static stock Click_Menu(playerid)
{
	switch(g_IdList[playerid])
	{
		case INV_LIST_PLAYER: callcmd::menu(playerid);
		case INV_LIST_VEHICLE: if(g_IdVehicleinv[playerid] > -1) ShowStatsCar(playerid, g_IdVehicleinv[playerid]);
		case INV_LIST_HOUSE: callcmd::hm(playerid);
		case INV_LIST_FACTION: callcmd::lm(playerid);
	}
}

static stock Click_Info(playerid)
{
	if(g_IdSlot[playerid] != -1)
	{
		new list = g_OldList[playerid], cell = g_IdSlot[playerid] - INV_TD_FIRST_SLOT;
		ShowPlayerInventoryDialog(playerid, g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell], g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell], true);
	}
	else if(g_IdSlotLeft[playerid] == INV_TD_HANDS) ShowPlayerInventoryDialog(playerid, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1], g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1], false);
	else SendClientMessage(playerid, COLOR_WARNING, "[!] Выберите предмет");
}

static stock Click_Use(playerid)
{
	if(IsPlayerInAnyVehicle(playerid)) return;

	new target = g_Targetplayer[playerid];
	if(target != -1)
	{
		new string[90];
		format(string, sizeof(string), "Использовать этот предмет на игрока %s", g_PlayerInfo[target][pName]);
		Dialog_OpenPartner(playerid, target, Dialog:ItemUseOn, DIALOG_STYLE_MSGBOX, "Использование", string, "ОК", "Отмена");
	}
	else if(g_Targetcar[playerid] != -1) Use_ItemOnVehicle(g_Targetcar[playerid], playerid);
	else Use_ItemOnMyself(playerid);
}

static stock bool:Target_IsNear(playerid, target)
{
	return GetPlayerDistanceFromPoint(target, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) < 5.0;
}

static stock Click_Give(playerid)
{
	new target = g_Targetplayer[playerid];
	if(target <= -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы передать предмет нужно выделить игрока/автомобиль (ПКМ)");
		return;
	}
	if(g_IdSlot[playerid] == -1 && g_IdSlotLeft[playerid] != INV_TD_HANDS) return;
	if(!Target_IsNear(playerid, target) || g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1) return;

	new string[100];
	format(string, sizeof(string), "Вы хотите передать этот предмет игроку:\n- %s?", g_PlayerInfo[target][pName]);
	Dialog_OpenPartner(playerid, target, Dialog:ItemGive, DIALOG_STYLE_MSGBOX, "Передача", string, "Да", "Нет");
}

static stock Click_Drop(playerid)
{
	new item;
	if(g_IdSlot[playerid] != -1) item = g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY][g_IdSlot[playerid] - INV_TD_FIRST_SLOT];
	else if(g_IdSlotLeft[playerid] == INV_TD_HANDS) item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];

	if(item > 0) Dialog_Open(playerid, Dialog:ItemDrop, DIALOG_STYLE_MSGBOX, "Выбросить", "Вы хотите положить этот предмет на землю?", "Да", "Нет");
	else SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы выбросить предмет вам нужно выбрать его");
}

static stock Click_Delete(playerid)
{
	if(g_IdSlot[playerid] != -1 || g_IdSlotLeft[playerid] == INV_TD_HANDS) Dialog_Open(playerid, Dialog:ItemDestroy, DIALOG_STYLE_MSGBOX, "Уничтожить", "Вы хотите Уничтожить этот предмет?", "Да", "Нет");
	else SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы уничтожить предмет вам нужно выбрать его");
}

// These six buttons are the tabs of a shop, otherwise they work with the items of the player.
static stock Click_Action(playerid, button)
{
	if(g_OldListOver[playerid] == INV_LIST_GOODS)
	{
		Shop_OnTab(playerid, button);
		return;
	}
	if(g_IdList[playerid] != INV_LIST_PLAYER) return;

	switch(button)
	{
		case INV_TD_INFO: Click_Info(playerid);
		case INV_TD_PARK: LoadParkingMenu(playerid);
		case INV_TD_USE: Click_Use(playerid);
		case INV_TD_GIVE: Click_Give(playerid);
		case INV_TD_DROP: Click_Drop(playerid);
		case INV_TD_DELETE: Click_Delete(playerid);
	}
}

static stock Click_Documents(playerid)
{
	new faction = g_PlayerInfo[playerid][pMember], string[100];
	if(faction > 0) format(string, sizeof(string), "%s\n%s\n\n", ITEM_NAMES[faction+514][itemDescription], FACTION_RANKS[faction][g_PlayerInfo[playerid][pRank]]);
	else
	{
		new const JOBS[][] = {"Безработный", "Водитель автобуса", "Таксист", "Авто механик", "Дальнобойщик"};
		new job = g_PlayerInfo[playerid][pJob];
		format(string, sizeof(string), "Прожил в штате: %i\n%s\n\n", g_PlayerInfo[playerid][pLevel], JOBS[(1 <= job < sizeof(JOBS)) ? job : 0]);
	}
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, string);

	Gesture_ShowCard(playerid);
	ApplyAnimation_R(playerid, "GHANDS", "gsign5LH", 4.1, 0, 0, 0, 0, 0, 1);
}

static stock Click_Phone(playerid)
{
	if(g_PlayerInfo[playerid][pPhoneNumber] <= 0) return;

	new string[100];
	g_DialogSlot[playerid] = INV_TD_PHONE;
	format(string, sizeof(string), "Номер: %i | Баланс телефона: %i$", g_PlayerInfo[playerid][pPhoneNumber], g_PlayerInfo[playerid][pMobile]);
	if(g_PhoneOff[playerid] == 0) Dialog_Open(playerid, Dialog:PhoneMenu, DIALOG_STYLE_LIST, string, "- Набрать номер\n- Отправить сообщение\n- Включить телефон", "Выбрать", "Отмена");
	else Dialog_Open(playerid, Dialog:PhoneMenu, DIALOG_STYLE_LIST, string, "- Позвонить\n- Отправить сообщение\n- Выключить телефон", "Выбрать", "Отмена");
}

static stock Click_Money(playerid)
{
	new target = g_Targetplayer[playerid];
	if(target <= -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выделите персонажа для перевода");
		return;
	}
	if(!Target_IsNear(playerid, target)) return;
	if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1 || g_DeathTimer[playerid] != -1) return;
	if(g_PlayerInfo[target][pCuffed] == 1 || g_PlayerInfo[target][pRope] == 1 || g_DeathTimer[target] != -1) return;

	g_DialogSlot[playerid] = INV_TD_MONEY;
	Dialog_OpenPartner(playerid, target, Dialog:GiveMoney, DIALOG_STYLE_INPUT, "Передача денег", "Введите сумму для передачи:", "Выбрать", "Отмена");
	SetPlayerChatBubble(playerid, "Достал бумажник", COLOR_PURPLE, RADIUS_TAG, 10000);
}

// The things that the player always has with them, or the parts of the vehicle whose boot is open.
static stock Click_Pocket(playerid, button)
{
	new list = g_IdList[playerid];
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || list >= INV_LIST_SHOP) return;
	if(list == INV_LIST_VEHICLE)
	{
		Tuning_OnClick(playerid, button - INV_TD_GPS);
		return;
	}
	if(button == INV_TD_ARMOUR)
	{
		Armour_OnClick(playerid);
		return;
	}
	if(list != INV_LIST_PLAYER) return;

	switch(button)
	{
		case INV_TD_GPS: callcmd::gps(playerid);
		case INV_TD_DOCUMENTS: Click_Documents(playerid);
		case INV_TD_PHONE: Click_Phone(playerid);
		case INV_TD_MONEY: Click_Money(playerid);
		case INV_TD_CLOCK: if(g_PlayerInfo[playerid][pClock] > 0) callcmd::time(playerid);
	}
}

static stock Click_Need(playerid, need)
{
	switch(g_IdList[playerid])
	{
		case INV_LIST_PLAYER: Dialog_Message(playerid, NEED_TITLES[need][0], PLAYER_NEED_TEXTS[need], "Отмена");
		case INV_LIST_VEHICLE: Dialog_Message(playerid, NEED_TITLES[need][1], VEHICLE_NEED_TEXTS[min(need, 2)], "Отмена");
		case INV_LIST_HOUSE:
		{
			if(need == 0) Dialog_Message(playerid, "Потребность: Квартплата", "Если индикатор потребности 'Квартплата' станет красным\nто в ближайший час у вас конфискуют дом\n\nЧтобы пополнить счёт дома\nвам нужно посетить Банк\n\nНе дайте индикатору стать красным", "Отмена");
		}
		case INV_LIST_FACTION: if(need == 0) callcmd::lm(playerid);
	}
}

// Returns 0 when the textdraw does not belong to the inventory.
stock Inventory_OnClick(playerid, PlayerText:playertextid)
{
	new id = INV_TD_BUY;
	while(id < MAX_INVENTORY_TD && g_GuiInventory[playerid][id] != playertextid) id++;

	switch(id)
	{
		case INV_TD_FIRST_SLOT..MAX_SLOT_TD-1: Slot_OnClick(playerid, id);

		case INV_TD_BUY: Shop_OnBuyButton(playerid);
		case INV_TD_INFO, INV_TD_PARK, INV_TD_USE, INV_TD_GIVE, INV_TD_DROP, INV_TD_DELETE: Click_Action(playerid, id);
		case INV_TD_PLAYER: openplayerinv(playerid);
		case INV_TD_SELL: Click_Sell(playerid);
		case INV_TD_FACTION: OpenFactionWarehouse(playerid);
		case INV_TD_VEHICLE: Click_Vehicle(playerid);
		case INV_TD_HOUSE: Click_House(playerid);
		case INV_TD_MENU: Click_Menu(playerid);
		case INV_TD_CLOSE: HidePlayerInventory(playerid);

		case INV_TD_BIG_SLOT: Clothes_OnClick(playerid);
		case INV_TD_GPS..INV_TD_CLOCK: Click_Pocket(playerid, id);
		case INV_TD_HANDS: Hands_OnClick(playerid);
		case INV_TD_AMMO: Ammo_OnClick(playerid);
		case INV_TD_CRAFT_LEFT, INV_TD_CRAFT_RIGHT: Craft_OnPartClick(playerid, id);
		case INV_TD_CRAFT_RESULT: Craft_OnResultClick(playerid);
		case INV_TD_CRAFT: Craft_OnMakeClick(playerid);
		case INV_TD_NEED..INV_TD_NEED+3: Click_Need(playerid, id - INV_TD_NEED);
		case INV_TD_TITLE: {}
		default: return 0;
	}
	return 1;
}
