#if defined _core_session_included
	#endinput
#endif
#define _core_session_included

// A session token identifies one connection. Player ids are reused, so every delayed callback
// (MySQL, timer) must carry the token and compare it before touching the player's data.
static SessionToken:g_PlayerSessionId[MAX_PLAYERS];

stock SessionToken:Session_Get(playerid)
{
	return g_PlayerSessionId[playerid];
}

// Call first in OnPlayerConnect and last in OnPlayerDisconnect.
stock Session_Renew(playerid)
{
	g_PlayerSessionId[playerid]++;
}

stock bool:Session_IsValid(playerid, SessionToken:session)
{
	if(!(0 <= playerid < MAX_PLAYERS) || !IsPlayerConnected(playerid)) return false;
	return g_PlayerSessionId[playerid] == session;
}
