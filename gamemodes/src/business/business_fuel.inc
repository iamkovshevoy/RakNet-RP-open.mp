#if defined _business_business_fuel_included
	#endinput
#endif
#define _business_business_fuel_included

// Fuel stations: loading, saving, pumps on the map, the daily tax.

forward OnGasStationsLoaded();
forward OnGasStationOwnerChecked(i);

// Class 4 has four pumps, the others have six.
static stock GasStationPumpCount(station) return g_gas_station_info[station][gs_class] == 4 ? 4 : 6;

// The object of a pump with its number. The bigger the pump, the more fuel the station holds.
static stock GasStationCreatePump(station, pump)
{
	new model = g_gas_station_info[station][gs_pump][pump];
	new
		Float:x = g_gas_station_info[station][gs_pump_x][pump],
		Float:y = g_gas_station_info[station][gs_pump_y][pump];
	new
		Float:z = g_gas_station_info[station][gs_pump_z][pump],
		Float:angle = g_gas_station_info[station][gs_pump_rot][pump];

	switch(model)
	{
		case 1244:
		{
			z -= 0.7;
			g_gas_station_info[station][gs_max_fuel] += 1500;
		}

		case 3465:
		{
			z -= 0.2;
			g_gas_station_info[station][gs_max_fuel] += 2500;
		}

		default:
		{
			angle -= 90.0;
			g_gas_station_info[station][gs_max_fuel] += 4000;
		}
	}


	new text[4];

	format(text, sizeof text, "№%i", pump + 1);
	g_gas_station_info[station][gs_object][pump] = CreateDynamicObject(model, x, y, z, 0.0, 0.0, angle);
	g_gas_station_info[station][gs_label][pump] = CreateDynamic3DTextLabel(
		text,
		COLOR_WHITE,
		x,
		y,
		z,
		5.0,
		INVALID_PLAYER_ID,
		INVALID_VEHICLE_ID,
		0,
		0,
		0,
		-1,
		5.0
	);
}


static stock GasStationFormatLabel(station, text[], size)
{
	format(
		text,
		size,
		"Автозаправка\n%s\n\nЦена 1л: %i$\nВвоз: %i$",
		g_gas_station_info[station][gs_message],
		g_gas_station_info[station][gs_fuel_price],
		g_gas_station_info[station][gs_purchase_price]
	);
}


// After a new name or price
stock GasStationUpdateLabel(station)
{
	new text[LEN_STATION_LABEL];

	GasStationFormatLabel(station, text, sizeof text);
	UpdateDynamic3DTextLabelText(g_gas_station_info[station][gs_label][6], COLOR_WHITE, text);
}


// The pumps and the label. A station without an owner has no pumps, only the label with the price.
static stock GasStationCreate(station)
{
	new
		text[LEN_STATION_LABEL],
		Float:distance = 5.0;

	g_gas_station_info[station][gs_max_fuel] = 0;

	if(g_gas_station_info[station][gs_owned] > -1)
	{
		for(new pump, count = GasStationPumpCount(station); pump < count; pump++)
			GasStationCreatePump(station, pump);


		if(g_gas_station_info[station][gs_class] == 4)
			distance = 10.0;


		GasStationFormatLabel(station, text, sizeof text);
	}
	else
	{
		for(new pump = 0; pump < MAX_PUMPS; pump++)
			g_gas_station_info[station][gs_pump][pump] = 1244;


		format(
			text,
			sizeof text,
			"Автозаправка\n%s\nЦена: %i$\nНажмите Y для покупки",
			g_gas_station_info[station][gs_message],
			g_gas_station_info[station][gs_price]
		);
	}


	g_gas_station_info[station][gs_label][6] = CreateDynamic3DTextLabel(text, COLOR_WHITE, g_gas_station_info[station][gs_fill_x], g_gas_station_info[station][gs_fill_y], g_gas_station_info[station][gs_fill_z],
		distance, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 5.0);
}


static stock GasStationLoadPumps(station, row)
{
	new column[12];

	for(new pump = 0; pump < MAX_PUMPS; pump++)
	{
		format(column, sizeof column, "Colonca%i", pump + 1);
		g_gas_station_info[station][gs_pump][pump] = CacheGetInt(row, column);
		format(column, sizeof column, "Colonca_X_%i", pump + 1);
		g_gas_station_info[station][gs_pump_x][pump] = CacheGetFloat(row, column);
		format(column, sizeof column, "Colonca_Y_%i", pump + 1);
		g_gas_station_info[station][gs_pump_y][pump] = CacheGetFloat(row, column);
		format(column, sizeof column, "Colonca_Z_%i", pump + 1);
		g_gas_station_info[station][gs_pump_z][pump] = CacheGetFloat(row, column);
		format(column, sizeof column, "Colonca_R_%i", pump + 1);
		g_gas_station_info[station][gs_pump_rot][pump] = CacheGetFloat(row, column);
	}
}


public OnGasStationsLoaded()
{
	new
		rows = cache_num_rows(),
		station = 1;

	for(new i = 0; i < rows && station < MAX_GAS_STATIONS; i++, station++)
	{
		g_gas_station_info[station][gs_id] = CacheGetInt(i, "id");
		g_gas_station_info[station][gs_owned] = CacheGetInt(i, "Owned");
		cache_get_value_name(i, "Message", g_gas_station_info[station][gs_message], 24);
		g_gas_station_info[station][gs_lock] = CacheGetInt(i, "Lock");
		g_gas_station_info[station][gs_fill_x] = CacheGetFloat(i, "Fill_X");
		g_gas_station_info[station][gs_fill_y] = CacheGetFloat(i, "Fill_Y");
		g_gas_station_info[station][gs_fill_z] = CacheGetFloat(i, "Fill_Z");
		g_gas_station_info[station][gs_cash] = CacheGetInt(i, "Cash");
		g_gas_station_info[station][gs_price] = CacheGetInt(i, "Cena"); // цена бизнеса
		g_gas_station_info[station][gs_fuel_price] = CacheGetInt(i, "Cena_Fuell_1");
		g_gas_station_info[station][gs_purchase_price] = CacheGetInt(i, "Cenapokupki");
		g_gas_station_info[station][gs_class] = CacheGetInt(i, "Klass");
		g_gas_station_info[station][gs_fuel_amount] = CacheGetInt(i, "b2ObKolicestvo");
		g_gas_station_info[station][gs_city] = CacheGetInt(i, "Gorod");
		GasStationLoadPumps(station, i);

		new city = g_gas_station_info[station][gs_city];

		g_city_business_count[city]++;
		g_gas_station_info[station][gs_takings] = g_city_house_class_tax[city][g_gas_station_info[station][gs_class] == 4 ? 7 : 8];

		new
			Float:x = g_gas_station_info[station][gs_fill_x],
			Float:y = g_gas_station_info[station][gs_fill_y],
			Float:z = g_gas_station_info[station][gs_fill_z];
		new area = CreateDynamicSphere(x, y, z, 5.0, 0, 0, -1);

		g_area_type[area] = AREA_TYPE_GAS_STATION;
		g_area_id[area] = station;

		GasStationCreate(station);
		g_gas_station_info[station][gs_icon] = CreateDynamicMapIcon(x, y, z, 47, 0, 0, 0, -1, 150.0);
	}


	print("===============================");
	print("Результат загрузки АЗС:");
	printf("Найдено строк в БД:		[%i]", rows);
	printf("Начальный ID массива:		[%i]", g_gas_station_info[0][gs_id]);

	if(station == MAX_GAS_STATIONS)
		printf("Загружено строк: [%i/%i]	[ГОТОВО]", station, MAX_GAS_STATIONS);
	else
		printf("Загружено строк: [%i/%i]	[ОШИБКА]", station, MAX_GAS_STATIONS);


	return 1;
}


stock SaveGasStations(b)
{
	new update_query[434];

	format(update_query, sizeof update_query, "UPDATE `"TBL_BIZZES_ZAPRAVKI"` \
		SET `Owned` = '%i', `Cash` = '%i', `Colonca1` = '%i', `Colonca2` = '%i', `Colonca3` = '%i', \
		`Colonca4` = '%i', `Colonca5` = '%i', `Colonca6` = '%i', `Cenapokupki` = '%i', `Cena_Fuell_1` = '%i', \
		`b2ObKolicestvo` = '%i' \
		WHERE `id` = '%i'",
		g_gas_station_info[b][gs_owned],
		g_gas_station_info[b][gs_cash],
		g_gas_station_info[b][gs_pump][0],
		g_gas_station_info[b][gs_pump][1],
		g_gas_station_info[b][gs_pump][2],
		g_gas_station_info[b][gs_pump][3],
		g_gas_station_info[b][gs_pump][4],
		g_gas_station_info[b][gs_pump][5],
		g_gas_station_info[b][gs_purchase_price],
		g_gas_station_info[b][gs_fuel_price],
		g_gas_station_info[b][gs_fuel_amount],
		g_gas_station_info[b][gs_id]);
	mysql_tquery(g_sql, update_query, "", "");

	return 1;
}


// After a change of the owner or of a pump. The ids are cleared: the streamer gives them to other things later.
stock UpdateGasStation(station)
{
	for(new pump = 0; pump < MAX_PUMPS; pump++)
	{
		DestroyDynamicObject(g_gas_station_info[station][gs_object][pump]);
		g_gas_station_info[station][gs_object][pump] = 0;
	}


	for(new label = 0; label <= MAX_PUMPS; label++)
	{
		DestroyDynamic3DTextLabel(g_gas_station_info[station][gs_label][label]);
		g_gas_station_info[station][gs_label][label] = Text3D:0;
	}


	GasStationCreate(station);
}


stock GasStationSaveCash(station)
{
	new query[82];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES_ZAPRAVKI"` SET `Cash` = '%i' WHERE `id` = '%i'",
		g_gas_station_info[station][gs_cash],
		g_gas_station_info[station][gs_id]
	);
	mysql_tquery(g_sql, query, "", "");
}


// Goes back to the state, the caller saves the station
stock GasStationRelease(station)
{
	g_gas_station_info[station][gs_owned] = -1;

	for(new pump = 0; pump < MAX_PUMPS; pump++)
		g_gas_station_info[station][gs_pump][pump] = 1244;


	g_gas_station_info[station][gs_purchase_price] = g_gas_station_info[station][gs_cash] = 0;
}


// The daily tax. The station is taken away when there is not enough money on its account.
stock UnloadGasStationCash()
{
	for(new i = 1; i < MAX_GAS_STATIONS; i++)
	{
		new const owner = g_gas_station_info[i][gs_owned];

		if(owner == -1)
			continue;


		if(g_gas_station_info[i][gs_cash] >= g_gas_station_info[i][gs_takings])
		{
			OwnerFind(owner, "OnGasStationOwnerChecked", i);
			continue;
		}


		OwnerSavePayout(owner, 2, g_gas_station_info[i][gs_cash] + g_gas_station_info[i][gs_price] / 2);
		GasStationRelease(i);
		SaveGasStations(i);
	}

	return 1;
}

// Without rows the account of the owner does not exist any more
public OnGasStationOwnerChecked(i)
{
	if(cache_num_rows() == 0)
	{
		GasStationRelease(i);
		SaveGasStations(i);

		return 1;
	}


	g_gas_station_info[i][gs_cash] -= g_gas_station_info[i][gs_takings];
	g_faction_info[g_gas_station_info[i][gs_city] + 1][fi_treasury] += g_gas_station_info[i][gs_takings];
	GasStationSaveCash(i);


	return 1;
}
