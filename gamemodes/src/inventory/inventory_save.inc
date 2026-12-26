#if defined _inventory_inventory_save_included
	#endinput
#endif
#define _inventory_inventory_save_included

// Writing the storages (player, vehicle, house, faction) to the database.

// Writes 48 cells to the columns <letter>0 .. <letter>47 of the row where id_column = id
static stock StorageSaveCells(const table[], const id_column[], id, const letter[], const cells[])
{
	static query[1280]; // 48 cells by 26 characters at most

	new pair[27]; // , `V47` = '-2147483648'

	format(query, sizeof query, "UPDATE `%s` SET ", table);

	for(new i = 0; i < INV_CELLS; i++)
	{
		format(pair, sizeof pair, "%s`%s%i` = '%i'", i > 0 ? ", " : "", letter, i, cells[i]);
		strcat(query, pair);
	}


	format(query, sizeof query, "%s WHERE `%s` = '%i'", query, id_column, id);
	mysql_tquery(g_sql, query, "", "");
}


// The items are in the columns of item_letter, their amounts in V0 .. V47
static stock StorageSave(const table[], const id_column[], id, const item_letter[], const items[], const values[])
{
	StorageSaveCells(table, id_column, id, item_letter, items);
	StorageSaveCells(table, id_column, id, "V", values);
}


stock InventorySavePlayer(playerid)
{
	StorageSave(
		TBL_MEMBERS,
		"member_id",
		g_player_info[playerid][pi_id],
		"P",
		g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item],
		g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount]
	);

	return 1;
}


// Saves a player's vehicle and takes it off the map.
stock InventorySaveVehicle(vehicleid)
{
	if(g_vehicle_info[vehicleid][vi_base_type] != 3)
		return 1;


	new query3[787];

	format(query3, sizeof query3, "UPDATE `"TBL_VEHICLES_PLAYER"` \
		SET `Car_Component0` = '%i', `Car_Component1` = '%i', `Car_Component2` = '%i', `Car_Component3` = '%i', \
		`Car_Component4` = '%i', `Car_Component5` = '%i', `Car_Component6` = '%i', `Car_Component7` = '%i', \
		`Car_Component8` = '%i', `Car_Component9` = '%i', `Car_Component10` = '%i', `Car_Component11` = '%i', \
		`Car_Component12` = '%i', `Car_Component13` = '%i', `Fuel` = '%f', `vehicleHealth` = '%f', \
		`Locked` = '%i', `Owned` = '%i', `Probeg` = '%f', `KeyBroken` = '%i' \
		WHERE `ID` = '%i'",
		g_vehicle_info[vehicleid][vi_components][0],
		g_vehicle_info[vehicleid][vi_components][1],
		g_vehicle_info[vehicleid][vi_components][2],
		g_vehicle_info[vehicleid][vi_components][3],
		g_vehicle_info[vehicleid][vi_components][4],
		g_vehicle_info[vehicleid][vi_components][5],
		g_vehicle_info[vehicleid][vi_components][6],
		g_vehicle_info[vehicleid][vi_components][7],
		g_vehicle_info[vehicleid][vi_components][8],
		g_vehicle_info[vehicleid][vi_components][9],
		g_vehicle_info[vehicleid][vi_components][10],
		g_vehicle_info[vehicleid][vi_components][11],
		g_vehicle_info[vehicleid][vi_components][12],
		g_vehicle_info[vehicleid][vi_components][13],
		g_vehicle_info[vehicleid][vi_fuel],
		g_vehicle_info[vehicleid][vi_vehicle_health],
		g_vehicle_info[vehicleid][vi_locked],
		g_vehicle_info[vehicleid][vi_owned],
		g_vehicle_info[vehicleid][vi_mileage],
		g_vehicle_info[vehicleid][vi_key],
		g_vehicle_info[vehicleid][vi_id]);
	mysql_tquery(g_sql, query3, "", "");

	// The trunk and then HideVeh, all at once: the queries run in the order they are sent, so whatever
	// is loaded next already sees the saved row, and the vehicle id is not kept until a later callback.
	StorageSave(TBL_VEHICLES_PLAYER, "ID", g_vehicle_info[vehicleid][vi_id], "C", g_vehicle_info[vehicleid][vi_items], g_vehicle_info[vehicleid][vi_amounts]);
	HideVeh(vehicleid);


	return 1;
}


static stock InventorySaveParts(vehicleid)
{
	new
		query[600], // 14 parts by 35 characters at most
		pair[36]; // , `Car_Component13` = '-2147483648'

	query = "UPDATE `"TBL_VEHICLES_PLAYER"` SET ";

	for(new i = 0; i < VEHICLE_COMPONENTS; i++)
	{
		format(pair, sizeof pair, "%s`Car_Component%i` = '%i'", i > 0 ? ", " : "", i, g_vehicle_info[vehicleid][vi_components][i]);
		strcat(query, pair);
	}

	format(query, sizeof query, "%s WHERE `ID` = '%i'", query, g_vehicle_info[vehicleid][vi_id]);
	mysql_tquery(g_sql, query, "", "");
}


// The boot and the parts: they are moved from one to the other. The vehicle stays on the map
stock InventorySaveBoot(vehicleid)
{
	if(g_vehicle_info[vehicleid][vi_base_type] != 3)
		return;


	InventorySaveParts(vehicleid);
	StorageSave(TBL_VEHICLES_PLAYER, "ID", g_vehicle_info[vehicleid][vi_id], "C", g_vehicle_info[vehicleid][vi_items], g_vehicle_info[vehicleid][vi_amounts]);
}


stock InventorySaveHouse(houseid)
{
	StorageSave(TBL_HOUSE, "ID", g_house_info[houseid][hi_id], "H", g_house_info[houseid][hi_items], g_house_info[houseid][hi_amounts]);

	return 1;
}


stock InventorySaveFaction(factionid)
{
	StorageSave(TBL_FRAC_INFO, "fId", g_faction_info[factionid][fi_id], "F", g_faction_info[factionid][fi_items], g_faction_info[factionid][fi_amounts]);

	return 1;
}


// The cells, the hands and what is worn. A store is saved together with them: if the server crashes, an item is only in one place.
stock InventorySaveCarried(playerid)
{
	g_player_temp[playerid][pt_items_changed] = false;

	new query[220];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` SET `Pistol` = '%i', `PistolAmmo` = '%i', `Bronga` = '%.1f', `Char` = '%i', `Char_Valve` = '%i' WHERE `member_id` = '%i'",
		g_left_inventory[playerid][li_item][1],
		g_left_inventory[playerid][li_amount][1],
		g_player_info[playerid][pi_armour],
		g_player_info[playerid][pi_skin],
		g_player_info[playerid][pi_skin_wear],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, query, "", "");
	InventorySavePlayer(playerid);
}


// Called before the player leaves the store, while its number is still known, and every minute.
// The money is saved at once, so without this a crash of the server would give the sold things back.
stock InventoryStoreSave(playerid)
{
	if(!g_player_temp[playerid][pt_store_changed])
	{
		if(g_player_temp[playerid][pt_items_changed])
			InventorySaveCarried(playerid);

		return;
	}


	g_player_temp[playerid][pt_store_changed] = false;

	if(g_id_vehicle_inventory[playerid] != -1)
		InventorySaveBoot(g_id_vehicle_inventory[playerid]);


	if(g_id_house[playerid] != -1)
		InventorySaveHouse(g_id_house[playerid]);


	if(g_id_faction[playerid] != -1)
		InventorySaveFaction(g_id_faction[playerid]);


	InventorySaveCarried(playerid);
}
