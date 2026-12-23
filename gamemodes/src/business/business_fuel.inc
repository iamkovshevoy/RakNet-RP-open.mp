#if defined _business_business_fuel_included
	#endinput
#endif
#define _business_business_fuel_included

// Fuel stations: loading, saving, pumps on the map, the daily tax.

forward LoadGasStations();
forward GetOwnerGasStation(i);

// Class 4 has four pumps, the others have six.
static stock GasStation_PumpCount(station) return g_GasStationInfo[station][b2Class] == 4 ? 4 : 6;

// The object of a pump with its number. The bigger the pump, the more fuel the station holds.
static stock GasStation_CreatePump(station, pump)
{
	new model = g_GasStationInfo[station][b2Pump][pump];
	new Float:x = g_GasStationInfo[station][b2PumpX][pump], Float:y = g_GasStationInfo[station][b2PumpY][pump];
	new Float:z = g_GasStationInfo[station][b2PumpZ][pump], Float:angle = g_GasStationInfo[station][b2PumpRot][pump];
	switch(model)
	{
		case 1244:
		{
			z -= 0.7;
			g_GasStationInfo[station][b2MaxFuel] += 1500;
		}
		case 3465:
		{
			z -= 0.2;
			g_GasStationInfo[station][b2MaxFuel] += 2500;
		}
		default:
		{
			angle -= 90.0;
			g_GasStationInfo[station][b2MaxFuel] += 4000;
		}
	}

	new text[4];
	format(text, sizeof(text), "№%i", pump + 1);
	g_GasStationInfo[station][b2Object][pump] = CreateDynamicObject(model, x, y, z, 0.0, 0.0, angle);
	g_GasStationInfo[station][b2Label][pump] = CreateDynamic3DTextLabel(text, COLOR_WHITE, x, y, z, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 5.0);
}

static stock GasStation_FormatLabel(station, text[], size)
{
	format(text, size, "Автозаправка\n%s\n\nЦена 1л: %i$\nВвоз: %i$", g_GasStationInfo[station][b2Message], g_GasStationInfo[station][b2FuelPrice], g_GasStationInfo[station][b2PurchasePrice]);
}

// After a new name or price
stock GasStation_UpdateLabel(station)
{
	new text[82];
	GasStation_FormatLabel(station, text, sizeof(text));
	UpdateDynamic3DTextLabelText(g_GasStationInfo[station][b2Label][6], COLOR_WHITE, text);
}

// The pumps and the label. A station without an owner has no pumps, only the label with the price.
static stock GasStation_Create(station)
{
	new text[82], Float:distance = 5.0;
	g_GasStationInfo[station][b2MaxFuel] = 0;
	if(g_GasStationInfo[station][b2Owned] > -1)
	{
		for(new pump, count = GasStation_PumpCount(station); pump < count; pump++) GasStation_CreatePump(station, pump);
		if(g_GasStationInfo[station][b2Class] == 4) distance = 10.0;
		GasStation_FormatLabel(station, text, sizeof(text));
	}
	else
	{
		for(new pump; pump < 6; pump++) g_GasStationInfo[station][b2Pump][pump] = 1244;
		format(text, sizeof(text), "Автозаправка\n%s\nЦена: %i$\nНажмите Y для покупки", g_GasStationInfo[station][b2Message], g_GasStationInfo[station][b2Price]);
	}
	g_GasStationInfo[station][b2Label][6] = CreateDynamic3DTextLabel(text, COLOR_WHITE, g_GasStationInfo[station][b2Fill_X], g_GasStationInfo[station][b2Fill_Y], g_GasStationInfo[station][b2Fill_Z],
		distance, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 5.0);
}

static stock GasStation_LoadPumps(station, row)
{
	new column[12];
	for(new pump; pump < 6; pump++)
	{
		format(column, sizeof(column), "Colonca%i", pump + 1);
		g_GasStationInfo[station][b2Pump][pump] = Cache_GetInt(row, column);
		format(column, sizeof(column), "Colonca_X_%i", pump + 1);
		g_GasStationInfo[station][b2PumpX][pump] = Cache_GetFloat(row, column);
		format(column, sizeof(column), "Colonca_Y_%i", pump + 1);
		g_GasStationInfo[station][b2PumpY][pump] = Cache_GetFloat(row, column);
		format(column, sizeof(column), "Colonca_Z_%i", pump + 1);
		g_GasStationInfo[station][b2PumpZ][pump] = Cache_GetFloat(row, column);
		format(column, sizeof(column), "Colonca_R_%i", pump + 1);
		g_GasStationInfo[station][b2PumpRot][pump] = Cache_GetFloat(row, column);
	}
}

public LoadGasStations()
{
	new rows, station = 1;
	cache_get_row_count(rows);
	for(new i; i < rows && station < MAX_GAS_STATIONS; i++, station++)
	{
		g_GasStationInfo[station][b2id] = Cache_GetInt(i, "id");
		g_GasStationInfo[station][b2Owned] = Cache_GetInt(i, "Owned");
		cache_get_value_name(i, "Message", g_GasStationInfo[station][b2Message], 24);
		g_GasStationInfo[station][b2Lock] = Cache_GetInt(i, "Lock");
		g_GasStationInfo[station][b2Fill_X] = Cache_GetFloat(i, "Fill_X");
		g_GasStationInfo[station][b2Fill_Y] = Cache_GetFloat(i, "Fill_Y");
		g_GasStationInfo[station][b2Fill_Z] = Cache_GetFloat(i, "Fill_Z");
		g_GasStationInfo[station][b2Cash] = Cache_GetInt(i, "Cash");
		g_GasStationInfo[station][b2Price] = Cache_GetInt(i, "Cena"); // цена бизнеса
		g_GasStationInfo[station][b2FuelPrice] = Cache_GetInt(i, "Cena_Fuell_1");
		g_GasStationInfo[station][b2PurchasePrice] = Cache_GetInt(i, "Cenapokupki");
		g_GasStationInfo[station][b2Class] = Cache_GetInt(i, "Klass");
		g_GasStationInfo[station][b2FuelAmount] = Cache_GetInt(i, "b2ObKolicestvo");
		g_GasStationInfo[station][b2City] = Cache_GetInt(i, "Gorod");
		GasStation_LoadPumps(station, i);

		new city = g_GasStationInfo[station][b2City];
		g_CityBusinessCount[city]++;
		g_GasStationInfo[station][b2Takings] = g_CityHouseClassTax[city][g_GasStationInfo[station][b2Class] == 4 ? 7 : 8];

		new Float:x = g_GasStationInfo[station][b2Fill_X], Float:y = g_GasStationInfo[station][b2Fill_Y], Float:z = g_GasStationInfo[station][b2Fill_Z];
		new area = CreateDynamicSphere(x, y, z, 5.0, 0, 0, -1);
		g_AreaType[area] = D_GUN_AREA_TYPE_6;
		g_AreaId[area] = station;

		GasStation_Create(station);
		g_GasStationInfo[station][b2Icon] = CreateDynamicMapIcon(x, y, z, 47, 0, 0, 0, -1, 150.0);
	}
	print("===============================");
	print("Результат загрузки АЗС:");
	printf("Найдено строк в БД:		[%i]",rows);
	printf("ID началы массива:		[%i]",g_GasStationInfo[0][b2id]);
	if(station == MAX_GAS_STATIONS) printf("Загружены строк: [%i/%i]	[ГОТОВО]",station,MAX_GAS_STATIONS);
	else printf("Загружены строк: [%i/%i]	[ОШИБКА]",station,MAX_GAS_STATIONS);
	return 1;
}

stock SaveGasStations(b)
{
	new updateQuery[350];
	format(updateQuery,sizeof(updateQuery),"UPDATE bizzes_zapravki SET Owned=%i,Cash=%i,Colonca1=%i,Colonca2=%i,Colonca3=%i,Colonca4=%i,Colonca5=%i,Colonca6=%i,Cenapokupki=%i,Cena_Fuell_1=%i,b2ObKolicestvo=%i WHERE id=%i",
	g_GasStationInfo[b][b2Owned],
	g_GasStationInfo[b][b2Cash],
	g_GasStationInfo[b][b2Pump][0],
	g_GasStationInfo[b][b2Pump][1],
	g_GasStationInfo[b][b2Pump][2],
	g_GasStationInfo[b][b2Pump][3],
	g_GasStationInfo[b][b2Pump][4],
	g_GasStationInfo[b][b2Pump][5],
	g_GasStationInfo[b][b2PurchasePrice],
	g_GasStationInfo[b][b2FuelPrice],
	g_GasStationInfo[b][b2FuelAmount],
	g_GasStationInfo[b][b2id]);
	mysql_tquery(g_SQL, updateQuery, "", "");
	return 1;
}

// After a change of the owner or of a pump. The ids are cleared: the streamer gives them to other things later.
stock UpdateGasStation(station)
{
	for(new pump; pump < 6; pump++)
	{
		DestroyDynamicObject(g_GasStationInfo[station][b2Object][pump]);
		g_GasStationInfo[station][b2Object][pump] = 0;
	}
	for(new label; label < 7; label++)
	{
		DestroyDynamic3DTextLabel(g_GasStationInfo[station][b2Label][label]);
		g_GasStationInfo[station][b2Label][label] = Text3D:0;
	}
	GasStation_Create(station);
}

stock GasStation_SaveCash(station)
{
	new query[68];
	format(query, sizeof(query), "UPDATE bizzes_zapravki SET Cash=%i WHERE id=%i", g_GasStationInfo[station][b2Cash], g_GasStationInfo[station][b2id]);
	mysql_tquery(g_SQL, query, "", "");
}

// Goes back to the state, the caller saves the station
stock GasStation_Release(station)
{
	g_GasStationInfo[station][b2Owned] = -1;
	for(new pump; pump < 6; pump++) g_GasStationInfo[station][b2Pump][pump] = 1244;
	g_GasStationInfo[station][b2PurchasePrice] = g_GasStationInfo[station][b2Cash] = 0;
}

// The daily tax. The station is taken away when there is not enough money on its account.
stock UnloadGasStationCash()
{
	for(new i = 1; i < MAX_GAS_STATIONS; i++)
	{
		new const owner = g_GasStationInfo[i][b2Owned];
		if(owner == -1) continue;
		if(g_GasStationInfo[i][b2Cash] > g_GasStationInfo[i][b2Takings])
		{
			Owner_Find(owner, "GetOwnerGasStation", i);
			continue;
		}
		Owner_SavePayout(owner, 2, g_GasStationInfo[i][b2Cash] + g_GasStationInfo[i][b2Price] / 2);
		GasStation_Release(i);
		SaveGasStations(i);
	}
	return 1;
}

// Without rows the account of the owner does not exist any more
public GetOwnerGasStation(i)
{
	new rows;
	cache_get_row_count(rows);
	if(!rows)
	{
		GasStation_Release(i);
		SaveGasStations(i);
		return 1;
	}
	g_GasStationInfo[i][b2Cash] -= g_GasStationInfo[i][b2Takings];
	g_FactionInfo[g_GasStationInfo[i][b2City] + 1][fTreasury] += g_GasStationInfo[i][b2Takings];
	GasStation_SaveCash(i);
	return 1;
}
