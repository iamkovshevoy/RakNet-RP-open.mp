#if defined _ui_target_included
	#endinput
#endif
#define _ui_target_included

#include <YSI_Coding\y_hooks>

forward TargetPlayerTimer(playerid, aimed_id); // Timer

// The panel at the top of the screen: name and two bars of the player or vehicle the player is looking at.

static enum
{
	TARGET_BAR_HEALTH,
	TARGET_BAR_EXTRA, // armour of a player, fuel of a vehicle
	TARGET_BARS
}

static enum
{
	TARGET_TD_BOX,
	TARGET_TD_NAME,
	TARGET_TD_VALUE,
	TARGET_TD_PARTS = TARGET_TD_VALUE + TARGET_BARS
}

const Float:TARGET_BAR_X = 272.0;
const Float:TARGET_BAR_WIDTH = 104.0;
const Float:TARGET_BAR_HEIGHT = 3.2;

static const Float:TARGET_BAR_Y[TARGET_BARS] = {25.0, 31.5};
static const Float:TARGET_VALUE_Y[TARGET_BARS] = {23.8, 30.3};
static const TARGET_BAR_COLOUR[TARGET_BARS] = {0xB823207C, 0x00558095};

static PlayerText:g_target_td[MAX_PLAYERS][TARGET_TD_PARTS];
static PlayerBar:g_target_bar[MAX_PLAYERS][TARGET_BARS];
static Float:g_target_value[MAX_PLAYERS][TARGET_BARS]; // the number on the screen, it can be above the maximum of the bar

// Call for every player slot in OnGameModeInit.
stock TargetInitPanel(playerid)
{
	for(new i = 0; i < TARGET_TD_PARTS; i++)
		g_target_td[playerid][i] = PlayerText:INVALID_TEXT_DRAW;


	for(new i = 0; i < TARGET_BARS; i++)
	{
		g_target_bar[playerid][i] = INVALID_PLAYER_BAR_ID;
		g_target_value[playerid][i] = 0.0;
	}
}


static stock PlayerText:TargetCreateText(playerid, Float:x, Float:y, const text[], Float:width, Float:height, colour)
{
	new const PlayerText:td = CreatePlayerTextDraw(playerid, x, y, text);

	PlayerTextDrawLetterSize(playerid, td, width, height);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN_CENTER);
	PlayerTextDrawColour(playerid, td, colour);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawBackgroundColour(playerid, td, 51);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_2);
	PlayerTextDrawSetProportional(playerid, td, true);

	return td;
}


static stock PlayerText:TargetCreateBox(playerid)
{
	new const PlayerText:td = CreatePlayerTextDraw(playerid, 372.000000, 7.722222, "_");

	PlayerTextDrawLetterSize(playerid, td, 0.000000, 1.434773);
	PlayerTextDrawTextSize(playerid, td, 272.000000, 0.000000);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN_LEFT);
	PlayerTextDrawColour(playerid, td, -1);
	PlayerTextDrawUseBox(playerid, td, true);
	PlayerTextDrawBoxColour(playerid, td, 39);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawBackgroundColour(playerid, td, -16776961);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT_0);

	return td;
}


stock TargetCreatePanel(playerid)
{
	g_target_td[playerid][TARGET_TD_BOX] = TargetCreateBox(playerid);
	g_target_td[playerid][TARGET_TD_NAME] = TargetCreateText(playerid, 321.999938, 11.199998, "_", 0.136997, 0.687404, -181);

	// The bars are created before the numbers, so the numbers are drawn over them.
	for(new i = 0; i < TARGET_BARS; i++)
		g_target_bar[playerid][i] = CreatePlayerProgressBar(playerid, TARGET_BAR_X, TARGET_BAR_Y[i], TARGET_BAR_WIDTH, TARGET_BAR_HEIGHT, TARGET_BAR_COLOUR[i]);


	for(new i = 0; i < TARGET_BARS; i++)
		g_target_td[playerid][TARGET_TD_VALUE + i] = TargetCreateText(playerid, 322.333709, TARGET_VALUE_Y[i], "0", 0.097666, 0.596148, -156);
}


stock TargetDestroyPanel(playerid)
{
	for(new i = 0; i < TARGET_TD_PARTS; i++)
		PlayerTextDrawDestroy(playerid, g_target_td[playerid][i]);


	for(new i = 0; i < TARGET_BARS; i++)
		DestroyPlayerProgressBar(playerid, g_target_bar[playerid][i]);


	TargetInitPanel(playerid);
}


stock TargetShowPanel(playerid)
{
	for(new i = 0; i < TARGET_BARS; i++)
		ShowPlayerProgressBar(playerid, g_target_bar[playerid][i]);


	for(new i = 0; i < TARGET_TD_PARTS; i++)
		PlayerTextDrawShow(playerid, g_target_td[playerid][i]);
}


stock TargetHidePanel(playerid)
{
	for(new i = 0; i < TARGET_BARS; i++)
		HidePlayerProgressBar(playerid, g_target_bar[playerid][i]);


	for(new i = 0; i < TARGET_TD_PARTS; i++)
		PlayerTextDrawHide(playerid, g_target_td[playerid][i]);
}


stock TargetSetName(playerid, const name[])
{
	PlayerTextDrawSetString(playerid, g_target_td[playerid][TARGET_TD_NAME], "%s", name);
}


// Called twice a second for a visible panel, so nothing is sent while the value is the same.
static stock TargetSetBar(playerid, row, Float:value, Float:max_value)
{
	new PlayerBar:bar = g_target_bar[playerid][row];

	if(!IsValidPlayerProgressBar(playerid, bar))
		return;


	if(GetPlayerProgressBarMaxValue(playerid, bar) != max_value)
		SetPlayerProgressBarMaxValue(playerid, bar, max_value);

	else if(g_target_value[playerid][row] == value)
		return;


	g_target_value[playerid][row] = value;
	SetPlayerProgressBarValue(playerid, bar, value);
	PlayerTextDrawSetString(playerid, g_target_td[playerid][TARGET_TD_VALUE + row], "%.0f", value);
}


// The same limits as in SetPlayerHealthEx.
static stock Float:TargetGetMaxHealth(playerid)
{
	new points = g_player_info[playerid][pi_job_cash];

	if(points > 3000)
		return 160.0;


	if(points > 2000)
		return 140.0;


	if(points > 1000)
		return 120.0;


	return 100.0;
}


static stock TargetUpdatePlayer(playerid, targetid)
{
	TargetSetBar(playerid, TARGET_BAR_HEALTH, g_player_info[targetid][pi_health], TargetGetMaxHealth(targetid));
	TargetSetBar(playerid, TARGET_BAR_EXTRA, g_player_info[targetid][pi_armour], 100.0);
}


stock TargetUpdateVehicle(playerid, vehicleid)
{
	new Float:tank = CAR_DATA[g_vehicle_info[vehicleid][vi_model]][vm_max_fuel];

	TargetSetBar(playerid, TARGET_BAR_HEALTH, g_vehicle_info[vehicleid][vi_vehicle_health] / 10, 100.0);
	TargetSetBar(playerid, TARGET_BAR_EXTRA, g_vehicle_info[vehicleid][vi_fuel], tank > 0.0 ? tank : 100.0);
}


// g_streamed_players[playerid] holds the ones who see the player
hook OnPlayerStreamIn(playerid, forplayerid)
{
	Iter_Add(g_streamed_players[playerid], forplayerid);

	return 1;
}


hook OnPlayerStreamOut(playerid, forplayerid)
{
	if(forplayerid == INVALID_PLAYER_ID)
		return 0;


	if(playerid == INVALID_PLAYER_ID)
		return 0;


	if(g_target_player[forplayerid] == playerid)
	{
		TimerStop(g_active_time[forplayerid]);
		TargetHidePanel(forplayerid);
		g_target_player[forplayerid] = -1;
	}


	Iter_Remove(g_streamed_players[playerid], forplayerid);


	return 1;
}


stock TargetFindPlayer(playerid)
{
	new target_player = GetPlayerCameraTargetPlayer(playerid);

	if(target_player != INVALID_PLAYER_ID)
	{
		g_target_player[playerid] = target_player;

		new target_text[LEN_TARGET_NAME];

		format(target_text, sizeof target_text, "%s - %i", g_player_info[target_player][pi_name], target_player);
		TargetSetName(playerid, target_text);

		TargetUpdatePlayer(playerid, target_player);

		TargetShowPanel(playerid);

		TimerStop(g_active_time[playerid]);
		g_active_time[playerid] = SetTimerEx("TargetPlayerTimer", 500, true, "ii", playerid, target_player);

		return target_player;
	}


	TargetClear(playerid);


	return INVALID_PLAYER_ID;
}

// The panel follows the player while he is looked at
public TargetPlayerTimer(playerid, aimed_id)
{
	if(g_active_time[playerid] == -1)
		return 1;


	if(aimed_id != INVALID_PLAYER_ID && g_target_player[playerid] == aimed_id)
		TargetUpdatePlayer(playerid, aimed_id);
	else
	{
		TimerStop(g_active_time[playerid]);
		g_target_player[playerid] = -1;
		TargetHidePanel(playerid);
	}


	return 1;
}
