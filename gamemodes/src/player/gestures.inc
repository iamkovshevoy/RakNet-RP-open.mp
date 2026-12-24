#if defined _player_gestures_included
	#endinput
#endif
#define _player_gestures_included

// Short animations and effects that end by a timer: talking, giving a thing, a thing in the hands, being drunk.

const LEN_ANIM_LIB = 13;
const LEN_ANIM_NAME = 18;

forward TalkAnimationEnd(playerid);
forward GiveAnimationEnd(giveplayerid);
forward HideHandObject(playerid, index);
forward DrinkTimer(playerid, time);

stock TalkAnimationStart(playerid, time)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		ApplyAnimationEx(playerid, "PED", "IDLE_chat", 4.1, 0, 1, 1, 1, 1, 1);
		TimerStop(g_chat_anim[playerid]);

		if(time > 50)
			time = 50;


		g_chat_anim[playerid] = SetTimerEx("TalkAnimationEnd", time * 60, false, "i", playerid);
	}

	return 1;
}

public TalkAnimationEnd(playerid)
{
	if(g_chat_anim[playerid] > -1)
	{
		ApplyAnimationEx(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
		g_chat_anim[playerid] = -1;
	}

	return 1;
}


public GiveAnimationEnd(giveplayerid)
{
	if(g_giver_timers[giveplayerid] > -1)
	{
		ApplyAnimationEx(giveplayerid, "INT_SHOP", "shop_shelf", 4.1, 0, 0, 0, 0, 0, 1);
		g_giver_timers[giveplayerid] = -1;
	}

	return 1;
}


public HideHandObject(playerid, index)
{
	if(g_hide_obj_hands[playerid] > -1)
	{
		if(IsPlayerAttachedObjectSlotUsed(playerid, index))
			RemovePlayerAttachedObject(playerid, index);


		g_hide_obj_hands[playerid] = -1;
	}

	return 1;
}


stock DrinkStart(playerid, time)
{
	TimerStop(g_drink_timer[playerid]);
	g_drink_timer[playerid] = SetTimerEx("DrinkTimer", 2000, true, "ii", playerid, g_unix + time);

	return 1;
}

public DrinkTimer(playerid, time)
{
	if(g_unix < time)
	{
		SetPlayerDrunkLevel(playerid, 4900);

		return 1;
	}


	TimerStop(g_drink_timer[playerid]);


	return 1;
}


// ------------------------------ /anim ------------------------------

static enum E_ANIMATION
{
	SPECIAL_ACTION:an_action, // instead of an animation, when it is not SPECIAL_ACTION_NONE
	an_library[LEN_ANIM_LIB],
	an_name[LEN_ANIM_NAME],
	Float:an_delta,
	an_loop,
	an_lock_x,
	an_lock_y,
	an_freeze,
	an_time
}

// In the order of the menu
static const ANIMATIONS[][E_ANIMATION] =
{
	{SPECIAL_ACTION_NONE, "VENDING", "VEND_Drink2_P", 25.5, 0, 1, 0, 1, 1},
	{SPECIAL_ACTION_NONE, "PED", "SEAT_down", 4.1, 0, 0, 0, 1, 1},
	{SPECIAL_ACTION_DANCE1, "", "", 0.0, 0, 0, 0, 0, 0},
	{SPECIAL_ACTION_NONE, "DANCING", "DAN_Loop_A", 4.1, 1, 1, 1, 1, 1},
	{SPECIAL_ACTION_DANCE4, "", "", 0.0, 0, 0, 0, 0, 0},
	{SPECIAL_ACTION_HANDSUP, "", "", 0.0, 0, 0, 0, 0, 0},
	{SPECIAL_ACTION_NONE, "Attractors", "Stepsit_in", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "Attractors", "Stepsit_out", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "FOOD", "SHP_Tray_Lift_Out", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "FOOD", "SHP_Tray_Out", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "GANGS", "hndshkca", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "GANGS", "hndshkda", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "GANGS", "hndshkea", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "GANGS", "leanIN", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "OTB", "wtchrace_lose", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "COP_AMBIENT", "Copbrowse_shake", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "CRACK", "crckidle1", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "CRACK", "crckidle2", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "JST_BUISNESS", "girl_02", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "DAM_JUMP", "DAM_Dive_Loop", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "DEALER", "DEALER_IDLE", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "TATTOOS", "TAT_ArmL_Out_T", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "BEACH", "Lay_Bac_Loop", 4.1, 0, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "DEALER", "DRUGS_BUY", 4.1, 1, 1, 1, 1, 1},
	{SPECIAL_ACTION_NONE, "RYDER", "RYD_Die_PT1", 4.1, 1, 1, 1, 1, 1}
};

stock AnimationStop(playerid)
{
	g_is_animating[playerid] = 0;
	ClearAnimations(playerid, SYNC_ALL);
	ApplyAnimationEx(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
}


static stock bool:AnimationIsAllowed(playerid)
{
	return GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && g_washroom_timer[playerid] == -1
		&& g_player_info[playerid][pi_cuffed] != 1 && g_player_info[playerid][pi_rope] != 1
		&& g_called_studio[playerid] == 0 && g_mobile[playerid] == INVALID_PLAYER_ID;
}


// Numbers from 1, as in the menu; 0 stops the animation
stock AnimationPlay(playerid, number)
{
	if(!AnimationIsAllowed(playerid))
		return;


	if(number == 0)
	{
		AnimationStop(playerid);

		return;
	}


	if(!(1 <= number <= sizeof ANIMATIONS))
		return;


	number--;

	if(ANIMATIONS[number][an_action] != SPECIAL_ACTION_NONE)
		SetPlayerSpecialActionEx(playerid, ANIMATIONS[number][an_action]);
	else
	{
		ApplyAnimationEx(
			playerid,
			ANIMATIONS[number][an_library],
			ANIMATIONS[number][an_name],
			ANIMATIONS[number][an_delta],
			ANIMATIONS[number][an_loop],
			ANIMATIONS[number][an_lock_x],
			ANIMATIONS[number][an_lock_y],
			ANIMATIONS[number][an_freeze],
			ANIMATIONS[number][an_time]
		);
	}


	PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
	g_is_animating[playerid] = 1;
}


CMD:anim(playerid, params[])
{
	if(!AnimationIsAllowed(playerid))
		return 1;


	new number;

	if(!sscanf(params, "i", number))
		AnimationPlay(playerid, number);
	else
	{
		Dialog_Open(
			playerid,
			Dialog:Animations,
			DIALOG_STYLE_LIST,
			"Анимации",
			"[1] Отдать честь\n[2] Сесть\n[3] Танец 1\n[4] Танец 2\n[5] Стриптиз\n[6] Руки вверх\n[7] Сесть\n[8] Встать\n[9] Замереть\n[10] Смирно\n[11] Рукопожатие\n[12] Привет кулаками\n[13] Пузом в пузо\n[14] Стоять\n[15] Facepalm\n[16] Встать на колени\n[17] Крэк (сидеть)\n[18] Спать\n[19] Сидеть\n[20] Стоять на руках\n[21] Dealer\n[22] Гопник\n[23] Лежать\n[24] Отталкивать\n[25] Пьяная походка",
			"Выбрать",
			"Отмена"
		);
	}


	return 1;
}


// The document in the hand for a second
stock GestureShowCard(playerid)
{
	new const faction = g_player_info[playerid][pi_member];

	// a gang shows its bandana, the others a card
	if(12 <= faction <= 22)
	{
		SetPlayerAttachedObjectEx(
			playerid,
			2,
			18909,
			5,
			0.125999,
			0.047999,
			-0.020000,
			-18.000097,
			47.700019,
			109.699905,
			0.359999,
			1.093999,
			1.278999,
			TEAM_BANDANAS[faction],
			TEAM_BANDANAS[faction]
		);
	}
	else
	{
		SetPlayerAttachedObjectEx(
			playerid,
			2,
			1581,
			5,
			0.092000,
			0.030999,
			-0.006000,
			15.399999,
			82.499771,
			178.099761,
			0.195999,
			0.114999,
			0.221000,
			TEAM_BANDANAS[faction],
			TEAM_BANDANAS[faction]
		);
	}


	TimerStop(g_hide_obj_hands[playerid]);
	g_hide_obj_hands[playerid] = SetTimerEx("HideHandObject", 1255, false, "ii", playerid, 2);
}
