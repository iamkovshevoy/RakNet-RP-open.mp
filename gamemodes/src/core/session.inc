#if defined _core_session_included
	#endinput
#endif
#define _core_session_included

// A session token identifies one connection. Player ids are reused, so every delayed callback
// (MySQL, timer) must carry the token and compare it before touching the player's data.
static SessionToken:g_player_session_id[MAX_PLAYERS];

stock SessionToken:SessionGet(playerid)
{
	return g_player_session_id[playerid];
}


// Call first in OnPlayerConnect and last in OnPlayerDisconnect.
stock SessionRenew(playerid)
{
	g_player_session_id[playerid]++;
}


stock bool:SessionIsValid(playerid, SessionToken:session)
{
	if(!(0 <= playerid < MAX_PLAYERS))
		return false;


	if(!IsPlayerConnected(playerid))
		return false;


	return g_player_session_id[playerid] == session;
}
