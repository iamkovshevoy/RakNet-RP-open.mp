#if defined _inventory_inventory_equip_included
	#endinput
#endif
#define _inventory_inventory_equip_included

// The slots at the left of the inventory window: hands, ammunition, armour, crafting, and the parts of a vehicle.

enum TuningSlotEnum
{
	tsTextdraw,
	CARMODTYPE:tsType, // the index in Car_Component as well
	tsText[48]
}

stock const TUNING_SLOTS[][TuningSlotEnum] =
{
	{INV_TD_GPS, CARMODTYPE_FRONT_BUMPER, "[!] Слот для Переднего бампера"},
	{INV_TD_DOCUMENTS, CARMODTYPE_REAR_BUMPER, "[!] Слот для Заднего бампера"},
	{INV_TD_PHONE, CARMODTYPE_SIDESKIRT, "[!] Слот для Боковых юбок"},
	{INV_TD_MONEY, CARMODTYPE_SPOILER, "[!] Слот для Спойлера"},
	{INV_TD_ARMOUR, CARMODTYPE_ROOF, "[!] Слот для Ковша на крыше"},
	{INV_TD_CLOCK, CARMODTYPE_WHEELS, "[!] Слот для Колёс"}
};

// They are ready and can not be used for crafting.
stock const CRAFTED_ITEMS[] =
{
	I_TAZER, I_DEAGLE, I_SHOT, I_MP5, I_AK, I_MK,
	I_GOLF_CLUB, I_NIGHTSTICK, I_BASEBALL, I_SHOVEL, I_POOL, I_KATANA,
	D_WHITE, D_ORANGE, D_BLUE, D_YELLOW, D_GREEN, D_RED,
	D_HEALTH, D_ADRENALINE
};

// The slot becomes chosen, the second click releases it.
static stock Equip_Toggle(playerid, id, bool:filled, limit = INV_LIST_FACTION, released = BOX_BACKGROUND_COLOR)
{
	if(g_IdSlotLeft[playerid] == -1 && filled)
	{
		if(g_OldListOver[playerid] >= limit) return;
		Inventory_ShowColour(playerid, id, PRESS_SLOT);
		g_IdSlotLeft[playerid] = id;
	}
	else if(g_IdSlotLeft[playerid] == id)
	{
		Inventory_ShowColour(playerid, id, released);
		g_IdSlotLeft[playerid] = -1;
	}
	else return;

	g_OldList[playerid] = g_IdList[playerid];
}

// The chosen item leaves its slot of the 48.
static stock Equip_TakeChosen(playerid, &item, &value)
{
	new list = g_OldList[playerid], id = g_IdSlot[playerid], cell = id - INV_TD_FIRST_SLOT;
	item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell];
	value = g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];

	Inventory_SetCell(playerid, list, cell, 0, 0);
	if(list == g_IdList[playerid]) freeslot(playerid, id);
	g_IdSlot[playerid] = -1;
}

static stock Equip_GetChosen(playerid)
{
	return g_InventorySlotObject[playerid][g_OldList[playerid]][SLOT_INVENTORY][g_IdSlot[playerid] - INV_TD_FIRST_SLOT];
}

static stock Hands_PlayReload(playerid)
{
	switch(g_PlayerInfo[playerid][PlayerWeapon_R])
	{
		case WEAPON_SILENCED, WEAPON_DEAGLE: ApplyAnimation_R(playerid, "PYTHON", "python_reload", 4.1, 0, 0, 0, 0, 0, 1);
		case WEAPON_SHOTGUN: ApplyAnimation_R(playerid, "BUDDY", "buddy_reload", 4.1, 0, 0, 0, 0, 0, 1);
		case WEAPON_MP5, WEAPON_AK47, WEAPON_M4: ApplyAnimation_R(playerid, "UZI", "UZI_reload", 4.1, 0, 0, 0, 0, 0, 1);
	}
}

// ------------------------------------------------------------------ taking things off into an empty slot

static stock bool:TakeOff_Clothes(playerid, &item, &value)
{
	new skin = g_PlayerInfo[playerid][pSkin];
	if(IsPlayerInAnyVehicle(playerid)) return false;
	if(SKIN_DATA[skin][sWear] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя снять эту одежду");
		return false;
	}
	item = GetSkinItem(skin);
	value = g_PlayerInfo[playerid][pSkinWear];

	Skin_TakeOff(playerid);
	g_PlayerInfo[playerid][pSkinWear] = 0;
	SetPlayerSkin(playerid, g_PlayerInfo[playerid][pSkin]);
	return true;
}

static stock bool:TakeOff_Tuning(playerid, slot, &item, &value)
{
	new vehicleid = g_IdVehicleinv[playerid], component = _:TUNING_SLOTS[slot][tsType];
	if(IsPlayerInAnyVehicle(playerid) || vehicleid == -1) return false;
	if(g_PlayerInfo[playerid][pJob] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет может использовать только Авто механик");
		return false;
	}
	item = g_VehicleInfo[vehicleid][Car_Component][component];
	value = 1;
	RemoveVehicleComponent(vehicleid, ITEM_INFO[item][Objectid]);
	g_VehicleInfo[vehicleid][Car_Component][component] = 0;
	return true;
}

static stock TakeOff_Hands(playerid, &item, &value)
{
	item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
	value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
	if(HANDS_COORDS[item][hands_object] <= 0)
	{
		item = value = 0;
		return;
	}
	g_CarryAnim[playerid] = 0;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGunEx(playerid);
	Inventory_SetFree(playerid, INV_TD_AMMO);
}

// The weapon without ammunition stays in the hands as another item.
static stock TakeOff_Ammo(playerid, &item, &value)
{
	value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
	Hands_PlayReload(playerid);
	item = Hands_UnloadGun(playerid);
}

// The chosen left slot is emptied into the slot id.
stock Equip_TakeOff(playerid, id)
{
	new left = g_IdSlotLeft[playerid], list = g_OldList[playerid], item, value;
	switch(left)
	{
		case INV_TD_BIG_SLOT: if(!TakeOff_Clothes(playerid, item, value)) return;
		case INV_TD_GPS..INV_TD_CLOCK:
		{
			if(list == INV_LIST_VEHICLE)
			{
				if(!TakeOff_Tuning(playerid, left - INV_TD_GPS, item, value)) return;
			}
			else if(left == INV_TD_ARMOUR)
			{
				item = ARMOUR;
				value = floatround(g_PlayerInfo[playerid][pArmour], floatround_round);
				g_PlayerInfo[playerid][pArmour] = 0.0;
				SetPlayerArmour_R(playerid, 0.0);
				g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][0] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][0] = 0;
			}
			else return;
		}
		case INV_TD_HANDS: TakeOff_Hands(playerid, item, value);
		case INV_TD_AMMO: TakeOff_Ammo(playerid, item, value);
		case INV_TD_CRAFT_LEFT..INV_TD_CRAFT_RESULT:
		{
			item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][left - INV_TD_AMMO];
			value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][left - INV_TD_AMMO];
			g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][left - INV_TD_AMMO] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][left - INV_TD_AMMO] = 0;
		}
		default: return;
	}

	Inventory_SetCell(playerid, list, id - INV_TD_FIRST_SLOT, item, value);
	if(left == INV_TD_BIG_SLOT)
	{
		Inventory_ShowItem(playerid, left, GetSkinItem(g_PlayerInfo[playerid][pSkin]));
		Hands_PlayTake(playerid, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1]);
	}
	else
	{
		freeslot(playerid, left);
		if(left == INV_TD_AMMO) Inventory_ShowColour(playerid, left, BOX_COLOR_ON_OVER_GLOBAL);
	}
	UpdateInventorySlot(playerid, item, id, list);
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = -1;
}

// ------------------------------------------------------------------ clicks on the left slots

// The six parts of the vehicle whose boot is open.
stock Tuning_OnClick(playerid, slot)
{
	new id = TUNING_SLOTS[slot][tsTextdraw], vehicleid = g_IdVehicleinv[playerid], component = _:TUNING_SLOTS[slot][tsType];
	if(g_PlayerInfo[playerid][pJob] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет может использовать только Авто механик");
		return;
	}
	if(g_IdSlot[playerid] == -1)
	{
		Equip_Toggle(playerid, id, g_VehicleInfo[vehicleid][Car_Component][component] > 0 && (id != INV_TD_ARMOUR || !IsPlayerInAnyVehicle(playerid)));
		return;
	}

	new item = Equip_GetChosen(playerid), value;
	if(IsPlayerInAnyVehicle(playerid) || !(38 <= item <= 176)) return;

	new CARMODTYPE:type = GetVehicleComponentType(ITEM_INFO[item][Objectid]);
	// the bullbars have types that the vehicle does not keep
	if(type < CARMODTYPE_FRONT_BULLBAR && g_VehicleInfo[vehicleid][Car_Component][_:type] != 0) return;
	if(type != TUNING_SLOTS[slot][tsType])
	{
		SendClientMessage(playerid, COLOR_WARNING, "%s", TUNING_SLOTS[slot][tsText]);
		return;
	}
	if(!IsVehicleUpgradeCompatible(g_VehicleInfo[vehicleid][Model], ITEM_INFO[item][Objectid])) return;

	ApplyAnimation_R(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.1, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(playerid, 32000, 0.0, 0.0, 0.0);
	Equip_TakeChosen(playerid, item, value);
	g_VehicleInfo[vehicleid][Car_Component][component] = item;
	AddVehicleComponent(vehicleid, ITEM_INFO[item][Objectid]);
	Inventory_ShowItem(playerid, id, item);
	g_IdSlotLeft[playerid] = -1;
}

// The clothes on the player.
stock Clothes_OnClick(playerid)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] != INV_LIST_PLAYER) return;
	if(g_IdSlot[playerid] != -1)
	{
		Use_ItemOnMyself(playerid);
		return;
	}
	if(g_IdSlotLeft[playerid] != INV_TD_BIG_SLOT)
	{
		if(g_OldListOver[playerid] >= 1) return;
		Inventory_UnselectLeft(playerid);
	}
	Equip_Toggle(playerid, INV_TD_BIG_SLOT, true);
}

stock Armour_OnClick(playerid)
{
	if(g_IdSlot[playerid] == -1)
	{
		Equip_Toggle(playerid, INV_TD_ARMOUR, g_PlayerInfo[playerid][pArmour] > 0.0);
		return;
	}
	if(Equip_GetChosen(playerid) != ARMOUR)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Слот для Бронежилета");
		return;
	}
	if(g_OldList[playerid] != INV_LIST_PLAYER) return;
	if(g_PlayerInfo[playerid][pArmour] != 0.0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Бронежилет ещё на вас");
		return;
	}

	new item, value;
	Equip_TakeChosen(playerid, item, value);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][0] = item;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][0] = value;
	g_PlayerInfo[playerid][pArmour] = value;
	SetPlayerArmour_R(playerid, g_PlayerInfo[playerid][pArmour]);

	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][INV_TD_ARMOUR], BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInventory[playerid][INV_TD_ARMOUR], ITEM_INFO[item][Objectid]);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInventory[playerid][INV_TD_ARMOUR], FLOATER_IN_ARMOUR);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_ARMOUR]);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}

// hands_gun: 0 a thing, 1 a cold weapon, 2 a firearm, 3 ammunition, 4 a firearm without ammunition.
stock Hands_OnClick(playerid)
{
	if(g_IdSlot[playerid] == -1)
	{
		Equip_Toggle(playerid, INV_TD_HANDS, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] > 0);
		return;
	}

	new item = Equip_GetChosen(playerid), value, kind = ITEM_INFO[item][hands_gun];
	if(HANDS_COORDS[item][hands_object] <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет нельзя взять в руки");
		return;
	}
	if(g_OldList[playerid] != INV_LIST_PLAYER || g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] > 0 || !(0 <= kind <= 4)) return;

	Equip_TakeChosen(playerid, item, value);
	g_IdSlotLeft[playerid] = -1;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = item;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = value;

	if(kind == 1 || kind == 2) Hands_GiveWeapon(playerid, item, value);
	else Hands_PlayTake(playerid, item);
	Hands_Attach(playerid, item);
	Inventory_ShowItem(playerid, INV_TD_HANDS, item);

	if(item == 538)
	{
		GivePlayerWeapon(playerid, WEAPON_CAMERA, 10);
		SetPlayerChatBubble(playerid, "Зарядил(а) фотокамеру", COLOR_PURPLE, RADIUS_TAG, 10000);
		ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
		PlayerPlaySound(playerid, 31807, 0.0, 0.0, 0.0);
	}
	else PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);

	if(kind == 2 || kind == 4)
	{
		new ammo = (kind == 2 && value > 0) ? ITEM_INFO[item][gun_ammo_id] : 0;
		if(ammo) Inventory_ShowPreview(playerid, INV_TD_AMMO, ammo);
		else
		{
			Inventory_SetFree(playerid, INV_TD_AMMO);
			PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_AMMO]);
		}
	}
}

// Ammunition for the weapon in the hands.
stock Ammo_OnClick(playerid)
{
	new weapon = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
	if(g_IdSlot[playerid] == -1)
	{
		Equip_Toggle(playerid, INV_TD_AMMO, ITEM_INFO[weapon][hands_gun] == 2, INV_LIST_SHOP, COLOR_WARNING);
		return;
	}

	new ammo = Equip_GetChosen(playerid), value;
	if(HANDS_COORDS[ammo][hands_object] <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет нельзя взять в руки");
		return;
	}
	if(g_OldList[playerid] != INV_LIST_PLAYER) return;
	if(ITEM_INFO[ammo][hands_gun] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Слот для патронов");
		return;
	}
	if(ITEM_INFO[weapon][gun_ammo_id] != ITEM_INFO[ammo][canUse])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Эти патроны не для этого оружия");
		return;
	}
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 200)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Максимальное вместимость 200 патронов в оружие, разделите патроны");
		return;
	}
	if(ITEM_INFO[weapon][hands_gun] != 4) return;

	RemovePlayerAttachedObject_R(playerid, HANDS_COORDS[weapon][hands_slot]);
	Equip_TakeChosen(playerid, ammo, value);
	g_IdSlotLeft[playerid] = -1;

	weapon = ITEM_INFO[ammo][gun_ammo_id];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = weapon;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = value;
	Hands_GiveWeapon(playerid, weapon, value);
	Hands_Attach(playerid, weapon);

	Inventory_ShowItem(playerid, INV_TD_AMMO, ammo, BOX_COLOR_ON_OVER_GLOBAL);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	Hands_PlayReload(playerid);
}

// The two parts of what is crafted. A thing goes there whole, for the others the number is asked.
stock Craft_OnPartClick(playerid, id)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] >= INV_LIST_SHOP) return;

	new part = id - INV_TD_AMMO;
	if(g_IdSlot[playerid] == -1)
	{
		Equip_Toggle(playerid, id, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][part] > 0);
		return;
	}
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][part] != 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Уберите предмет из слота");
		return;
	}

	new item = Equip_GetChosen(playerid), value;
	for(new i; i < sizeof(CRAFTED_ITEMS); i++)
	{
		if(CRAFTED_ITEMS[i] != item) continue;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет уже готовый");
		return;
	}
	if(ITEM_INFO[item][itemType] != 1)
	{
		g_LeftSlotId[playerid] = id;
		Dialog_Open(playerid, Dialog:ItemUseCount, DIALOG_STYLE_INPUT, "Количество", "Введите количество которое хотите использовать", "Да", "Отмена");
		return;
	}

	Equip_TakeChosen(playerid, item, value);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][part] = item;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][part] = value;
	Inventory_ShowItem(playerid, id, item);
	g_IdSlotLeft[playerid] = -1;
	g_LeftSlotId[playerid] = 0;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}

stock Craft_OnResultClick(playerid)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] >= INV_LIST_SHOP) return;
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][4] == 0) return;

	if(g_IdSlot[playerid] != -1) SendClientMessage(playerid, COLOR_WARNING, "[!] Сюда нельзя поместить предмет");
	else Equip_Toggle(playerid, INV_TD_CRAFT_RESULT, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][4] > 0);
}

// ------------------------------ recipes ------------------------------

const CRAFT_LEFT = 2; // cells of g_LeftInventory
const CRAFT_RIGHT = 3;
const CRAFT_RESULT = 4;

enum RecipeEnum
{
	rcFirst,
	rcFirstCount,
	rcSecond,
	rcSecondCount,
	rcResult,
	rcResultCount
};

// The two parts can lie in any order
static const RECIPES[][RecipeEnum] =
{
	{D_WOODEN, 2, D_ROCK, 2, D_GUN_GRIP, 1},
	{568, 2, 569, 2, D_GUN_GRIP, 1},
	{D_GUN_GRIP, 1, D_GUN_PARTS_SHOT, 10, I_SHOT, 10},
	{D_GUN_GRIP, 1, D_GUN_PARTS_DEAG, 10, I_DEAGLE, 10},
	{D_GUN_GRIP, 1, D_GUN_PARTS_MP5, 10, I_MP5, 10},
	{D_GUN_GRIP, 1, D_GUN_PARTS_AK, 10, I_AK, 10},
	{D_GUN_GRIP, 1, D_GUN_PARTS_M4, 10, I_MK, 10}
};

static stock bool:Craft_HasPart(playerid, cell, item, count)
{
	return g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][cell] == item && g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][cell] >= count;
}

static stock bool:Craft_TryRecipe(playerid, recipe, first, second)
{
	if(!Craft_HasPart(playerid, first, RECIPES[recipe][rcFirst], RECIPES[recipe][rcFirstCount])) return false;
	if(!Craft_HasPart(playerid, second, RECIPES[recipe][rcSecond], RECIPES[recipe][rcSecondCount])) return false;

	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][first] -= RECIPES[recipe][rcFirstCount];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][second] -= RECIPES[recipe][rcSecondCount];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_RESULT] = RECIPES[recipe][rcResult];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_RESULT] = RECIPES[recipe][rcResultCount];
	return true;
}

// The states of both parts are added up, not more than 100
static stock Craft_Join(playerid, result)
{
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_RESULT] = result;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_RESULT] = min(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_LEFT] + g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_RIGHT], 100);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_LEFT] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_LEFT] = 0;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_RIGHT] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][CRAFT_RIGHT] = 0;
}

static stock bool:Craft_TryJoin(playerid)
{
	if((Craft_HasPart(playerid, CRAFT_LEFT, D_ARMOUR_PLATES, 1) && Craft_HasPart(playerid, CRAFT_RIGHT, ARMOUR, 1))
	|| (Craft_HasPart(playerid, CRAFT_LEFT, ARMOUR, 1) && Craft_HasPart(playerid, CRAFT_RIGHT, D_ARMOUR_PLATES, 1)))
	{
		Craft_Join(playerid, ARMOUR);
		return true;
	}
	// two of the same clean clothes
	new item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_LEFT], skin = GetItemSkin(item);
	if(item != g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][CRAFT_RIGHT] || skin == -1 || SKIN_DATA[skin][sWear] != 0) return false;
	Craft_Join(playerid, item);
	return true;
}

static stock Craft_Make(playerid)
{
	new bool:made = Craft_TryJoin(playerid);
	for(new i; i < sizeof(RECIPES) && !made; i++) made = Craft_TryRecipe(playerid, i, CRAFT_LEFT, CRAFT_RIGHT) || Craft_TryRecipe(playerid, i, CRAFT_RIGHT, CRAFT_LEFT);

	if(made) Craft_FinishItem(playerid);
	else SendClientMessage(playerid, COLOR_WARNING, "[!] Для создания предмета не хватает компонентов");
}

stock Craft_OnMakeClick(playerid)
{
	if(g_OldListOver[playerid] >= INV_LIST_SHOP || g_IdList[playerid] >= INV_LIST_SHOP) return;

	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][4] != 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Перенесите предмет в инвентарь для создания нового");
	else Craft_Make(playerid);
}
