#if defined _db_connection_included
	#endinput
#endif
#define _db_connection_included

new MySQL:g_sql = MYSQL_INVALID_HANDLE;

// Some inserts leave out columns that have no default value, and strict mode rejects them.
// The setting belongs to the connection and is lost when the plugin reconnects.
stock DatabaseDisableStrictMode()
{
	mysql_tquery(g_sql, "SET SESSION sql_mode=REPLACE(REPLACE(@@SESSION.sql_mode,'STRICT_TRANS_TABLES',''),'STRICT_ALL_TABLES','')", "", "");
}


stock DatabaseConnect()
{
	g_sql = mysql_connect_file("mysql.ini");

	if(g_sql == MYSQL_INVALID_HANDLE || mysql_errno(g_sql) != 0)
		print("База данных не подключена: проверьте mysql.ini");


	mysql_set_charset("cp1251", g_sql);
	mysql_tquery(g_sql, "SET NAMES 'cp1251'", "", "");
	mysql_tquery(g_sql, "SET CHARACTER SET 'cp1251'", "", "");
	DatabaseDisableStrictMode();

	new stats[LEN_MYSQL_STATS];

	mysql_stat(stats, sizeof stats, g_sql);
	print(stats);

	mysql_get_charset(stats, sizeof stats, g_sql);
	print(stats);
}
