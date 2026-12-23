#if defined _inventory_inventory_save_included
	#endinput
#endif
#define _inventory_inventory_save_included

// Writing the storages (player, vehicle, house, faction) to the database.

// Writes 48 cells to the columns <letter>0 .. <letter>47 of the row where idColumn = id
static stock Storage_SaveCells(const table[], const idColumn[], id, const letter[], const cells[])
{
	new query[832], pair[20];
	format(query, sizeof(query), "UPDATE %s SET ", table);
	for(new i; i < INV_CELLS; i++)
	{
		format(pair, sizeof(pair), "%s%s%i=%i", i > 0 ? "," : "", letter, i, cells[i]);
		strcat(query, pair);
	}
	format(pair, sizeof(pair), "=%i", id);
	strcat(query, " WHERE ");
	strcat(query, idColumn);
	strcat(query, pair);
	mysql_tquery(g_SQL, query, "", "");
}

// The items are in the columns of itemLetter, their amounts in V0 .. V47
static stock Storage_Save(const table[], const idColumn[], id, const itemLetter[], const items[], const values[])
{
	Storage_SaveCells(table, idColumn, id, itemLetter, items);
	Storage_SaveCells(table, idColumn, id, "V", values);
}

stock mysql_player_INVENTORY_ALL(playerid)
{
	Storage_Save("members", "member_id", g_PlayerInfo[playerid][pID], "P", g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY], g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY_VALUE]);
	return 1;
}

// Saves a player's vehicle and takes it off the map.
stock mysql_vehicle_INVENTORY_ALL(vehicleid)
{
	if(g_VehicleInfo[vehicleid][BASE_TYPE] != 3) return 1;

	new query3[640];
	format(query3,sizeof(query3),"UPDATE vehicles_player SET Car_Component0=%i,Car_Component1=%i,Car_Component2=%i,Car_Component3=%i,Car_Component4=%i,Car_Component5=%i,Car_Component6=%i,Car_Component7=%i,Car_Component8=%i,Car_Component9=%i,Car_Component10=%i,Car_Component11=%i,Car_Component12=%i,Car_Component13=%i,Fuel=%f,vehicleHealth=%f,Locked=%i,Owned=%i,Probeg=%f,KeyBroken=%i WHERE ID=%i",
	g_VehicleInfo[vehicleid][Car_Component][0],
	g_VehicleInfo[vehicleid][Car_Component][1],
	g_VehicleInfo[vehicleid][Car_Component][2],
	g_VehicleInfo[vehicleid][Car_Component][3],
	g_VehicleInfo[vehicleid][Car_Component][4],
	g_VehicleInfo[vehicleid][Car_Component][5],
	g_VehicleInfo[vehicleid][Car_Component][6],
	g_VehicleInfo[vehicleid][Car_Component][7],
	g_VehicleInfo[vehicleid][Car_Component][8],
	g_VehicleInfo[vehicleid][Car_Component][9],
	g_VehicleInfo[vehicleid][Car_Component][10],
	g_VehicleInfo[vehicleid][Car_Component][11],
	g_VehicleInfo[vehicleid][Car_Component][12],
	g_VehicleInfo[vehicleid][Car_Component][13],
	g_VehicleInfo[vehicleid][Fuel],
	g_VehicleInfo[vehicleid][vehicleHealth],
	g_VehicleInfo[vehicleid][Locked],		
	g_VehicleInfo[vehicleid][Owned],
	g_VehicleInfo[vehicleid][Mileage],
	g_VehicleInfo[vehicleid][Key],
	g_VehicleInfo[vehicleid][vID]);
	mysql_tquery(g_SQL, query3, "", "");

	// The trunk and then HideVeh, all at once: the queries run in the order they are sent, so whatever
	// is loaded next already sees the saved row, and the vehicle id is not kept until a later callback.
	Storage_Save("vehicles_player", "ID", g_VehicleInfo[vehicleid][vID], "C", g_VehicleInfo[vehicleid][Inventory_Car], g_VehicleInfo[vehicleid][Inventory_Car_Value]);
	HideVeh(vehicleid);
	return 1;
}

stock mysql_house_INVENTORY_ALL(houseid)
{
	Storage_Save("house", "ID", g_HouseInfo[houseid][hID], "H", g_HouseInfo[houseid][hInventory], g_HouseInfo[houseid][hInventory_Value]);
	return 1;
}

stock mysql_faction_INVENTORY_ALL(factionid)
{
	Storage_Save("frac_info", "fId", g_FactionInfo[factionid][fId], "F", g_FactionInfo[factionid][Inventory_Faction], g_FactionInfo[factionid][Inventory_Faction_Value]);
	return 1;
}
