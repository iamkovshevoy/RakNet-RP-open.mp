#if defined _core_restart_included
	#endinput
#endif
#define _core_restart_included

// The restart of the server: every day at 5 o'clock and by the command /restart.

const RESTART_HOUR = 5;

// Nobody can enter after this
stock RestartKickPlayers(const reason[])
{
	SetGameModeText("ПЕРЕЗАГРУЗКА СЕРВЕРА");
	SendClientMessageToAll(COLOR_DANGER, "[SERVER] Внимание! Происходит перезагрузка сервера");
	SendClientMessageToAll(COLOR_DANGER, "[SERVER] Это займёт не более 5 минут");
	printf("ПОДГОТОВКА К ПЕРЕЗАГРУЗКЕ %02d:%02d:%02d%s", g_hour, g_minute, g_second, reason);

	g_server_access = false;

	new max_players = GetMaxPlayers();

	for(new i = 0; i < max_players; i++)
		KickPlayer(i, KICK_SILENT);


	TextDrawDestroy(g_site_textdraw);
}


stock RestartSaveTreasuries(first, last)
{
	for(new i = first; i <= last; i++)
		FactionSaveTreasury(i);
}


stock RestartSaveCityTaxes()
{
	for(new city = 0; city < sizeof g_city_house_class_tax; city++)
		CitySaveTaxes(city);
}


stock RestartSaveInventories()
{
	for(new i = 1; i != MAX_FACTIONS; i++)
		InventorySaveFaction(i);


	for(new i = 1; i < MAX_VEHICLES; i++)
	{
		if(!GetVehicleModel(i))
			continue;


		if(g_admin_vehicle[i] == true)
			continue;


		if(g_vehicle_info[i][vi_base_type] != 3)
			continue;


		InventorySaveVehicle(i);
	}


	for(new i = 1; i < MAX_HOUSE; i++)
		InventorySaveHouse(i);
}


static stock RestartPrintStats()
{
	new stats[LEN_MYSQL_STATS];

	mysql_stat(stats, sizeof stats, g_sql);
	print(stats);
}


static stock RestartWarn()
{
	for(new i = 0; i < 15; i++)
		SendClientMessageToAll(COLOR_WARNING, "[!] ");


	SendClientMessageToAll(COLOR_DANGER, "[SERVER] Внимание! Перезагрузка сервера через 3 минуты");
	SendClientMessageToAll(COLOR_DANGER, "[SERVER] Это займёт не более 5 минут");
	SendClientMessageToAll(COLOR_DANGER, "");
	SendClientMessageToAll(COLOR_DANGER, "");
}


// The taxes are taken a minute before the city treasuries are saved: the owners are checked in the database first
static stock RestartTakeTaxes()
{
	mysql_tquery(g_sql, "UPDATE `"TBL_MEMBERS"` SET `Online` = '0'", "", "");
	RestartSaveTreasuries(12, 16);
	RestartSaveCityTaxes();
	UnloadHouseCash();
	UnloadBusinessCash();
	UnloadGasStationCash();
}


static stock RestartSave()
{
	RestartSaveTreasuries(1, 3);
	DestroyMenu(g_homeless_menu);
	DestroyMenu(g_recon_menu);
	RestartSaveInventories();
	RestartPrintStats();
	printf("ГОТОВ К ПЕРЕЗАГРУЗКЕ %02d:%02d:%02d", g_hour, g_minute, g_second);
}


// Called every minute
stock RestartDaily()
{
	if(g_hour != RESTART_HOUR)
		return;


	switch(g_minute)
	{
		case 2:
			RestartWarn();

		case 5:
			RestartKickPlayers("");

		case 6:
			RestartTakeTaxes();

		case 7:
			RestartSave();

		case 9:
		{
			RestartPrintStats();
			SendRconCommand("exit");
		}
	}
}
