#if defined _nav_gps_included
	#endinput
#endif
#define _nav_gps_included

// Navigator marker: a race checkpoint shown until the player reaches it.
// Bus routes and the driving test use race checkpoints of their own and must call GPS_OFF first.
static bool:g_GpsMarkerShown[MAX_PLAYERS];

stock GPS_ON(playerid, type, Float:x, Float:y, Float:z, Float:x1, Float:x2, Float:x3, Float:range)
{
	SetPlayerRaceCheckpoint(playerid, CP_TYPE:type, x, y, z, x1, x2, x3, range);
	g_GpsMarkerShown[playerid] = true;
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Следуйте к красной иконке на миникарте");
	return 1;
}

stock GPS_OFF(playerid)
{
	if (g_GpsMarkerShown[playerid])
	{
		DisablePlayerRaceCheckpoint(playerid);
		g_GpsMarkerShown[playerid] = false;
	}
	return 1;
}

stock bool:GPS_IsOn(playerid)
{
	return g_GpsMarkerShown[playerid];
}
