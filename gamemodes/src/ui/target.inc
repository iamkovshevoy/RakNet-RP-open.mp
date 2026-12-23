#if defined _ui_target_included
	#endinput
#endif
#define _ui_target_included

#include <YSI_Coding\y_hooks>

forward Detect_Active(playerid,aimedId); // Timer

// The panel at the top of the screen: name and two bars of the player or vehicle the player is looking at.

enum
{
	TARGET_BAR_HEALTH,
	TARGET_BAR_EXTRA, // armour of a player, fuel of a vehicle
	TARGET_BARS
}

enum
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

static PlayerText:g_TargetTD[MAX_PLAYERS][TARGET_TD_PARTS];
static PlayerBar:g_TargetBar[MAX_PLAYERS][TARGET_BARS];
static Float:g_TargetValue[MAX_PLAYERS][TARGET_BARS]; // the number on the screen, it can be above the maximum of the bar

// Call for every player slot in OnGameModeInit.
stock Target_InitPanel(playerid)
{
	for (new i; i < TARGET_TD_PARTS; i++) g_TargetTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
	for (new i; i < TARGET_BARS; i++)
	{
		g_TargetBar[playerid][i] = INVALID_PLAYER_BAR_ID;
		g_TargetValue[playerid][i] = 0.0;
	}
}

static stock PlayerText:Target_CreateText(playerid, Float:x, Float:y, const text[], Float:width, Float:height, colour)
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

static stock PlayerText:Target_CreateBox(playerid)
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

stock Target_CreatePanel(playerid)
{
	g_TargetTD[playerid][TARGET_TD_BOX] = Target_CreateBox(playerid);
	g_TargetTD[playerid][TARGET_TD_NAME] = Target_CreateText(playerid, 321.999938, 11.199998, "_", 0.136997, 0.687404, -181);

	// The bars are created before the numbers, so the numbers are drawn over them.
	for (new i; i < TARGET_BARS; i++) g_TargetBar[playerid][i] = CreatePlayerProgressBar(playerid, TARGET_BAR_X, TARGET_BAR_Y[i], TARGET_BAR_WIDTH, TARGET_BAR_HEIGHT, TARGET_BAR_COLOUR[i]);
	for (new i; i < TARGET_BARS; i++) g_TargetTD[playerid][TARGET_TD_VALUE + i] = Target_CreateText(playerid, 322.333709, TARGET_VALUE_Y[i], "0", 0.097666, 0.596148, -156);
}

stock Target_DestroyPanel(playerid)
{
	for (new i; i < TARGET_TD_PARTS; i++) PlayerTextDrawDestroy(playerid, g_TargetTD[playerid][i]);
	for (new i; i < TARGET_BARS; i++) DestroyPlayerProgressBar(playerid, g_TargetBar[playerid][i]);
	Target_InitPanel(playerid);
}

stock Target_ShowPanel(playerid)
{
	for (new i; i < TARGET_BARS; i++) ShowPlayerProgressBar(playerid, g_TargetBar[playerid][i]);
	for (new i; i < TARGET_TD_PARTS; i++) PlayerTextDrawShow(playerid, g_TargetTD[playerid][i]);
}

stock Target_HidePanel(playerid)
{
	for (new i; i < TARGET_BARS; i++) HidePlayerProgressBar(playerid, g_TargetBar[playerid][i]);
	for (new i; i < TARGET_TD_PARTS; i++) PlayerTextDrawHide(playerid, g_TargetTD[playerid][i]);
}

stock Target_SetName(playerid, const name[])
{
	PlayerTextDrawSetString(playerid, g_TargetTD[playerid][TARGET_TD_NAME], "%s", name);
}

// Called twice a second for a visible panel, so nothing is sent while the value is the same.
static stock Target_SetBar(playerid, row, Float:value, Float:max_value)
{
	new PlayerBar:bar = g_TargetBar[playerid][row];
	if (!IsValidPlayerProgressBar(playerid, bar)) return;

	if (GetPlayerProgressBarMaxValue(playerid, bar) != max_value) SetPlayerProgressBarMaxValue(playerid, bar, max_value);
	else if (g_TargetValue[playerid][row] == value) return;

	g_TargetValue[playerid][row] = value;
	SetPlayerProgressBarValue(playerid, bar, value);
	PlayerTextDrawSetString(playerid, g_TargetTD[playerid][TARGET_TD_VALUE + row], "%.0f", value);
}

// The same limits as in SetPlayerHealth_R.
static stock Float:Target_GetMaxHealth(playerid)
{
	new points = g_PlayerInfo[playerid][pJobCash];
	if (points > 3000) return 160.0;
	if (points > 2000) return 140.0;
	if (points > 1000) return 120.0;
	return 100.0;
}

stock Target_UpdatePlayer(playerid, targetid)
{
	Target_SetBar(playerid, TARGET_BAR_HEALTH, g_PlayerInfo[targetid][pHealth], Target_GetMaxHealth(targetid));
	Target_SetBar(playerid, TARGET_BAR_EXTRA, g_PlayerInfo[targetid][pArmour], 100.0);
}

stock Target_UpdateVehicle(playerid, vehicleid)
{
	new Float:tank = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
	Target_SetBar(playerid, TARGET_BAR_HEALTH, g_VehicleInfo[vehicleid][vehicleHealth] / 10, 100.0);
	Target_SetBar(playerid, TARGET_BAR_EXTRA, g_VehicleInfo[vehicleid][Fuel], tank > 0.0 ? tank : 100.0);
}

// g_OnPlayersStream[playerid] holds the ones who see the player
hook OnPlayerStreamIn(playerid, forplayerid)
{
	Iter_Add(g_OnPlayersStream[playerid], forplayerid);
	return 1;
}

hook OnPlayerStreamOut(playerid, forplayerid)
{
	if(forplayerid == INVALID_PLAYER_ID || playerid == INVALID_PLAYER_ID) return 0;
	if(g_Targetplayer[forplayerid] == playerid)
	{
		Timer_Stop(g_ActiveTime[forplayerid]);
		Target_HidePanel(forplayerid);
		g_Targetplayer[forplayerid] = -1;
	}
	Iter_Remove(g_OnPlayersStream[playerid], forplayerid);
	return 1;
}

stock target_player(playerid)
{
	new targetPlayer = GetPlayerCameraTargetPlayer(playerid);
	if(targetPlayer != INVALID_PLAYER_ID)
	{
		g_Targetplayer[playerid] = targetPlayer;

		new targetText[30];
		format(targetText,sizeof(targetText),"%s - %i",g_PlayerInfo[targetPlayer][pName],targetPlayer);
		Target_SetName(playerid, targetText);

		Target_UpdatePlayer(playerid, targetPlayer);

		Target_ShowPanel(playerid);

		Timer_Stop(g_ActiveTime[playerid]);
		g_ActiveTime[playerid] = SetTimerEx("Detect_Active", 500, true, "ii", playerid,targetPlayer);

		return targetPlayer;
	}
	untarget(playerid);
	return INVALID_PLAYER_ID;
}

// The panel follows the player while he is looked at
public Detect_Active(playerid,aimedId)
{
	if(g_ActiveTime[playerid] == -1) return 1;
	if(aimedId != INVALID_PLAYER_ID && g_Targetplayer[playerid] == aimedId) Target_UpdatePlayer(playerid, aimedId);
	else
	{
		Timer_Stop(g_ActiveTime[playerid]);
		g_Targetplayer[playerid] = -1;
		Target_HidePanel(playerid);
	}
	return 1;
}
