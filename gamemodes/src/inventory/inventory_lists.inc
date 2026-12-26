#if defined _inventory_inventory_lists_included
	#endinput
#endif
#define _inventory_inventory_lists_included

// The pages of the inventory window: the things of the player, the boot of a vehicle, the warehouse of a faction.

static stock InventoryShowPlayerItems(playerid)
{
	InventoryLoadSide(playerid);

	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++)
		InventoryShowColour(playerid, id, BOX_BACKGROUND_COLOR);
}


// Everything but the cells: a page of a shop looks like that too, whatever was open before
stock InventoryShowPlayerLook(playerid)
{
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "%s", g_player_info[playerid][pi_name]);
	InventorySetBigSlot(playerid, g_player_info[playerid][pi_skin]);
	InventoryShowPlayerItems(playerid);
	NeedShowPage(playerid);
}


stock InventoryOpenPlayer(playerid)
{
	if(g_id_list[playerid] == INV_LIST_PLAYER)
		return 1;


	InventoryOpenPage(playerid, INV_LIST_PLAYER, INV_TD_PLAYER);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_PLAYER], "INV");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_MENU], "PLAYER MENU");
	ShopNameTabs(playerid, "USE", "GIVE", "DROP", "INFO", "PARK", "DELETE");
	InventoryShowPlayerLook(playerid);
	InventoryShowCells(playerid);


	return 1;
}


static stock bool:WarehouseIsBusy(playerid, factionid)
{
	foreach(new i: Player)
	{
		if(i != playerid && g_id_faction[i] == factionid)
			return true;
	}

	return false;
}


stock OpenFactionWarehouse(playerid)
{
	new factionid = g_player_info[playerid][pi_member];

	if(g_id_list[playerid] == INV_LIST_FACTION)
		return 1;


	if(factionid == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не состоите во фракции");


	if(!IsDeputy(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не заместитель/лидер фракции");


	if(!FactionIsAtBase(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть на базе фракции");


	if(WarehouseIsBusy(playerid, factionid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Один из игроков уже использует склад фракции");
		InventoryForgetStorage(playerid, INV_LIST_FACTION);

		return 1;
	}


	g_id_faction[playerid] = factionid;

	InventoryOpenPage(playerid, INV_LIST_FACTION, INV_TD_FACTION);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_FACTION], "FRAC");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "Warehouse");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_MENU], "FRACTION MENU");
	ShopNameTabs(playerid);
	InventorySetBigSlot(playerid, 1314);

	for(new i = 0; i < INV_CELLS; i++)
	{
		g_inventory_slot_object[playerid][INV_LIST_FACTION][isl_item][i] = g_faction_info[factionid][fi_items][i];
		g_inventory_slot_object[playerid][INV_LIST_FACTION][isl_amount][i] = g_faction_info[factionid][fi_amounts][i];
	}


	InventoryShowCells(playerid);

	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++)
		InventoryFreeSlot(playerid, id);


	for(new i = 0; i < MAX_NEEDS; i++)
		PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_NEED + i]);


	return 1;
}


static stock BootShowCells(playerid, vehicleid)
{
	new count = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_trunk_slots];

	for(new i = 0; i < count && i < INV_CELLS; i++)
	{
		g_inventory_slot_object[playerid][INV_LIST_VEHICLE][isl_item][i] = g_vehicle_info[vehicleid][vi_items][i];
		g_inventory_slot_object[playerid][INV_LIST_VEHICLE][isl_amount][i] = g_vehicle_info[vehicleid][vi_amounts][i];
	}


	InventoryShowCells(playerid, count);
}


// A locked vehicle shows its parts and state, but not what is in the boot
stock VehicleInventoryShow(playerid, vehicleid, bool:locked)
{
	InventoryOpenPage(playerid, INV_LIST_VEHICLE, INV_TD_VEHICLE);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "%s", CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_name]);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_MENU], "%s", locked ? "VEHICLE MENU - LOCKED" : "VEHICLE MENU");
	ShopNameTabs(playerid);

	new PlayerText:picture = g_gui_inventory[playerid][INV_TD_BIG_SLOT];

	PlayerTextDrawSetPreviewModel(playerid, picture, g_vehicle_info[vehicleid][vi_model]);
	PlayerTextDrawSetPreviewVehicleColours(playerid, picture, g_vehicle_info[vehicleid][vi_color][0], g_vehicle_info[vehicleid][vi_color][1]);
	PlayerTextDrawSetPreviewRot(playerid, picture, -90.0, 0.0, 180.0, 0.8);
	PlayerTextDrawShow(playerid, picture);

	for(new i = 0; i < sizeof TUNING_SLOTS; i++)
	{
		new id = TUNING_SLOTS[i][ts_textdraw];

		InventorySetSideItem(playerid, id, g_vehicle_info[vehicleid][vi_components][_:TUNING_SLOTS[i][ts_type]]);
		PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
	}


	if(locked)
		InventoryShowCells(playerid, 0);
	else
		BootShowCells(playerid, vehicleid);


	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED], "REPAIR");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED + 1], "REFILL");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED + 2], "COLOR");
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED + 3], "COLOR");
	VehicleShowBars(playerid, vehicleid);

	for(new i = 0; i < MAX_VEHICLE_COLOURS; i++)
		PlayerTextDrawBoxColour(playerid, g_gui_inventory[playerid][INV_TD_NEED + 2 + i], VEHICLE_COLOURS_RGBA[g_vehicle_info[vehicleid][vi_color][i]]);


	for(new i = 0; i < MAX_NEEDS; i++)
		PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_NEED + i]);


	return 1;
}


static stock HouseShowCells(playerid, houseid)
{
	new const count = g_house_info[houseid][hi_inv_slots];

	for(new i = 0; i < count && i < INV_CELLS; i++)
	{
		g_inventory_slot_object[playerid][INV_LIST_HOUSE][isl_item][i] = g_house_info[houseid][hi_items][i];
		g_inventory_slot_object[playerid][INV_LIST_HOUSE][isl_amount][i] = g_house_info[houseid][hi_amounts][i];
	}


	InventoryShowCells(playerid, count);
}


// A locked house shows how long it is paid for, but not what is in the storage
stock HouseInventoryShow(playerid, houseid, bool:locked)
{
	InventoryOpenPage(playerid, INV_LIST_HOUSE, INV_TD_HOUSE);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "House %i", houseid);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_MENU], "%s", locked ? "HOUSE MENU - LOCKED" : "HOUSE MENU");
	ShopNameTabs(playerid);

	new PlayerText:picture = g_gui_inventory[playerid][INV_TD_BIG_SLOT];

	PlayerTextDrawSetPreviewModel(playerid, picture, 1272);
	PlayerTextDrawSetPreviewRot(playerid, picture, 0.0, 0.0, 0.0, 1.2);
	PlayerTextDrawShow(playerid, picture);

	if(locked)
		InventoryShowCells(playerid, 0);
	else
		HouseShowCells(playerid, houseid);


	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++)
		InventoryFreeSlot(playerid, id);


	HouseShowRentBar(playerid, houseid);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED], "RENT");
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_NEED]);

	for(new i = 1; i < MAX_NEEDS; i++)
		PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_NEED + i]);
}
