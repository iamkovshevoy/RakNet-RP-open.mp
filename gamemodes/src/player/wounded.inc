#if defined _player_wounded_included
	#endinput
#endif
#define _player_wounded_included

// A wounded player lies and waits for the medics. When the time is over he dies and comes to the hospital, see spawn.inc.

forward DeathTimer(playerid);
forward ReanimationTimer(playerid, patientid, time, SessionToken:target_session);

stock DeathStart(playerid, time)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	g_death[playerid] = g_unix + time; // +
	TimerStop(g_death_timer[playerid]);
	// =====
	TogglePlayerControllableEx(playerid, 3);
	SetPlayerCameraPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2] - 0.2); // Камера позиция.
	SetPlayerCameraLookAt(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2] + 10); // Камера направление.
	SetPlayerWeather(playerid, 50);
	SetPlayerTime(playerid, 809, 999);

	ApplyAnimationEx(playerid, "CRACK", "crckdeth2", 4.0, 1, 0, 0, 0, 0, 1);
	// =====
	g_player_info[playerid][pi_health] = 100;
	SetPlayerHealth(playerid, g_player_info[playerid][pi_health]);
	// =====
	g_death_timer[playerid] = SetTimerEx("DeathTimer", 1200, true, "i", playerid);

	ServiceCall(playerid, SERVICE_MEDICS, true);
	ServiceCall(playerid, SERVICE_POLICE, true);
	ServiceCall(playerid, SERVICE_CLEANERS, true);

	SendClientMessage(playerid, COLOR_INFO, "[Телефон] Держитесь помощь в пути..");


	return 1;
}


stock DeathCancel(playerid)
{
	TimerStop(g_death_timer[playerid]);
	SetPlayerWeather(playerid, g_weather);
	SetPlayerTime(playerid, g_hour, g_minute);
	g_player_temp[playerid][pt_wounded] = false;

	return 1;
}


static stock WoundedDie(playerid)
{
	DeathCancel(playerid); // the next spawn is in the hospital, not on the ground again
	GameTextForPlayer(playerid, "~r~Wasted~n~", 5000, 2);
	g_player_info[playerid][pi_health] = g_player_info[playerid][pi_armour] = 0.0;
	SetPlayerHealth(playerid, g_player_info[playerid][pi_health]);
	SetPlayerArmour(playerid, g_player_info[playerid][pi_armour]);
}


public DeathTimer(playerid)
{
	if(g_unix >= g_death[playerid])
	{
		WoundedDie(playerid);

		return 1;
	}


	SetPlayerChatBubble(playerid, "Без сознания", COLOR_PURPLE, RADIUS_TAG, 5000);
	GameTextForPlayer(playerid, "~r~Wasted~n~%i", 5000, 4, g_death[playerid] - g_unix);
	ApplyAnimationEx(playerid, "CRACK", "crckdeth2", 4.0, 1, 0, 0, 0, 0, 1);


	return 1;
}


stock ReanimationStart(playerid, patientid, time)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	TimerStop(g_reanimation_timer[playerid]);
	ApplyAnimationEx(playerid, "MEDIC", "CPR", 1.0, 1, 0, 0, 0, 0, 1);
	g_reanimation_timer[playerid] = SetTimerEx("ReanimationTimer", 2000, true, "iiii", playerid, patientid, g_unix + time, _:SessionGet(patientid));


	return 1;
}


static stock ReanimationStop(playerid)
{
	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(g_reanimation_timer[playerid]);
}


// The medic looks at the same player, stands near and holds a first-aid kit
static stock bool:ReanimationIsPossible(playerid, patientid, SessionToken:session)
{
	if(g_target_player[playerid] != patientid)
		return false;


	if(!SessionIsValid(patientid, session))
		return false;


	if(GetPlayerDistanceFromPoint(patientid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) >= 5)
		return false;


	return g_left_inventory[playerid][li_item][1] == 20;
}


static stock ReanimationTellLate(playerid, patientid)
{
	SendClientMessage(playerid, COLOR_WARNING, "Вы не успели реанимировать %s", g_player_info[patientid][pi_name]);
}


static stock ReanimationFinish(playerid, patientid)
{
	PlayerPlaySound(patientid, 0, 0.0, 0.0, 0.0);
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);

	g_death[patientid] = 0;
	SetPlayerInteriorEx(patientid, g_player_info[playerid][pi_interior]);
	SetPlayerVirtualWorldEx(patientid, g_player_info[playerid][pi_virtual_world]);
	SetPlayerSkin(patientid, g_player_info[patientid][pi_skin]);
	TogglePlayerControllableEx(patientid, 1);
	DeathCancel(patientid);
	g_player_info[patientid][pi_health] = 20;
	SetPlayerHealth(patientid, g_player_info[patientid][pi_health]);
	SetCameraBehindPlayer(patientid);

	if(g_left_inventory[patientid][li_item][1] > 0 && g_player_info[patientid][pi_cuffed] == 0 && g_player_info[patientid][pi_rope] == 0)
		HandsRestore(patientid);


	if(g_left_inventory[playerid][li_amount][1] > 1)
		g_left_inventory[playerid][li_amount][1]--;
	else
		ResetPlayerGun(playerid);


	if(g_player_info[patientid][pi_bank] > 700)
	{
		MoneyGiveBank(patientid, -700);
		MoneyGiveBank(playerid, 700);
	}


	SendClientMessage(playerid, COLOR_WARNING, "Вы спасли %s", g_player_info[patientid][pi_name]);
	SendClientMessage(patientid, COLOR_WARNING, "Вас спас %s", g_player_info[playerid][pi_name]);
	SetPlayerChatBubble(playerid, "использовал(a) аптечку", COLOR_PURPLE, RADIUS_TAG, 10000);
}


public ReanimationTimer(playerid, patientid, time, SessionToken:target_session)
{
	if(ReanimationIsPossible(playerid, patientid, target_session))
	{
		if(g_death_timer[patientid] == -1) // not wounded any more: 0 - another medic has saved him, otherwise he has died
		{
			if(g_death[patientid] != 0)
				ReanimationTellLate(playerid, patientid);
		}

		else if(g_unix >= time)
			ReanimationFinish(playerid, patientid);

		else if(g_unix <= g_death[patientid])
		{
			PlayerPlaySound(playerid, 6402, 0.0, 0.0, 0.0);
			PlayerPlaySound(patientid, 6402, 0.0, 0.0, 0.0);
			ApplyAnimationEx(playerid, "MEDIC", "CPR", 1.0, 1, 0, 0, 0, 0, 1);

			return 1;
		}

		else
		{
			g_death[patientid] = g_unix;
			WoundedDie(patientid);
			ReanimationTellLate(playerid, patientid);
		}
	}


	ReanimationStop(playerid);


	return 1;
}
