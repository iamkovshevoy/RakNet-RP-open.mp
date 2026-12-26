#if defined _faction_faction_db_included
	#endinput
#endif
#define _faction_faction_db_included

// Loading factions and city taxes.

const LEN_TAX_COLUMN = 32; // , `nalog_14` = '-2147483648'

forward OnFactionsLoaded();
forward OnCityStructureLoaded();

public OnFactionsLoaded()
{
	new
		rows = cache_num_rows(),
		ll = 1;

	for(new z = 0; z < rows; z++)
	{
		if(rows > 0)
		{
			g_faction_info[ll][fi_id] = CacheGetInt(z, "fId");
			g_faction_info[ll][fi_treasury] = CacheGetInt(z, "fObwak");
			g_faction_info[ll][fi_status] = CacheGetInt(z, "fStatus");

			new field_name[4];

			for(new id = 0; id < INV_CELLS; id++)
			{
				format(field_name, sizeof field_name, "F%i", id);
				g_faction_info[ll][fi_items][id] = CacheGetInt(z, field_name);

				format(field_name, sizeof field_name, "V%i", id);
				g_faction_info[ll][fi_amounts][id] = CacheGetInt(z, field_name);
			}


			ll++;
		}
		else
			printf("Ошибка ФРАКЦИИ %i", z);
	}


	print("===============================");
	print("Результат загрузки ФРАКЦИЙ:");
	printf("Найдено строк в БД:		[%i]", rows);
	printf("Начальный ID массива:		[%i]", g_faction_info[0][fi_id]);

	if(ll == MAX_FACTIONS)
		printf("Загружено строк: [%i/%i]	[ГОТОВО]", ll, MAX_FACTIONS);
	else
		printf("Загружено строк: [%i/%i]	[ОШИБКА]", ll, MAX_FACTIONS);


	return 1;
}


public OnCityStructureLoaded()
{
	new
		rows = cache_num_rows(),
		column[9];

	for(new city = 0; city < sizeof g_city_house_class_tax; city++)
	{
		for(new tax = 0; tax < sizeof g_city_house_class_tax[]; tax++)
		{
			format(column, sizeof column, "nalog_%i", tax);

			if(city < rows)
				g_city_house_class_tax[city][tax] = CacheGetInt(city, column);


			if(!(HOUSE_CLASS_TAX_MIN[tax] <= g_city_house_class_tax[city][tax] <= HOUSE_CLASS_TAX_MAX[tax]))
				g_city_house_class_tax[city][tax] = HOUSE_CLASS_TAX_MIN[tax];
		}
	}


	// They take the taxes from here
	print("===============================");
	mysql_tquery(g_sql, "SELECT * FROM `"TBL_HOUSE"`", "OnHousesLoaded", "");
	mysql_tquery(g_sql, "SELECT * FROM `"TBL_BIZZES"`", "OnBusinessesLoaded", "");
	mysql_tquery(g_sql, "SELECT * FROM `"TBL_BIZZES_ZAPRAVKI"`", "OnGasStationsLoaded", "");


	return 1;
}


stock FactionSaveTreasury(factionid)
{
	new query[79];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_FRAC_INFO"` SET `fObwak` = '%i' WHERE `fId` = '%i'",
		g_faction_info[factionid][fi_treasury],
		g_faction_info[factionid][fi_id]
	);
	mysql_tquery(g_sql, query, "", "");
}


stock CitySaveTaxes(city)
{
	new
		query[560] = "UPDATE `"TBL_URBAN_STRUCTURE"` SET ",
		column[LEN_TAX_COLUMN];

	for(new i = 0; i < sizeof g_city_house_class_tax[]; i++)
	{
		format(column, sizeof column, "%s`nalog_%i` = '%i'", i ? ", " : "", i, g_city_house_class_tax[city][i]);
		strcat(query, column);
	}


	format(column, sizeof column, " WHERE `id` = '%i'", city + 1);
	strcat(query, column);
	mysql_tquery(g_sql, query, "", "");
}
