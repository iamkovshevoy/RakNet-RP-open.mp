#if defined _inventory_inventory_dialogs_included
	#endinput
#endif
#define _inventory_inventory_dialogs_included

const ORE_PRICE_BRONZE = 7; // бронз вип
const ORE_PRICE_SILVER = 8; // сильвер вип
const ORE_PRICE_GOLD = 10; // голд вип

DialogResponse:ItemDrop(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(response)
	{
		if(g_id_slot[playerid] != -1)
			GroundItemDropInventory(playerid);

		else if(g_id_slot_left[playerid] == 74)
			GroundItemDropHands(playerid, 0);
	}

	return 1;
}


DialogResponse:ItemSteal(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_flood_drop_pick[playerid] == g_unix)
			return 1;


		g_flood_drop_pick[playerid] = g_unix;

		StealItemStart(playerid, 15);


		return 1;
	}
	else
		return 1;
}


DialogResponse:ItemGive(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(response)
	{
		new target = DialogGetPartner(playerid);

		if(target != INVALID_PLAYER_ID && target == g_target_player[playerid])
		{
			if(GetPlayerDistanceFromPoint(target, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) >= 5)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок слишком далеко");

			else if(g_player_info[playerid][pi_cuffed] == 1 || g_player_info[playerid][pi_rope] == 1 || g_death_timer[playerid] != -1)
				return 1;


			new
				amount,
				item = InventoryGetChosen(playerid, amount);

			if(item <= 0)
				return 1;


			new
				title[LEN_ITEM_TITLE],
				give_text[70 + LEN_ITEM_TITLE];

			ItemFormatTitle(item, amount, title, sizeof title);
			format(give_text, sizeof give_text, "- %s\nхочет передать вам предмет\n\n%s", g_player_info[playerid][pi_name], title);

			if(!DialogOpenPartner(target, playerid, Dialog:ItemOffer, DIALOG_STYLE_MSGBOX, "Передача", give_text, "Принять", "Отмена"))
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


			g_player_temp[target][pt_offer_item] = item;
			g_player_temp[target][pt_offer_amount] = amount;


			return 1;
		}
	}

	return 1;
}


static stock bool:OfferPutItem(playerid, giver, item, value)
{
	if(item == 0)
		return false;


	if(!GiveInventory(playerid, value, item))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		SendClientMessage(giver, COLOR_WARNING, "[!] У игрока нет места в инвентаре");

		return false;
	}


	ShowMessageTd(giver, "-", 1, item, value);
	ShowMessageTd(playerid, "+", 1, item, value);


	return true;
}


// What the giver has chosen in the window goes to the player: from one of the 48 cells or from the hands
DialogResponse:ItemOffer(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		SetPlayerChatBubble(playerid, "отказался(-ась) от предложения", COLOR_PURPLE, RADIUS_TAG, 10000);

		return 1;
	}


	new const giver = DialogGetPartner(playerid);

	if(giver == INVALID_PLAYER_ID)
		return 1;


	if(GetPlayerDistanceFromPoint(giver, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) >= 5)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок слишком далеко");


	new
		amount,
		item = StoreCheckChosen(giver) ? InventoryGetChosen(giver, amount) : 0;

	// the giver could choose another item while the offer was open
	if(item != g_player_temp[playerid][pt_offer_item] || amount != g_player_temp[playerid][pt_offer_amount])
	{
		SendClientMessage(giver, COLOR_WARNING, "[!] Передача отменена: выбранный предмет изменился");

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Передача отменена: игрок убрал или сменил предмет");
	}


	if(g_id_slot[giver] != -1)
	{
		new const
			list = g_old_list[giver],
			cell = g_id_slot[giver] - INV_TD_FIRST_SLOT;

		if(!OfferPutItem(playerid, giver, item, amount))
			return 1;


		InventorySetCell(giver, list, cell, 0, 0);
		UpdateInventorySlot(giver, 0, g_id_slot[giver], list);
		g_id_slot[giver] = -1;
	}

	else if(g_id_slot_left[giver] == INV_TD_HANDS)
	{
		if(!OfferPutItem(playerid, giver, item, amount))
			return 1;


		ResetPlayerGun(giver);
		UpdateInventorySlot(giver, 0, INV_TD_HANDS, INV_LIST_PLAYER);
		g_carry_anim[giver] = 0;
		SetPlayerSpecialActionEx(giver, SPECIAL_ACTION_NONE);
	}


	InventoryStoreSave(giver); // both at once: after a crash the item is only in one place
	InventoryStoreSave(playerid);


	return 1;
}


// Transfers between players, for the search of cheaters
static stock MoneyWriteLog(playerid, targetid, amount)
{
	new query[236];

	mysql_format(g_sql, query, sizeof query, "INSERT INTO `"TBL_CASH_LOG"` (`userid`, `toid`, `money`, `m_date`, `ip`, `toip`, `m_o_date`) \
		VALUES ('%i', '%i', '%i', '%i', '%e', '%e', '%i.%i.%i')",
		g_player_info[playerid][pi_id], g_player_info[targetid][pi_id], amount, g_unix, g_player_info[playerid][pi_ip], g_player_info[targetid][pi_ip], g_day, g_month, g_year);
	mysql_tquery(g_sql, query, "", "");

	if(amount < 90000)
		return;


	new text[141];

	format(
		text,
		sizeof text,
		"<ID:%i> Игрок: %s передал: %i | <ID:%i> Игрок: %s получил: %i",
		playerid,
		g_player_info[playerid][pi_name],
		amount,
		targetid,
		g_player_info[targetid][pi_name],
		amount
	);
	AdminMessage(text, COLOR_NOTICE);
}


static stock MoneyStopAnimation(playerid)
{
	if(g_is_animating[playerid] != 1)
		return;


	g_is_animating[playerid] = 0;
	ClearAnimations(playerid, SYNC_ALL);
}


DialogResponse:GiveMoney(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		SetPlayerChatBubble(playerid, "убрал(а) бумажник в карман", COLOR_PURPLE, RADIUS_TAG, 10000);

		return 1;
	}


	new const
		targetid = DialogGetPartner(playerid),
		amount = strval(inputtext);

	if(targetid == INVALID_PLAYER_ID || targetid != g_target_player[playerid])
		return 1;


	if(!(1 <= amount <= 100000))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверная сумма, введите от 1$ до 100 000$");


	if(g_player_info[playerid][pi_cash] < amount)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");


	if(!IsPlayerNearPlayer(5.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко");


	MoneyGiveCash(playerid, -amount);
	MoneyGiveCash(targetid, amount);
	MoneyWriteLog(playerid, targetid, amount);

	SetPlayerChatBubble(playerid, "достал(а) бумажник и передал(а) деньги %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[targetid][pi_name]);
	MoneyStopAnimation(playerid);
	MoneyStopAnimation(targetid);
	TimerStop(g_giver_timers[targetid]);
	g_giver_timers[targetid] = SetTimerEx("GiveAnimationEnd", 1220, false, "i", targetid);
	ApplyAnimationEx(playerid, "DEALER", "shop_pay", 4.1, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(targetid, 1052, 0.0, 0.0, 0.0);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(targetid, COLOR_WARNING, "[!] Вам передали деньги");


	return 1;
}


// The amount from the dialog of a sale, 0 - it is wrong, then the dialog is shown again
static stock SellReadAmount(playerid, const inputtext[], bool:farm)
{
	new amount;

	if(!sscanf(inputtext, "i", amount))
	{
		if(amount < 1 || amount > 1000)
			SendClientMessage(playerid, COLOR_WARNING, "[Продажа] Введите количество от 1 до 1000");

		else
		{
			new count;

			InventoryGetChosen(playerid, count);

			if(amount <= count)
				return amount;


			SendClientMessage(playerid, COLOR_WARNING, "[Продажа] У вас всего: %i", count);
		}
	}


	SellAskAmount(playerid, farm);


	return 0;
}


static stock SellGetPrice(playerid, item)
{
	if(item == ITEM_DRUG_FLORA_HARD)
		return 10;


	if(item == ITEM_DRUG_FLORA_LIGHT)
		return 5;


	switch(g_player_info[playerid][pi_donate_rank])
	{
		case 1:
			return ORE_PRICE_BRONZE;

		case 2:
			return ORE_PRICE_SILVER;

		case 3:
			return ORE_PRICE_GOLD;
	}


	return ORE_PRICE;
}


static stock SellShowEarned(playerid, item, amount, money)
{
	if(item == ITEM_DRUG_FLORA_HARD || item == ITEM_DRUG_FLORA_LIGHT)
	{
		SendClientMessage(playerid, -1, "Вы заработали {55AAFF}%i$", money);

		return;
	}


	new const VIP_NAMES[][] = {"", "[Bronze VIP]  ", "[Silver VIP]  ", "[Gold VIP]  "};
	new rank = g_player_info[playerid][pi_donate_rank];

	if(rank < 1 || rank > 3)
		rank = 0;


	SendClientMessage(playerid, -1, "%sВы заработали {55AAFF}%i$ за %i", VIP_NAMES[rank], money, amount);

	if(rank != 0)
		return;


	SendClientMessage(playerid, COLOR_SUCCESS, "Вы можете зарабатывать больше, если у вас VIP-аккаунт");
	SendClientMessage(playerid, COLOR_SUCCESS, "Для этого в панели игрока выберите раздел 'Пополнить счёт'");
	SendClientMessage(playerid, -1, "- Заработок с Bronze VIP: {FF8080}%i$", amount * ORE_PRICE_BRONZE);
	SendClientMessage(playerid, -1, "- Заработок с Silver VIP: {FF8080}%i$", amount * ORE_PRICE_SILVER);
	SendClientMessage(playerid, -1, "- Заработок с Gold VIP:  {FF8080}%i$", amount * ORE_PRICE_GOLD);
}


DialogResponse:ItemSell(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return 1;


	if(g_id_slot[playerid] == -1)
		return 1;


	new amount = SellReadAmount(playerid, inputtext, false);

	if(amount == 0)
		return 1;


	new point = SellFindPoint(playerid, 30.0);

	if(point == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко от покупателя");


	new
		id = g_id_slot[playerid],
		list = g_old_list[playerid],
		item = g_inventory_slot_object[playerid][list][isl_item][id - INV_TD_FIRST_SLOT];

	if(!SellPointTakes(point, item))
		return SendClientMessage(playerid, COLOR_WARNING, SELL_POINTS[point][sp_refusal]);


	if(SELL_POINTS[point][sp_stock] != -1)
		StockChange(SELL_POINTS[point][sp_stock], amount);


	new
		left = InventoryTakeFromCell(playerid, list, id - INV_TD_FIRST_SLOT, amount),
		money = amount * SellGetPrice(playerid, item);

	MoneyGiveCash(playerid, money);
	SellShowEarned(playerid, item, amount, money);
	UpdateInventorySlot(playerid, left, id, list);
	g_id_slot[playerid] = -1;


	return 1;
}


DialogResponse:ItemSellArea(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return 1;


	if(g_id_slot[playerid] == -1)
		return 1;


	new
		amount = SellReadAmount(playerid, inputtext, true),
		os = AreaFindPlace(playerid);

	if(amount == 0)
		return 1;


	if(os == -1)
		return 1;


	if(g_area_type[os] != AREA_TYPE_BUSINESS && g_area_type[os] != AREA_TYPE_BUSINESS_EXIT)
		return 1;


	new business = g_area_id[os];

	if(g_business_info[business][bi_class] < 5 || g_business_info[business][bi_class] > 10)
		return 1;


	// the owner is not paid, see SellItems
	if(business != g_player_info[playerid][pi_business] && g_business_info[business][bi_cash] - amount * g_business_info[business][bi_entrance_cost] < 2000)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно средств на счету бизнеса");


	if(g_business_info[business][bi_farm_stock] + amount > g_business_info[business][bi_max_products2])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно места на складе бизнеса");


	SellItems(playerid, amount, business);


	return 1;
}


// Moves a part of the chosen stack to the slot at the left of the window
DialogResponse:ItemUseCount(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return g_left_slot_id[playerid] = 0;


	if(g_id_slot[playerid] == -1)
		return 1;


	new
		id = g_id_slot[playerid],
		list = g_old_list[playerid],
		cell = id - INV_TD_FIRST_SLOT,
		value;
	new
		item = g_inventory_slot_object[playerid][list][isl_item][cell],
		count = g_inventory_slot_object[playerid][list][isl_amount][cell];

	if(item == 0)
		return 1;


	new bool:wrong = bool:sscanf(inputtext, "i", value);

	if(wrong || value < 1 || value > count)
	{
		if(!wrong)
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] У вас всего: %i", count);

		return Dialog_Open(playerid, Dialog:ItemUseCount, DIALOG_STYLE_INPUT, "Количество", "Введите количество, которое хотите использовать", "Да", "Отмена");
	}


	if(InventoryTakeFromCell(playerid, list, cell, value) == 0)
		UpdateInventorySlot(playerid, 0, id, list);
	else if(list == g_id_list[playerid]) // on another page this cell can be hidden
		InventoryShowColour(playerid, id, BOX_BACKGROUND_COLOR);


	new left = g_left_slot_id[playerid] - INV_TD_HANDS - 1;

	g_left_inventory[playerid][li_item][left] = item;
	g_left_inventory[playerid][li_amount][left] += value;
	UpdateInventorySlot(playerid, item, g_left_slot_id[playerid], list);
	g_id_slot[playerid] = g_id_slot_left[playerid] = -1;
	g_left_slot_id[playerid] = 0;


	return 1;
}


// Sells the chosen item to the player for the price of its cell. Returns 0 if there is no money or no space for it.
static stock ShopBuyGoods(playerid, list, amount)
{
	new
		cell = g_dialog_slot[playerid],
		item = g_inventory_slot_object[playerid][list][isl_item][cell],
		price = g_inventory_slot_object[playerid][list][isl_amount][cell];

	if(g_player_info[playerid][pi_cash] < price)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Продавец: У вас недостаточно денег для покупки");

		return 0;
	}


	if(!GiveInventory(playerid, amount, item))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return 0;
	}


	MoneyGiveCash(playerid, -price);

	if(ShopShowsAmount(item, amount))
		SendClientMessage(playerid, COLOR_SUCCESS, "[Покупка] Куплено: %s, %i шт за %i$", ITEM_NAMES[item][in_name], amount, price);
	else
		SendClientMessage(playerid, COLOR_SUCCESS, "[Покупка] Куплено: %s за %i$", ITEM_NAMES[item][in_name], price);


	return 1;
}


DialogResponse:TuningBuy(playerid, response, listitem, inputtext[])
{
	if(response && ShopBuyGoods(playerid, INV_LIST_GOODS, 1))
		ShowMessageTd(playerid, "+", 1, g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][g_dialog_slot[playerid]], 1);


	g_dialog_slot[playerid] = 0;


	return 1;
}


// How many are in one purchase; for clothes it is their condition.
stock GoodsGetAmount(item)
{
	switch(item)
	{
		case 13, 581..586:
			return 100;

		case 14..19:
			return 1000;

		case 20, 21:
			return 3;
	}

	return GetItemSkin(item) != -1 ? 100 : 1;
}


DialogResponse:ShopBuyItem(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new
			item = g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][g_dialog_slot[playerid]],
			amount = GoodsGetAmount(item);

		if(ShopBuyGoods(playerid, INV_LIST_GOODS, amount))
			ShowMessageTd(playerid, "+", 1, item, GetItemSkin(item) != -1 ? 1 : amount);
	}


	g_dialog_slot[playerid] = 0;


	return 1;
}


static stock ItemAskAmount(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:ItemTake,
		DIALOG_STYLE_INPUT,
		"Введите количество",
		"Введите количество, которое хотите взять\nПредмет будет помещён в свободный слот в инвентаре",
		"Да",
		"Отмена"
	);
}


// A part of the chosen things goes to an empty cell of the same page
DialogResponse:ItemTake(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return 1;


	if(g_id_slot[playerid] == -1)
		return 1;


	new const
		list = g_old_list[playerid],
		cell = g_id_slot[playerid] - INV_TD_FIRST_SLOT;
	new const
		item = g_inventory_slot_object[playerid][list][isl_item][cell],
		count = g_inventory_slot_object[playerid][list][isl_amount][cell];

	if(item == 0)
		return 1;


	new amount;

	if(sscanf(inputtext, "i", amount))
		return ItemAskAmount(playerid);


	if(!(1 <= amount < count))
	{
		SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] У вас всего: %i", count);

		return ItemAskAmount(playerid);
	}


	if(list != g_id_list[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала перенесите предмет в инвентарь");


	for(new i, cells = min(InventoryCountCells(playerid, list), INV_CELLS); i < cells; i++)
	{
		if(g_inventory_slot_object[playerid][list][isl_item][i] != 0)
			continue;


		InventorySetCell(playerid, list, cell, item, count - amount);
		InventorySetCell(playerid, list, i, item, amount);
		UpdateInventorySlot(playerid, item, INV_TD_FIRST_SLOT + i, list);
		InventoryShowColour(playerid, g_id_slot[playerid], BOX_BACKGROUND_COLOR);
		g_id_slot[playerid] = -1;


		return 1;
	}


	return SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Нет места");
}


DialogResponse:ItemInfo(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_id_slot[playerid] != -1)
		{
			if(ITEM_INFO[g_inventory_slot_object[playerid][g_old_list[playerid]][isl_item][g_id_slot[playerid] - 12]][ii_type] == 0)
			{
				ItemAskAmount(playerid);

				return 1;
			}
			else
			{
				SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Этот предмет невозможно разделить");

				return 1;
			}
		}
	}

	return 1;
}


stock BusinessGetAmount(item)
{
	switch(ITEM_INFO[item][ii_type_used])
	{
		case 1, 2, 5:
			return 10; // seeds
	}

	return GetItemSkin(item) != -1 ? 100 : 1;
}


// The page keeps the goods and the prices it was opened with, the business gets its present markup
static stock bool:BusinessPageIsActual(playerid, business)
{
	if(g_id_biz[playerid] != business)
		return false;


	new const
		cell = g_dialog_slot[playerid],
		item = g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_item][cell];

	return g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_amount][cell] == ITEM_INFO[item][ii_buy_price] + g_business_info[business][bi_price_prod];
}


static stock BusinessSell(playerid, business)
{
	if(!BusinessPageIsActual(playerid, business))
	{
		HidePlayerInventory(playerid);
		SendClientMessage(playerid, COLOR_WARNING, "[!] Цены изменились, откройте магазин заново");

		return;
	}


	if(g_business_info[business][bi_products] < 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Продавец: На складе закончился этот товар");

		return;
	}


	if(!ShopBuyGoods(playerid, INV_LIST_SHOP, BusinessGetAmount(g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_item][g_dialog_slot[playerid]])))
		return;


	g_business_info[business][bi_cash] += g_business_info[business][bi_price_prod];
	g_business_info[business][bi_products]--;
	BusinessSaveStock(business);
}


DialogResponse:ShopBuy(playerid, response, listitem, inputtext[])
{
	new areaid = AreaFindPlace(playerid);

	if(response && areaid != -1)
	{
		if(g_area_type[areaid] == AREA_TYPE_BUSINESS || g_area_type[areaid] == AREA_TYPE_BUSINESS_EXIT)
			BusinessSell(playerid, g_area_id[areaid]);
	}


	g_dialog_slot[playerid] = 0;


	return 1;
}


DialogResponse:ShopBuyOther(playerid, response, listitem, inputtext[])
{
	if(response)
		ShopBuyGoods(playerid, INV_LIST_SHOP, 1);


	g_dialog_slot[playerid] = 0;


	return 1;
}


DialogResponse:PaintBuy(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_player_info[playerid][pi_cash] < 1000)
		{
			SendClientMessage(playerid, COLOR_WARNING, "Продавец: У вас недостаточно денег для покупки");
			g_dialog_slot[playerid] = 0;

			return 1;
		}


		new const
			cell = g_dialog_slot[playerid],
			item = g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_item][cell];

		if(GiveInventory(playerid, g_inventory_slot_object[playerid][INV_LIST_GOODS][isl_amount][cell], item))
		{
			MoneyGiveCash(playerid, -1000);
			SendClientMessage(playerid, COLOR_SUCCESS, "[Покупка] Куплено: %s за 1000$", ITEM_NAMES[item][in_name]);
		}
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
	}


	g_dialog_slot[playerid] = 0;


	return 1;
}


DialogResponse:ItemUseOn(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return 1;


	new target = DialogGetPartner(playerid);

	if(target != INVALID_PLAYER_ID && target == g_target_player[playerid])
		UseItemOnPlayer(playerid, target);


	return 1;
}


DialogResponse:ItemDestroy(playerid, response, listitem, inputtext[])
{
	if(response && !StoreCheckChosen(playerid))
		return 1;


	if(!response)
		return 1;
	else
		DeleteInventory(playerid);

	return 1;
}
