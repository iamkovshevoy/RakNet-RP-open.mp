#if defined _ui_clicks_included
	#endinput
#endif
#define _ui_clicks_included

#include <YSI_Coding\y_hooks>

// Clicks on the textdraws and on the list of players, rows of the menus.

const CLICK_PAUSE = 250; // ms

// Escape: the server gets a click on no textdraw
static stock Click_OnEscape(playerid)
{
	if(g_Shower[playerid] != 0) HidePlayerInventory(playerid, .cancel_select = false);
	else if(g_Showerbuy[playerid] != 0) HidePlayerBuy(playerid, .cancel_select = false);
	else if(Auth_IsKeypadOpen(playerid)) Auth_OnKeypadEscape(playerid);
}

static stock bool:Click_IsFlood(playerid, list)
{
	new now = GetTickCount();
	if(g_FloodTd[playerid][list] > now) return true;
	g_FloodTd[playerid][list] = now + CLICK_PAUSE;
	return false;
}

hook OnPlayerClickTextDraw(playerid, Text:clickedid)
{
	if(Dialog_IsOpen(playerid))
	{
		Dialog_Hide(playerid);
		SelectTextDraw(playerid, SLOT_HIGHLIGHT);
		return 0;
	}
	if(Click_IsFlood(playerid, 0)) return 0;
	if(clickedid != Text:INVALID_TEXT_DRAW) return 1;
	Click_OnEscape(playerid);
	return 0;
}

hook OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
	if(Dialog_IsOpen(playerid) || Click_IsFlood(playerid, 1)) return 0;
	if(playertextid == PlayerText:INVALID_TEXT_DRAW)
	{
		Click_OnEscape(playerid);
		return 0;
	}
	if(!Inventory_OnClick(playerid, playertextid) && !Cargo_OnClick(playerid, playertextid)) Auth_OnKeypadClick(playerid, playertextid);
	return 1;
}

// An administrator comes to the player whom he clicks in the list
hook OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)
{
	if(!g_HasAccess[playerid] || g_PlayerInfo[playerid][pAdminLevel] < 3) return 0;
	if(clickedplayerid == INVALID_PLAYER_ID || g_PlayerInfo[clickedplayerid][pOnline] == 0) return 0;
	if(GetPlayerState(clickedplayerid) == PLAYER_STATE_SPECTATING) return 0;

	SetPlayerInterior_R(playerid, g_PlayerInfo[clickedplayerid][pInterior]);
	SetPlayerVirtualWorld_R(playerid, g_PlayerInfo[clickedplayerid][pVirtualWorld]);
	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER) SetVehiclePosition(GetPlayerVehicleID(playerid), g_OldPos[clickedplayerid][0], g_OldPos[clickedplayerid][1]+4, g_OldPos[clickedplayerid][2]);
	else SetPlayerPos_R(playerid, g_OldPos[clickedplayerid][0], g_OldPos[clickedplayerid][1]+2, g_OldPos[clickedplayerid][2]);
	return 1;
}

hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);
	if(menu == g_Reconmenu) Recon_OnMenu(playerid, row);
	else if(menu == g_HomelessMenu) Character_OnMenu(playerid, row);
	return 1;
}
