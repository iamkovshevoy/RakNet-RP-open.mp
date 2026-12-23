#if defined _player_death_included
	#endinput
#endif
#define _player_death_included

#include <YSI_Coding\y_hooks>

// The death of a player. Where he appears afterwards is in spawn.inc.

static stock Death_ByPlayer(playerid, killerid)
{
	if(killerid == playerid) Kick_S(playerid,"[KICK_S] S5");
	Gang_OnKill(killerid, playerid);
	if(g_PlayerInfo[playerid][pInterior] == 0) // the traces of the killer for the police
	{
		DGun_Object(737,g_PlayerInfo[killerid][pID],1,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2],g_PlayerInfo[playerid][pInterior],g_PlayerInfo[playerid][pVirtualWorld]);
	}
}

hook OnPlayerDeath(playerid, killerid, WEAPON:reason)
{
	if(!g_PlayerInfo[playerid][pOnline]) return 1;
	if(++g_DeathCount[playerid] > 1) // died twice without a spawn: a cheat
	{
		if(g_Kicktime[playerid] != -1) return 1;
		g_DeathCount[playerid] = 0;
		Kick_R(playerid, KICK_SILENT);
		return 1;
	}

	g_AirbreakWait[playerid] = g_Unix+10;
	Dialog_Hide(playerid);
	DGun_DropHands(playerid,1);
	if(g_PlayerInfo[playerid][pReg] == 0 && g_ChangeSkinReg[playerid] == 1)
	{
		g_ChangeSkinRegStart[playerid] = 1;
		return 1;
	}
	if(killerid != INVALID_PLAYER_ID) Death_ByPlayer(playerid, killerid);

	if(g_LegalDistance[playerid] == ON_FREEZE_DISTANCE) TogglePlayerControllable_R(playerid,1);
	if(g_Tazer[playerid] > 0)
	{
		g_Tazer[playerid] = 0;
		ClearAnimations(playerid, SYNC_ALL);
	}
	DisablePlayerCheckpoint(playerid);
	g_ArmyPass[playerid][0] = g_ArmyPass[playerid][1] = 0;
	g_PlayerInfo[playerid][pHealth] = g_PlayerInfo[playerid][pArmour] = 0.0;
	g_PlayerInfo[playerid][pAFK] = -2;
	g_Death[playerid] = 1;
	Phone_Drop(playerid);
	Missions_DropTarget(playerid);
	return 1;
}
