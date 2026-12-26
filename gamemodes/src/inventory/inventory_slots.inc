#if defined _inventory_inventory_slots_included
	#endinput
#endif
#define _inventory_inventory_slots_included

// Clicks on the 48 slots of the inventory window: choosing, moving and joining items.

// The boot of the transport of a faction or a business is only for its people, the lock is not asked in a business.
stock bool:BootIsOpenFor(playerid, vehicleid)
{
	new owner = g_vehicle_info[vehicleid][vi_faction];

	if(VEHICLE_FACTIONS[owner] != 0 && VEHICLE_FACTIONS[owner] != g_player_info[playerid][pi_member])
		return false;


	if(5 <= owner <= 10)
	{
		new business = g_player_info[playerid][pi_business];

		if(business == -1)
		{
			business = g_player_info[playerid][pi_job];

			if(business == 0)
				return false;
		}

		return owner == g_business_info[business][bi_class];
	}


	return g_vehicle_info[vehicleid][vi_locked] != 1;
}


// The page is open or the item that is chosen now lies there
static stock bool:InventoryUsesList(playerid, list)
{
	return g_id_list[playerid] == list || (g_id_slot[playerid] != -1 && g_old_list[playerid] == list);
}


static stock bool:BootIsUsedBy(playerid, vehicleid)
{
	if(g_shop_open[playerid] == 1) // the window of a cargo
		return true;


	if(!VehicleIsWithinReach(playerid, vehicleid))
		return false;


	return BootIsOpenFor(playerid, vehicleid) && InventoryUsesList(playerid, INV_LIST_VEHICLE);
}


// One player works with a boot at a time. The one who does not use it any more, or cannot open it, loses it.
stock bool:BootTakeOver(playerid, vehicleid)
{
	foreach(new i: Player)
	{
		if(i == playerid)
			continue;


		if(g_id_vehicle_inventory[i] != vehicleid)
			continue;


		if(BootIsUsedBy(i, vehicleid))
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Один из игроков уже использует багажник транспорта");

			return false;
		}


		if(g_id_list[i] == INV_LIST_VEHICLE)
		{
			HidePlayerInventory(i);
			SendClientMessage(i, COLOR_WARNING, "[!] Багажник открыл другой игрок");
		}
		else
			InventoryForgetStorage(i, INV_LIST_VEHICLE);
	}

	return true;
}


static stock VehicleOpenBoot(vehicleid)
{
	SetVehicleParamsEx(vehicleid, g_vehicle_info[vehicleid][vi_engine], g_vehicle_info[vehicleid][vi_lights], 0, g_vehicle_info[vehicleid][vi_locked], 0, 1, 0);
	TimerStop(g_close_boot_time[vehicleid]);
	g_close_boot_time[vehicleid] = SetTimerEx("VehicleCloseBoot", 2000, false, "i", vehicleid);
}


static stock bool:BootCheckAccess(playerid)
{
	new const vehicleid = g_id_vehicle_inventory[playerid];

	if(vehicleid == -1 || !VehicleIsWithinReach(playerid, vehicleid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Багажник недоступен, подойдите к транспорту");

	else if(CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots] == 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не имеет багажника");

	else if(!BootIsOpenFor(playerid, vehicleid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Багажник закрыт");

	else
		return true;

	return false;
}


// Every house has its own virtual world, the garage is in the same one
static stock bool:HouseCheckAccess(playerid)
{
	new const houseid = g_id_house[playerid];

	if(houseid == -1 || g_player_info[playerid][pi_virtual_world] != houseid)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома недоступен");

	else if(g_house_info[houseid][hi_lock] == 1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома закрыт");

	else
		return true;

	return false;
}


static stock bool:WarehouseCheckAccess(playerid)
{
	if(g_id_faction[playerid] != -1 && g_id_faction[playerid] == g_player_info[playerid][pi_member] && IsDeputy(playerid) && FactionIsAtBase(playerid))
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Склад фракции недоступен");


	return false;
}


// A store is used only while the player stands there and it is open. Otherwise the window is closed.
static stock bool:StoreCheckAccess(playerid, list)
{
	new bool:allowed = true;

	switch(list)
	{
		case INV_LIST_VEHICLE:
			allowed = BootCheckAccess(playerid);

		case INV_LIST_HOUSE:
			allowed = HouseCheckAccess(playerid);

		case INV_LIST_FACTION:
			allowed = WarehouseCheckAccess(playerid);
	}


	if(!allowed)
		HidePlayerInventory(playerid);


	return allowed;
}


// The chosen item can lie in a store that the player has already left
stock bool:StoreCheckChosen(playerid)
{
	return g_id_slot[playerid] == -1 || StoreCheckAccess(playerid, g_old_list[playerid]);
}


static stock bool:SlotCheckAccess(playerid)
{
	return StoreCheckAccess(playerid, g_id_list[playerid]) && StoreCheckChosen(playerid);
}


static stock SlotChoose(playerid, id)
{
	InventoryHighlightSlot(playerid, id);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
	g_id_slot[playerid] = id;
	g_id_slot_left[playerid] = -1;
	g_old_list[playerid] = g_id_list[playerid];
}


static stock SlotRelease(playerid, id)
{
	InventoryShowColour(playerid, id, BOX_BACKGROUND_COLOR);
	g_id_slot[playerid] = g_id_slot_left[playerid] = -1;
	g_old_list[playerid] = g_id_list[playerid];
}


// The chosen item goes to the slot id: an empty one, or one with the same item, then they are joined.
static stock SlotMoveChosen(playerid, id)
{
	new
		list = g_id_list[playerid],
		old_list = g_old_list[playerid],
		bool:same = (list == old_list);
	new
		chosen = g_id_slot[playerid],
		cell = id - INV_TD_FIRST_SLOT,
		old_cell = chosen - INV_TD_FIRST_SLOT;
	new item = g_inventory_slot_object[playerid][old_list][isl_item][old_cell];
	new value = g_inventory_slot_object[playerid][old_list][isl_amount][old_cell];
	new bool:joined = (g_inventory_slot_object[playerid][list][isl_item][cell] != 0);

	if(joined)
		value += g_inventory_slot_object[playerid][list][isl_amount][cell];


	InventorySetCell(playerid, list, cell, item, value);
	InventorySetCell(playerid, old_list, old_cell, 0, 0);

	if(same)
		UpdateInventorySlot(playerid, 0, chosen, old_list);


	UpdateInventorySlot(playerid, item, id, list);
	g_id_slot[playerid] = -1;

	if(!joined && (list == INV_LIST_VEHICLE || old_list == INV_LIST_VEHICLE) && !same)
		VehicleOpenBoot(g_id_vehicle_inventory[playerid]);


	if(joined == same)
		ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}


// A slot with an item that is not the chosen one.
static stock SlotOnItem(playerid, id)
{
	new
		list = g_id_list[playerid],
		old_list = g_old_list[playerid],
		chosen = g_id_slot[playerid],
		bool:same = (list == old_list);

	if(g_id_slot_left[playerid] != -1)
	{
		if(!same)
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете объединить предмет");

			return;
		}


		InventoryUnselectLeft(playerid);
	}


	if(chosen != -1)
	{
		new item = g_inventory_slot_object[playerid][list][isl_item][id - INV_TD_FIRST_SLOT];

		if(item == g_inventory_slot_object[playerid][old_list][isl_item][chosen - INV_TD_FIRST_SLOT] && ITEM_INFO[item][ii_type] == 0)
		{
			SlotMoveChosen(playerid, id);

			return;
		}


		if(same)
			InventoryShowColour(playerid, chosen, BOX_BACKGROUND_COLOR);
	}


	SlotChoose(playerid, id);
}


// How many cells the open page has: the boot of a vehicle and the storage of a house may be small
stock InventoryCountCells(playerid, list)
{
	switch(list)
	{
		case INV_LIST_VEHICLE:
			return CAR_DATA[g_vehicle_info[g_id_vehicle_inventory[playerid]][vi_model]][vm_trunk_slots];

		case INV_LIST_HOUSE:
			return g_house_info[g_id_house[playerid]][hi_inv_slots];
	}

	return INV_CELLS;
}


stock SlotOnClick(playerid, id)
{
	if(!SlotCheckAccess(playerid))
		return;


	new
		list = g_id_list[playerid],
		cell = id - INV_TD_FIRST_SLOT;

	if(list == -1)
		return;


	if(cell >= InventoryCountCells(playerid, list)) // what is put there would not be seen any more
		return;


	new
		bool:same = (list == g_old_list[playerid]),
		bool:empty = (g_inventory_slot_object[playerid][list][isl_item][cell] == 0);

	if(!same && empty && g_id_slot[playerid] == -1 && g_old_list_over[playerid] != INV_LIST_PARKING)
		return;


	// always, whatever was chosen before: goods must not be chosen as things of the player
	switch(g_old_list_over[playerid])
	{
		case INV_LIST_SHOP:
		{
			ShopOnShopSlot(playerid, cell);

			return;
		}

		case INV_LIST_GOODS:
		{
			ShopOnGoodsSlot(playerid, cell);

			return;
		}

		case INV_LIST_PARKING:
		{
			ShopOnParkingSlot(playerid, cell);

			return;
		}
	}


	if(!empty)
	{
		if(same && g_id_slot[playerid] == id)
			SlotRelease(playerid, id);
		else
			SlotOnItem(playerid, id);
	}

	else if(g_id_slot[playerid] != -1)
	{
		if(!same || g_id_slot_left[playerid] == -1)
			SlotMoveChosen(playerid, id);
	}

	else if(same && g_id_slot_left[playerid] != -1)
		EquipTakeOff(playerid, id);
}
