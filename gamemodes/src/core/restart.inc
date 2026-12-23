#if defined _core_restart_included
	#endinput
#endif
#define _core_restart_included

// The restart of the server: every day at 5 o'clock and by the command /restart.

#define RESTART_HOUR 5

// Nobody can enter after this
stock Restart_KickPlayers(const reason[])
{
	SetGameModeText("ПЕРЕЗАГРУЗКА СЕРВЕРА");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"[SERVER] Внимание! Происходит перезагрузка сервера");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"[SERVER] Это займёт не более 5 минут");
	printf("ПОДГОТОВКА К ПЕРЕЗАГРУЗКЕ %02d:%02d:%02d%s", g_Tmphour, g_Tmpminute, g_Tmpsecond, reason);

	g_ServerAccess = false;
	new maxPlayers = GetMaxPlayers();
	for(new i; i < maxPlayers; i++) Kick_R(i, KICK_SILENT);
	TextDrawDestroy(g_Textdrawsite);
}

stock Restart_SaveTreasuries(first, last)
{
	for(new i = first; i <= last; i++) Faction_SaveTreasury(i);
}

stock Restart_SaveCityTaxes()
{
	for(new city; city < sizeof(g_CityHouseClassTax); city++) City_SaveTaxes(city);
}

stock Restart_SaveInventories()
{
	for(new i = 1; i != MAX_FACTIONS; i++) mysql_faction_INVENTORY_ALL(i);
	for(new i = 1; i < MAX_VEHICLES; i++)
	{
		if(!GetVehicleModel(i)) continue;
		if(g_AdminVehicle[i] == true || g_VehicleInfo[i][BASE_TYPE] != 3) continue;
		mysql_vehicle_INVENTORY_ALL(i);
	}
	for(new i = 1; i < MAX_HOUSE; i++) mysql_house_INVENTORY_ALL(i);
}

static stock Restart_PrintStats()
{
	new stats[150];
	mysql_stat(stats, sizeof(stats), g_SQL);
	print(stats);
}

static stock Restart_Warn()
{
	for(new i; i < 15; i++) SendClientMessageToAll(COLOR_WARNING,"[!] ");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"[SERVER] Внимание! Перезагрузка сервера через 3 минуты");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"[SERVER] Это займёт не более 5 минут");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"");
	SendClientMessageToAll(COLOR_NEON_STAGE_3,"");
}

// The taxes are taken a minute before the city treasuries are saved: the owners are checked in the database first
static stock Restart_TakeTaxes()
{
	mysql_tquery(g_SQL, "UPDATE members SET Online=0", "", "");
	Restart_SaveTreasuries(12, 16);
	Restart_SaveCityTaxes();
	UnloadHouseCash();
	UnloadBusinessCash();
	UnloadGasStationCash();
}

static stock Restart_Save()
{
	Restart_SaveTreasuries(1, 3);
	DestroyMenu(g_HomelessMenu);
	DestroyMenu(g_Reconmenu);
	Restart_SaveInventories();
	Restart_PrintStats();
	printf("ГОТОВ К ПЕРЕЗАГРУЗКЕ %02d:%02d:%02d", g_Tmphour, g_Tmpminute, g_Tmpsecond);
}

// Called every minute
stock Restart_Daily()
{
	if(g_Tmphour != RESTART_HOUR) return;
	switch(g_Tmpminute)
	{
		case 2: Restart_Warn();
		case 5: Restart_KickPlayers("");
		case 6: Restart_TakeTaxes();
		case 7: Restart_Save();
		case 9:
		{
			Restart_PrintStats();
			SendRconCommand("exit");
		}
	}
}
