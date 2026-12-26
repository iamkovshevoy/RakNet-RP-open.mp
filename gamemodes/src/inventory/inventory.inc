#if defined _inventory_inventory_included
	#endinput
#endif
#define _inventory_inventory_included

// Giving items, taking them in hand, crafting and clearing.

// The cell that takes the item: with stack a pile of the same items, otherwise the first empty one. -1 - there is no room.
static stock InventoryFindCell(playerid, item, bool:stack = true)
{
	new empty = -1;

	for(new cell = 0; cell < INV_CELLS; cell++)
	{
		new inside = g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][cell];

		if(inside == 0)
		{
			if(empty == -1)
				empty = cell;


			continue;
		}


		if(stack && inside == item && ITEM_INFO[item][ii_type] == 0)
			return cell;
	}

	return empty;
}


static stock InventoryPut(playerid, value, item, bool:stack)
{
	new cell = InventoryFindCell(playerid, item, stack);

	if(cell == -1)
		return 0;


	if(g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][cell] == item)
		value += g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount][cell];


	InventorySetCell(playerid, INV_LIST_PLAYER, cell, item, value);

	if(g_inventory_open[playerid] == 1)
		UpdateInventorySlot(playerid, item, cell + INV_TD_FIRST_SLOT, INV_LIST_PLAYER);


	return 1;
}


// Gives the item in a cell of its own. Returns 0 if there is no room.
stock GiveInventory(playerid, value, itemid) return InventoryPut(playerid, value, itemid, false);

// The same, but adds it to a pile of such items if there is one
stock InventoryGiveToPile(playerid, value, item) return InventoryPut(playerid, value, item, true);

// A guide of one or two parts, they lie next to each other in the table of items. Shows only what has got into the inventory.
stock InventoryGiveGuide(playerid, first_part, parts = 2)
{
	new given = GiveInventory(playerid, 1, first_part) ? 1 : 0;

	if(parts > 1 && GiveInventory(playerid, 1, first_part + 1))
		given++;


	if(given > 0)
		ShowMessageTd(playerid, "+", 1, first_part + given - 1, given);


	if(given < parts)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен. Справочник можно купить в магазине 24/7");
}


stock HandsAttach(playerid, item)
{
	SetPlayerAttachedObjectEx(playerid, HANDS_COORDS[item][hn_slot], HANDS_COORDS[item][hn_object], HANDS_COORDS[item][hn_bone],
		HANDS_COORDS[item][hn_coords_x1], HANDS_COORDS[item][hn_coords_y1], HANDS_COORDS[item][hn_coords_z1],
		HANDS_COORDS[item][hn_coords_x2], HANDS_COORDS[item][hn_coords_y2], HANDS_COORDS[item][hn_coords_z2],
		HANDS_COORDS[item][hn_coords_x3], HANDS_COORDS[item][hn_coords_y3], HANDS_COORDS[item][hn_coords_z3]);
}


stock HandsPlayTake(playerid, item)
{
	if(ITEM_INFO[item][ii_hands_type] == 1)
	{
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_CARRY);
		g_carry_anim[playerid] = 1;
	}

	else if(ITEM_INFO[item][ii_hands_type] == 0)
		ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
}


stock HandsGiveWeapon(playerid, item, ammo)
{
	g_player_info[playerid][pi_weapon] = WEAPON:ITEM_INFO[item][ii_gun_id];
	g_player_info[playerid][pi_weapon_ammo] = ammo;
	GivePlayerWeapon(playerid, g_player_info[playerid][pi_weapon], ammo);
}


const ITEM_CAMERA = 538;

// The camera is a weapon of the game, but not of the mod. Returns false for any other item.
stock bool:HandsGiveCamera(playerid, item)
{
	if(item != ITEM_CAMERA)
		return false;


	ResetPlayerWeapons(playerid); // the film would add up
	GivePlayerWeapon(playerid, WEAPON_CAMERA, 10);


	return true;
}


// Puts the item in the empty hands and shows it in the window.
static stock HandsTake(playerid, value, item)
{
	g_carry_anim[playerid] = 0;
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	g_left_inventory[playerid][li_amount][1] = value;
	g_left_inventory[playerid][li_item][1] = item;
	g_player_temp[playerid][pt_items_changed] = true;

	new kind = ITEM_INFO[item][ii_hands_gun];

	if(kind == 1 || kind == 2)
		HandsGiveWeapon(playerid, item, value);
	else
		HandsGiveCamera(playerid, item);


	HandsPlayTake(playerid, item);
	HandsAttach(playerid, item);

	if(g_inventory_open[playerid] != 1)
		return;


	InventoryShowItem(playerid, INV_TD_HANDS, item);

	if(kind == 2)
		InventoryShowItem(playerid, INV_TD_AMMO, ITEM_INFO[item][ii_gun_ammo_id], BOX_COLOR_ON_OVER_GLOBAL);
}


// The item from the hands goes to the inventory.
static stock bool:HandsPutAway(playerid)
{
	new
		item = g_left_inventory[playerid][li_item][1],
		value = g_left_inventory[playerid][li_amount][1];
	new cell = InventoryFindCell(playerid, item);

	if(cell == -1)
		return false;


	if(g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][cell] == item)
		value += g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount][cell];


	InventorySetCell(playerid, INV_LIST_PLAYER, cell, item, value);
	ResetPlayerGun(playerid);

	if(g_inventory_open[playerid] == 1 && g_id_list[playerid] == INV_LIST_PLAYER)
		InventoryShowItem(playerid, cell + INV_TD_FIRST_SLOT, item);


	return true;
}


// Gives the item only to empty hands.
stock GiveHands(playerid, value, itemid)
{
	if(g_player_info[playerid][pi_cuffed] != 0)
		return 0;


	if(g_player_info[playerid][pi_rope] != 0)
		return 0;


	if(g_left_inventory[playerid][li_item][1] > 0)
		return 0;


	HandsTake(playerid, value, itemid);


	return 1;
}


// Gives the item to the hands, what was there goes to the inventory. With tied hands the new item goes there itself.
stock GiveHandsEx(playerid, value, itemid)
{
	if(g_player_info[playerid][pi_cuffed] != 0 || g_player_info[playerid][pi_rope] != 0)
		return GiveInventory(playerid, value, itemid);


	if(g_left_inventory[playerid][li_item][1] > 0 && !HandsPutAway(playerid))
		return 0;


	HandsTake(playerid, value, itemid);
	g_id_slot[playerid] = g_id_slot_left[playerid] = -1;


	return 1;
}


// No weapon in the hands, the item stays
static stock HandsDisarm(playerid)
{
	ResetPlayerWeapons(playerid);
	g_player_info[playerid][pi_weapon] = WEAPON_FIST;
	g_player_info[playerid][pi_weapon_ammo] = 0;
}


// The weapon in the hands is left without ammunition, returns the item of the ammunition
stock HandsUnloadGun(playerid)
{
	new const ammo = ITEM_INFO[g_left_inventory[playerid][li_item][1]][ii_gun_ammo_id];

	g_left_inventory[playerid][li_item][1] = ITEM_INFO[ammo][ii_gun_slot_id];
	g_left_inventory[playerid][li_amount][1] = 1;
	HandsDisarm(playerid);

	return ammo;
}


// Nothing is left in the hands
stock ResetPlayerGunEx(playerid)
{
	RemovePlayerAttachedObjectEx(playerid, HANDS_COORDS[g_left_inventory[playerid][li_item][1]][hn_slot]);
	g_left_inventory[playerid][li_item][1] = g_left_inventory[playerid][li_amount][1] = 0;
	g_player_temp[playerid][pt_items_changed] = true;
	g_rubber_ammo[playerid] = 0;
	HandsDisarm(playerid);
	PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_AMMO]);

	if(g_inventory_open[playerid] == 1)
		InventoryFreeSlot(playerid, INV_TD_HANDS);

	return 1;
}


// The same, and the slot of the hands is not chosen any more
stock ResetPlayerGun(playerid)
{
	ResetPlayerGunEx(playerid);
	g_id_slot_left[playerid] = -1;

	return 1;
}


stock CraftFinishItem(playerid)
{
	UpdateInventorySlot(playerid, g_left_inventory[playerid][li_item][4], 79, g_id_list[playerid]);

	if(g_left_inventory[playerid][li_amount][2] <= 0)
	{
		g_left_inventory[playerid][li_amount][2] = g_left_inventory[playerid][li_item][2] = 0;
		UpdateInventorySlot(playerid, 0, 77, g_id_list[playerid]);
	}


	if(g_left_inventory[playerid][li_amount][3] <= 0)
	{
		g_left_inventory[playerid][li_amount][3] = g_left_inventory[playerid][li_item][3] = 0;
		UpdateInventorySlot(playerid, 0, 78, g_id_list[playerid]);
	}


	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);


	return 1;
}


stock DeleteInventory(playerid)
{
	if(g_flood_drop_pick[playerid] == g_unix)
		return 1;


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы находитесь в транспорте");


	if(g_player_info[playerid][pi_cuffed] == 1)
		return 1;


	if(g_player_info[playerid][pi_rope] == 1)
		return 1;


	if(g_id_slot[playerid] != -1)
	{
		new const
			id = g_id_slot[playerid],
			list = g_old_list[playerid];

		InventorySetCell(playerid, list, id - INV_TD_FIRST_SLOT, 0, 0);
		UpdateInventorySlot(playerid, 0, id, list);
		g_id_slot[playerid] = -1;
	}

	else if(g_id_slot_left[playerid] == INV_TD_HANDS)
	{
		g_carry_anim[playerid] = 0;
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
		InventorySetFree(playerid, INV_TD_AMMO);
		UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_old_list[playerid]);
		ResetPlayerGun(playerid);
	}

	else
		return 1;


	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	g_flood_drop_pick[playerid] = g_unix;


	return 1;
}
