#if defined _house_house_db_included
	#endinput
#endif
#define _house_house_db_included

// Loading and saving houses, the map icon, the daily tax.

forward LoadHouse();
forward GetOwnerHouse(i);

// By the class of a house: how many slots and vehicles it has, and the garage with this interior
enum HouseClassEnum
{
	hcInventorySlots,
	hcVehicleSlots,
	Float:hcGarageEnter[3],
	Float:hcGarageExit[4],
	Float:hcGarageCarPos[4]
}

static const HOUSE_CLASSES[5][HouseClassEnum] =
{
	{12, 1, {2307.6379, -524.0767, 2355.7522}, {2309.3445, -510.3667, 2355.7522, 0.0}, {2305.9360, -513.3043, 2355.4578, 180.2965}},
	{24, 2, {-985.7930, 589.0214, 2361.2947}, {-970.9783, 599.5370, 2361.2983, 0.0}, {-975.3784, 596.0755, 2361.0015, 173.1010}},
	{36, 3, {1213.2825, -394.1492, 2552.6450}, {1206.3792, -412.0858, 2552.6450, 0.0}, {1209.9521, -408.4084, 2552.3496, 0.5119}},
	{42, 24, {-2005.2174, 1704.1627, 2003.2460}, {-2025.0847, 1691.7325, 1999.8044, 0.0}, {-2021.8771, 1688.3033, 1999.5403, 270.0149}},
	{48, 48, {-1261.8923, 1310.2745, 2120.7832}, {-1260.6461, 1321.3589, 2120.7319, 0.0}, {-1267.0057, 1313.3658, 2120.4980, 163.0346}}
};

static stock House_Read(id, row)
{
	g_HouseInfo[id][hID] = Cache_GetInt(row, "ID");
	g_HouseInfo[id][hOwned] = Cache_GetInt(row, "Owned");
	g_HouseInfo[id][hValue] = Cache_GetInt(row, "Value");
	g_HouseInfo[id][hLock] = Cache_GetInt(row, "Lock");
	g_HouseInfo[id][hClass] = Cache_GetInt(row, "Klass");
	g_HouseInfo[id][hRooms] = Cache_GetInt(row, "Comnat");
	g_HouseInfo[id][hFloors] = Cache_GetInt(row, "Itajey");
	g_HouseInfo[id][hEntrancex] = Cache_GetFloat(row, "Entrancex");
	g_HouseInfo[id][hEntrancey] = Cache_GetFloat(row, "Entrancey");
	g_HouseInfo[id][hEntrancez] = Cache_GetFloat(row, "Entrancez");
	g_HouseInfo[id][hExitx] = Cache_GetFloat(row, "Exitx");
	g_HouseInfo[id][hExity] = Cache_GetFloat(row, "Exity");
	g_HouseInfo[id][hExitz] = Cache_GetFloat(row, "Exitz");
	g_HouseInfo[id][hCarPos][0] = Cache_GetFloat(row, "autoX");
	g_HouseInfo[id][hCarPos][1] = Cache_GetFloat(row, "autoY");
	g_HouseInfo[id][hCarPos][2] = Cache_GetFloat(row, "autoZ");
	g_HouseInfo[id][hCarPos][3] = Cache_GetFloat(row, "autoR");
	g_HouseInfo[id][hInt] = Cache_GetInt(row, "Int");
	g_HouseInfo[id][hCity] = Cache_GetInt(row, "Gorod");
	g_HouseInfo[id][hGarage] = Cache_GetInt(row, "Garaj");
	g_HouseInfo[id][hCash] = Cache_GetInt(row, "hCash");

	new column[4];
	for(new i; i < INV_CELLS; i++)
	{
		format(column, sizeof(column), "H%i", i);
		g_HouseInfo[id][hInventory][i] = Cache_GetInt(row, column);
		format(column, sizeof(column), "V%i", i);
		g_HouseInfo[id][hInventory_Value][i] = Cache_GetInt(row, column);
	}
}

// The daily tax: the class of the house, more for the second floor and the garage
static stock House_SetTax(id)
{
	new city = g_HouseInfo[id][hCity] - 1, class = g_HouseInfo[id][hClass];
	if(city < 0 || city >= sizeof(g_CityHouseClassTax)) return;

	if(class >= 0 && class < sizeof(HOUSE_CLASSES)) g_HouseInfo[id][hTakings] = g_CityHouseClassTax[city][class];
	if(g_HouseInfo[id][hFloors] >= 2) g_HouseInfo[id][hTakings] += g_CityHouseClassTax[city][5];
	if(g_HouseInfo[id][hGarage]) g_HouseInfo[id][hTakings] += g_CityHouseClassTax[city][6];
}

static stock House_SetClass(id)
{
	new class = g_HouseInfo[id][hClass];
	if(class < 0 || class >= sizeof(HOUSE_CLASSES)) return;

	g_HouseInfo[id][hInv_Slots] = HOUSE_CLASSES[class][hcInventorySlots];
	g_HouseInfo[id][hOwner_Slots] = HOUSE_CLASSES[class][hcVehicleSlots];
	if(!g_HouseInfo[id][hGarage]) return;
	for(new i; i < 3; i++) g_HouseInfo[id][hGarageEnter][i] = HOUSE_CLASSES[class][hcGarageEnter][i];
	for(new i; i < 4; i++)
	{
		g_HouseInfo[id][hGarageExit][i] = HOUSE_CLASSES[class][hcGarageExit][i];
		g_HouseInfo[id][hGarageCarPos][i] = HOUSE_CLASSES[class][hcGarageCarPos][i];
	}
}

static stock House_BindArea(id, area, type)
{
	g_AreaType[area] = type;
	g_AreaId[area] = id;
}

static stock House_CreateStreetArea(id, type, Float:x, Float:y, Float:z, Float:radius)
{
	House_BindArea(id, CreateDynamicSphere(x, y, z, radius, 0, 0, -1), type);
}

// Every house has its own virtual world inside
static stock House_CreateInnerArea(id, type, Float:x, Float:y, Float:z, Float:radius)
{
	House_BindArea(id, CreateDynamicSphere(x, y, z, radius, id, g_HouseInfo[id][hInt], -1), type);
}

// The icon on the map, a house for sale also has a sign on the ground
static stock House_CreateIcon(id)
{
	new Float:x = g_HouseInfo[id][hEntrancex], Float:y = g_HouseInfo[id][hEntrancey], Float:z = g_HouseInfo[id][hEntrancez];
	new bool:forSale = (g_HouseInfo[id][hOwned] == -1);
	g_HouseInfo[id][hIcon] = CreateDynamicMapIcon(x, y, z, forSale ? 31 : 32, 0, 0, 0, -1, 150.0);
	if(forSale) g_HouseInfo[id][hPickup] = CreateDynamicObject(19470, x, y, z - 1, 0.0, 0.0, 0.0, 0, 0, -1, 50.0, 0.0);
}

// The place for a vehicle near the house, and the garage if there is one
static stock House_CreateParking(id)
{
	new bool:garage = (g_HouseInfo[id][hGarage] != 0);
	new Float:x = g_HouseInfo[id][hCarPos][0], Float:y = g_HouseInfo[id][hCarPos][1], Float:z = g_HouseInfo[id][hCarPos][2];
	House_CreateStreetArea(id, garage ? D_GUN_AREA_TYPE_25 : D_GUN_AREA_TYPE_65, x, y, z, 5.0);
	g_HouseInfo[id][hGarageLabel] = CreateDynamic3DTextLabel(garage ? "Гараж\nЗона парковки" : "Зона парковки", COLOR_WHITE, x, y, z, 5.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 5.0);
	if(!garage) return;

	House_CreateInnerArea(id, D_GUN_AREA_TYPE_30, g_HouseInfo[id][hGarageEnter][0], g_HouseInfo[id][hGarageEnter][1], g_HouseInfo[id][hGarageEnter][2], 3.0); // to the house
	x = g_HouseInfo[id][hGarageExit][0], y = g_HouseInfo[id][hGarageExit][1], z = g_HouseInfo[id][hGarageExit][2];
	House_CreateInnerArea(id, D_GUN_AREA_TYPE_26, x, y, z, 7.0); // to the street
	House_CreateInnerArea(id, D_GUN_AREA_TYPE_34, x, y, z, 70.0); // the whole garage
}

static stock House_Create(id)
{
	House_CreateIcon(id);
	House_CreateParking(id);
	House_CreateStreetArea(id, D_GUN_AREA_TYPE_7, g_HouseInfo[id][hEntrancex], g_HouseInfo[id][hEntrancey], g_HouseInfo[id][hEntrancez], 2.0); // the entrance

	new Float:x = g_HouseInfo[id][hExitx], Float:y = g_HouseInfo[id][hExity], Float:z = g_HouseInfo[id][hExitz];
	House_CreateInnerArea(id, D_GUN_AREA_TYPE_27, x, y, z, 2.0); // the exit
	House_CreateInnerArea(id, D_GUN_AREA_TYPE_32, x, y, z, 60.0); // the whole house
	House_CreateInnerArea(id, D_GUN_AREA_TYPE_29, 215.0075, 436.9210, 2220.2681, 3.0); // the shower
}

public LoadHouse()
{
	new rows, id = 1;
	cache_get_row_count(rows);
	for(new row; row < rows && id < MAX_HOUSE; row++, id++)
	{
		House_Read(id, row);
		new city = g_HouseInfo[id][hCity] - 1;
		if(city >= 0 && city < sizeof(g_CityHouseCount)) g_CityHouseCount[city]++;
		House_SetTax(id);
		House_SetClass(id);
		House_Create(id);
	}
	print("===============================");
	print("Результат загрузки ДОМОВ:");
	printf("Найдено строк в БД:		[%i]", rows);
	printf("ID началы массива:		[%i]", g_HouseInfo[0][hID]);
	printf("Загружены строк: [%i/%i]	[%s]", id, MAX_HOUSE, id == MAX_HOUSE ? "ГОТОВО" : "ОШИБКА");
	return 1;
}

stock SaveHouseAll(i)
{
	new updateQuery[74];
	format(updateQuery, sizeof(updateQuery), "UPDATE house SET Owned=%i,`Lock`=%i WHERE ID=%i",
	g_HouseInfo[i][hOwned],
	g_HouseInfo[i][hLock],
	g_HouseInfo[i][hID]);
	mysql_tquery(g_SQL, updateQuery, "", "");
	return 1;
}

stock UpdateHouse(i)
{
	DestroyDynamicMapIcon(g_HouseInfo[i][hIcon]);
	if(g_HouseInfo[i][hOwned] != -1) DestroyDynamicObject(g_HouseInfo[i][hPickup]);
	House_CreateIcon(i);
	return 1;
}

// The daily tax. The house is taken away when there is not enough money on its account.
stock UnloadHouseCash()
{
	for(new i = 1; i < MAX_HOUSE; i++)
	{
		new const owner = g_HouseInfo[i][hOwned];
		if(owner == -1) continue;
		if(g_HouseInfo[i][hCash] > g_HouseInfo[i][hTakings])
		{
			Owner_Find(owner, "GetOwnerHouse", i);
			continue;
		}

		g_HouseInfo[i][hOwned] = -1;
		new query[72];
		format(query, sizeof(query), "UPDATE house SET Owned=-1,`Lock`=%i WHERE ID=%i", g_HouseInfo[i][hLock], g_HouseInfo[i][hID]);
		mysql_tquery(g_SQL, query, "", "");
		Owner_SavePayout(owner, 0, g_HouseInfo[i][hValue] / 2);
	}
	return 1;
}

// Without rows the account of the owner does not exist any more
public GetOwnerHouse(i)
{
	new rows, query[100];
	cache_get_row_count(rows);
	if(rows)
	{
		g_HouseInfo[i][hCash] -= g_HouseInfo[i][hTakings];
		g_FactionInfo[g_HouseInfo[i][hCity]][fTreasury] += g_HouseInfo[i][hTakings];
		format(query, sizeof(query), "UPDATE house SET hCash=%i WHERE ID=%i", g_HouseInfo[i][hCash], g_HouseInfo[i][hID]);
	}
	else
	{
		g_HouseInfo[i][hCash] = 100;
		g_HouseInfo[i][hOwned] = -1;
		format(query, sizeof(query), "UPDATE house SET Owned=-1,`Lock`=%i,hCash=%i WHERE ID=%i", g_HouseInfo[i][hLock], g_HouseInfo[i][hCash], g_HouseInfo[i][hID]);
	}
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}
