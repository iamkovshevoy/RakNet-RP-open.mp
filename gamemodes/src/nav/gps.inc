#if defined _nav_gps_included
	#endinput
#endif
#define _nav_gps_included

// Navigator marker: a race checkpoint shown until the player reaches it.
// Bus routes and the driving test use race checkpoints of their own and must call GpsStop first.
static bool:g_gps_marker_shown[MAX_PLAYERS];

stock GpsStart(playerid, type, Float:x, Float:y, Float:z, Float:x1, Float:x2, Float:x3, Float:range)
{
	SetPlayerRaceCheckpoint(playerid, CP_TYPE:type, x, y, z, x1, x2, x3, range);
	g_gps_marker_shown[playerid] = true;
	SendClientMessage(playerid, COLOR_DANGER, "Следуйте к красной иконке на миникарте");

	return 1;
}


stock GpsStop(playerid)
{
	if(g_gps_marker_shown[playerid])
	{
		DisablePlayerRaceCheckpoint(playerid);
		g_gps_marker_shown[playerid] = false;
	}

	return 1;
}


stock bool:GpsIsOn(playerid)
{
	return g_gps_marker_shown[playerid];
}
