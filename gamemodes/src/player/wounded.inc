#if defined _player_wounded_included
	#endinput
#endif
#define _player_wounded_included

// A wounded player lies and waits for the medics. When the time is over he dies and comes to the hospital, see spawn.inc.

forward DEATHTIMER(playerid);
forward REANIMATIONTIMER(playerid,patientid,time,SessionToken:target_session);

stock start_death_func(playerid, time)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	g_Death[playerid] = g_Unix + time; //+
	Timer_Stop(g_DeathTimer[playerid]);
	// =====
	TogglePlayerControllable_R(playerid, 3);
	SetPlayerCameraPos(playerid,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]-0.2); 		//Камера позиция.
	SetPlayerCameraLookAt(playerid,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]+10);	 	//Камера направление.
	SetPlayerWeather(playerid,50);
	SetPlayerTime(playerid,809,999);

	ApplyAnimation_R(playerid, "CRACK", "crckdeth2", 4.0, 1, 0, 0, 0, 0,1);
	// =====
	g_PlayerInfo[playerid][pHealth] = 100;
	SetPlayerHealth(playerid,g_PlayerInfo[playerid][pHealth]);
	// =====
	g_DeathTimer[playerid] = SetTimerEx("DEATHTIMER", 1200, true, "i", playerid);

	Service_Call(playerid, SERVICE_MEDICS, true);
	Service_Call(playerid, SERVICE_POLICE, true);
	Service_Call(playerid, SERVICE_CLEANERS, true);

	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Держитесь помощь в пути..");
	return 1;
}

stock cancel_death_func(playerid)
{
	Timer_Stop(g_DeathTimer[playerid]);
	SetPlayerWeather(playerid,g_Tmpweather);
	SetPlayerTime(playerid,g_Tmphour,g_Tmpminute);
	DeletePVar(playerid,"deathVAR");
	return 1;
}

static stock Wounded_Die(playerid)
{
	cancel_death_func(playerid); // the next spawn is in the hospital, not on the ground again
	GameTextForPlayer(playerid, "~r~Wasted~n~", 5000, 2);
	g_PlayerInfo[playerid][pHealth] = g_PlayerInfo[playerid][pArmour] = 0.0;
	SetPlayerHealth(playerid,g_PlayerInfo[playerid][pHealth]);
	SetPlayerArmour(playerid,g_PlayerInfo[playerid][pArmour]);
}

public DEATHTIMER(playerid)
{
	if(g_Unix >= g_Death[playerid])
	{
		Wounded_Die(playerid);
		return 1;
	}
	SetPlayerChatBubble(playerid,"Без сознания",COLOR_PURPLE,RADIUS_TAG,5000);
	GameTextForPlayer(playerid, "~r~Wasted~n~%i", 5000, 4, g_Death[playerid] - g_Unix);
	ApplyAnimation_R(playerid, "CRACK", "crckdeth2", 4.0, 1, 0, 0, 0, 0,1);
	return 1;
}

stock start_reanimation(playerid,patientid,time)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	Timer_Stop(g_ReanimationTimer[playerid]);
	ApplyAnimation_R(playerid, "MEDIC", "CPR", 1.0, 1, 0, 0, 0, 0,1);
	g_ReanimationTimer[playerid] = SetTimerEx("REANIMATIONTIMER", 2000, true, "iiii", playerid,patientid,g_Unix + time,_:Session_Get(patientid));
	return 1;
}

static stock Reanimation_Stop(playerid)
{
	ApplyAnimation_R(playerid, "CRIB","CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(g_ReanimationTimer[playerid]);
}

// The medic looks at the same player, stands near and holds a first-aid kit
static stock bool:Reanimation_IsPossible(playerid, patientid, SessionToken:session)
{
	if(g_Targetplayer[playerid] != patientid || !Session_IsValid(patientid, session)) return false;
	if(GetPlayerDistanceFromPoint(patientid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) >= 5) return false;
	return g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] == 20;
}

static stock Reanimation_TellLate(playerid, patientid)
{
	SendClientMessage(playerid, COLOR_WARNING, "Вы не успели реанимировать %s", g_PlayerInfo[patientid][pName]);
}

static stock Reanimation_Finish(playerid, patientid)
{
	PlayerPlaySound(patientid, 0, 0.0, 0.0, 0.0);
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);

	g_Death[patientid] = 0;
	SetPlayerInterior_R(patientid,g_PlayerInfo[playerid][pInterior]);
	SetPlayerVirtualWorld_R(patientid,g_PlayerInfo[playerid][pVirtualWorld]);
	SetPlayerSkin(patientid,g_PlayerInfo[patientid][pSkin]);
	TogglePlayerControllable_R(patientid, 1);
	cancel_death_func(patientid);
	g_PlayerInfo[patientid][pHealth] = 20;
	SetPlayerHealth(patientid,g_PlayerInfo[patientid][pHealth]);
	SetCameraBehindPlayer(patientid);

	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 1) g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1]--;
	else ResetPlayerGun(playerid);

	if(g_PlayerInfo[patientid][pBank] > 700)
	{
		GivePlayerMoneyBANK_J(patientid,-700);
		GivePlayerMoneyBANK_J(playerid,700);
	}
	SendClientMessage(playerid, COLOR_WARNING, "Вы спасли %s", g_PlayerInfo[patientid][pName]);
	SendClientMessage(patientid, COLOR_WARNING, "Вас спас %s", g_PlayerInfo[playerid][pName]);
	SetPlayerChatBubble(playerid,"использовал(a) аптечку",COLOR_PURPLE,RADIUS_TAG,10000);
}

public REANIMATIONTIMER(playerid,patientid,time,SessionToken:target_session)
{
	if(Reanimation_IsPossible(playerid, patientid, target_session))
	{
		if(g_DeathTimer[patientid] == -1) // not wounded any more: 0 - another medic has saved him, otherwise he has died
		{
			if(g_Death[patientid] != 0) Reanimation_TellLate(playerid, patientid);
		}
		else if(g_Unix >= time) Reanimation_Finish(playerid, patientid);
		else if(g_Unix <= g_Death[patientid])
		{
			PlayerPlaySound(playerid, 6402, 0.0, 0.0, 0.0);
			PlayerPlaySound(patientid, 6402, 0.0, 0.0, 0.0);
			ApplyAnimation_R(playerid, "MEDIC", "CPR", 1.0, 1, 0, 0, 0, 0,1);
			return 1;
		}
		else
		{
			g_Death[patientid] = g_Unix;
			Wounded_Die(patientid);
			Reanimation_TellLate(playerid, patientid);
		}
	}
	Reanimation_Stop(playerid);
	return 1;
}
