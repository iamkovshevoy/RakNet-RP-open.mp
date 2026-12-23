#if defined _inventory_inventory_dialogs_included
	#endinput
#endif
#define _inventory_inventory_dialogs_included

DialogResponse:ItemDrop(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_IdSlot[playerid] != -1) DGun_DropInventory(playerid);
		else if(g_IdSlotLeft[playerid] == 74)DGun_DropHands(playerid,0);
	}
	return 1;
}

DialogResponse:ItemSteal(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_FloodDropPick[playerid] == g_Unix) return 1;
		g_FloodDropPick[playerid] = g_Unix;

		stolen_object(playerid,15);
		return 1;
	}
	else return 1;
}

DialogResponse:ItemGive(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new target = Dialog_GetPartner(playerid);
		if(target != INVALID_PLAYER_ID && target == g_Targetplayer[playerid])
		{
			if(GetPlayerDistanceFromPoint(target, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) >= 5)return 1;
			else if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1 || g_DeathTimer[playerid] != -1)return 1;
			
			new giveText[100];
			format(giveText,sizeof(giveText),"- %s\nХочет передать вам предмет",g_PlayerInfo[playerid][pName]);
			if(!Dialog_OpenPartner(target,playerid,Dialog:ItemOffer,DIALOG_STYLE_MSGBOX, "Передача",giveText, "Принять", "Отмена")) return SendClientMessage(playerid, COLOR_WARNING,"[!] Игрок занят, повторите позже");
			return 1;
		}
	}
	return 1;
}

static stock bool:Offer_PutItem(playerid, giver, item, value)
{
	if(item == 0) return false;
	if(!GiveInventory(playerid, value, item))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		SendClientMessage(giver, COLOR_WARNING, "[!] У игрока нет места в инвентаре");
		return false;
	}
	ShowMessageTD(giver, "-", 1, item, value);
	ShowMessageTD(playerid, "+", 1, item, value);
	return true;
}

// What the giver has chosen in the window goes to the player: from one of the 48 cells or from the hands
DialogResponse:ItemOffer(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		SetPlayerChatBubble(playerid, "Отказался от предложения", COLOR_PURPLE, RADIUS_TAG, 10000);
		return 1;
	}
	new const giver = Dialog_GetPartner(playerid);
	if(giver == INVALID_PLAYER_ID) return 1;
	if(GetPlayerDistanceFromPoint(giver, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) >= 5) return 1;

	if(g_IdSlot[giver] != -1)
	{
		new const list = g_OldList[giver], cell = g_IdSlot[giver] - INV_TD_FIRST_SLOT;
		if(!Offer_PutItem(playerid, giver, g_InventorySlotObject[giver][list][SLOT_INVENTORY][cell], g_InventorySlotObject[giver][list][SLOT_INVENTORY_VALUE][cell])) return 1;
		Inventory_SetCell(giver, list, cell, 0, 0);
		UpdateInventorySlot(giver, 0, g_IdSlot[giver], list);
		g_IdSlot[giver] = -1;
	}
	else if(g_IdSlotLeft[giver] == INV_TD_HANDS)
	{
		if(!Offer_PutItem(playerid, giver, g_LeftInventory[giver][SLOT_LEFT_INVENTORY][1], g_LeftInventory[giver][SLOT_LEFT_INVENTORY_VALUE][1])) return 1;
		ResetPlayerGun(giver);
		UpdateInventorySlot(giver, 0, INV_TD_HANDS, INV_LIST_PLAYER);
		g_CarryAnim[giver] = 0;
		SetPlayerSpecialAction_R(giver, SPECIAL_ACTION_NONE);
	}
	return 1;
}

// Transfers between players, for the search of cheaters
static stock Money_WriteLog(playerid, targetid, amount)
{
	new query[200];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO cash_log (userid,toid,money,m_date,ip,toip,m_o_date) VALUES (%i,%i,%i,%i,'%e','%e','%d.%d.%d')",
	g_PlayerInfo[playerid][pID], g_PlayerInfo[targetid][pID], amount, g_Unix, g_PlayerInfo[playerid][pIP], g_PlayerInfo[targetid][pIP], g_Tmpday, g_Tmpmonth, g_Tmpyear);
	mysql_tquery(g_SQL, query, "", "");

	if(amount < 90000) return;
	new text[141];
	format(text, sizeof(text), "<ID:%i> Игрок: %s Передал - %i | <ID:%i> Игрок: %s Получил - %i", playerid, g_PlayerInfo[playerid][pName], amount, targetid, g_PlayerInfo[targetid][pName], amount);
	AdminMessage(text, COLOR_NEON_STAGE_2);
}

static stock Money_StopAnimation(playerid)
{
	if(g_IsAnimating[playerid] != 1) return;
	g_IsAnimating[playerid] = 0;
	ClearAnimations(playerid, SYNC_ALL);
}

DialogResponse:GiveMoney(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		SetPlayerChatBubble(playerid, "Убрал бумажник в карман", COLOR_PURPLE, RADIUS_TAG, 10000);
		return 1;
	}
	new const targetid = Dialog_GetPartner(playerid), amount = strval(inputtext);
	if(targetid == INVALID_PLAYER_ID || targetid != g_Targetplayer[playerid]) return 1;
	if(!(1 <= amount <= 100000)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверная сумма, не более 100000 и не менее 1");
	if(g_PlayerInfo[playerid][pRCash] < amount) return SendClientMessage(playerid, COLOR_WARNING, "[!] У Вас нет столько денег");
	if(!ProxDetectorS(5.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко");

	GivePlayerMoney_J(playerid, -amount);
	GivePlayerMoney_J(targetid, amount);
	Money_WriteLog(playerid, targetid, amount);

	SetPlayerChatBubble(playerid, "Достал бумажник и передал(а) деньги %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[targetid][pName]);
	Money_StopAnimation(playerid);
	Money_StopAnimation(targetid);
	Timer_Stop(g_GiverTimers[targetid]);
	g_GiverTimers[targetid] = SetTimerEx("Anims", 1220, false, "i", targetid);
	ApplyAnimation_R(playerid, "DEALER", "shop_pay", 4.1, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(targetid, 1052, 0.0, 0.0, 0.0);
	PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
	SendClientMessage(targetid, COLOR_WARNING, "[!] Вам передали деньги");
	return 1;
}

// The amount from the dialog of a sale, 0 - it is wrong, then the dialog is shown again
static stock Sell_ReadAmount(playerid, const inputtext[], bool:farm)
{
	new amount;
	if(!sscanf(inputtext,"i",amount))
	{
		if(amount < 1 || amount > 1000) SendClientMessage(playerid,COLOR_WARNING,"[Продажа] Нельзя более 1000 и менее 1");
		else if(amount <= g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY_VALUE][g_IdSlot[playerid] - INV_TD_FIRST_SLOT]) return amount;
	}
	Sell_AskAmount(playerid, farm);
	return 0;
}

static stock Sell_GetPrice(playerid, item)
{
	if(item == D_DRUG_FLORA_HARD) return 10;
	if(item == D_DRUG_FLORA_LIGHT) return 5;
	switch(g_PlayerInfo[playerid][pDonate_Rank])
	{
		case 1: return ORE_PRICE_BRONZE;
		case 2: return ORE_PRICE_SILVER;
		case 3: return ORE_PRICE_GOLD;
	}
	return ORE_PRICE;
}

static stock Sell_ShowEarned(playerid, item, amount, money)
{
	if(item == D_DRUG_FLORA_HARD || item == D_DRUG_FLORA_LIGHT)
	{
		SendClientMessage(playerid, -1, "Вы заработали {55AAFF}%i$", money);
		return;
	}
	new const VIP_NAMES[][] = {"", "[Bronze VIP]  ", "[Silver VIP]  ", "[Gold VIP]  "};
	new rank = g_PlayerInfo[playerid][pDonate_Rank];
	if(rank < 1 || rank > 3) rank = 0;
	SendClientMessage(playerid, -1, "%sВы заработали {55AAFF}%i$ за %i", VIP_NAMES[rank], money, amount);
	if(rank != 0) return;

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы можете зарабатывать больше если у вас VIP аккаунт");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Для этого в панели игрока выберите раздел 'Пополнить счёт'");
	SendClientMessage(playerid, -1, "- Заработок с Bronz VIP: {FF8080}$%i", amount * ORE_PRICE_BRONZE);
	SendClientMessage(playerid, -1, "- Заработок с Silver VIP: {FF8080}$%i", amount * ORE_PRICE_SILVER);
	SendClientMessage(playerid, -1, "- Заработок с Gold VIP:  {FF8080}$%i", amount * ORE_PRICE_GOLD);
}

DialogResponse:ItemSell(playerid, response, listitem, inputtext[])
{
	if(!response || g_IdSlot[playerid] == -1) return 1;
	new amount = Sell_ReadAmount(playerid, inputtext, false);
	if(amount == 0) return 1;
	new point = Sell_FindPoint(playerid, 30.0);
	if(point == -1) return 1;

	new id = g_IdSlot[playerid], list = g_OldList[playerid], item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][id - INV_TD_FIRST_SLOT];
	new wanted = SELL_POINTS[point][spItem];
	if(item != wanted && (wanted != D_DRUG_FLORA_LIGHT || item != D_DRUG_FLORA_HARD)) return SendClientMessage(playerid, COLOR_WARNING, SELL_POINTS[point][spRefusal]);

	if(SELL_POINTS[point][spStock] != -1) Stock_Change(SELL_POINTS[point][spStock], amount);
	new left = Inventory_TakeFromCell(playerid, list, id - INV_TD_FIRST_SLOT, amount), money = amount * Sell_GetPrice(playerid, item);
	GivePlayerMoney_J(playerid, money);
	Sell_ShowEarned(playerid, item, amount, money);
	UpdateInventorySlot(playerid, left, id, list);
	g_IdSlot[playerid] = -1;
	return 1;
}

DialogResponse:ItemSellArea(playerid, response, listitem, inputtext[])
{
	if(!response || g_IdSlot[playerid] == -1) return 1;
	new amount = Sell_ReadAmount(playerid, inputtext, true), os = g_PlayerAreaID[playerid];
	if(amount == 0 || os == -1) return 1;
	if(g_AreaType[os] != D_GUN_AREA_TYPE_33 && g_AreaType[os] != D_GUN_AREA_TYPE_9) return 1;

	new business = g_AreaId[os];
	if(g_BusinessInfo[business][bClass] < 5 || g_BusinessInfo[business][bClass] > 10) return 1;
	// the owner is not paid, see SellItems
	if(business != g_PlayerInfo[playerid][pBiz] && g_BusinessInfo[business][bCash] - amount*g_BusinessInfo[business][bEntranceCost] < 2000) return SendClientMessage(playerid, COLOR_WARNING,"[!] Недостаточно средств на счету бизнеса");
	if(g_BusinessInfo[business][bFarmStock] + amount > g_BusinessInfo[business][bMaxProducts2]) return SendClientMessage(playerid, COLOR_WARNING,"[!] Недостаточно места на складе бизнеса");
	SellItems(playerid, amount, business);
	return 1;
}

// Moves a part of the chosen stack to the slot at the left of the window
DialogResponse:ItemUseCount(playerid, response, listitem, inputtext[])
{
	if(!response) return g_LeftSlotId[playerid] = 0;
	if(g_IdSlot[playerid] == -1) return 1;

	new id = g_IdSlot[playerid], list = g_OldList[playerid], cell = id - INV_TD_FIRST_SLOT, value;
	new item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell], count = g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];
	if(item == 0) return 1;
	new bool:wrong = bool:sscanf(inputtext,"i",value);
	if(wrong || value < 1 || value > count)
	{
		if(!wrong) SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] У вас всего: %i", count);
		return Dialog_Open(playerid,Dialog:ItemUseCount,DIALOG_STYLE_INPUT,"Количество","Введите количество которое хотите использовать","Да","Отмена");
	}

	if(Inventory_TakeFromCell(playerid, list, cell, value) == 0) UpdateInventorySlot(playerid,0,id,list);
	else Inventory_ShowColour(playerid, id, BOX_BACKGROUND_COLOR);

	new left = g_LeftSlotId[playerid] - INV_TD_HANDS - 1;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][left] = item;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][left] += value;
	UpdateInventorySlot(playerid,item,g_LeftSlotId[playerid],list);
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = -1;
	g_LeftSlotId[playerid] = 0;
	return 1;
}

// Sells the chosen item to the player for the price of its cell. Returns 0 if there is no money or no space for it.
static stock Shop_Buy(playerid, list, amount)
{
	new cell = g_DialogSlot[playerid], price = g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];
	if(g_PlayerInfo[playerid][pRCash] < price)
	{
		SendClientMessage(playerid, COLOR_WARNING,"Продавец: У вас недостаточно денег для покупки");
		return 0;
	}
	if(!GiveInventory(playerid, amount, g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell]))
	{
		SendClientMessage(playerid, COLOR_WARNING,"[!] Инвентарь переполнен");
		return 0;
	}
	GivePlayerMoney_J(playerid, -price);
	return 1;
}

DialogResponse:TuningBuy(playerid, response, listitem, inputtext[])
{
	if(response && Shop_Buy(playerid, INV_LIST_GOODS, 1))
	{
		ShowMessageTD(playerid,"+",1,g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][g_DialogSlot[playerid]],1);
	}
	g_DialogSlot[playerid] = 0;
	return 1;
}

// How many are in one purchase; for clothes it is their condition.
static stock Goods_GetAmount(item)
{
	switch(item)
	{
		case 13, 581..586: return 100;
		case 14..19: return 1000;
		case 20, 21: return 3;
	}
	return GetItemSkin(item) != -1 ? 100 : 1;
}

DialogResponse:ShopBuyItem(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		new item = g_InventorySlotObject[playerid][INV_LIST_GOODS][SLOT_INVENTORY][g_DialogSlot[playerid]], amount = Goods_GetAmount(item);
		if(Shop_Buy(playerid, INV_LIST_GOODS, amount)) ShowMessageTD(playerid,"+",1,item,GetItemSkin(item) != -1 ? 1 : amount);
	}
	g_DialogSlot[playerid] = 0;
	return 1;
}

static stock Item_AskAmount(playerid)
{
	return Dialog_Open(playerid, Dialog:ItemTake, DIALOG_STYLE_INPUT, "Введите количество", "Введите количество которое хотите взять\nПредмет будет помещён в свободный слот в инвентаре", "Да", "Отмена");
}

// How many cells the open page has: the boot of a vehicle and the storage of a house may be small
static stock Inventory_CountCells(playerid, list)
{
	switch(list)
	{
		case INV_LIST_VEHICLE: return CAR_DATA[g_VehicleInfo[g_IdVehicleinv[playerid]][Model]][vTrunkSlots];
		case INV_LIST_HOUSE: return g_HouseInfo[g_IdHouse[playerid]][hInv_Slots];
	}
	return INV_CELLS;
}

// A part of the chosen things goes to an empty cell of the same page
DialogResponse:ItemTake(playerid, response, listitem, inputtext[])
{
	if(!response || g_IdSlot[playerid] == -1) return 1;
	new const list = g_OldList[playerid], cell = g_IdSlot[playerid] - INV_TD_FIRST_SLOT;
	new const item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell], count = g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];
	if(item == 0) return 1;

	new amount;
	if(sscanf(inputtext, "i", amount)) return Item_AskAmount(playerid);
	if(!(1 <= amount < count))
	{
		SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] У вас всего: %i", count);
		return Item_AskAmount(playerid);
	}
	if(list != g_IdList[playerid]) return 1;

	for(new i, cells = min(Inventory_CountCells(playerid, list), INV_CELLS); i < cells; i++)
	{
		if(g_InventorySlotObject[playerid][list][SLOT_INVENTORY][i] != 0) continue;
		Inventory_SetCell(playerid, list, cell, item, count - amount);
		Inventory_SetCell(playerid, list, i, item, amount);
		UpdateInventorySlot(playerid, item, INV_TD_FIRST_SLOT + i, list);
		g_IdSlot[playerid] = -1;
		return 1;
	}
	return SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Нет места");
}

DialogResponse:ItemInfo(playerid, response, listitem, inputtext[])
{
	if(response)
    {
		if(g_IdSlot[playerid] != -1)
		{
			if(ITEM_INFO[g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY][g_IdSlot[playerid]-12]][itemType] == 0)
			{
				Item_AskAmount(playerid);
				return 1;
			}
			else
			{
				SendClientMessage(playerid,BOX_COLOR_ON_OVER_GLOBAL,"[Инвентарь] Этот предмет невозможно разделить");
				return 1;
			}
		}
	}
	return 1;
}

static stock Business_GetAmount(item)
{
	switch(ITEM_INFO[item][type_used])
	{
		case 1, 2, 5: return 10; // seeds
	}
	return GetItemSkin(item) != -1 ? 100 : 1;
}

static stock Business_Sell(playerid, business)
{
	if(g_BusinessInfo[business][bProducts] < 1)
	{
		SendClientMessage(playerid, COLOR_WARNING,"Продавец: На складе закончился этот товар");
		return;
	}
	if(!Shop_Buy(playerid, INV_LIST_SHOP, Business_GetAmount(g_InventorySlotObject[playerid][INV_LIST_SHOP][SLOT_INVENTORY][g_DialogSlot[playerid]]))) return;

	g_BusinessInfo[business][bCash] += g_BusinessInfo[business][bPriceProd];
	g_BusinessInfo[business][bProducts]--;
	Business_SaveStock(business);
}

DialogResponse:ShopBuy(playerid, response, listitem, inputtext[])
{
	new areaid = g_PlayerAreaID[playerid];
	if(response && areaid != -1)
	{
		if(g_AreaType[areaid] == D_GUN_AREA_TYPE_33 || g_AreaType[areaid] == D_GUN_AREA_TYPE_9) Business_Sell(playerid, g_AreaId[areaid]);
	}
	g_DialogSlot[playerid] = 0;
	return 1;
}

DialogResponse:ShopBuyOther(playerid, response, listitem, inputtext[])
{
	if(response) Shop_Buy(playerid, INV_LIST_SHOP, 1);
	g_DialogSlot[playerid] = 0;
	return 1;
}

DialogResponse:PaintBuy(playerid, response, listitem, inputtext[])
{
	if(response)
    {
		if(g_PlayerInfo[playerid][pRCash] < 1000)
		{
			SendClientMessage(playerid, COLOR_WARNING,"Продавец: У вас недостаточно денег для покупки");
			g_DialogSlot[playerid] = 0;
			return 1;
		}
		for(new id2; id2 <= 47; id2++)
		{
			if(g_InventorySlotObject[playerid][0][SLOT_INVENTORY][id2] == 0)
			{
				g_InventorySlotObject[playerid][0][SLOT_INVENTORY][id2] = g_InventorySlotObject[playerid][5][SLOT_INVENTORY][g_DialogSlot[playerid]];
				g_InventorySlotObject[playerid][0][SLOT_INVENTORY_VALUE][id2] = g_InventorySlotObject[playerid][5][SLOT_INVENTORY_VALUE][g_DialogSlot[playerid]];
				GivePlayerMoney_J(playerid,-1000);
				break;
			}
		}
	}
	g_DialogSlot[playerid] = 0;
	return 1;
}

DialogResponse:ItemUseOn(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new target = Dialog_GetPartner(playerid);
	if(target != INVALID_PLAYER_ID && target == g_Targetplayer[playerid]) Use_ItemOnPlayer(playerid,target);
	return 1;
}

DialogResponse:ItemDestroy(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	else Delete_Inventory(playerid);
	return 1;
}
