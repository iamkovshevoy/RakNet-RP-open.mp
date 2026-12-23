#if defined _faction_faction_db_included
	#endinput
#endif
#define _faction_faction_db_included

// Loading factions and city taxes.

forward LoadFactions();
forward LoadStructure();

public LoadFactions()
{
	new rows,ll = 1;
	cache_get_row_count(rows);
	for(new z = 0; z < rows; z++)
	{
		if(rows)
		{
			g_FactionInfo[ll][fId] 			= Cache_GetInt(z, "fId");
			g_FactionInfo[ll][fTreasury]		= Cache_GetInt(z, "fObwak");
			g_FactionInfo[ll][fStatus] 		= Cache_GetInt(z, "fStatus");

			new columnName[4];
			for(new id; id <= 47;id++)
			{
				format(columnName, sizeof(columnName),"F%i",id);
				g_FactionInfo[ll][Inventory_Faction][id] = Cache_GetInt(z, columnName);

				format(columnName, sizeof(columnName),"V%i",id);
				g_FactionInfo[ll][Inventory_Faction_Value][id] = Cache_GetInt(z, columnName);
			}
			ll++;
		}
		else printf("Ошибка ФРАКЦИИ %i",z);
	}
	print("===============================");
	print("Результат загрузки ФРАКЦИЙ:");
	printf("Найдено строк в БД:		[%i]",rows);
	printf("ID началы массива:		[%i]",g_FactionInfo[0][fId]);
	if(ll == MAX_FACTIONS) printf("Загружены строк: [%i/%i]	[ГОТОВО]",ll,MAX_FACTIONS);
	else printf("Загружены строк: [%i/%i]	[ОШИБКА]",ll,MAX_FACTIONS);
	return 1;
}

public LoadStructure()
{
	new rows, column[9];
	cache_get_row_count(rows);
	for(new city; city < sizeof(g_CityHouseClassTax); city++)
	{
		for(new tax; tax < sizeof(g_CityHouseClassTax[]); tax++)
		{
			format(column, sizeof(column), "nalog_%i", tax);
			if(city < rows) g_CityHouseClassTax[city][tax] = Cache_GetInt(city, column);
			if(!(HOUSE_CLASS_TAX_MIN[tax] <= g_CityHouseClassTax[city][tax] <= HOUSE_CLASS_TAX_MAX[tax])) g_CityHouseClassTax[city][tax] = HOUSE_CLASS_TAX_MIN[tax];
		}
	}

	// They take the taxes from here
	print("===============================");
	mysql_tquery(g_SQL, "SELECT * FROM house", "LoadHouse", "");
	mysql_tquery(g_SQL, "SELECT * FROM bizzes", "LoadBusinesses", "");
	mysql_tquery(g_SQL, "SELECT * FROM bizzes_zapravki", "LoadGasStations", "");
	return 1;
}

stock Faction_SaveTreasury(factionid)
{
	new query[65];
	format(query, sizeof(query), "UPDATE frac_info SET fObwak=%i WHERE fId=%i", g_FactionInfo[factionid][fTreasury], g_FactionInfo[factionid][fId]);
	mysql_tquery(g_SQL, query, "", "");
}

stock City_SaveTaxes(city)
{
	new query[400] = "UPDATE `urban_structure` SET ", column[26];
	for(new i; i < sizeof(g_CityHouseClassTax[]); i++)
	{
		format(column, sizeof(column), "%s`nalog_%i`=%i", i ? "," : "", i, g_CityHouseClassTax[city][i]);
		strcat(query, column);
	}
	format(column, sizeof(column), " WHERE `id`=%i", city + 1);
	strcat(query, column);
	mysql_tquery(g_SQL, query, "", "");
}
