#if defined _inventory_inventory_use_included
	#endinput
#endif
#define _inventory_inventory_use_included

// Using the selected item on yourself, a vehicle or another player.

const ITEM_SPRAY_CAN = 37;
const ITEM_CANISTER = 201;
const ITEM_TOOLS = 504;
const ITEM_LOCKPICK = 738;

// The skin shops that a gift with clothes takes from, the other gifts take from UNBOXING.
#define GIFT_CLOTHES_FIRST			541
#define GIFT_CLOTHES_LAST			543
#define GIFT_LAST					545
#define GIFT_PUMPKIN				613
#define ITEM_SIM_CARD				570
#define ITEM_MEDIC_BAG				20
#define ITEM_HANDCUFFS				611
#define ITEM_ROPE					612
#define ITEM_ROPE_KNIFE				706
#define ITEM_HANDCUFFS_KEY			707
#define SEALED_GUN_FIRST			599
#define SEALED_AMMO_FIRST			605
#define SEALED_AMMO_LAST			610

enum DrugEnum
{
	drItem,
	drPower, // the health, the time and the addiction grow with it
	drName[12]
}

stock const DRUGS[][DrugEnum] =
{
	{D_WHITE, 1, "кокаин"},
	{D_ORANGE, 2, "эфедрин"},
	{D_BLUE, 3, "метадон"},
	{D_YELLOW, 4, "эфедрон"},
	{D_GREEN, 5, "первитин"},
	{D_RED, 6, "героин"}
};

enum FoodEnum
{
	fdItem,
	fdDrink, // added to pDrink
	fdEat, // added to pEat, only food changes it and water
	fdDrunk, // seconds
	fdText[40]
}

stock const FOOD[][FoodEnum] =
{
	{D_PIZZA_BOX, -5, 30, 0, "съел(a) пиццу"},
	{177, -5, 30, 0, "съел(a) Гамбургер"},
	{178, -10, 50, 0, "съел(a) Чикенбургер"},
	{179, -10, 60, 0, "съел(a) МакЧикен"},
	{180, -10, 70, 0, "съел(a) двойной Чизбургер"},
	{181, -20, 80, 0, "съел(a) Биг Тейсти"},
	{182, -20, 90, 0, "съел(a) Биг Мак"},
	{183, -5, 30, 0, "съел(a) пиццу 'Палермо'"},
	{184, -10, 50, 0, "съел(a) пиццу 'Сицилия'"},
	{185, -10, 60, 0, "съел(a) пиццу 'Джемини'"},
	{186, -10, 70, 0, "съел(a) пиццу 'Сан-Даниэле'"},
	{187, -20, 80, 0, "съел(a) пиццу 'Милана'"},
	{188, -20, 90, 0, "съел(a) пиццу 'Монте Амиата'"},
	{189, -5, 30, 0, "съел(a) салат 'Витаминный'"},
	{190, -10, 50, 0, "съел(a) салат 'Крабик'"},
	{191, -10, 60, 0, "съел(a) филе горбуши с грибами"},
	{192, -10, 70, 0, "съел(a) макароны с сыром"},
	{193, -20, 80, 0, "съел(a) куру в сметанном соусе"},
	{194, -20, 90, 0, "съел(a) суп грибной со сметаной"},
	{195, 30, -5, 0, "выпил(a) воды"},
	{196, 20, 0, 60, "выпил(a) пиво"},
	{197, 5, 0, 720, "выпил(a) водку"},
	{198, 5, 0, 300, "выпил(a) Мартини"},
	{199, 5, 0, 720, "выпил(a) Виски"},
	{200, 5, 0, 600, "выпил(a) Текила"}
};

static stock bool:Use_Drug(playerid, drug)
{
	if(g_PlayerInfo[playerid][pDrugUse] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя употреблять наркотик слишком часто");
		return false;
	}
	new power = DRUGS[drug][drPower];
	g_PlayerInfo[playerid][pDrugUse] = power * 2; // minutes
	g_PlayerInfo[playerid][pJobCash] += power;
	g_PlayerInfo[playerid][pWithdrawal] = 0;
	Need_AddDrink(playerid, -5);
	SetPlayerHealth_R(playerid, g_PlayerInfo[playerid][pHealth] + power * 10);
	SetPlayerWeather(playerid, 10);
	setdrink(playerid, power * 120);
	Need_ShowWithdrawal(playerid);
	Need_ShowDrink(playerid);

	ApplyAnimation_R(playerid, "SMOKING", "M_smk_drag", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "употребил(a) %s", COLOR_PURPLE, RADIUS_TAG, 10000, DRUGS[drug][drName]);
	return true;
}

static stock bool:Use_FirstAid(playerid, bool:hands)
{
	if(g_PlayerInfo[playerid][pHealthUse] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя использовать аптечку слишком часто");
		return false;
	}
	g_PlayerInfo[playerid][pHealthUse] = 12; // minutes
	SetPlayerHealth_R(playerid, g_PlayerInfo[playerid][pHealth] + (hands ? 100 : 60));
	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "использовал(a) аптечку", COLOR_PURPLE, RADIUS_TAG, 10000);
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	return true;
}

// Metadoxil takes the addiction away.
static stock bool:Use_Antidrug(playerid)
{
	if(g_PlayerInfo[playerid][pUnDrugUse] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя употреблять Метадоксил слишком часто");
		return false;
	}
	g_PlayerInfo[playerid][pUnDrugUse] = 15; // minutes
	g_PlayerInfo[playerid][pDrugUse] = 1;
	g_PlayerInfo[playerid][pWithdrawal] = 0;
	g_PlayerInfo[playerid][pJobCash] = max(g_PlayerInfo[playerid][pJobCash] - 100, 0);
	Need_AddDrink(playerid, -5);
	SetPlayerWeather(playerid, 10);
	Need_ShowWithdrawal(playerid);
	Need_ShowDrink(playerid);
	SetPlayerChatBubble(playerid, "использовал(a) метадоксил", COLOR_PURPLE, RADIUS_TAG, 10000);
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	return true;
}

static stock Use_Food(playerid, food)
{
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, FOOD[food][fdText]);
	if(FOOD[food][fdDrink] > 0) ApplyAnimation_R(playerid, "VENDING", "VEND_Drink_P", 4.0, 0, 0, 0, 0, 0, 1);
	else ApplyAnimation_R(playerid, "VENDING", "vend_eat1_P", 4.0, 0, 0, 0, 0, 0, 1);

	Need_AddDrink(playerid, FOOD[food][fdDrink]);
	Need_ShowDrink(playerid);
	if(FOOD[food][fdEat] != 0)
	{
		Need_AddEat(playerid, FOOD[food][fdEat]);
		Need_ShowEat(playerid);
	}
	if(FOOD[food][fdDrunk] > 0) setdrink(playerid, FOOD[food][fdDrunk]);
}

static stock Use_SimCard(playerid)
{
	g_PlayerInfo[playerid][pPhoneNumber] = 1000000000 + random(410065407);
	mysql_player_update_int(playerid, "Pnumber", g_PlayerInfo[playerid][pPhoneNumber]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Вы сменили номер телефона на [%i]", g_PlayerInfo[playerid][pPhoneNumber]);
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}

static stock Gift_GetClothes(playerid, shop)
{
	if(g_PlayerInfo[playerid][pSex] == 1) return GetSkinItem(g_SkinShopListM[shop][random(g_SkinShopCountM[shop])]);
	return GetSkinItem(g_SkinShopListF[shop][random(g_SkinShopCountF[shop])]);
}

static stock Gift_Give(playerid, item, value, shown)
{
	if(GiveInventory(playerid, value, item)) ShowMessageTD(playerid, "+", 1, item, shown);
}

static stock bool:Use_Gift(playerid, gift)
{
	new bool:pumpkin = (gift == GIFT_PUMPKIN), cell;
	while(cell < INV_CELLS && g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][cell] != 0) cell++;
	if(cell == INV_CELLS)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		return false;
	}
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, pumpkin ? "заглянул(a) в тыкву" : "открыл(a) подарок");
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);

	if(GIFT_CLOTHES_FIRST <= gift <= GIFT_CLOTHES_LAST)
	{
		Gift_Give(playerid, Gift_GetClothes(playerid, 1 + gift - GIFT_CLOTHES_FIRST), 200, 1);
		return true;
	}

	new item = UNBOXING[1 + random(sizeof(UNBOXING) - 1)][0], value;
	switch(item)
	{
		case 1000:
		{
			value = 3000 + random(15000);
			GivePlayerMoney_J(playerid, value);
			SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s оказались деньги: %i$", pumpkin ? "[Тыква] Внутри тыквы" : "[Подарок] Внутри подарка", value);
		}
		case 1001:
		{
			value = 6 + random(30);
			g_PlayerInfo[playerid][pDonateMoney] += value;
			mysql_player_update_int(playerid, "DonateMREAL", g_PlayerInfo[playerid][pDonateMoney]);
			SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s оказались рубли: %iруб", pumpkin ? "[Тыква] Внутри тыквы" : "[Подарок] Внутри подарка", value);
		}
		default:
		{
			if(D_WHITE <= item <= D_RED) value = 20 + random(10);
			else if(item == D_HEALTH || item == D_ADRENALINE) value = 5 + random(10);
			else value = 1;
			Gift_Give(playerid, item, value, value);
		}
	}
	return true;
}

static stock Hands_Clear(playerid)
{
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_OldList[playerid]);
	ResetPlayerGun(playerid);
}

// One item in the hands less.
stock Hands_UseOne(playerid)
{
	if(--g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] <= 0) Hands_Clear(playerid);
	g_CarryAnim[playerid] = 0;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
}

// The chosen slot has one item less, or none of them.
static stock Slot_UseChosen(playerid, bool:all = false)
{
	new list = g_OldList[playerid], id = g_IdSlot[playerid], cell = id - INV_TD_FIRST_SLOT;
	new value = all ? 0 : g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] - 1;

	if(value > 0) Inventory_SetCell(playerid, list, cell, g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell], value);
	else Inventory_SetCell(playerid, list, cell, 0, 0);
	if(list == g_IdList[playerid])
	{
		if(value > 0) Inventory_ShowColour(playerid, id, BOX_BACKGROUND_COLOR);
		else freeslot(playerid, id);
	}
	g_IdSlot[playerid] = -1;
}

// A sealed box holds a gun or its ammunition. From the hands it is taken into the hands.
static stock Use_SealedBox(playerid, box, bool:hands)
{
	if(!IsDeputy(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не смогли открыть запечатанный ящик");
		return;
	}
	new item = box - 12, value = 1;
	if(box >= SEALED_AMMO_FIRST)
	{
		item = box - 24;
		value = 10 + random(90);
	}

	if(!hands)
	{
		if(GiveInventory(playerid, value, item)) Slot_UseChosen(playerid);
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		return;
	}
	if(g_PlayerInfo[playerid][pCuffed] != 0 || g_PlayerInfo[playerid][pRope] != 0) return;

	ResetPlayerGun(playerid);
	if(GiveHandsEx(playerid, value, item)) ShowMessageTD(playerid, "+", 1, item, value);
}

// The clothes of a faction are only for its people, the cities and the hospitals share them.
static stock bool:Clothes_IsAllowed(playerid, skin)
{
	new faction = g_PlayerInfo[playerid][pMember];
	switch(faction)
	{
		case 1..3: faction = 1;
		case 4..6: faction = 4;
		case 7, 8: faction = 7;
		case 9, 10: faction = 9;
	}
	return SKIN_DATA[skin][sFaction] == 0 || SKIN_DATA[skin][sFaction] == faction;
}

static stock Use_Clothes(playerid, item, wear, bool:hands)
{
	if(IsPlayerInAnyVehicle(playerid)) return;

	new skin = GetItemSkin(item);
	if(SKIN_DATA[g_PlayerInfo[playerid][pSkin]][sWear] == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нужно быть без одежды");
		return;
	}
	if(ITEM_INFO[item][itemSex] != g_PlayerInfo[playerid][pSex])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете одеть эту одежду");
		return;
	}
	if(!Clothes_IsAllowed(playerid, skin))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нужно состоять во фракции, чтобы носить эту одежду");
		return;
	}

	g_PlayerInfo[playerid][pSkin] = skin;
	g_PlayerInfo[playerid][pSkinWear] = wear;
	SetPlayerSkin(playerid, skin);
	if(g_IdList[playerid] == INV_LIST_PLAYER) changebigslot(playerid, skin);
	if(hands)
	{
		Hands_Clear(playerid);
		g_CarryAnim[playerid] = 0;
		SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	}
	else
	{
		Slot_UseChosen(playerid, .all = true);
		Hands_PlayTake(playerid, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1]);
	}
}

// Returns true when the item is used up.
static stock bool:Use_Item(playerid, item, bool:hands)
{
	for(new i; i < sizeof(FOOD); i++)
	{
		if(FOOD[i][fdItem] != item) continue;
		Use_Food(playerid, i);
		return true;
	}
	for(new i; i < sizeof(DRUGS); i++)
	{
		if(DRUGS[i][drItem] == item) return Use_Drug(playerid, i);
	}
	switch(item)
	{
		case D_HEALTH: return Use_FirstAid(playerid, hands);
		case D_ADRENALINE: return Use_Antidrug(playerid);
		case GIFT_CLOTHES_FIRST..GIFT_LAST, GIFT_PUMPKIN: return Use_Gift(playerid, item);
		case ITEM_SIM_CARD:
		{
			Use_SimCard(playerid);
			return true;
		}
	}
	return bool:Plant_Seed(playerid, item);
}

// The chosen item is in the hands or in one of the 48 slots.
stock Use_ItemOnMyself(playerid)
{
	new bool:hands = (g_IdSlotLeft[playerid] == INV_TD_HANDS), item, value;
	if(hands)
	{
		item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
		value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
		if(item <= 0)
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать предмет вам нужно выбрать его");
			return;
		}
	}
	else
	{
		if(g_IdSlot[playerid] == -1) return;
		item = g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY][g_IdSlot[playerid] - INV_TD_FIRST_SLOT];
		value = g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY_VALUE][g_IdSlot[playerid] - INV_TD_FIRST_SLOT];
	}

	if(GetItemSkin(item) != -1) Use_Clothes(playerid, item, value, hands);
	else if(SEALED_GUN_FIRST <= item <= SEALED_AMMO_LAST) Use_SealedBox(playerid, item, hands);
	else if(Use_Item(playerid, item, hands))
	{
		if(hands) Hands_UseOne(playerid);
		else Slot_UseChosen(playerid);
	}
}

// The item selected in a cell goes to the hands first
static stock bool:Use_TakeSelected(playerid)
{
	if(g_IdSlot[playerid] == -1) return true;

	new list = g_OldList[playerid], cell = g_IdSlot[playerid] - INV_TD_FIRST_SLOT;
	new amount = Inventory_GetAmount(playerid, list, cell);
	if(amount <= 0 && g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет уже забрали");
		return false;
	}
	if(!GiveHands(playerid, amount, g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell])) return false;

	Inventory_SetCell(playerid, list, cell, 0, 0);
	UpdateInventorySlot(playerid, 0, g_IdSlot[playerid], list);
	g_IdSlot[playerid] = -1;
	g_IdSlotLeft[playerid] = INV_TD_HANDS;
	PlayerTextDrawBoxColour(playerid, g_GuiInventory[playerid][INV_TD_HANDS], PRESS_BUTTON);
	return true;
}

stock Use_ItemOnVehicle(vehicleid, playerid)
{
	if(GetVehicleDistanceFromPoint(vehicleid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) > 5) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко");
	if(g_Tazer[playerid] > 0 || g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1) return 1;
	if(!Use_TakeSelected(playerid) || g_IdSlotLeft[playerid] != INV_TD_HANDS) return 1;

	switch(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1])
	{
		case ITEM_SPRAY_CAN: Dialog_Open(playerid, Dialog:VehPaint, DIALOG_STYLE_MSGBOX, "Покраска", "Выберите слой", "Слой I", "Слой II");
		case ITEM_TOOLS: Dialog_Open(playerid, Dialog:VehRepair, DIALOG_STYLE_MSGBOX, "Ремонт", "Хотите отремонтировать это авто?", "Ремонт", "Отмена");
		case ITEM_CANISTER: Dialog_Open(playerid, Dialog:VehRefuel, DIALOG_STYLE_MSGBOX, "Заправка", "Хотите заправить это авто?", "Да", "Отмена");
		case ITEM_LOCKPICK: if(g_VehicleInfo[vehicleid][Locked] == 1) Dialog_Open(playerid, Dialog:VehBreakIn, DIALOG_STYLE_MSGBOX, "Взлом", "Хотите взломать это авто?", "Да", "Отмена");
	}
	return 1;
}

// ------------------------------ on another player ------------------------------

static stock bool:Bind_IsPossible(playerid, targetid)
{
	if(g_PlayerInfo[targetid][pRope] == 1) SendClientMessage(playerid, COLOR_WARNING, "[!] Он связан");
	else if(g_PlayerInfo[targetid][pCuffed] == 1) SendClientMessage(playerid, COLOR_WARNING, "[!] На нём одеты наручники");
	else if(IsPlayerInAnyVehicle(targetid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не должен находиться в транспорте");
	else return true;
	return false;
}

// Common for the handcuffs and the rope, both leave the hands of the player
static stock Bind_Apply(playerid, targetid)
{
	if(g_IsAnimating[playerid] == 1) Animation_Stop(playerid);
	SetPlayerSpecialAction_R(targetid, SPECIAL_ACTION_CUFFED);
	g_Tazer[targetid] = 0;
	TogglePlayerControllable_R(targetid, 1);
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_OldList[playerid]);
	ResetPlayerGun(playerid);
}

static stock Bind_Remove(playerid, targetid, const text[])
{
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerSpecialAction_R(targetid, SPECIAL_ACTION_NONE);
	RemovePlayerAttachedObject_R(targetid, 8);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
}

static stock Use_Handcuffs(playerid, targetid)
{
	if(!IsLawFaction(playerid) || !Bind_IsPossible(playerid, targetid)) return;
	Bind_Apply(playerid, targetid);
	SetPlayerAttachedObject_R(targetid, 8, 19418, 6, 0.037000, 0.039999, -0.019999, -0.400003, -15.500006, 92.200042, 1.131999, 1.000000, 1.659999);
	g_PlayerInfo[targetid][pCuffed] = 1;
	mysql_player_update_int(targetid, "Cuffed", 1);
}

static stock Use_Rope(playerid, targetid)
{
	if(!Bind_IsPossible(playerid, targetid)) return;
	Bind_Apply(playerid, targetid);
	SetPlayerAttachedObject_R(targetid, 8, 19088, 6, 0.023000, -0.026000, -0.073000, -119.300086, -94.599998, 32.899997, 0.319999, 0.561999, 0.014000);
	g_PlayerInfo[targetid][pRope] = 1;
}

static stock Use_HandcuffsKey(playerid, targetid)
{
	if(!IsLawFaction(playerid) || g_PlayerInfo[targetid][pCuffed] != 1 || !GiveHandsEx(playerid, 1, ITEM_HANDCUFFS)) return;
	Bind_Remove(playerid, targetid, "снял(a) наручники");
	g_PlayerInfo[targetid][pCuffed] = 0;
	mysql_player_update_int(targetid, "Cuffed", 0);
}

static stock Use_Knife(playerid, targetid)
{
	if(g_PlayerInfo[targetid][pRope] != 1 || !GiveHandsEx(playerid, 1, ITEM_ROPE)) return;
	Bind_Remove(playerid, targetid, "развязал(a) верёвку");
	g_PlayerInfo[targetid][pRope] = 0;
}

static stock Use_MedicBag(playerid, targetid)
{
	if(g_PlayerInfo[playerid][pMember] != 7 && g_PlayerInfo[playerid][pMember] != 8)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использовать этот предмет может только медперсонал");
		return;
	}
	if(g_DeathTimer[targetid] != -1)
	{
		start_reanimation(playerid, targetid, 50);
		return;
	}
	if(g_PlayerInfo[targetid][pHealthUse] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок недавно использовал аптчеку");
		return;
	}
	new Float:health;
	GetPlayerHealth(targetid, health);
	SetPlayerHealth_R(targetid, health + 100.0);
	g_PlayerInfo[targetid][pHealthUse] = 12; // minutes

	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "использовал(a) аптечку", COLOR_PURPLE, RADIUS_TAG, 10000);
	SendClientMessage(playerid, COLOR_WARNING, "Вы вылечили игрока %s до %0.0f хп", g_PlayerInfo[targetid][pName], g_PlayerInfo[targetid][pHealth]);
	SendClientMessage(targetid, COLOR_WARNING, "Вас вылечил игрок %s до %0.0f хп", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pHealth]);
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 1) g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1]--;
	else ResetPlayerGun(playerid);
}

stock Use_ItemOnPlayer(playerid, targetid)
{
	if(GetPlayerDistanceFromPoint(targetid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) >= 5.0) return 1;
	if(g_Tazer[playerid] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы оглушены");
	if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1 || g_DeathTimer[playerid] != -1) return 1;
	if(!Use_TakeSelected(playerid) || g_IdSlotLeft[playerid] != INV_TD_HANDS) return 1;

	switch(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1])
	{
		case ITEM_HANDCUFFS: Use_Handcuffs(playerid, targetid);
		case ITEM_ROPE: Use_Rope(playerid, targetid);
		case ITEM_HANDCUFFS_KEY: Use_HandcuffsKey(playerid, targetid);
		case ITEM_ROPE_KNIFE: Use_Knife(playerid, targetid);
		case ITEM_MEDIC_BAG: Use_MedicBag(playerid, targetid);
	}
	return 1;
}
