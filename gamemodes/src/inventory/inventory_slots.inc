#if defined _inventory_inventory_slots_included
	#endinput
#endif
#define _inventory_inventory_slots_included

// Clicks on the 48 slots of the inventory window: choosing, moving and joining items.

static stock Vehicle_OpenBoot(vehicleid)
{
	SetVehicleParamsEx(vehicleid, g_VehicleInfo[vehicleid][Engine], g_VehicleInfo[vehicleid][Lights], 0, g_VehicleInfo[vehicleid][Locked], 0, 1, 0);
	Timer_Stop(g_CloseBootTime[vehicleid]);
	g_CloseBootTime[vehicleid] = SetTimerEx("Close_Boot", 2000, false, "i", vehicleid);
}

// The boot and the store of the house are used only while the player stands there and they are open.
static stock bool:Slot_CheckAccess(playerid)
{
	if(g_OldList[playerid] == INV_LIST_VEHICLE || g_IdList[playerid] == INV_LIST_VEHICLE)
	{
		new vehicleid = g_IdVehicleinv[playerid];
		if(vehicleid != -1 && Vehicle_IsWithinReach(playerid, vehicleid))
		{
			if(CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots] == 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Транспорт не имеет багажника");
			else if(g_VehicleInfo[vehicleid][Locked] == 1) SendClientMessage(playerid, COLOR_WARNING, "[!] Багажник закрыт");
			else return true;
		}
	}
	else if(g_OldList[playerid] == INV_LIST_HOUSE || g_IdList[playerid] == INV_LIST_HOUSE)
	{
		if(g_IdHouse[playerid] != -1)
		{
			if(g_HouseInfo[g_IdHouse[playerid]][hLock] != 1) return true;
			SendClientMessage(playerid, COLOR_WARNING, "[!] Склад дома закрыт");
		}
	}
	else return true;

	HidePlayerInventory(playerid);
	return false;
}

static stock Slot_Choose(playerid, id)
{
	Inventory_HighlightSlot(playerid, id);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);
	g_IdSlot[playerid] = id;
	g_IdSlotLeft[playerid] = -1;
	g_OldList[playerid] = g_IdList[playerid];
}

static stock Slot_Release(playerid, id)
{
	Inventory_ShowColour(playerid, id, BOX_BACKGROUND_COLOR);
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = -1;
	g_OldList[playerid] = g_IdList[playerid];
}

// The chosen item goes to the slot id: an empty one, or one with the same item, then they are joined.
static stock Slot_MoveChosen(playerid, id)
{
	new list = g_IdList[playerid], oldList = g_OldList[playerid], bool:same = (list == oldList);
	new chosen = g_IdSlot[playerid], cell = id - INV_TD_FIRST_SLOT, oldCell = chosen - INV_TD_FIRST_SLOT;
	new item = g_InventorySlotObject[playerid][oldList][SLOT_INVENTORY][oldCell];
	new value = g_InventorySlotObject[playerid][oldList][SLOT_INVENTORY_VALUE][oldCell];
	new bool:joined = (g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] != 0);

	if(joined) value += g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];
	Inventory_SetCell(playerid, list, cell, item, value);
	Inventory_SetCell(playerid, oldList, oldCell, 0, 0);

	if(same) UpdateInventorySlot(playerid, 0, chosen, oldList);
	UpdateInventorySlot(playerid, item, id, list);
	g_IdSlot[playerid] = -1;

	if(!joined && (list == INV_LIST_VEHICLE || oldList == INV_LIST_VEHICLE) && !same) Vehicle_OpenBoot(g_IdVehicleinv[playerid]);
	if(joined == same) ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}

// A slot with an item that is not the chosen one.
static stock Slot_OnItem(playerid, id)
{
	new list = g_IdList[playerid], oldList = g_OldList[playerid], chosen = g_IdSlot[playerid], bool:same = (list == oldList);
	if(g_IdSlotLeft[playerid] != -1)
	{
		if(same) Inventory_UnselectLeft(playerid);
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете объединить предмет");
		return;
	}
	if(chosen != -1)
	{
		new item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][id - INV_TD_FIRST_SLOT];
		if(item == g_InventorySlotObject[playerid][oldList][SLOT_INVENTORY][chosen - INV_TD_FIRST_SLOT] && ITEM_INFO[item][itemType] == 0)
		{
			Slot_MoveChosen(playerid, id);
			return;
		}
		if(same) Inventory_ShowColour(playerid, chosen, BOX_BACKGROUND_COLOR);
	}
	Slot_Choose(playerid, id);
}

stock Slot_OnClick(playerid, id)
{
	if(!Slot_CheckAccess(playerid)) return;

	new list = g_IdList[playerid], cell = id - INV_TD_FIRST_SLOT;
	if(list == -1) return;

	new bool:same = (list == g_OldList[playerid]), bool:empty = (g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] == 0);
	if(!same)
	{
		if(empty && g_IdSlot[playerid] == -1 && g_OldListOver[playerid] != INV_LIST_PARKING) return;
		switch(g_OldListOver[playerid])
		{
			case INV_LIST_SHOP:
			{
				Shop_OnShopSlot(playerid, cell);
				return;
			}
			case INV_LIST_GOODS:
			{
				Shop_OnGoodsSlot(playerid, cell);
				return;
			}
			case INV_LIST_PARKING:
			{
				Shop_OnParkingSlot(playerid, cell);
				return;
			}
		}
	}

	if(!empty)
	{
		if(same && g_IdSlot[playerid] == id) Slot_Release(playerid, id);
		else Slot_OnItem(playerid, id);
	}
	else if(g_IdSlot[playerid] != -1)
	{
		if(!same || g_IdSlotLeft[playerid] == -1) Slot_MoveChosen(playerid, id);
	}
	else if(same && g_IdSlotLeft[playerid] != -1) Equip_TakeOff(playerid, id);
}
