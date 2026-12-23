#if defined _db_connection_included
	#endinput
#endif
#define _db_connection_included

new MySQL:g_SQL = MYSQL_INVALID_HANDLE;

// Some inserts leave out columns that have no default value, and strict mode rejects them.
// The setting belongs to the connection and is lost when the plugin reconnects.
stock Database_DisableStrictMode()
{
	mysql_tquery(g_SQL, "SET SESSION sql_mode=REPLACE(REPLACE(@@SESSION.sql_mode,'STRICT_TRANS_TABLES',''),'STRICT_ALL_TABLES','')", "", "");
}

stock Database_Connect()
{
	g_SQL = mysql_connect_file("mysql.ini");
	if(g_SQL == MYSQL_INVALID_HANDLE || mysql_errno(g_SQL) != 0) print("База данных не подключена: проверьте mysql.ini");

	mysql_set_charset("cp1251", g_SQL);
	mysql_tquery(g_SQL, "SET NAMES 'cp1251'", "", "");
	mysql_tquery(g_SQL, "SET CHARACTER SET 'cp1251'", "", "");
	Database_DisableStrictMode();

	new stats[150];
	mysql_stat(stats, sizeof(stats), g_SQL);
	print(stats);

	mysql_get_charset(stats, sizeof(stats), g_SQL);
	print(stats);
}
