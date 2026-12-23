#if defined _business_business_db_included
	#endinput
#endif
#define _business_business_db_included

// Loading businesses, the daily tax.

forward LoadBusinesses();
forward GetOwnerBiz(i);

// Icons on the map and the tax columns of urban_structure, by the class of a business: see BusinessEnum
static const BUSINESS_ICONS[] = {10, 29, 50, 38, 49, 56, 56, 56, 56, 56, 56};
static const BUSINESS_TAXES[] = {9, 10, 11, 12, 13, 14, 14, 14, 14, 14, 14};

static stock Business_BindArea(id, area, type)
{
	g_AreaType[area] = type;
	g_AreaId[area] = id;
}

static stock Business_CreateField(id, const Float:points[], Float:minZ, Float:maxZ, size)
{
	Business_BindArea(id, CreateDynamicPolygon(points, minZ, maxZ, size, 0, 0, -1), D_GUN_AREA_TYPE_13);
}

static stock Business_CreateFields(id)
{
	switch(g_BusinessInfo[id][bClass])
	{
		case 5: // на холме выезд с лс
		{
			Business_CreateField(id, g_ZonesPoints1, 10.0, 35.5, sizeof(g_ZonesPoints1));
			Business_CreateField(id, g_ZonesPoints2, 3.0, 13.0, sizeof(g_ZonesPoints2));
		}
		case 6: // возле пещеры выезд с лс
		{
			Business_CreateField(id, g_ZonesPoints3, 9.0, 236.0, sizeof(g_ZonesPoints3));
			Business_CreateField(id, g_ZonesPoints4, 12.5, 66.5, sizeof(g_ZonesPoints4));
		}
		case 7: Business_CreateField(id, g_ZonesPoints5, 27.0, 36.5, sizeof(g_ZonesPoints5)); // между ЛС и ЛВ возле трассы
		case 8: // возле лесопилки
		{
			Business_CreateField(id, g_ZonesPoints6, 1.0, 10.0, sizeof(g_ZonesPoints6));
			Business_CreateField(id, g_ZonesPoints7, 1.0, 4.0, sizeof(g_ZonesPoints7));
		}
		case 9:
		{
			Business_CreateField(id, g_ZonesPoints8, 0.0, 3.3, sizeof(g_ZonesPoints8));
			Business_CreateField(id, g_ZonesPoints9, 0.0, 3.3, sizeof(g_ZonesPoints9));
		}
		case 10: Business_CreateField(id, g_ZonesPoints10, 129.0, 129.5, sizeof(g_ZonesPoints10));
	}
}

static stock Business_CreateExitArea(id)
{
	new area = CreateDynamicSphere(g_BusinessInfo[id][bExitX], g_BusinessInfo[id][bExitY], g_BusinessInfo[id][bExitZ], 1.0, g_BusinessInfo[id][bVirtual], g_BusinessInfo[id][bInterior], -1);
	Business_BindArea(id, area, D_GUN_AREA_TYPE_9);
}

static stock Business_CreateBarArea(id)
{
	new area = CreateDynamicSphere(g_BusinessInfo[id][bBarX], g_BusinessInfo[id][bBarY], g_BusinessInfo[id][bBarZ], 10.0, g_BusinessInfo[id][bVirtual], g_BusinessInfo[id][bInterior], -1);
	Business_BindArea(id, area, D_GUN_AREA_TYPE_33);
}

// All the shops of the class 3 have the same interior, the places inside are not taken from the database
static stock Business_CreateShop(id)
{
	g_BusinessInfo[id][bExitX] = 1515.8264;
	g_BusinessInfo[id][bExitY] = -1335.5464;
	g_BusinessInfo[id][bExitZ] = 837.9559;
	g_BusinessInfo[id][bBarX] = 1509.3567;
	g_BusinessInfo[id][bBarY] = -1335.9424;
	g_BusinessInfo[id][bBarZ] = 837.9559;

	new seller = CreateActor(216, g_BusinessInfo[id][bBarX], g_BusinessInfo[id][bBarY], g_BusinessInfo[id][bBarZ], 178.9151);
	SetActorVirtualWorld(seller, g_BusinessInfo[id][bVirtual]);
	SetActorInvulnerable(seller, true);

	Business_CreateBarArea(id);
	Business_CreateExitArea(id);
}

// The label at the entrance, a business without an owner also has a sign on the ground
static stock Business_CreateLabel(id, Float:x, Float:y, Float:z)
{
	new text[160];
	if(g_BusinessInfo[id][bOwned] == -1)
	{
		g_BusinessInfo[id][bPickup] = CreateDynamicObject(19470, x, y, z - 1.0, 0.0, 0.0, 0.0, 0, 0, -1, 50.0, 0.0);
		format(text, sizeof(text), "%s\nЦена: %i$", g_BusinessInfo[id][bMessage], g_BusinessInfo[id][bBuyPrice]);
	}
	else Business_FormatText(id, text, sizeof(text));
	g_BusinessInfo[id][b3Dtext] = CreateDynamic3DTextLabel(text, COLOR_WHITE, x, y, z + 0.75, 20.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 0, 0, -1, 20.0);
}

static stock Business_Create(id)
{
	new class = g_BusinessInfo[id][bClass];
	new Float:x = g_BusinessInfo[id][bEntranceX], Float:y = g_BusinessInfo[id][bEntranceY], Float:z = g_BusinessInfo[id][bEntranceZ];

	Business_CreateLabel(id, x, y, z);
	Business_BindArea(id, CreateDynamicSphere(x, y, z, 1.0, 0, 0, -1), D_GUN_AREA_TYPE_8);
	if(class >= 0 && class < sizeof(BUSINESS_ICONS))
	{
		g_BusinessInfo[id][bTakings] = g_CityHouseClassTax[g_BusinessInfo[id][bCity]][BUSINESS_TAXES[class]];
		Business_CreateFields(id);
		g_BusinessInfo[id][bIcon] = CreateDynamicMapIcon(x, y, z, BUSINESS_ICONS[class], 0, 0, 0, -1, 150.0);

		if(class == 3) Business_CreateShop(id);
		else
		{
			Business_CreateExitArea(id);
			Business_CreateBarArea(id);
		}
	}
	Business_BindArea(id, CreateDynamicSphere(x, y, z, 5.0, 0, 0, -1), D_GUN_AREA_TYPE_10);
}

public LoadBusinesses()
{
	new rows, id = 1;
	cache_get_row_count(rows);
	for(new i; i < rows && id < MAX_BUSINESSES; i++, id++)
	{
		g_BusinessInfo[id][bID] = Cache_GetInt(i, "ID");
		g_BusinessInfo[id][bOwned] = Cache_GetInt(i, "Owned");
		cache_get_value_name(i, "Message", g_BusinessInfo[id][bMessage], 32);
		g_BusinessInfo[id][bEnterProdPrice] = Cache_GetInt(i, "EnterProdPrice");
		g_BusinessInfo[id][bEntranceX] = Cache_GetFloat(i, "EntranceX");
		g_BusinessInfo[id][bEntranceY] = Cache_GetFloat(i, "EntranceY");
		g_BusinessInfo[id][bEntranceZ] = Cache_GetFloat(i, "EntranceZ");
		g_BusinessInfo[id][bExitX] = Cache_GetFloat(i, "ExitX");
		g_BusinessInfo[id][bExitY] = Cache_GetFloat(i, "ExitY");
		g_BusinessInfo[id][bExitZ] = Cache_GetFloat(i, "ExitZ");
		g_BusinessInfo[id][bBuyPrice] = Cache_GetInt(i, "BuyPrice");
		g_BusinessInfo[id][bEntranceCost] = Cache_GetInt(i, "EntranceCost");
		g_BusinessInfo[id][bCash] = Cache_GetInt(i, "Cash");
		g_BusinessInfo[id][bLocked] = Cache_GetInt(i, "Locked");
		g_BusinessInfo[id][bInterior] = Cache_GetInt(i, "Interior");
		g_BusinessInfo[id][bProducts] = Cache_GetInt(i, "Products");
		g_BusinessInfo[id][bMaxProducts] = Cache_GetInt(i, "MaxProducts");
		g_BusinessInfo[id][bMaxProducts2] = Cache_GetInt(i, "MaxProducts2");
		g_BusinessInfo[id][bPriceProd] = Cache_GetInt(i, "PriceProd");
		g_BusinessInfo[id][bClass] = Cache_GetInt(i, "Klass");
		g_BusinessInfo[id][bFarmStock] = Cache_GetInt(i, "Weed");
		g_BusinessInfo[id][bVirtual] = Cache_GetInt(i, "Virtual");
		g_BusinessInfo[id][bBarX] = Cache_GetFloat(i, "BarX");
		g_BusinessInfo[id][bBarY] = Cache_GetFloat(i, "BarY");
		g_BusinessInfo[id][bBarZ] = Cache_GetFloat(i, "BarZ");
		g_BusinessInfo[id][bCity] = Cache_GetInt(i, "Gorod");

		g_CityBusinessCount[g_BusinessInfo[id][bCity]]++;
		Business_Create(id);
	}
	print("===============================");
	print("Результат загрузки БИЗНЕСОВ:");
	printf("Найдено строк в БД:		[%i]",rows);
	printf("ID началы массива:		[%i]",g_BusinessInfo[0][bID]);
	if(id == MAX_BUSINESSES) printf("Загружены строк: [%i/%i]	[ГОТОВО]",id,MAX_BUSINESSES);
	else printf("Загружены строк: [%i/%i]	[ОШИБКА]",id,MAX_BUSINESSES);
	return 1;
}

// The daily tax. The business is taken away when there is not enough money on its account.
stock UnloadBusinessCash()
{
	for(new i = 1; i < MAX_BUSINESSES; i++)
	{
		new const owner = g_BusinessInfo[i][bOwned];
		if(owner == -1) continue;
		if(g_BusinessInfo[i][bCash] > g_BusinessInfo[i][bTakings])
		{
			Owner_Find(owner, "GetOwnerBiz", i);
			continue;
		}
		Owner_SavePayout(owner, 1, g_BusinessInfo[i][bCash] + g_BusinessInfo[i][bBuyPrice] / 2);
		Business_Release(i);
	}
	return 1;
}

// Without rows the account of the owner does not exist any more
public GetOwnerBiz(i)
{
	new rows;
	cache_get_row_count(rows);
	if(!rows)
	{
		Business_Release(i);
		return 1;
	}
	g_BusinessInfo[i][bCash] -= g_BusinessInfo[i][bTakings];
	g_FactionInfo[g_BusinessInfo[i][bCity] + 1][fTreasury] += g_BusinessInfo[i][bTakings];
	Business_SaveValue(i, "Cash", g_BusinessInfo[i][bCash]);
	return 1;
}
