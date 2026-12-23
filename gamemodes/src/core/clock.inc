#if defined _core_clock_included
	#endinput
#endif
#define _core_clock_included

// The timers that work all the time, 8 times in a second. They are started in startup.inc.

forward Timer_Unix();
forward Timer_Anticheat();
forward Timer_Mover();
forward KickTimer(playerid);

static g_LastCheck; // when the anticheat works the next time

public Timer_Unix()
{
	if(g_TimersUnix > -1)
	{
		g_Unix = gettime(g_Tmphour, g_Tmpminute, g_Tmpsecond);

		if(g_UnixHour <= g_Unix)
		{
			Payday_Start();
			g_UnixHour = g_Unix+3600;
		}
		else if(g_UnixMin <= g_Unix)
		{
			Minutes();
			g_UnixMin = g_Unix - g_Tmpsecond + 60; // the next minute of the clock
		}
		else if(g_UnixSec <= g_Unix)
		{
			Second();
			g_UnixSec = g_Unix+1;
		}
	}
	return 1;
}

public Timer_Anticheat()
{
	if(g_TimerAnticheat == -1 || g_Unix < g_LastCheck) return 1;
	if(g_Unix - g_LastCheck <= 3) RAC(); // not after a freeze of the server
	g_LastCheck = g_Unix+2;
	return 1;
}

public Timer_Mover()
{
	if(g_TimerMover == -1) return 1;
	foreach(new playerid: Player)
	{
		if(!g_PlayerInfo[playerid][pOnline] || g_PlayerInfo[playerid][pAFK] <= -2) continue;
		if(g_CasinoTableId[playerid])
		{
			if(g_StatusGame[playerid] == 1) Casino_MoveMarker(playerid);
		}
		else if(g_Noclipdata[playerid][cameramode] == CAMERA_MODE_FLY) Noclip_ReadKeys(playerid);
	}
	return 1;
}

// A kick waits a little for the message to reach the player
public KickTimer(playerid)
{
	if(g_Kicktime[playerid] > -1)
	{
		if(playerid != INVALID_PLAYER_ID) Kick(playerid);
		g_Kicktime[playerid] = -1;
	}
	return 1;
}
