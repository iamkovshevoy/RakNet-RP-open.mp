#if defined _house_house_db_included
	#endinput
#endif
#define _house_house_db_included

// Loading and saving houses, the map icon, the daily tax.

forward OnHousesLoaded();
forward OnHouseOwnerChecked(i);

// By the class of a house: how many slots and vehicles it has, and the garage with this interior
static enum E_HOUSE_CLASS
{
	hc_inventory_slots,
	hc_vehicle_slots,
	Float:hc_garage_enter[MAX_COORDS],
	Float:hc_garage_exit[MAX_COORDS_ANGLE],
	Float:hc_garage_car_pos[MAX_COORDS_ANGLE]
}

static const HOUSE_CLASSES[MAX_HOUSE_CLASSES][E_HOUSE_CLASS] =
{
	{12, 1, {2307.6379, -524.0767, 2355.7522}, {2309.3445, -510.3667, 2355.7522, 0.0}, {2305.9360, -513.3043, 2355.4578, 180.2965}},
	{24, 2, {-985.7930, 589.0214, 2361.2947}, {-970.9783, 599.5370, 2361.2983, 0.0}, {-975.3784, 596.0755, 2361.0015, 173.1010}},
	{36, 3, {1213.2825, -394.1492, 2552.6450}, {1206.3792, -412.0858, 2552.6450, 0.0}, {1209.9521, -408.4084, 2552.3496, 0.5119}},
	{42, 24, {-2005.2174, 1704.1627, 2003.2460}, {-2025.0847, 1691.7325, 1999.8044, 0.0}, {-2021.8771, 1688.3033, 1999.5403, 270.0149}},
	{48, 48, {-1261.8923, 1310.2745, 2120.7832}, {-1260.6461, 1321.3589, 2120.7319, 0.0}, {-1267.0057, 1313.3658, 2120.4980, 163.0346}}
};

static stock HouseRead(id, row)
{
	g_house_info[id][hi_id] = CacheGetInt(row, "ID");
	g_house_info[id][hi_owned] = CacheGetInt(row, "Owned");
	g_house_info[id][hi_value] = CacheGetInt(row, "Value");
	g_house_info[id][hi_lock] = CacheGetInt(row, "Lock");
	g_house_info[id][hi_class] = CacheGetInt(row, "Klass");
	g_house_info[id][hi_rooms] = CacheGetInt(row, "Comnat");
	g_house_info[id][hi_floors] = CacheGetInt(row, "Itajey");
	g_house_info[id][hi_entrancex] = CacheGetFloat(row, "Entrancex");
	g_house_info[id][hi_entrancey] = CacheGetFloat(row, "Entrancey");
	g_house_info[id][hi_entrancez] = CacheGetFloat(row, "Entrancez");
	g_house_info[id][hi_exitx] = CacheGetFloat(row, "Exitx");
	g_house_info[id][hi_exity] = CacheGetFloat(row, "Exity");
	g_house_info[id][hi_exitz] = CacheGetFloat(row, "Exitz");
	g_house_info[id][hi_car_pos][0] = CacheGetFloat(row, "autoX");
	g_house_info[id][hi_car_pos][1] = CacheGetFloat(row, "autoY");
	g_house_info[id][hi_car_pos][2] = CacheGetFloat(row, "autoZ");
	g_house_info[id][hi_car_pos][3] = CacheGetFloat(row, "autoR");
	g_house_info[id][hi_interior] = CacheGetInt(row, "Int");
	g_house_info[id][hi_city] = CacheGetInt(row, "Gorod");
	g_house_info[id][hi_garage] = CacheGetInt(row, "Garaj");
	g_house_info[id][hi_cash] = CacheGetInt(row, "hCash");

	new column[4];

	for(new i = 0; i < INV_CELLS; i++)
	{
		format(column, sizeof column, "H%i", i);
		g_house_info[id][hi_items][i] = CacheGetInt(row, column);
		format(column, sizeof column, "V%i", i);
		g_house_info[id][hi_amounts][i] = CacheGetInt(row, column);
	}
}


// The things in the storage stay there when the house is sold
stock bool:HouseHasItems(houseid)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		if(g_house_info[houseid][hi_items][i] != 0)
			return true;
	}


	return false;
}


// The daily tax: the class of the house, more for the second floor and the garage
static stock HouseSetTax(id)
{
	new
		city = g_house_info[id][hi_city] - 1,
		class = g_house_info[id][hi_class];

	if(city < 0 || city >= sizeof g_city_house_class_tax)
		return;


	if(class >= 0 && class < sizeof HOUSE_CLASSES)
		g_house_info[id][hi_takings] = g_city_house_class_tax[city][class];


	if(g_house_info[id][hi_floors] >= 2)
		g_house_info[id][hi_takings] += g_city_house_class_tax[city][5];


	if(g_house_info[id][hi_garage] != 0)
		g_house_info[id][hi_takings] += g_city_house_class_tax[city][6];
}


static stock HouseSetClass(id)
{
	new class = g_house_info[id][hi_class];

	if(class < 0 || class >= sizeof HOUSE_CLASSES)
		return;


	g_house_info[id][hi_inv_slots] = HOUSE_CLASSES[class][hc_inventory_slots];
	g_house_info[id][hi_owner_slots] = HOUSE_CLASSES[class][hc_vehicle_slots];

	if(g_house_info[id][hi_garage] == 0)
		return;


	for(new i = 0; i < MAX_COORDS; i++)
		g_house_info[id][hi_garage_enter][i] = HOUSE_CLASSES[class][hc_garage_enter][i];


	for(new i = 0; i < MAX_COORDS_ANGLE; i++)
	{
		g_house_info[id][hi_garage_exit][i] = HOUSE_CLASSES[class][hc_garage_exit][i];
		g_house_info[id][hi_garage_car_pos][i] = HOUSE_CLASSES[class][hc_garage_car_pos][i];
	}
}


static stock HouseBindArea(id, area, type)
{
	g_area_type[area] = type;
	g_area_id[area] = id;
}


static stock HouseCreateStreetArea(id, type, Float:x, Float:y, Float:z, Float:radius)
{
	HouseBindArea(id, CreateDynamicSphere(x, y, z, radius, 0, 0, -1), type);
}


// Every house has its own virtual world inside
static stock HouseCreateInnerArea(id, type, Float:x, Float:y, Float:z, Float:radius)
{
	HouseBindArea(id, CreateDynamicSphere(x, y, z, radius, id, g_house_info[id][hi_interior], -1), type);
}


// The icon on the map, a house for sale also has a sign on the ground
static stock HouseCreateIcon(id)
{
	new
		Float:x = g_house_info[id][hi_entrancex],
		Float:y = g_house_info[id][hi_entrancey],
		Float:z = g_house_info[id][hi_entrancez];
	new bool:for_sale = (g_house_info[id][hi_owned] == -1);

	g_house_info[id][hi_icon] = CreateDynamicMapIcon(x, y, z, for_sale ? 31 : 32, 0, 0, 0, -1, 150.0);

	if(for_sale)
		g_house_info[id][hi_pickup] = CreateDynamicObject(19470, x, y, z - 1, 0.0, 0.0, 0.0, 0, 0, -1, 50.0, 0.0);
}


// The place for a vehicle near the house, and the garage if there is one
static stock HouseCreateParking(id)
{
	new bool:garage = (g_house_info[id][hi_garage] != 0);
	new
		Float:x = g_house_info[id][hi_car_pos][0],
		Float:y = g_house_info[id][hi_car_pos][1],
		Float:z = g_house_info[id][hi_car_pos][2];

	HouseCreateStreetArea(id, garage ? AREA_TYPE_GARAGE_ENTRANCE : AREA_TYPE_VEHICLE_LOAD, x, y, z, 5.0);
	g_house_info[id][hi_garage_label] = CreateDynamic3DTextLabel(
		garage ? "Гараж\nЗона парковки" : "Зона парковки",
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

	if(!garage)
		return;


	HouseCreateInnerArea(
		id,
		AREA_TYPE_GARAGE_TO_HOUSE,
		g_house_info[id][hi_garage_enter][0],
		g_house_info[id][hi_garage_enter][1],
		g_house_info[id][hi_garage_enter][2],
		3.0
	); // to the house
	x = g_house_info[id][hi_garage_exit][0], y = g_house_info[id][hi_garage_exit][1], z = g_house_info[id][hi_garage_exit][2];
	HouseCreateInnerArea(id, AREA_TYPE_GARAGE_EXIT, x, y, z, 7.0); // to the street
	HouseCreateInnerArea(id, AREA_TYPE_HOUSE_GARAGE, x, y, z, 70.0); // the whole garage
}


static stock HouseCreate(id)
{
	HouseCreateIcon(id);
	HouseCreateParking(id);
	HouseCreateStreetArea(id, AREA_TYPE_HOUSE_ENTRANCE, g_house_info[id][hi_entrancex], g_house_info[id][hi_entrancey], g_house_info[id][hi_entrancez], 2.0); // the entrance

	new
		Float:x = g_house_info[id][hi_exitx],
		Float:y = g_house_info[id][hi_exity],
		Float:z = g_house_info[id][hi_exitz];

	HouseCreateInnerArea(id, AREA_TYPE_HOUSE_EXIT, x, y, z, 2.0); // the exit
	HouseCreateInnerArea(id, AREA_TYPE_HOUSE, x, y, z, 60.0); // the whole house
	HouseCreateInnerArea(id, AREA_TYPE_WASHROOM, 215.0075, 436.9210, 2220.2681, 3.0); // the shower
}


public OnHousesLoaded()
{
	new
		rows = cache_num_rows(),
		id = 1;

	for(new row = 0; row < rows && id < MAX_HOUSE; row++, id++)
	{
		HouseRead(id, row);

		new city = g_house_info[id][hi_city] - 1;

		if(city >= 0 && city < sizeof g_city_house_count)
			g_city_house_count[city]++;


		HouseSetTax(id);
		HouseSetClass(id);
		HouseCreate(id);
	}


	print("===============================");
	print("Результат загрузки ДОМОВ:");
	printf("Найдено строк в БД:		[%i]", rows);
	printf("Начальный ID массива:		[%i]", g_house_info[0][hi_id]);
	printf("Загружено строк: [%i/%i]	[%s]", id, MAX_HOUSE, id == MAX_HOUSE ? "ГОТОВО" : "ОШИБКА");


	return 1;
}


stock SaveHouseAll(i)
{
	new update_query[100];

	format(update_query, sizeof update_query, "UPDATE `"TBL_HOUSE"` SET `Owned` = '%i', `Lock` = '%i' WHERE `ID` = '%i'",
		g_house_info[i][hi_owned],
		g_house_info[i][hi_lock],
		g_house_info[i][hi_id]);
	mysql_tquery(g_sql, update_query, "", "");

	return 1;
}


stock UpdateHouse(i)
{
	DestroyDynamicMapIcon(g_house_info[i][hi_icon]);

	if(g_house_info[i][hi_owned] != -1)
		DestroyDynamicObject(g_house_info[i][hi_pickup]);


	HouseCreateIcon(i);


	return 1;
}


// The daily tax. The house is taken away when there is not enough money on its account.
stock UnloadHouseCash()
{
	for(new i = 1; i < MAX_HOUSE; i++)
	{
		new const owner = g_house_info[i][hi_owned];

		if(owner == -1)
			continue;


		if(g_house_info[i][hi_cash] >= g_house_info[i][hi_takings])
		{
			OwnerFind(owner, "OnHouseOwnerChecked", i);
			continue;
		}


		g_house_info[i][hi_owned] = -1;

		new query[91];

		format(
			query,
			sizeof query,
			"UPDATE `"TBL_HOUSE"` SET `Owned` = '-1', `Lock` = '%i' WHERE `ID` = '%i'",
			g_house_info[i][hi_lock],
			g_house_info[i][hi_id]
		);
		mysql_tquery(g_sql, query, "", "");
		OwnerSavePayout(owner, 0, g_house_info[i][hi_value] / 2);
	}

	return 1;
}

// Without rows the account of the owner does not exist any more
public OnHouseOwnerChecked(i)
{
	new
		rows = cache_num_rows(),
		query[126];

	if(rows > 0)
	{
		g_house_info[i][hi_cash] -= g_house_info[i][hi_takings];
		g_faction_info[g_house_info[i][hi_city]][fi_treasury] += g_house_info[i][hi_takings];
		format(query, sizeof query, "UPDATE `"TBL_HOUSE"` SET `hCash` = '%i' WHERE `ID` = '%i'", g_house_info[i][hi_cash], g_house_info[i][hi_id]);
	}
	else
	{
		g_house_info[i][hi_cash] = 100;
		g_house_info[i][hi_owned] = -1;
		format(
			query,
			sizeof query,
			"UPDATE `"TBL_HOUSE"` SET `Owned` = '-1', `Lock` = '%i', `hCash` = '%i' WHERE `ID` = '%i'",
			g_house_info[i][hi_lock],
			g_house_info[i][hi_cash],
			g_house_info[i][hi_id]
		);
	}


	mysql_tquery(g_sql, query, "", "");


	return 1;
}
