#if defined _db_cache_included
	#endinput
#endif
#define _db_cache_included

// CacheGetInt reads an integer column of the active cache and returns it, or 0 when it is NULL or missing.
stock CacheGetInt(row, const column[])
{
	new value;

	cache_get_value_name_int(row, column, value);

	return value;
}


// CacheGetFloat reads a float column of the active cache and returns it, or 0.0 when it is NULL or missing.
stock Float:CacheGetFloat(row, const column[])
{
	new Float:value;

	cache_get_value_name_float(row, column, value);

	return value;
}
