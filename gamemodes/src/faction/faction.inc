#if defined _faction_faction_included
	#endinput
#endif
#define _faction_faction_included

// Leader and base checks, the state warehouse, dismissal of a player who is offline.

forward OnOfflineMemberLoaded(player_account_id, playerid, inputtext[], SessionToken:session);

const MAX_FACTION_BASES = 24; // the number of the faction is the index, 0 - none

// From this rank a member is a deputy
static const DEPUTY_RANKS[MAX_FACTION_BASES] = {0, 12, 12, 12, 13, 13, 13, 7, 7, 19, 19, 10, 9, 9, 9, 9, 9, 9, 9, 9, 9, 8, 8, 5};

const Float:FACTION_BASE_RADIUS = 60.0;

static enum E_FACTION_BASE
{
	Float:fb_x,
	Float:fb_y,
	Float:fb_z,
	fb_world,
	fb_interior
}

static const FACTION_BASES[MAX_FACTION_BASES][E_FACTION_BASE] =
{
	{0.0, 0.0, 0.0, -1, -1},
	{366.0413, 160.1860, 1008.3828, 9, 3}, // mayor LS
	{366.0413, 160.1860, 1008.3828, 10, 3}, // mayor SF
	{366.0413, 160.1860, 1008.3828, 11, 3}, // mayor LV
	{254.1367, 77.1690, 1003.6406, 0, 6}, // police LS
	{254.1367, 77.1690, 1003.6406, 10, 6}, // police SF
	{211.2182, 186.0266, 1003.0313, 122, 3}, // police LV
	{1395.1324, -48.5525, 1617.5299, 1, 6}, // hospital LS
	{1395.1324, -48.5525, 1617.5299, 2, 6}, // hospital SF
	{-1407.6449, 504.6170, 3974.7346, 19, 6}, // aircraft carrier
	{339.0515, 1992.3945, 3404.1602, 15, 6}, // base 51
	{220.8007, 109.8770, 1003.2188, 2, 10}, // FBI
	{2496.012939, -1708.923217, 1014.742187, 1, 3}, // gangs
	{-61.2984, 1364.5847, 1080.2109, 34, 6},
	{-49.7558, 1400.3553, 1084.4297, 36, 8},
	{2454.7808, -1705.2721, 1013.5078, 75, 2},
	{2815.4727, -1166.8260, 1029.1719, 35, 8},
	{1276.0503, -792.1428, 1084.0078, 1004, 5}, // Russian mafia
	{1276.0503, -792.1428, 1084.0078, 1001, 5}, // LCN
	{1276.0503, -792.1428, 1084.0078, 1003, 5}, // Yakuza
	{1276.0503, -792.1428, 1084.0078, 1002, 5}, // Triads
	{-132.483, 1305.730, 833.286, 1, 18}, // bikers
	{206.777, 980.829, 827.556, 2, 18}, // bikers
	{-1260.7357, 1056.7738, 2855.7764, 1, 6} // news
};

stock IsDeputy(playerid)
{
	new const faction = g_player_info[playerid][pi_member];

	if(faction <= 0 || faction >= MAX_FACTION_BASES)
		return 0;

	return g_player_info[playerid][pi_rank] >= DEPUTY_RANKS[faction] ? 1 : 0;
}


// The player is a civilian again, the colour of the name too
stock FactionLeave(playerid)
{
	g_player_info[playerid][pi_rank] = g_player_info[playerid][pi_member] = g_player_info[playerid][pi_leader] = 0;
	SetPlayerColor(playerid, PLAYER_TEAM_COLORS[0]);
}


// Service of the state: it cannot have a business or a job
stock FactionIsState(factionid)
{
	return (1 <= factionid <= 11 || factionid == 23) ? 1 : 0;
}


// Whether the player stands inside the base of the faction
stock FactionIsAtBase(playerid)
{
	new const faction = g_player_info[playerid][pi_member];

	if(faction <= 0 || faction >= MAX_FACTION_BASES)
		return 0;


	if(g_player_info[playerid][pi_virtual_world] != FACTION_BASES[faction][fb_world])
		return 0;


	if(g_player_info[playerid][pi_interior] != FACTION_BASES[faction][fb_interior])
		return 0;


	return IsPlayerInRangeOfPoint(playerid, FACTION_BASE_RADIUS, FACTION_BASES[faction][fb_x], FACTION_BASES[faction][fb_y], FACTION_BASES[faction][fb_z]) ? 1 : 0;
}


// An empty cell of the warehouse, -1 - it is full
stock WarehouseFindFree(factionid)
{
	for(new i = 0; i < INV_CELLS; i++)
	{
		if(g_faction_info[factionid][fi_items][i] == 0)
			return i;
	}

	return -1;
}


public OnOfflineMemberLoaded(player_account_id, playerid, inputtext[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() > 0)
	{
		new member = CacheGetInt(0, "Member");
		new leader = CacheGetInt(0, "Leader");

		if(member != g_player_info[playerid][pi_member])
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не состоит в вашей фракции");

		else if(leader != 0)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете снять лидера фракции");


		new buffer_text[99];

		mysql_format(g_sql, buffer_text, sizeof buffer_text, "UPDATE `"TBL_MEMBERS"` SET `Member` = '0', `Rank` = '0' WHERE `name` = '%e'", inputtext);
		mysql_tquery(g_sql, buffer_text, "", "");

		new entry_price_text[49];

		format(entry_price_text, sizeof entry_price_text, "Игрок %s успешно уволен", inputtext);
		SendClientMessage(playerid, COLOR_SUCCESS, "%s", entry_price_text);
	}
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот ник не зарегистрирован");


	return 1;
}
