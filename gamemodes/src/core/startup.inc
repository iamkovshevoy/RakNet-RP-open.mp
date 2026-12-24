#if defined _core_startup_included
	#endinput
#endif
#define _core_startup_included

// Steps of OnGameModeInit that belong to no single system.

// Nothing has an owner until the database answers.
stock StartupResetOwners()
{
	for(new v = 1; v < MAX_VEHICLES; v++)
		g_driver_vehicle[v] = g_driver_vehicle_old[v] = g_vehicle_info[v][vi_owned] = g_vehicle_info[v][vi_base_type] = -1;


	for(new h = 1; h < MAX_HOUSE; h++)
		g_house_info[h][hi_owned] = -1;


	for(new b = 1; b < MAX_BUSINESSES; b++)
		g_business_info[b][bi_owned] = -1;


	for(new station = 1; station < MAX_GAS_STATIONS; station++)
		g_gas_station_info[station][gs_owned] = -1;
}


// Skins that the clothes shops sell: not for factions, grouped by class and sex.
stock StartupFillSkinShops()
{
	for(new skin = 0; skin < sizeof SKIN_DATA; skin++)
	{
		new class = SKIN_DATA[skin][sk_class];

		if(SKIN_DATA[skin][sk_faction] != 0)
			continue;


		if(!(0 <= class < sizeof g_skin_shop_list_m))
			continue;


		if(SKIN_DATA[skin][sk_sex] == 1)
		{
			if(g_skin_shop_count_m[class] < sizeof g_skin_shop_list_m[])
				g_skin_shop_list_m[class][g_skin_shop_count_m[class]++] = skin;
		}

		else if(SKIN_DATA[skin][sk_sex] == 0)
		{
			if(g_skin_shop_count_f[class] < sizeof g_skin_shop_list_f[])
				g_skin_shop_list_f[class][g_skin_shop_count_f[class]++] = skin;
		}
	}
}


stock StartupSetServerRules()
{
	ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
	LimitGlobalChatRadius(0.0);
	LimitPlayerMarkerRadius(0.0);
	SendRconCommand("sleep 1");
	SetGameModeText("Raknet RP");
	ShowNameTags(true);
	SetNameTagDrawDistance(RADIUS_TAG);
	DisableInteriorEnterExits();
	EnableStuntBonusForAll(false);
	ManualVehicleEngineAndLights();
}


stock StartupCreateMenus()
{
	g_homeless_menu = CreateMenu("RakNet", 1, 50.0, 160.0, 90.0);
	AddMenuItem(g_homeless_menu, 0, "> Next >");
	AddMenuItem(g_homeless_menu, 0, "< Back <");
	AddMenuItem(g_homeless_menu, 0, "Save");

	g_recon_menu = CreateMenu("rm", 1, 0.0, 180.0, 87.0);
	AddMenuItem(g_recon_menu, 0, ">> Next");
	AddMenuItem(g_recon_menu, 0, "<< Back");
	AddMenuItem(g_recon_menu, 0, "Update");
	AddMenuItem(g_recon_menu, 0, "Stats");
	AddMenuItem(g_recon_menu, 0, "Freeze");
	AddMenuItem(g_recon_menu, 0, "GMtest");
	AddMenuItem(g_recon_menu, 0, "Slap");
	AddMenuItem(g_recon_menu, 0, "Re Off");
}


stock StartupCreateSiteTextdraw()
{
	g_site_textdraw = TextDrawCreate(577.000000, 7.000000, "RAKNET.RU");
	TextDrawAlignment(g_site_textdraw, TEXT_DRAW_ALIGN_CENTER);
	TextDrawBackgroundColour(g_site_textdraw, COLOR_DANGER);
	TextDrawFont(g_site_textdraw, TEXT_DRAW_FONT_2);
	TextDrawLetterSize(g_site_textdraw, 0.250000, 1.400000);
	TextDrawColour(g_site_textdraw, COLOR_DANGER);
	TextDrawSetOutline(g_site_textdraw, 0);
	TextDrawSetProportional(g_site_textdraw, true);
	TextDrawSetShadow(g_site_textdraw, 0);
}


stock StartupResetPlayers()
{
	new maxplayers = GetMaxPlayers();

	for(new playerid = 0; playerid < maxplayers; playerid++)
	{
		PlayerReset(playerid);
		TargetInitPanel(playerid);
		AuthInitKeypad(playerid);
		g_gui_admin_menu[playerid] = PlayerText:INVALID_TEXT_DRAW;

		for(new i = 0; i < sizeof g_gui_infobox[]; i++)
			g_gui_infobox[playerid][i] = PlayerText:INVALID_TEXT_DRAW;


		for(new i = 0; i < sizeof g_gui_speedometer[]; i++)
			g_gui_speedometer[playerid][i] = PlayerText:INVALID_TEXT_DRAW;


		for(new i = 0; i < sizeof g_gui_loadmenu[]; i++)
			g_gui_loadmenu[playerid][i] = PlayerText:INVALID_TEXT_DRAW;


		for(new i = 0; i < sizeof g_gui_inventory[]; i++)
			g_gui_inventory[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
	}


	Iter_Init(g_streamed_players);
}


// UnixTimer runs the hours and the minutes when they begin on the clock: the first ones are the next hour and the next minute.
stock StartupStartTimers()
{
	TimerStop(g_timer_mover);
	g_timer_mover = SetTimer("MoverTimer", 125, true);
	TimerStop(g_timer_anticheat);
	g_timer_anticheat = SetTimer("AnticheatTimer", 125, true);

	g_unix = gettime(g_hour, g_minute, g_second);
	g_unix_sec = g_unix - g_minute * 60 - g_second;
	g_unix_min = g_unix - g_second + 60;
	g_unix_hour = g_unix_sec + 3600;

	TimerStop(g_timers_unix);
	g_timers_unix = SetTimer("UnixTimer", 125, true);
}
