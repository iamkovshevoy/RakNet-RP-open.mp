#if defined _inventory_inventory_lists_included
	#endinput
#endif
#define _inventory_inventory_lists_included

// The pages of the inventory window: the things of the player, the boot of a vehicle, the warehouse of a faction.

static stock Inventory_ShowPlayerItems(playerid)
{
	Inventory_LoadSide(playerid);
	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++) Inventory_ShowColour(playerid, id, BOX_BACKGROUND_COLOR);
}

stock openplayerinv(playerid)
{
	if(g_IdList[playerid] == INV_LIST_PLAYER) return 1;

	g_DealershipPage[playerid] = 0;
	Inventory_OpenPage(playerid, INV_LIST_PLAYER, INV_TD_PLAYER);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_PLAYER], "INV");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "%s", g_PlayerInfo[playerid][pName]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "PLAYER MENU");
	Shop_NameTabs(playerid, "USE", "GIVE", "DROP", "INFO", "PARK", "DELETE");
	changebigslot(playerid, g_PlayerInfo[playerid][pSkin]);
	Inventory_ShowCells(playerid);
	Inventory_ShowPlayerItems(playerid);

	Need_ShowPage(playerid);
	return 1;
}

static stock bool:Warehouse_IsBusy(playerid, factionid)
{
	foreach(new i: Player)
	{
		if(i != playerid && g_IdFaction[i] == factionid) return true;
	}
	return false;
}

stock OpenFactionWarehouse(playerid)
{
	new factionid = g_PlayerInfo[playerid][pMember];
	if(g_IdList[playerid] == INV_LIST_FACTION) return 1;
	if(factionid == 0) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы не состоите во фракции");
	if(!IsDeputy(playerid)) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы не заместитель/лидер фракции");
	if(!Faction_IsAtBase(playerid)) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы должны быть на базе фракции");
	if(Warehouse_IsBusy(playerid, factionid))
	{
		SendClientMessage(playerid, COLOR_WARNING,"[!] Один из игроков уже использует склад фракции");
		Inventory_ForgetStorage(playerid, INV_LIST_FACTION);
		return 1;
	}
	g_IdFaction[playerid] = factionid;

	Inventory_OpenPage(playerid, INV_LIST_FACTION, INV_TD_FACTION);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_FACTION], "FRAC");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "FRACTION MENU");
	Shop_NameTabs(playerid);
	changebigslot(playerid, 1314);

	for(new i; i < INV_CELLS; i++)
	{
		g_InventorySlotObject[playerid][INV_LIST_FACTION][SLOT_INVENTORY][i] = g_FactionInfo[factionid][Inventory_Faction][i];
		g_InventorySlotObject[playerid][INV_LIST_FACTION][SLOT_INVENTORY_VALUE][i] = g_FactionInfo[factionid][Inventory_Faction_Value][i];
	}
	Inventory_ShowCells(playerid);
	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++) freeslot(playerid, id);
	for(new i; i < 4; i++) PlayerTextDrawHide(playerid, g_GuiInventory[playerid][INV_TD_NEED + i]);
	return 1;
}

static stock Boot_ShowCells(playerid, vehicleid)
{
	new count = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vTrunkSlots];
	for(new i; i < count && i < INV_CELLS; i++)
	{
		g_InventorySlotObject[playerid][INV_LIST_VEHICLE][SLOT_INVENTORY][i] = g_VehicleInfo[vehicleid][Inventory_Car][i];
		g_InventorySlotObject[playerid][INV_LIST_VEHICLE][SLOT_INVENTORY_VALUE][i] = g_VehicleInfo[vehicleid][Inventory_Car_Value][i];
	}
	Inventory_ShowCells(playerid, count);
}

// A locked vehicle shows its parts and state, but not what is in the boot
stock VehicleInventory_Show(playerid, vehicleid, bool:locked)
{
	Inventory_OpenPage(playerid, INV_LIST_VEHICLE, INV_TD_VEHICLE);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "%s", CAR_DATA[g_VehicleInfo[vehicleid][Model]][vName]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "%s", locked ? "VEHICLE MENU - LOCKED" : "VEHICLE MENU");
	Shop_NameTabs(playerid);

	new PlayerText:picture = g_GuiInventory[playerid][INV_TD_BIG_SLOT];
	PlayerTextDrawSetPreviewModel(playerid, picture, g_VehicleInfo[vehicleid][Model]);
	PlayerTextDrawSetPreviewVehicleColours(playerid, picture, g_VehicleInfo[vehicleid][vColor][0], g_VehicleInfo[vehicleid][vColor][1]);
	PlayerTextDrawSetPreviewRot(playerid, picture, -90.0, 0.0, 180.0, 0.8);
	PlayerTextDrawShow(playerid, picture);

	for(new i; i < sizeof(TUNING_SLOTS); i++)
	{
		new id = TUNING_SLOTS[i][tsTextdraw];
		Inventory_SetSideItem(playerid, id, g_VehicleInfo[vehicleid][Car_Component][_:TUNING_SLOTS[i][tsType]]);
		PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);
	}
	if(locked) Inventory_ShowCells(playerid, 0);
	else Boot_ShowCells(playerid, vehicleid);

	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED], "REPAIR");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED + 1], "REFILL");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED + 2], "COLOR");
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED + 3], "COLOR");
	Vehicle_ShowBars(playerid, vehicleid);
	for(new i; i < 2; i++) PlayerTextDrawBoxColour(playerid, g_GuiInventory[playerid][INV_TD_NEED + 2 + i], VEHICLE_COLOURS_RGBA[g_VehicleInfo[vehicleid][vColor][i]]);
	for(new i; i < 4; i++) PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_NEED + i]);
	return 1;
}

static stock House_ShowCells(playerid, houseid)
{
	new const count = g_HouseInfo[houseid][hInv_Slots];
	for(new i; i < count && i < INV_CELLS; i++)
	{
		g_InventorySlotObject[playerid][INV_LIST_HOUSE][SLOT_INVENTORY][i] = g_HouseInfo[houseid][hInventory][i];
		g_InventorySlotObject[playerid][INV_LIST_HOUSE][SLOT_INVENTORY_VALUE][i] = g_HouseInfo[houseid][hInventory_Value][i];
	}
	Inventory_ShowCells(playerid, count);
}

// A locked house shows how long it is paid for, but not what is in the storage
stock HouseInventory_Show(playerid, houseid, bool:locked)
{
	Inventory_OpenPage(playerid, INV_LIST_HOUSE, INV_TD_HOUSE);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "House %i", houseid);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "%s", locked ? "HOUSE MENU - LOCKED" : "HOUSE MENU");
	Shop_NameTabs(playerid);

	new PlayerText:picture = g_GuiInventory[playerid][INV_TD_BIG_SLOT];
	PlayerTextDrawSetPreviewModel(playerid, picture, 1272);
	PlayerTextDrawSetPreviewRot(playerid, picture, 0.0, 0.0, 0.0, 1.2);
	PlayerTextDrawShow(playerid, picture);

	if(locked) Inventory_ShowCells(playerid, 0);
	else House_ShowCells(playerid, houseid);
	for(new id = INV_TD_GPS; id <= INV_TD_CLOCK; id++) freeslot(playerid, id);

	House_ShowRentBar(playerid, houseid);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED], "RENT");
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_NEED]);
	for(new i = 1; i < 4; i++) PlayerTextDrawHide(playerid, g_GuiInventory[playerid][INV_TD_NEED + i]);
}
