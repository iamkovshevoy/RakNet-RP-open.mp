#if defined _business_business_db_included
	#endinput
#endif
#define _business_business_db_included

// Loading businesses, the daily tax.

static Float:g_zones_points1[] =
{
	-591.0, -1287.0,
	-517.0, -1287.0,
	-465.0, -1287.0,
	-438.0, -1279.0,
	-341.0, -1262.0,
	-353.0, -1322.0,
	-370.0, -1381.0,
	-400.0, -1402.0,
	-503.0, -1413.0,
	-528.0, -1423.0,
	-553.0, -1441.0,
	-595.0, -1411.0,
	-594.0, -1338.0,
	-591.0, -1287.0
};

static Float:g_zones_points2[] =
{
	-328.0, -1311.0,
	-210.0, -1307.0,
	-162.0, -1296.0,
	-164.0, -1330.0,
	-163.0, -1389.0,
	-158.0, -1417.0,
	-225.0, -1428.0,
	-306.0, -1435.0,
	-336.0, -1435.0,
	-326.0, -1345.0,
	-328.0, -1311.0
};

static Float:g_zones_points3[] =
{
	736.0, -242.0,
	759.0, -222.0,
	855.0, -221.0,
	853.0, -257.0,
	900.0, -298.0,
	1001.0, -280.0,
	1003.0, -395.0,
	904.0, -368.0,
	777.0, -274.0,
	738.0, -264.0,
	736.0, -242.0
};

static Float:g_zones_points4[] =
{
	774.0, -290.0,
	775.0, -443.0,
	1004.0, -445.0,
	1002.0, -410.0,
	906.0, -386.0,
	774.0, -290.0
};

static Float:g_zones_points5[] =
{
	1915.0, 247.0,
	2004.0, 237.0,
	2001.0, 169.0,
	1907.0, 190.0,
	1915.0, 247.0
};

static Float:g_zones_points6[] =
{
	-203.0, 179.0,
	-179.0, 178.0,
	-99.0, 152.0,
	-118.0, 93.0,
	-191.0, 120.0,
	-219.0, 141.0,
	-203.0, 179.0
};

static Float:g_zones_points7[] =
{
	-230.0, 105.0,
	-158.0, 78.0,
	-123.0, 61.0,
	-178.0, -84.0,
	-212.0, -87.0,
	-267.0, -67.0,
	-279.0, -51.0,
	-278.0, -32.0,
	-258.0, 41.0,
	-230.0, 105.0
};

static Float:g_zones_points8[] =
{
	18.0, 69.0,
	40.0, 63.0,
	82.0, 27.0,
	71.0, -49.0,
	21.0, 9.0,
	5.0, 38.0,
	18.0, 69.0
};

static Float:g_zones_points9[] =
{
	-12.0, 6.0,
	32.0, -47.0,
	56.0, -95.0,
	44.0, -115.0,
	26.0, -121.0,
	-50.0, -109.0,
	-34.0, -49.0,
	-12.0, 6.0
};

static Float:g_zones_points10[] =
{
	-1198.0, -927.0,
	-1166.0, -909.0,
	-1004.0, -911.0,
	-1003.0, -1061.0,
	-1200.0, -1064.0,
	-1198.0, -927.0
};

forward OnBusinessesLoaded();
forward OnBusinessOwnerChecked(i);

// Icons on the map and the tax columns of urban_structure, by the class of a business: see E_BUSINESS_INFO
static const BUSINESS_ICONS[] = {10, 29, 50, 38, 49, 56, 56, 56, 56, 56, 56};
static const BUSINESS_TAXES[] = {9, 10, 11, 12, 13, 14, 14, 14, 14, 14, 14};

static stock BusinessBindArea(id, area, type)
{
	g_area_type[area] = type;
	g_area_id[area] = id;
}


static stock BusinessCreateField(id, const Float:points[], Float:min_z, Float:max_z, size)
{
	BusinessBindArea(id, CreateDynamicPolygon(points, min_z, max_z, size, 0, 0, -1), AREA_TYPE_FARM_FIELD);
}


static stock BusinessCreateFields(id)
{
	switch(g_business_info[id][bi_class])
	{
		case 5: // на холме выезд с лс
		{
			BusinessCreateField(id, g_zones_points1, 10.0, 35.5, sizeof g_zones_points1);
			BusinessCreateField(id, g_zones_points2, 3.0, 13.0, sizeof g_zones_points2);
		}

		case 6: // возле пещеры выезд с лс
		{
			BusinessCreateField(id, g_zones_points3, 9.0, 236.0, sizeof g_zones_points3);
			BusinessCreateField(id, g_zones_points4, 12.5, 66.5, sizeof g_zones_points4);
		}

		case 7:
			BusinessCreateField(id, g_zones_points5, 27.0, 36.5, sizeof g_zones_points5); // между ЛС и ЛВ возле трассы

		case 8: // возле лесопилки
		{
			BusinessCreateField(id, g_zones_points6, 1.0, 10.0, sizeof g_zones_points6);
			BusinessCreateField(id, g_zones_points7, 1.0, 4.0, sizeof g_zones_points7);
		}

		case 9:
		{
			BusinessCreateField(id, g_zones_points8, 0.0, 3.3, sizeof g_zones_points8);
			BusinessCreateField(id, g_zones_points9, 0.0, 3.3, sizeof g_zones_points9);
		}

		case 10:
			BusinessCreateField(id, g_zones_points10, 129.0, 129.5, sizeof g_zones_points10);
	}
}


static stock BusinessCreateExitArea(id)
{
	new area = CreateDynamicSphere(
		g_business_info[id][bi_exit_x],
		g_business_info[id][bi_exit_y],
		g_business_info[id][bi_exit_z],
		1.0,
		g_business_info[id][bi_virtual],
		g_business_info[id][bi_interior],
		-1
	);

	BusinessBindArea(id, area, AREA_TYPE_BUSINESS_EXIT);
}


static stock BusinessCreateBarArea(id)
{
	new area = CreateDynamicSphere(
		g_business_info[id][bi_bar_x],
		g_business_info[id][bi_bar_y],
		g_business_info[id][bi_bar_z],
		10.0,
		g_business_info[id][bi_virtual],
		g_business_info[id][bi_interior],
		-1
	);

	BusinessBindArea(id, area, AREA_TYPE_BUSINESS);
}


// All the shops of the class 3 have the same interior, the places inside are not taken from the database
static stock BusinessCreateShop(id)
{
	g_business_info[id][bi_exit_x] = 1515.8264;
	g_business_info[id][bi_exit_y] = -1335.5464;
	g_business_info[id][bi_exit_z] = 837.9559;
	g_business_info[id][bi_bar_x] = 1509.3567;
	g_business_info[id][bi_bar_y] = -1335.9424;
	g_business_info[id][bi_bar_z] = 837.9559;

	new seller = CreateActor(216, g_business_info[id][bi_bar_x], g_business_info[id][bi_bar_y], g_business_info[id][bi_bar_z], 178.9151);

	SetActorVirtualWorld(seller, g_business_info[id][bi_virtual]);
	SetActorInvulnerable(seller, true);

	BusinessCreateBarArea(id);
	BusinessCreateExitArea(id);
}


// The label at the entrance, a business without an owner also has a sign on the ground
static stock BusinessCreateLabel(id, Float:x, Float:y, Float:z)
{
	new text[LEN_LABEL];

	if(g_business_info[id][bi_owned] == -1)
	{
		g_business_info[id][bi_pickup] = CreateDynamicObject(19470, x, y, z - 1.0, 0.0, 0.0, 0.0, 0, 0, -1, 50.0, 0.0);
		format(text, sizeof text, "%s\nЦена: %i$", g_business_info[id][bi_message], g_business_info[id][bi_buy_price]);
	}
	else
		BusinessFormatText(id, text, sizeof text);


	g_business_info[id][bi_label] = CreateDynamic3DTextLabel(text, COLOR_WHITE, x, y, z + 0.75, 20.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 20.0);
}


static stock BusinessCreate(id)
{
	new class = g_business_info[id][bi_class];
	new
		Float:x = g_business_info[id][bi_entrance_x],
		Float:y = g_business_info[id][bi_entrance_y],
		Float:z = g_business_info[id][bi_entrance_z];

	BusinessCreateLabel(id, x, y, z);
	BusinessBindArea(id, CreateDynamicSphere(x, y, z, 1.0, 0, 0, -1), AREA_TYPE_BUSINESS_ENTRANCE);

	if(class >= 0 && class < sizeof BUSINESS_ICONS)
	{
		g_business_info[id][bi_takings] = g_city_house_class_tax[g_business_info[id][bi_city]][BUSINESS_TAXES[class]];
		BusinessCreateFields(id);
		g_business_info[id][bi_icon] = CreateDynamicMapIcon(x, y, z, BUSINESS_ICONS[class], 0, 0, 0, -1, 150.0);

		if(class == 3)
			BusinessCreateShop(id);
		else
		{
			BusinessCreateExitArea(id);
			BusinessCreateBarArea(id);
		}
	}


	BusinessBindArea(id, CreateDynamicSphere(x, y, z, 5.0, 0, 0, -1), AREA_TYPE_BUSINESS_UNLOAD);
}


public OnBusinessesLoaded()
{
	new
		rows = cache_num_rows(),
		id = 1;

	for(new i = 0; i < rows && id < MAX_BUSINESSES; i++, id++)
	{
		g_business_info[id][bi_id] = CacheGetInt(i, "ID");
		g_business_info[id][bi_owned] = CacheGetInt(i, "Owned");
		cache_get_value_name(i, "Message", g_business_info[id][bi_message], 32);
		g_business_info[id][bi_enter_prod_price] = CacheGetInt(i, "EnterProdPrice");
		g_business_info[id][bi_entrance_x] = CacheGetFloat(i, "EntranceX");
		g_business_info[id][bi_entrance_y] = CacheGetFloat(i, "EntranceY");
		g_business_info[id][bi_entrance_z] = CacheGetFloat(i, "EntranceZ");
		g_business_info[id][bi_exit_x] = CacheGetFloat(i, "ExitX");
		g_business_info[id][bi_exit_y] = CacheGetFloat(i, "ExitY");
		g_business_info[id][bi_exit_z] = CacheGetFloat(i, "ExitZ");
		g_business_info[id][bi_buy_price] = CacheGetInt(i, "BuyPrice");
		g_business_info[id][bi_entrance_cost] = CacheGetInt(i, "EntranceCost");
		g_business_info[id][bi_cash] = CacheGetInt(i, "Cash");
		g_business_info[id][bi_locked] = CacheGetInt(i, "Locked");
		g_business_info[id][bi_interior] = CacheGetInt(i, "Interior");
		g_business_info[id][bi_products] = CacheGetInt(i, "Products");
		g_business_info[id][bi_max_products] = CacheGetInt(i, "MaxProducts");
		g_business_info[id][bi_max_products2] = CacheGetInt(i, "MaxProducts2");
		g_business_info[id][bi_price_prod] = CacheGetInt(i, "PriceProd");
		g_business_info[id][bi_class] = CacheGetInt(i, "Klass");
		g_business_info[id][bi_farm_stock] = CacheGetInt(i, "Weed");
		g_business_info[id][bi_virtual] = CacheGetInt(i, "Virtual");
		g_business_info[id][bi_bar_x] = CacheGetFloat(i, "BarX");
		g_business_info[id][bi_bar_y] = CacheGetFloat(i, "BarY");
		g_business_info[id][bi_bar_z] = CacheGetFloat(i, "BarZ");
		g_business_info[id][bi_city] = CacheGetInt(i, "Gorod");

		g_city_business_count[g_business_info[id][bi_city]]++;
		BusinessCreate(id);
	}


	print("===============================");
	print("Результат загрузки БИЗНЕСОВ:");
	printf("Найдено строк в БД:		[%i]", rows);
	printf("Начальный ID массива:		[%i]", g_business_info[0][bi_id]);

	if(id == MAX_BUSINESSES)
		printf("Загружено строк: [%i/%i]	[ГОТОВО]", id, MAX_BUSINESSES);
	else
		printf("Загружено строк: [%i/%i]	[ОШИБКА]", id, MAX_BUSINESSES);


	return 1;
}


// The daily tax. The business is taken away when there is not enough money on its account.
stock UnloadBusinessCash()
{
	for(new i = 1; i < MAX_BUSINESSES; i++)
	{
		new const owner = g_business_info[i][bi_owned];

		if(owner == -1)
			continue;


		if(g_business_info[i][bi_cash] >= g_business_info[i][bi_takings])
		{
			OwnerFind(owner, "OnBusinessOwnerChecked", i);
			continue;
		}


		OwnerSavePayout(owner, 1, g_business_info[i][bi_cash] + g_business_info[i][bi_buy_price] / 2);
		BusinessRelease(i);
	}

	return 1;
}

// Without rows the account of the owner does not exist any more
public OnBusinessOwnerChecked(i)
{
	if(cache_num_rows() == 0)
	{
		BusinessRelease(i);

		return 1;
	}


	g_business_info[i][bi_cash] -= g_business_info[i][bi_takings];
	g_faction_info[g_business_info[i][bi_city] + 1][fi_treasury] += g_business_info[i][bi_takings];
	BusinessSaveValue(i, "Cash", g_business_info[i][bi_cash]);


	return 1;
}
