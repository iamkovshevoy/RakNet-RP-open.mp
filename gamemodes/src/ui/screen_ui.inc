#if defined _ui_screen_ui_included
	#endinput
#endif
#define _ui_screen_ui_included

// The textdraws of the screen: the message box, the speedometer, the cargo menu and the admin panel.

forward HideMessageTD(playerid); // Timer

const MESSAGE_TIME = 2000; // ms

enum ScreenPartEnum
{
	spId, // index in the array of the textdraws. The rows are created from top to bottom, the later ones lie above
	Float:spX,
	Float:spY,
	spText[24],
	TEXT_DRAW_FONT:spFont,
	TEXT_DRAW_ALIGN:spAlign, // 0 - not set
	Float:spLetterX,
	Float:spLetterY,
	Float:spSizeX, // both sizes are 0.0 - not set
	Float:spSizeY,
	spColour,
	spBackground,
	spBox, // 0 - without a box
	spOutline,
	spShadow,
	bool:spSelectable
}

// g_GuiAdminmenu
static const ADMIN_PANEL[1][ScreenPartEnum] =
{
	{0, 475.0, 210.0, "_", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_LEFT, 0.3, 1.22, 600.0, 180.0, COLOR_WHITE, COLOR_BLACK, COLOR_BLACK, 1, 2, false}
};

// g_GuiInfobox: the frame, the picture and the text
static const MESSAGE_BOX[3][ScreenPartEnum] =
{
	{0, 346.333343, 397.648071, "usebox", TEXT_DRAW_FONT_0, TEXT_DRAW_ALIGN_LEFT, 0.0, 5.200205, 289.999847, 0.0, BOX_COLOR_GLOBAL, BOX_COLOR_GLOBAL, BOX_COLOR_GLOBAL, 0, 0, false},
	{1, 294.333312, 400.71112, "_", TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_LEFT, 0.0, 0.0, 48.00003, 31.940734, COLOR_WHITE, BOX_COLOR_GLOBAL_2, 0, 0, 0, false},
	{2, 320.000183, 438.874053, "_", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.161666, 0.857481, -12.333333, 651.674377, -1, 51, BOX_COLOR_GLOBAL_2, 0, 0, false}
};

// g_GuiSpeedometer: 1 is the speed, 4 the fuel, 6 the picture of the vehicle
static const SPEEDOMETER[15][ScreenPartEnum] =
{
	{0, 549.0, 355.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, -0.490001, 7.399999, 47.0, -124.0, -1, 255, 927086657, 0, 1, false},
	{1, 552.0, 368.0, "0", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:0, 0.5, 2.4, 0.0, 0.0, -1, 255, 0, 0, 0, false},
	{2, 565.0, 363.0, "km/h", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:0, 0.4, 1.0, 0.0, 0.0, -1, 255, 0, 0, 0, false},
	{3, 542.0, 423.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.559999, -7.599999, 492.0, 0.0, -1, 255, 2122219134, 0, 1, false},
	{4, 551.0, 404.0, "0", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:0, 0.5, 1.0, 0.0, 0.0, -1, 255, 0, 0, 0, false},
	{5, 565.0, 392.0, "Fuel", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN:0, 0.4, 1.0, 0.0, 0.0, -1, 255, 0, 0, 0, false},
	{6, 482.0, 362.0, "_", TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN:0, 0.48, 1.12, 62.0, 54.0, 0xFFFFFFFF, 0x00000000, 0, 0, 0, false},
	{7, 532.0, 356.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.6, -0.099999, 494.0, -3.0, -1, 255, -1, 0, 1, false},
	{8, 493.0, 372.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 0.4, 493.0, -3.0, -1, 255, -1, 0, 1, false},
	{9, 493.0, 400.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 0.4, 493.0, -3.0, -1, 255, -1, 0, 1, false},
	{10, 533.0, 400.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 0.4, 533.0, -3.0, -1, 255, -1, 0, 1, false},
	{11, 533.0, 372.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 0.4, 533.0, -3.0, -1, 255, -1, 0, 1, false},
	{12, 499.0, 422.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, -0.199999, 527.0, -3.0, -1, 255, -1, 0, 1, false},
	{13, 500.0, 378.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 2.2, 493.0, -3.0, -1, 255, -1, 0, 1, false},
	{14, 533.0, 378.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN:0, 0.57, 2.2, 526.0, -3.0, -1, 255, -1, 0, 1, false}
};

// g_GuiLoadmenu, see CARGO_TD_* in cargo_menu.inc
static const CARGO_MENU[12][ScreenPartEnum] =
{
	{0, 549.0, 266.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.5, 9.499999, 0.0, -124.0, -1, 255, 927086657, 0, 1, false},
	{9, 549.0, 271.0, "_", TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.5, 5.199999, 20.0, 66.0, -1, 255, BOX_COLOR_GLOBAL, 0, 1, false},
	{1, 534.0, 276.0, "_", TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.35, 2.299999, 30.0, 25.0, -1, BOX_BACKGROUND_COLOR, 0, 0, 1, false},
	{2, 572.0, 275.0, "+", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.35, 1.099998, 10.0, 11.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{3, 526.0, 275.0, "-", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.35, 1.099998, 10.0, 11.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{4, 549.0, 323.0, "BUY", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.099999, 8.0, 66.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{5, 572.0, 289.0, ">", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.35, 1.099998, 10.0, 11.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{6, 526.0, 289.0, "<", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.35, 1.099998, 10.0, 11.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{7, 549.0, 338.0, "CANCEL", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.099999, 9.0, 66.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{8, 548.0, 301.0, "amount: 0~n~price: 0$", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.2, 0.899998, 0.0, 0.0, -1, 255, 0, 0, 0, false},
	{10, 579.0, 251.0, "UNLOAD", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.199999, 8.0, 55.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{11, 518.0, 251.0, "LOAD", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.199999, 8.0, 55.0, -1, 255, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true}
};

static stock PlayerText:Screen_CreatePart(playerid, const part[ScreenPartEnum])
{
	new PlayerText:textdraw = CreatePlayerTextDraw(playerid, part[spX], part[spY], "%s", part[spText]);
	PlayerTextDrawFont(playerid, textdraw, part[spFont]);
	if(part[spAlign] != TEXT_DRAW_ALIGN:0) PlayerTextDrawAlignment(playerid, textdraw, part[spAlign]);
	PlayerTextDrawLetterSize(playerid, textdraw, part[spLetterX], part[spLetterY]);
	if(part[spSizeX] != 0.0 || part[spSizeY] != 0.0) PlayerTextDrawTextSize(playerid, textdraw, part[spSizeX], part[spSizeY]);
	PlayerTextDrawColour(playerid, textdraw, part[spColour]);
	PlayerTextDrawBackgroundColour(playerid, textdraw, part[spBackground]);
	if(part[spBox] != 0)
	{
		PlayerTextDrawUseBox(playerid, textdraw, true);
		PlayerTextDrawBoxColour(playerid, textdraw, part[spBox]);
	}
	PlayerTextDrawSetOutline(playerid, textdraw, part[spOutline]);
	PlayerTextDrawSetShadow(playerid, textdraw, part[spShadow]);
	PlayerTextDrawSetProportional(playerid, textdraw, true);
	PlayerTextDrawSetSelectable(playerid, textdraw, part[spSelectable]);
	return textdraw;
}

// Creates the textdraws once for a player.
stock Load_All_TD(playerid)
{
	if(GetPVarInt(playerid, "LoadAllTD") != 0) return;
	SetPVarInt(playerid, "LoadAllTD", 1);

	g_GuiAdminmenu[playerid] = Screen_CreatePart(playerid, ADMIN_PANEL[0]);
	for(new i; i < sizeof(MESSAGE_BOX); i++) g_GuiInfobox[playerid][MESSAGE_BOX[i][spId]] = Screen_CreatePart(playerid, MESSAGE_BOX[i]);

	Speedometer_Reset(playerid);
	for(new i; i < sizeof(SPEEDOMETER); i++) g_GuiSpeedometer[playerid][SPEEDOMETER[i][spId]] = Screen_CreatePart(playerid, SPEEDOMETER[i]);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiSpeedometer[playerid][6], -90.0, 0.0, 180.0, 0.8);
	PlayerTextDrawSetPreviewModel(playerid, g_GuiSpeedometer[playerid][6], 411);

	for(new i; i < sizeof(CARGO_MENU); i++) g_GuiLoadmenu[playerid][CARGO_MENU[i][spId]] = Screen_CreatePart(playerid, CARGO_MENU[i]);

	Auth_CreateKeypad(playerid);
	Target_CreatePanel(playerid);
}

static stock Message_StartTimer(playerid)
{
	Timer_Stop(g_MessageTimer[playerid]);
	g_MessageTimer[playerid] = SetTimerEx("HideMessageTD", MESSAGE_TIME, false, "i", playerid);
}

static stock Message_SetItem(playerid, item)
{
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInfobox[playerid][1], ITEM_INFO[item][Objectid]);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInfobox[playerid][1], ITEM_INFO[item][coords_x], ITEM_INFO[item][coords_y], ITEM_INFO[item][coords_z], ITEM_INFO[item][coords_r]);
}

static stock bool:Message_IsPriceItem(item)
{
	switch(item)
	{
		case 505, 593, 595 .. 598: return true;
	}
	return false;
}

// The player has got an item: its picture and the amount
static stock Message_ShowGift(playerid, const text[], item, value)
{
	PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
	if(g_Shower[playerid] != 0) return; // the inventory is open

	Message_SetItem(playerid, item);
	if(value != 0 || ITEM_INFO[item][itemType] != 1)
	{
		new amount[12];
		if(Message_IsPriceItem(item)) format(amount, sizeof(amount), "%i$", value);
		else format(amount, 7, "%s%i", text, value);
		PlayerTextDrawSetString(playerid, g_GuiInfobox[playerid][2], "%s", amount);
		PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][2]);
	}
	PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][0]);
	PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][1]);
	Message_StartTimer(playerid);
}

// style: 0 - a text, 1 - a new item and its amount, 2 - a text with the picture of an item
stock ShowMessageTD(playerid,const text[],style,item = 0,value = 0)
{
	if(style == 1)
	{
		Message_ShowGift(playerid, text, item, value);
		return 1;
	}
	if(style != 0 && style != 2) return 1;

	if(style == 2)
	{
		Message_SetItem(playerid, item);
		PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][0]);
		PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][1]);
	}
	PlayerTextDrawSetString(playerid, g_GuiInfobox[playerid][2], "%s", text);
	if(g_MessageTimer[playerid] == -1) PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][2]);
	Message_StartTimer(playerid);
	return 1;
}

public HideMessageTD(playerid)
{
	if(g_MessageTimer[playerid] > -1)
	{
		PlayerTextDrawHide(playerid, g_GuiInfobox[playerid][0]);
		PlayerTextDrawHide(playerid, g_GuiInfobox[playerid][1]);
		PlayerTextDrawHide(playerid, g_GuiInfobox[playerid][2]);
		g_MessageTimer[playerid] = -1;
	}
	return 1;
}
