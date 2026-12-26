#if defined _player_death_included
	#endinput
#endif
#define _player_death_included

#include <YSI_Coding\y_hooks>

// The death of a player. Where he appears afterwards is in spawn.inc.

static stock DeathByPlayer(playerid, killerid)
{
	if(killerid == playerid)
		KickAtOnce(playerid, "[KICK_S] S5");


	GangOnKill(killerid, playerid);

	if(g_player_info[playerid][pi_interior] == 0) // the traces of the killer for the police
	{
		GroundItemObject(
			737,
			g_player_info[killerid][pi_id],
			1,
			g_old_pos[playerid][0],
			g_old_pos[playerid][1],
			g_old_pos[playerid][2],
			g_player_info[playerid][pi_interior],
			g_player_info[playerid][pi_virtual_world]
		);
	}
}


hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(g_player_info[playerid][pi_online] == 0)
		return 1;


	if(++g_death_count[playerid] > 1) // died twice without a spawn: a cheat
	{
		if(g_kick_timer[playerid] != -1)
			return 1;


		g_death_count[playerid] = 0;
		KickPlayer(playerid, KICK_SILENT);


		return 1;
	}


	g_airbreak_wait[playerid] = g_unix + 10;
	Dialog_Hide(playerid);
	InterruptActions(playerid);
	GroundItemDropHands(playerid, 1);

	if(g_player_info[playerid][pi_registered] == 0 && g_change_skin_reg[playerid] == 1)
	{
		g_change_skin_reg_start[playerid] = 1;

		return 1;
	}


	if(killerid != INVALID_PLAYER_ID)
		DeathByPlayer(playerid, killerid);


	if(g_legal_distance[playerid] == ON_FREEZE_DISTANCE)
		TogglePlayerControllableEx(playerid, 1);


	if(g_tazer[playerid] > 0)
	{
		g_tazer[playerid] = 0;
		ClearAnimations(playerid, SYNC_ALL);
	}


	DisablePlayerCheckpoint(playerid);
	g_army_pass[playerid][0] = g_army_pass[playerid][1] = 0;
	g_player_info[playerid][pi_health] = g_player_info[playerid][pi_armour] = 0.0;
	g_player_info[playerid][pi_afk] = -2;
	g_death[playerid] = 1;
	PhoneDrop(playerid);
	MissionsDropTarget(playerid);


	return 1;
}
