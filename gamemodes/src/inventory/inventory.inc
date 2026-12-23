#if defined _inventory_inventory_included
	#endinput
#endif
#define _inventory_inventory_included

// Giving items, taking them in hand, crafting and clearing.

// The first cell that takes the item: an empty one or, with stack, the same item that lies in piles. -1 - there is no room.
static stock Inventory_FindCell(playerid, item, bool:stack = true)
{
	for(new cell; cell < INV_CELLS; cell++)
	{
		new inside = g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][cell];
		if(inside == 0 || (stack && inside == item && ITEM_INFO[item][itemType] == 0)) return cell;
	}
	return -1;
}

static stock Inventory_Put(playerid, value, item, bool:stack)
{
	new cell = Inventory_FindCell(playerid, item, stack);
	if(cell == -1) return 0;

	if(g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][cell] == item) value += g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY_VALUE][cell];
	Inventory_SetCell(playerid, INV_LIST_PLAYER, cell, item, value);
	if(g_Shower[playerid] == 1) UpdateInventorySlot(playerid, item, cell + INV_TD_FIRST_SLOT, INV_LIST_PLAYER);
	return 1;
}

// Gives the item in a cell of its own. Returns 0 if there is no room.
stock GiveInventory(playerid,value,itemid) return Inventory_Put(playerid, value, itemid, false);

// The same, but adds it to a pile of such items if there is one
stock Inventory_GiveToPile(playerid, value, item) return Inventory_Put(playerid, value, item, true);

// Both parts of a guide, they lie next to each other in the table of items. Shows only what has got into the inventory.
stock Inventory_GiveGuide(playerid, firstPart)
{
	new given = GiveInventory(playerid, 1, firstPart) ? 1 : 0;
	if(GiveInventory(playerid, 1, firstPart + 1)) given++;

	if(given > 0) ShowMessageTD(playerid, "+", 1, firstPart + given - 1, given);
	if(given < 2) SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен. Справочник можно купить в магазине 24/7");
}

stock Hands_Attach(playerid, item)
{
	SetPlayerAttachedObject_R(playerid, HANDS_COORDS[item][hands_slot], HANDS_COORDS[item][hands_object], HANDS_COORDS[item][hands_bone],
		HANDS_COORDS[item][hands_coords_x1], HANDS_COORDS[item][hands_coords_y1], HANDS_COORDS[item][hands_coords_z1],
		HANDS_COORDS[item][hands_coords_x2], HANDS_COORDS[item][hands_coords_y2], HANDS_COORDS[item][hands_coords_z2],
		HANDS_COORDS[item][hands_coords_x3], HANDS_COORDS[item][hands_coords_y3], HANDS_COORDS[item][hands_coords_z3]);
}

stock Hands_PlayTake(playerid, item)
{
	if(ITEM_INFO[item][hands_type] == 1)
	{
		SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_CARRY);
		g_CarryAnim[playerid] = 1;
	}
	else if(ITEM_INFO[item][hands_type] == 0) ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
}

stock Hands_GiveWeapon(playerid, item, ammo)
{
	g_PlayerInfo[playerid][PlayerWeapon_R] = WEAPON:ITEM_INFO[item][gun_id];
	g_PlayerInfo[playerid][PlayerWeaponAmmo_R] = ammo;
	GivePlayerWeapon(playerid, g_PlayerInfo[playerid][PlayerWeapon_R], ammo);
}

// Puts the item in the empty hands and shows it in the window.
static stock Hands_Take(playerid, value, item)
{
	g_CarryAnim[playerid] = 0;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = value;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = item;

	new kind = ITEM_INFO[item][hands_gun];
	if(kind == 1 || kind == 2) Hands_GiveWeapon(playerid, item, value);
	Hands_PlayTake(playerid, item);
	Hands_Attach(playerid, item);

	if(g_Shower[playerid] != 1) return;
	Inventory_ShowItem(playerid, INV_TD_HANDS, item);
	if(kind == 2) Inventory_ShowItem(playerid, INV_TD_AMMO, ITEM_INFO[item][gun_ammo_id], BOX_COLOR_ON_OVER_GLOBAL);
}

// The item from the hands goes to the inventory.
static stock bool:Hands_PutAway(playerid)
{
	new item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1], value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
	new cell = Inventory_FindCell(playerid, item);
	if(cell == -1) return false;

	if(g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][cell] == item) value += g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY_VALUE][cell];
	Inventory_SetCell(playerid, INV_LIST_PLAYER, cell, item, value);
	ResetPlayerGun(playerid);
	if(g_Shower[playerid] == 1 && g_IdList[playerid] == INV_LIST_PLAYER) Inventory_ShowItem(playerid, cell + INV_TD_FIRST_SLOT, item);
	return true;
}

// Gives the item only to empty hands.
stock GiveHands(playerid,value,itemid)
{
	if(g_PlayerInfo[playerid][pCuffed] != 0 || g_PlayerInfo[playerid][pRope] != 0) return 0;
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] > 0) return 0;

	Hands_Take(playerid, value, itemid);
	return 1;
}

// Gives the item to the hands, what was there goes to the inventory. With tied hands the new item goes there itself.
stock GiveHandsEx(playerid,value,itemid)
{
	if(g_PlayerInfo[playerid][pCuffed] != 0 || g_PlayerInfo[playerid][pRope] != 0) return GiveInventory(playerid, value, itemid);
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] > 0 && !Hands_PutAway(playerid)) return 0;

	Hands_Take(playerid, value, itemid);
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = -1;
	return 1;
}

// No weapon in the hands, the item stays
stock Hands_Disarm(playerid)
{
	ResetPlayerWeapons(playerid);
	g_PlayerInfo[playerid][PlayerWeapon_R] = WEAPON_FIST;
	g_PlayerInfo[playerid][PlayerWeaponAmmo_R] = 0;
}

// The weapon in the hands is left without ammunition, returns the item of the ammunition
stock Hands_UnloadGun(playerid)
{
	new const ammo = ITEM_INFO[g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1]][gun_ammo_id];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = ITEM_INFO[ammo][gun_slot_id];
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = 1;
	Hands_Disarm(playerid);
	return ammo;
}

// Nothing is left in the hands
stock ResetPlayerGunEx(playerid)
{
	RemovePlayerAttachedObject_R(playerid, HANDS_COORDS[g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1]][hands_slot]);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = 0;
	g_RubberAmmo[playerid] = 0;
	Hands_Disarm(playerid);
	PlayerTextDrawHide(playerid, g_GuiInventory[playerid][INV_TD_AMMO]);
	return 1;
}

// The same, and the slot of the hands is not chosen any more
stock ResetPlayerGun(playerid)
{
	ResetPlayerGunEx(playerid);
	g_IdSlotLeft[playerid] = -1;
	return 1;
}

stock Craft_FinishItem(playerid)
{
	UpdateInventorySlot(playerid,g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][4],79,g_IdList[playerid]);
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][2] <= 0)
	{
		g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][2] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][2] = 0;
		UpdateInventorySlot(playerid,0,77,g_IdList[playerid]);
	}
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][3] <= 0)
	{
		g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][3] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][3] = 0;
		UpdateInventorySlot(playerid,0,78,g_IdList[playerid]);
	}
	ApplyAnimation_R(playerid,"INT_HOUSE","wash_up",4.1,0,0,0,0,0,1);
	return 1;
}

stock Delete_Inventory(playerid)
{
	if(g_FloodDropPick[playerid] == g_Unix) return 1;
	if(IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы находитесь в транспорте");
	if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1) return 1;

	if(g_IdSlot[playerid] != -1)
	{
		new const id = g_IdSlot[playerid], list = g_OldList[playerid];
		Inventory_SetCell(playerid, list, id - INV_TD_FIRST_SLOT, 0, 0);
		UpdateInventorySlot(playerid, 0, id, list);
		g_IdSlot[playerid] = -1;
	}
	else if(g_IdSlotLeft[playerid] == INV_TD_HANDS)
	{
		g_CarryAnim[playerid] = 0;
		SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
		Inventory_SetFree(playerid, INV_TD_AMMO);
		UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_OldList[playerid]);
		ResetPlayerGun(playerid);
	}
	else return 1;

	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	g_FloodDropPick[playerid] = g_Unix;
	return 1;
}
