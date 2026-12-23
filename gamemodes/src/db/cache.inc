#if defined _db_cache_included
	#endinput
#endif
#define _db_cache_included

// Cache_GetInt reads an integer column of the active cache and returns it, or 0 when it is NULL or missing.
stock Cache_GetInt(row, const column[])
{
	new value;
	cache_get_value_name_int(row, column, value);
	return value;
}

// Cache_GetFloat reads a float column of the active cache and returns it, or 0.0 when it is NULL or missing.
stock Float:Cache_GetFloat(row, const column[])
{
	new Float:value;
	cache_get_value_name_float(row, column, value);
	return value;
}
