#if defined _core_startup_included
	#endinput
#endif
#define _core_startup_included

// Steps of OnGameModeInit that belong to no single system.

// Nothing has an owner until the database answers.
stock Startup_ResetOwners()
{
	for(new v = 1; v < MAX_VEHICLES; v++)
	{
		g_DriverVehicle[v] = g_DriverVehicleOld[v] = g_VehicleInfo[v][Owned] = g_VehicleInfo[v][BASE_TYPE] = -1;
	}
	for(new h = 1; h < MAX_HOUSE; h++) g_HouseInfo[h][hOwned] = -1;
	for(new b = 1; b < MAX_BUSINESSES; b++) g_BusinessInfo[b][bOwned] = -1;
	for(new station = 1; station < MAX_GAS_STATIONS; station++) g_GasStationInfo[station][b2Owned] = -1;
}

// Skins that the clothes shops sell: not for factions, grouped by class and sex.
stock Startup_FillSkinShops()
{
	for(new skin; skin < sizeof(SKIN_DATA); skin++)
	{
		new class = SKIN_DATA[skin][sClass];
		if(SKIN_DATA[skin][sFaction] != 0 || !(0 <= class < sizeof(g_SkinShopListM))) continue;

		if(SKIN_DATA[skin][sSex] == 1)
		{
			if(g_SkinShopCountM[class] < sizeof(g_SkinShopListM[])) g_SkinShopListM[class][g_SkinShopCountM[class]++] = skin;
		}
		else if(SKIN_DATA[skin][sSex] == 0)
		{
			if(g_SkinShopCountF[class] < sizeof(g_SkinShopListF[])) g_SkinShopListF[class][g_SkinShopCountF[class]++] = skin;
		}
	}
}

stock Startup_SetServerRules()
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

stock Startup_CreateMenus()
{
	g_HomelessMenu = CreateMenu("RakNet", 1, 50.0, 160.0, 90.0);
	AddMenuItem(g_HomelessMenu ,0,"> Next >");
	AddMenuItem(g_HomelessMenu ,0,"< Back <");
	AddMenuItem(g_HomelessMenu ,0,"Save");

	g_Reconmenu = CreateMenu("rm", 1, 0.0, 180.0, 87.0);
	AddMenuItem(g_Reconmenu,0,">> Next");
	AddMenuItem(g_Reconmenu,0,"<< Back");
	AddMenuItem(g_Reconmenu,0,"Update");
	AddMenuItem(g_Reconmenu,0,"Stats");
	AddMenuItem(g_Reconmenu,0,"Freeze");
	AddMenuItem(g_Reconmenu,0,"GMtest");
	AddMenuItem(g_Reconmenu,0,"Slap");
	AddMenuItem(g_Reconmenu,0,"Re Off");
}

stock Startup_CreateSiteTextdraw()
{
	g_Textdrawsite = TextDrawCreate(577.000000, 7.000000, "RAKNET.RU");
	TextDrawAlignment(g_Textdrawsite, TEXT_DRAW_ALIGN_CENTER);
	TextDrawBackgroundColour(g_Textdrawsite, COLOR_NEON_STAGE_3);
	TextDrawFont(g_Textdrawsite, TEXT_DRAW_FONT_2);
	TextDrawLetterSize(g_Textdrawsite, 0.250000, 1.400000);
	TextDrawColour(g_Textdrawsite, COLOR_NEON_STAGE_3);
	TextDrawSetOutline(g_Textdrawsite, 0);
	TextDrawSetProportional(g_Textdrawsite, true);
	TextDrawSetShadow(g_Textdrawsite, 0);
}

stock Startup_ResetPlayers()
{
	new maxplayers = GetMaxPlayers();
	for(new playerid; playerid < maxplayers; playerid++)
	{
		Player_Reset(playerid);
		Target_InitPanel(playerid);
		Auth_InitKeypad(playerid);
		g_GuiAdminmenu[playerid] = PlayerText:INVALID_TEXT_DRAW;
		for(new i; i < sizeof(g_GuiInfobox[]); i++) g_GuiInfobox[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
		for(new i; i < sizeof(g_GuiSpeedometer[]); i++) g_GuiSpeedometer[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
		for(new i; i < sizeof(g_GuiLoadmenu[]); i++) g_GuiLoadmenu[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
		for(new i; i < sizeof(g_GuiInventory[]); i++) g_GuiInventory[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
	}
	Iter_Init(g_OnPlayersStream);
}

// Timer_Unix runs the hours and the minutes when they begin on the clock: the first ones are the next hour and the next minute.
stock Startup_StartTimers()
{
	Timer_Stop(g_TimerMover);
	g_TimerMover = SetTimer("Timer_Mover", 125, true);
	Timer_Stop(g_TimerAnticheat);
	g_TimerAnticheat = SetTimer("Timer_Anticheat", 125, true);

	g_Unix = gettime(g_Tmphour, g_Tmpminute, g_Tmpsecond);
	g_UnixSec = g_Unix - g_Tmpminute * 60 - g_Tmpsecond;
	g_UnixMin = g_Unix - g_Tmpsecond + 60;
	g_UnixHour = g_UnixSec + 3600;

	Timer_Stop(g_TimersUnix);
	g_TimersUnix = SetTimer("Timer_Unix", 125, true);
}
