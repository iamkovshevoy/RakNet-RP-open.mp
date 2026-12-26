#if defined _vehicle_vehicle_db_included
	#endinput
#endif
#define _vehicle_vehicle_db_included

// Loading, saving, buying and selling vehicles.

forward OnVehiclesLoaded();
forward OnFactionVehiclesLoaded();
forward OnPlayerVehicleLoaded(player_account_id, playerid, Float:posX, Float:posY, Float:posZ, Float:pos_r, interior, vworld, price, SessionToken:session);
forward OnBoughtVehicleSaved(player_account_id, playerid, modelid, color1, color2, Float:posX, Float:posY, Float:posZ, Float:pos_r, Float:hp, Float:fuel, unix_date, SessionToken:session);

// ------------------------------ public vehicles ------------------------------

static enum E_VEHICLE_KIND
{
	vk_faction, // the column Faction: whose it is or for which work
	vk_respawn, // seconds
	bool:vk_sign, // a taxi has the fare on the roof
	bool:vk_rent,
	bool:vk_full_tank // the fuel from the database is not used
}

static const VEHICLE_KINDS[][E_VEHICLE_KIND] =
{
	{5, 1800, false, false, false},
	{6, 1800, false, false, false},
	{7, 1800, false, false, false},
	{8, 1800, false, false, false},
	{9, 1800, false, false, false},
	{10, 1800, false, false, false},
	{30, 150, true, true, true}, // taxi LS
	{31, 15, false, false, true}, // driving school
	{32, 150, false, false, true}, // buses LS
	{33, 150, false, false, true}, // intercity buses LS
	{34, 1800, false, true, true},
	{38, 1800, false, true, false},
	{45, 1800, false, false, false},
	{150, 1800, false, true, false},
	{300, 150, true, true, true}, // taxi SF
	{301, 150, true, true, true}, // taxi LV
	{322, 150, false, false, true},
	{332, 150, false, false, true}, // buses SF
	{333, 150, false, false, true}, // intercity buses SF
	{334, 150, false, false, true} // buses LV
};

const FACTION_VEHICLE_RESPAWN = 900;
const FACTION_VEHICLE_RESPAWN_LONG = 1800; // of the ones that are in the table of public vehicles

static stock bool:VehicleIsOfFaction(faction)
{
	for(new i = 0; i < sizeof VEHICLE_ACCESS; i++)
	{
		if(VEHICLE_ACCESS[i][va_faction] == faction)
			return true;
	}

	return false;
}


static stock VehicleKindFind(faction)
{
	for(new i = 0; i < sizeof VEHICLE_KINDS; i++)
	{
		if(VEHICLE_KINDS[i][vk_faction] == faction)
			return i;
	}

	return -1;
}


static stock VehicleSetPosition(vehicleid, Float:x, Float:y, Float:z, Float:angle)
{
	g_vehicle_info[vehicleid][vi_current_pos][0] = x;
	g_vehicle_info[vehicleid][vi_current_pos][1] = y;
	g_vehicle_info[vehicleid][vi_current_pos][2] = z;
	g_vehicle_info[vehicleid][vi_current_pos][3] = angle;
}


// What all the tables of vehicles have in common
static stock VehicleLoadRow(vehicleid, row)
{
	g_vehicle_info[vehicleid][vi_model] = CacheGetInt(row, "Model");
	g_vehicle_info[vehicleid][vi_color][0] = max(CacheGetInt(row, "vColor1"), 0); // -1 is a random colour
	g_vehicle_info[vehicleid][vi_color][1] = max(CacheGetInt(row, "vColor2"), 0);
	g_vehicle_info[vehicleid][vi_id] = CacheGetInt(row, "ID");
	g_vehicle_info[vehicleid][vi_owned] = CacheGetInt(row, "Owned");
	g_vehicle_info[vehicleid][vi_key] = CacheGetInt(row, "KeyBroken");
	g_vehicle_info[vehicleid][vi_locked] = CacheGetInt(row, "Locked");
	g_vehicle_info[vehicleid][vi_faction] = CacheGetInt(row, "Faction");
	g_vehicle_info[vehicleid][vi_fuel] = CacheGetFloat(row, "Fuel");
	g_vehicle_info[vehicleid][vi_date] = CacheGetInt(row, "vDate");
	g_vehicle_info[vehicleid][vi_mileage] = CacheGetFloat(row, "Probeg");
	g_vehicle_info[vehicleid][vi_base_type] = CacheGetInt(row, "BASE_TYPE");

	new column[16];

	for(new i = 0; i < VEHICLE_COMPONENTS; i++)
	{
		format(column, sizeof column, "Car_Component%i", i);
		g_vehicle_info[vehicleid][vi_components][i] = CacheGetInt(row, column);
	}


	g_driver_vehicle[vehicleid] = g_driver_vehicle_old[vehicleid] = -1;
	g_admin_vehicle[vehicleid] = false;
}


// A vehicle that always stands at its place on the map. Returns its id or INVALID_VEHICLE_ID.
static stock VehicleAddStatic(row, respawn)
{
	new const Float:x = CacheGetFloat(row, "CurrentPos1");
	new const Float:y = CacheGetFloat(row, "CurrentPos2");
	new const Float:z = CacheGetFloat(row, "CurrentPos3");
	new const Float:angle = CacheGetFloat(row, "CurrentPos4");
	new const vehicleid = AddStaticVehicleEx(CacheGetInt(row, "Model"), x, y, z, angle, CacheGetInt(row, "vColor1"), CacheGetInt(row, "vColor2"), respawn);

	if(!(0 < vehicleid < MAX_VEHICLES))
	{
		printf("[VEHICLES] The vehicle %i is not created: a wrong model or too many vehicles", CacheGetInt(row, "ID"));

		return INVALID_VEHICLE_ID;
	}


	VehicleLoadRow(vehicleid, row);
	VehicleSetPosition(vehicleid, x, y, z, angle);
	g_vehicle_info[vehicleid][vi_interior] = CacheGetInt(row, "vInt");
	g_vehicle_info[vehicleid][vi_world] = CacheGetInt(row, "vVirt");
	SetVehicleHealthEx(vehicleid, 1000.0);
	SetVehicleNumberPlate(vehicleid, "RakNet");


	return vehicleid;
}


static stock VehicleFillTank(vehicleid)
{
	g_vehicle_info[vehicleid][vi_fuel] = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];
}


static stock TaxiAddSign(vehicleid)
{
	new
		fare[20],
		sign = CreateDynamicObject(19477, 0.0, 0.0, -10.0, -50.0, 0.0, 0.0);

	format(fare, sizeof fare, "%i$", g_taxi_fare);
	g_vehicle_info[vehicleid][vi_objects][0] = sign;
	AttachDynamicObjectToVehicle(sign, vehicleid, -0.389999, 1.540000, 0.119999, 3.099999, 306.100006, 81.300056);
	SetDynamicObjectMaterialText(sign, 0, fare);
}


static stock VehicleReportKind(row)
{
	printf("[VEHICLES] The vehicle %i is skipped: unknown Faction %i", CacheGetInt(row, "ID"), CacheGetInt(row, "Faction"));
}


// The table vehicles: rent, taxi, buses, driving school
public OnVehiclesLoaded()
{
	if(!g_vehicles_load)
		return 1;


	new rows = cache_num_rows();

	for(new row = 0; row < rows; row++)
	{
		new
			faction = CacheGetInt(row, "Faction"),
			kind = VehicleKindFind(faction);

		if(kind == -1)
		{
			if(VehicleIsOfFaction(faction))
				VehicleAddStatic(row, FACTION_VEHICLE_RESPAWN_LONG);
			else
				VehicleReportKind(row);

			continue;
		}


		new vehicleid = VehicleAddStatic(row, VEHICLE_KINDS[kind][vk_respawn]);

		if(vehicleid == INVALID_VEHICLE_ID)
			continue;


		if(VEHICLE_KINDS[kind][vk_sign])
			TaxiAddSign(vehicleid);


		if(VEHICLE_KINDS[kind][vk_rent])
			g_rent_car_tf[vehicleid] = true;


		if(VEHICLE_KINDS[kind][vk_full_tank])
			VehicleFillTank(vehicleid);
	}


	return 1;
}


// The table vehicles_frac
public OnFactionVehiclesLoaded()
{
	if(!g_faction_vehicles_load)
		return 1;


	new rows = cache_num_rows();

	for(new row = 0; row < rows; row++)
	{
		if(!VehicleIsOfFaction(CacheGetInt(row, "Faction")))
		{
			VehicleReportKind(row);
			continue;
		}


		new vehicleid = VehicleAddStatic(row, FACTION_VEHICLE_RESPAWN);

		if(vehicleid != INVALID_VEHICLE_ID)
			VehicleFillTank(vehicleid);
	}


	return 1;
}


// ------------------------------ vehicles of players ------------------------------

static stock VehicleLoadBoot(vehicleid)
{
	new column[4];

	for(new i = 0; i < INV_CELLS; i++)
	{
		format(column, sizeof column, "C%i", i);
		g_vehicle_info[vehicleid][vi_items][i] = CacheGetInt(0, column);
		format(column, sizeof column, "V%i", i);
		g_vehicle_info[vehicleid][vi_amounts][i] = CacheGetInt(0, column);
	}
}


// Puts what is loaded into g_vehicle_info on the vehicle itself
static stock VehicleApply(vehicleid, const plate[])
{
	for(new i = 0; i < VEHICLE_COMPONENTS; i++)
		AddVehicleComponent(vehicleid, ITEM_INFO[g_vehicle_info[vehicleid][vi_components][i]][ii_objectid]);


	LinkVehicleToInterior(vehicleid, g_vehicle_info[vehicleid][vi_interior]);
	SetVehicleVirtualWorld(vehicleid, g_vehicle_info[vehicleid][vi_world]);
	SetVehicleHealthEx(vehicleid, (g_vehicle_info[vehicleid][vi_vehicle_health] < 250.0) ? 250.0 : g_vehicle_info[vehicleid][vi_vehicle_health]);
	VehicleApplyParams(vehicleid);
	SetVehicleNumberPlate(vehicleid, plate);

	if(g_vehicle_info[vehicleid][vi_paint_job] != -1)
		ChangeVehiclePaintjob(vehicleid, g_vehicle_info[vehicleid][vi_paint_job]);
}


public OnPlayerVehicleLoaded(player_account_id, playerid, Float:posX, Float:posY, Float:posZ, Float:pos_r, interior, vworld, price, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	for(new i = 0; i < MAX_VEHICLES; i++)
	{
		if(g_vehicle_info[i][vi_owned] == g_player_info[playerid][pi_id])
			return 1;
	}


	new rows = cache_num_rows();

	if(rows == 0)
		return 1;


	if(g_player_info[playerid][pi_vehicleid] != 0)
		return 1;


	if(g_player_info[playerid][pi_cash] < price) // spent during the query
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег");


	new modelid = CacheGetInt(0, "Model");
	new vehicleid = CreateVehicle(
		modelid,
		posX,
		posY,
		(modelid == 553) ? posZ + 1.0 : posZ,
		pos_r,
		CacheGetInt(0, "vColor1"),
		CacheGetInt(0, "vColor2"),
		43200
	);

	if(vehicleid == INVALID_VEHICLE_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сейчас мы не можем выдать транспорт. Попробуйте позже");


	g_player_info[playerid][pi_vehicleid] = vehicleid;
	VehicleLoadRow(vehicleid, 0);
	VehicleLoadBoot(vehicleid);
	VehicleSetPosition(vehicleid, posX, posY, posZ, pos_r);
	g_vehicle_info[vehicleid][vi_interior] = interior;
	g_vehicle_info[vehicleid][vi_world] = vworld;
	g_vehicle_info[vehicleid][vi_paint_job] = CacheGetInt(0, "vPaintJob");
	g_vehicle_info[vehicleid][vi_vehicle_health] = CacheGetFloat(0, "vehicleHealth");
	g_vehicle_info[vehicleid][vi_engine] = 0;
	g_rent_car_tf[vehicleid] = g_car_wrecked[vehicleid] = false;
	VehicleApply(vehicleid, g_player_info[playerid][pi_name]);

	if(price > 0)
		MoneyGiveCash(playerid, -price);


	return 1;
}


static stock VehicleDeleteUnpaid(row_id)
{
	new query[72];

	format(query, sizeof query, "DELETE FROM `"TBL_VEHICLES_PLAYER"` WHERE `ID` = '%i'", row_id);
	mysql_tquery(g_sql, query, "", "");
}


// Saves and hides the vehicle that the player has now, the place is free for another one.
stock VehiclePutAway(playerid)
{
	if(g_player_info[playerid][pi_vehicleid] == 0)
		return;


	InventorySaveVehicle(g_player_info[playerid][pi_vehicleid]);
	g_player_info[playerid][pi_vehicleid] = 0;
}


// Brings the player's vehicle chosen in the list (LoadID) instead of the present one.
// The price is taken in OnPlayerVehicleLoaded, when the vehicle stands there.
stock VehicleDeliver(playerid, Float:x, Float:y, Float:z, Float:angle, interior, world, price = 0)
{
	VehiclePutAway(playerid);

	new query[112];

	format(
		query,
		sizeof query,
		"SELECT * FROM `"TBL_VEHICLES_PLAYER"` WHERE `ID` = '%i' AND `Owned` = '%i' LIMIT 1",
		g_player_temp[playerid][pt_deliver_id],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(
		g_sql,
		query,
		"OnPlayerVehicleLoaded",
		"iiffffiiii",
		g_player_info[playerid][pi_id],
		playerid,
		x,
		y,
		z,
		angle,
		interior,
		world,
		price,
		_:SessionGet(playerid)
	);
}


// A new vehicle right from the dealer: locked, with an empty boot
static stock VehicleInitBought(vehicleid, playerid, row_id, modelid, color1, color2, Float:hp, Float:fuel, date)
{
	VehicleClearData(vehicleid);
	g_vehicle_info[vehicleid][vi_id] = row_id;
	g_vehicle_info[vehicleid][vi_model] = modelid;
	g_vehicle_info[vehicleid][vi_owned] = g_player_info[playerid][pi_id];
	g_vehicle_info[vehicleid][vi_base_type] = 3;
	g_vehicle_info[vehicleid][vi_fuel] = fuel;
	g_vehicle_info[vehicleid][vi_color][0] = color1;
	g_vehicle_info[vehicleid][vi_color][1] = color2;
	g_vehicle_info[vehicleid][vi_date] = date;
	g_vehicle_info[vehicleid][vi_locked] = 1;

	VehicleApplyParams(vehicleid);
	SetVehicleNumberPlate(vehicleid, g_player_info[playerid][pi_name]);
	g_vehicle_info[vehicleid][vi_vehicle_health] = hp;
	SetVehicleHealthEx(vehicleid, hp);
}


// The row of the vehicle is in the database: brings it and takes the money. The row is deleted if the player can not buy it any more.
public OnBoughtVehicleSaved(player_account_id, playerid, modelid, color1, color2, Float:posX, Float:posY, Float:posZ, Float:pos_r, Float:hp, Float:fuel, unix_date, SessionToken:session)
{
	new row_id = cache_insert_id();

	if(!SessionIsValid(playerid, session) || player_account_id != g_player_info[playerid][pi_id])
	{
		VehicleDeleteUnpaid(row_id); // the player left

		return 1;
	}


	if(g_player_info[playerid][pi_cash] < CAR_DATA[modelid][vm_price])
	{
		VehicleDeleteUnpaid(row_id); // the money was spent during the query

		return SendClientMessage(playerid, COLOR_WARNING, "Продавец: У вас недостаточно денег для покупки");
	}


	new vehicleid = CreateVehicle(modelid, posX, posY, (modelid == 553) ? posZ + 1.0 : posZ, pos_r, color1, color2, 0);

	if(vehicleid == INVALID_VEHICLE_ID)
	{
		VehicleDeleteUnpaid(row_id);

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Сейчас мы не можем выдать транспорт, деньги не списаны. Попробуйте позже");
	}


	g_player_info[playerid][pi_vehicleid] = vehicleid;
	VehicleInitBought(vehicleid, playerid, row_id, modelid, color1, color2, hp, fuel, unix_date);
	VehicleSetPosition(vehicleid, posX, posY, posZ, pos_r);
	MoneyGiveCash(playerid, -CAR_DATA[modelid][vm_price]);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Мы выгнали транспорт к входу в автосалон");
	SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Спасибо за покупку, удачи на дорогах");


	return 1;
}


// The vehicle changes its owner. Without a house only its state is saved.
stock VehicleGiveToPlayer(playerid, vehicleid)
{
	g_vehicle_info[vehicleid][vi_owned] = g_player_info[playerid][pi_id];

	if(g_player_info[playerid][pi_house] == -1)
	{
		InventorySaveVehicle(vehicleid);
		g_player_info[playerid][pi_vehicleid] = 0; // after a trade it was still the vehicle that was given away

		return;
	}


	new query[94];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_VEHICLES_PLAYER"` SET `Owned` = '%i' WHERE `ID` = '%i'",
		g_vehicle_info[vehicleid][vi_owned],
		g_vehicle_info[vehicleid][vi_id]
	);
	mysql_tquery(g_sql, query, "", "");
	g_player_info[playerid][pi_vehicleid] = vehicleid;
	SetVehicleNumberPlate(vehicleid, g_player_info[playerid][pi_name]);
}


// The vehicle is sold to the state for a half of the price
stock VehicleSellToState(vehicleid, playerid)
{
	if(!GetVehicleModel(vehicleid))
		return 1;


	if(!DestroyVehicle(vehicleid))
		return 1;


	new sql[89];

	format(
		sql,
		sizeof sql,
		"DELETE FROM `"TBL_VEHICLES_PLAYER"` WHERE `ID` = '%i' AND `Owned` = '%i'",
		g_vehicle_info[vehicleid][vi_id],
		g_vehicle_info[vehicleid][vi_owned]
	);
	mysql_tquery(g_sql, sql, "", "");

	MoneyGiveCash(playerid, CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_price] / 2);
	VehicleClearData(vehicleid);
	g_vehicle_info[vehicleid][vi_model] = g_player_info[playerid][pi_vehicleid] = 0;


	return 1;
}
