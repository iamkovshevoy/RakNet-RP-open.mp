#if defined _inventory_inventory_slots_included
	#endinput
#endif
#define _inventory_inventory_slots_included

// Clicks on the 48 slots of the inventory window: choosing, moving and joining items.

static stock VehicleOpenBoot(vehicleid)
{
	SetVehicleParamsEx(vehicleid, g_vehicle_info[vehicleid][vi_engine], g_vehicle_info[vehicleid][vi_lights], 0, g_vehicle_info[vehicleid][vi_locked], 0, 1, 0);
	TimerStop(g_close_boot_time[vehicleid]);
	g_close_boot_time[vehicleid] = SetTimerEx("VehicleCloseBoot", 2000, false, "i", vehicleid);
}


// The boot and the store of the house are used only while the player stands there and they are open.
static stock bool:SlotCheckAccess(playerid)
{
	if(g_old_list[playerid] == INV_LIST_VEHICLE || g_id_list[playerid] == INV_LIST_VEHICLE)
	{
		new vehicleid = g_id_vehicle_inventory[playerid];

		if(vehicleid != -1 && VehicleIsWithinReach(playerid, vehicleid))
		{
			if(CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots] == 0)
				SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не имеет багажника");

			else if(g_vehicle_info[vehicleid][vi_locked] == 1)
				SendClientMessage(playerid, COLOR_WARNING, "[!] Багажник закрыт");

			else
				return true;
		}
	}

	else if(g_old_list[playerid] == INV_LIST_HOUSE || g_id_list[playerid] == INV_LIST_HOUSE)
	{
		if(g_id_house[playerid] != -1)
		{
			if(g_house_info[g_id_house[playerid]][hi_lock] != 1)
				return true;


			SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома закрыт");
		}
	}

	else
		return true;


	HidePlayerInventory(playerid);


	return false;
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
		if(same)
			InventoryUnselectLeft(playerid);
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете объединить предмет");

		return;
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


stock SlotOnClick(playerid, id)
{
	if(!SlotCheckAccess(playerid))
		return;


	new
		list = g_id_list[playerid],
		cell = id - INV_TD_FIRST_SLOT;

	if(list == -1)
		return;


	new
		bool:same = (list == g_old_list[playerid]),
		bool:empty = (g_inventory_slot_object[playerid][list][isl_item][cell] == 0);

	if(!same)
	{
		if(empty && g_id_slot[playerid] == -1 && g_old_list_over[playerid] != INV_LIST_PARKING)
			return;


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
