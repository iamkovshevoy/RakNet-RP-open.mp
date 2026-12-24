#if defined _core_clock_included
	#endinput
#endif
#define _core_clock_included

// The timers that work all the time, 8 times in a second. They are started in startup.inc.

forward UnixTimer();
forward AnticheatTimer();
forward MoverTimer();
forward KickTimer(playerid);

static g_last_check; // when the anticheat works the next time

public UnixTimer()
{
	if(g_timers_unix > -1)
	{
		g_unix = gettime(g_hour, g_minute, g_second);

		if(g_unix_hour <= g_unix)
		{
			PaydayStart();
			g_unix_hour = g_unix + 3600;
		}

		else if(g_unix_min <= g_unix)
		{
			Minutes();
			g_unix_min = g_unix - g_second + 60; // the next minute of the clock
		}

		else if(g_unix_sec <= g_unix)
		{
			Second();
			g_unix_sec = g_unix + 1;
		}
	}

	return 1;
}


public AnticheatTimer()
{
	if(g_timer_anticheat == -1)
		return 1;


	if(g_unix < g_last_check)
		return 1;


	if(g_unix - g_last_check <= 3) // not after a freeze of the server
		TrackPlayerPositions();


	g_last_check = g_unix + 2;


	return 1;
}


public MoverTimer()
{
	if(g_timer_mover == -1)
		return 1;


	foreach(new playerid: Player)
	{
		if(g_player_info[playerid][pi_online] == 0)
			continue;


		if(g_player_info[playerid][pi_afk] <= -2)
			continue;


		if(g_casino_table_id[playerid] != 0)
		{
			if(g_status_game[playerid] == 1)
				CasinoMoveMarker(playerid);
		}

		else if(g_noclip_data[playerid][nc_cameramode] == CAMERA_MODE_FLY)
			NoclipReadKeys(playerid);
	}


	return 1;
}


// A kick waits a little for the message to reach the player
public KickTimer(playerid)
{
	if(g_kick_timer[playerid] > -1)
	{
		if(playerid != INVALID_PLAYER_ID)
			Kick(playerid);


		g_kick_timer[playerid] = -1;
	}

	return 1;
}
