#if defined _ui_screen_ui_included
	#endinput
#endif
#define _ui_screen_ui_included

// The textdraws of the screen: the message box, the speedometer, the cargo menu and the admin panel.

const LEN_SCREEN_TEXT = 24;

forward HideMessageTextdraw(playerid); // Timer

const MESSAGE_TIME = 2000; // ms

static enum E_SCREEN_PART
{
	scp_id, // index in the array of the textdraws. The rows are created from top to bottom, the later ones lie above
	Float:scp_x,
	Float:scp_y,
	scp_text[LEN_SCREEN_TEXT],
	TEXT_DRAW_FONT:scp_font,
	TEXT_DRAW_ALIGN:scp_align, // 0 - not set
	Float:scp_letter_x,
	Float:scp_letter_y,
	Float:scp_size_x, // both sizes are 0.0 - not set
	Float:scp_size_y,
	scp_colour,
	scp_background,
	scp_box, // 0 - without a box
	scp_outline,
	scp_shadow,
	bool:scp_selectable
}

// g_gui_admin_menu
static const ADMIN_PANEL[][E_SCREEN_PART] =
{
	{0, 475.0, 210.0, "_", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_LEFT, 0.3, 1.22, 600.0, 180.0, COLOR_WHITE, COLOR_BLACK, COLOR_BLACK, 1, 2, false}
};

// g_gui_infobox: the frame, the picture and the text
static const MESSAGE_BOX[MAX_INFOBOX_TD][E_SCREEN_PART] =
{
	{0, 346.333343, 397.648071, "usebox", TEXT_DRAW_FONT_0, TEXT_DRAW_ALIGN_LEFT, 0.0, 5.200205, 289.999847, 0.0, BOX_COLOR_GLOBAL, BOX_COLOR_GLOBAL, BOX_COLOR_GLOBAL, 0, 0, false},
	{1, 294.333312, 400.71112, "_", TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_LEFT, 0.0, 0.0, 48.00003, 31.940734, COLOR_WHITE, BOX_COLOR_GLOBAL_2, 0, 0, 0, false},
	{2, 320.000183, 438.874053, "_", TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.161666, 0.857481, -12.333333, 651.674377, -1, 51, BOX_COLOR_GLOBAL_2, 0, 0, false}
};

// g_gui_speedometer: 1 is the speed, 4 the fuel, 6 the picture of the vehicle
static const SPEEDOMETER[MAX_SPEEDOMETER_TD][E_SCREEN_PART] =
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

// g_gui_loadmenu, see CARGO_TD_* in cargo_menu.inc
static const CARGO_MENU[MAX_LOADMENU_TD][E_SCREEN_PART] =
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

static stock PlayerText:ScreenCreatePart(playerid, const part[E_SCREEN_PART])
{
	new PlayerText:textdraw = CreatePlayerTextDraw(playerid, part[scp_x], part[scp_y], "%s", part[scp_text]);

	PlayerTextDrawFont(playerid, textdraw, part[scp_font]);

	if(part[scp_align] != TEXT_DRAW_ALIGN:0)
		PlayerTextDrawAlignment(playerid, textdraw, part[scp_align]);


	PlayerTextDrawLetterSize(playerid, textdraw, part[scp_letter_x], part[scp_letter_y]);

	if(part[scp_size_x] != 0.0 || part[scp_size_y] != 0.0)
		PlayerTextDrawTextSize(playerid, textdraw, part[scp_size_x], part[scp_size_y]);


	PlayerTextDrawColour(playerid, textdraw, part[scp_colour]);
	PlayerTextDrawBackgroundColour(playerid, textdraw, part[scp_background]);

	if(part[scp_box] != 0)
	{
		PlayerTextDrawUseBox(playerid, textdraw, true);
		PlayerTextDrawBoxColour(playerid, textdraw, part[scp_box]);
	}


	PlayerTextDrawSetOutline(playerid, textdraw, part[scp_outline]);
	PlayerTextDrawSetShadow(playerid, textdraw, part[scp_shadow]);
	PlayerTextDrawSetProportional(playerid, textdraw, true);
	PlayerTextDrawSetSelectable(playerid, textdraw, part[scp_selectable]);


	return textdraw;
}


// Creates the textdraws once for a player.
stock ScreenCreateTextdraws(playerid)
{
	if(g_player_temp[playerid][pt_has_screen])
		return;


	g_player_temp[playerid][pt_has_screen] = true;

	g_gui_admin_menu[playerid] = ScreenCreatePart(playerid, ADMIN_PANEL[0]);

	for(new i = 0; i < sizeof MESSAGE_BOX; i++)
		g_gui_infobox[playerid][MESSAGE_BOX[i][scp_id]] = ScreenCreatePart(playerid, MESSAGE_BOX[i]);


	SpeedometerReset(playerid);

	for(new i = 0; i < sizeof SPEEDOMETER; i++)
		g_gui_speedometer[playerid][SPEEDOMETER[i][scp_id]] = ScreenCreatePart(playerid, SPEEDOMETER[i]);


	PlayerTextDrawSetPreviewRot(playerid, g_gui_speedometer[playerid][6], -90.0, 0.0, 180.0, 0.8);
	PlayerTextDrawSetPreviewModel(playerid, g_gui_speedometer[playerid][6], 411);

	for(new i = 0; i < sizeof CARGO_MENU; i++)
		g_gui_loadmenu[playerid][CARGO_MENU[i][scp_id]] = ScreenCreatePart(playerid, CARGO_MENU[i]);


	AuthCreateKeypad(playerid);
	TargetCreatePanel(playerid);
}


static stock MessageStartTimer(playerid)
{
	TimerStop(g_message_timer[playerid]);
	g_message_timer[playerid] = SetTimerEx("HideMessageTextdraw", MESSAGE_TIME, false, "i", playerid);
}


static stock MessageSetItem(playerid, item)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_infobox[playerid][1], ITEM_INFO[item][ii_objectid]);
	PlayerTextDrawSetPreviewRot(
		playerid,
		g_gui_infobox[playerid][1],
		ITEM_INFO[item][ii_coords_x],
		ITEM_INFO[item][ii_coords_y],
		ITEM_INFO[item][ii_coords_z],
		ITEM_INFO[item][ii_coords_r]
	);
}


static stock bool:MessageIsPriceItem(item)
{
	switch(item)
	{
		case 505, 593, 595..598:
			return true;
	}

	return false;
}


// The player has got an item: its picture and the amount
static stock MessageShowGift(playerid, const text[], item, value)
{
	PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);

	if(g_inventory_open[playerid] != 0) // the inventory is open
		return;


	MessageSetItem(playerid, item);

	if(value != 0 || ITEM_INFO[item][ii_type] != 1)
	{
		new amount[12];

		if(MessageIsPriceItem(item))
			format(amount, sizeof amount, "%i$", value);
		else
			format(amount, 7, "%s%i", text, value);


		PlayerTextDrawSetString(playerid, g_gui_infobox[playerid][2], "%s", amount);
		PlayerTextDrawShow(playerid, g_gui_infobox[playerid][2]);
	}


	PlayerTextDrawShow(playerid, g_gui_infobox[playerid][0]);
	PlayerTextDrawShow(playerid, g_gui_infobox[playerid][1]);
	MessageStartTimer(playerid);
}


// style: 0 - a text, 1 - a new item and its amount, 2 - a text with the picture of an item
stock ShowMessageTd(playerid, const text[], style, item = 0, value = 0)
{
	if(style == 1)
	{
		MessageShowGift(playerid, text, item, value);

		return 1;
	}


	if(style != 0 && style != 2)
		return 1;


	if(style == 2)
	{
		MessageSetItem(playerid, item);
		PlayerTextDrawShow(playerid, g_gui_infobox[playerid][0]);
		PlayerTextDrawShow(playerid, g_gui_infobox[playerid][1]);
	}


	PlayerTextDrawSetString(playerid, g_gui_infobox[playerid][2], "%s", text);

	if(g_message_timer[playerid] == -1)
		PlayerTextDrawShow(playerid, g_gui_infobox[playerid][2]);


	MessageStartTimer(playerid);


	return 1;
}


public HideMessageTextdraw(playerid)
{
	if(g_message_timer[playerid] > -1)
	{
		PlayerTextDrawHide(playerid, g_gui_infobox[playerid][0]);
		PlayerTextDrawHide(playerid, g_gui_infobox[playerid][1]);
		PlayerTextDrawHide(playerid, g_gui_infobox[playerid][2]);
		g_message_timer[playerid] = -1;
	}

	return 1;
}
