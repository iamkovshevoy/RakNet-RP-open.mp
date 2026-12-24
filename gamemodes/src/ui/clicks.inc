#if defined _ui_clicks_included
	#endinput
#endif
#define _ui_clicks_included

const MAX_FLOOD_TD = 2;

static g_flood_td[MAX_PLAYERS][MAX_FLOOD_TD];

#include <YSI_Coding\y_hooks>

// Clicks on the textdraws and on the list of players, rows of the menus.

const CLICK_PAUSE = 250; // ms

// Escape: the server gets a click on no textdraw
static stock ClickOnEscape(playerid)
{
	if(g_inventory_open[playerid] != 0)
		HidePlayerInventory(playerid, .cancel_select = false);

	else if(g_shop_open[playerid] != 0)
		HidePlayerBuy(playerid, .cancel_select = false);

	else if(AuthIsKeypadOpen(playerid))
		AuthOnKeypadEscape(playerid);
}


static stock bool:ClickIsFlood(playerid, list)
{
	new now = GetTickCount();

	if(g_flood_td[playerid][list] > now)
		return true;


	g_flood_td[playerid][list] = now + CLICK_PAUSE;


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


	if(ClickIsFlood(playerid, 0))
		return 0;


	if(clickedid != Text:INVALID_TEXT_DRAW)
		return 1;


	ClickOnEscape(playerid);


	return 0;
}


hook OnPlayerClickPlayerTextDraw(playerid, PlayerText:playertextid)
{
	if(Dialog_IsOpen(playerid))
		return 0;


	if(ClickIsFlood(playerid, 1))
		return 0;


	if(playertextid == PlayerText:INVALID_TEXT_DRAW)
	{
		ClickOnEscape(playerid);

		return 0;
	}


	if(!InventoryOnClick(playerid, playertextid) && !CargoOnClick(playerid, playertextid))
		AuthOnKeypadClick(playerid, playertextid);


	return 1;
}


// An administrator comes to the player whom he clicks in the list
hook OnPlayerClickPlayer(playerid, clickedplayerid, CLICK_SOURCE:source)
{
	if(!g_has_access[playerid])
		return 0;


	if(g_player_info[playerid][pi_admin_level] < 3)
		return 0;


	if(clickedplayerid == INVALID_PLAYER_ID)
		return 0;


	if(g_player_info[clickedplayerid][pi_online] == 0)
		return 0;


	if(GetPlayerState(clickedplayerid) == PLAYER_STATE_SPECTATING)
		return 0;


	SetPlayerInteriorEx(playerid, g_player_info[clickedplayerid][pi_interior]);
	SetPlayerVirtualWorldEx(playerid, g_player_info[clickedplayerid][pi_virtual_world]);

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SetVehiclePosition(GetPlayerVehicleID(playerid), g_old_pos[clickedplayerid][0], g_old_pos[clickedplayerid][1] + 4, g_old_pos[clickedplayerid][2]);
	else
		SetPlayerPosEx(playerid, g_old_pos[clickedplayerid][0], g_old_pos[clickedplayerid][1] + 2, g_old_pos[clickedplayerid][2]);


	return 1;
}


hook OnPlayerSelectedMenuRow(playerid, row)
{
	new Menu:menu = GetPlayerMenu(playerid);

	if(menu == g_recon_menu)
		ReconOnMenu(playerid, row);

	else if(menu == g_homeless_menu)
		CharacterOnMenu(playerid, row);

	return 1;
}
