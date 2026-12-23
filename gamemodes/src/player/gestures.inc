#if defined _player_gestures_included
	#endinput
#endif
#define _player_gestures_included

// Short animations and effects that end by a timer: talking, giving a thing, a thing in the hands, being drunk.

forward ClearAnim(playerid);
forward Anims(giveplayerid);
forward HideObjectsHands(playerid,index);
forward DRINKTIMER(playerid,time);

stock settalk(playerid, time)
{
	if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
	{
		ApplyAnimation_R(playerid,"PED","IDLE_chat",4.1,0,1,1,1,1,1);
		Timer_Stop(g_ChatAnim[playerid]);
		if(time > 50) time = 50;
		g_ChatAnim[playerid] = SetTimerEx("ClearAnim", time * 60, false, "i", playerid);
	}
	return 1;
}

public ClearAnim(playerid)
{
	if(g_ChatAnim[playerid] > -1)
	{
		ApplyAnimation_R(playerid,"CARRY","crry_prtial",4.0,0,0,0,0,0,1);
		g_ChatAnim[playerid] = -1;
	}
	return 1;
}

public Anims(giveplayerid)
{
	if(g_GiverTimers[giveplayerid] > -1)
	{
		ApplyAnimation_R(giveplayerid,"INT_SHOP","shop_shelf",4.1,0,0,0,0,0,1);
		g_GiverTimers[giveplayerid] = -1;
	}
	return 1;
}

public HideObjectsHands(playerid,index)
{
	if(g_HideObjHands[playerid] > -1)
	{
		if(IsPlayerAttachedObjectSlotUsed(playerid, index))RemovePlayerAttachedObject(playerid, index);
		g_HideObjHands[playerid] = -1;
	}
	return 1;
}

stock setdrink(playerid, time)
{
	Timer_Stop(g_DrinkTimer[playerid]);
	g_DrinkTimer[playerid] = SetTimerEx("DRINKTIMER", 2000, true, "ii", playerid,g_Unix + time);
	return 1;
}

public DRINKTIMER(playerid,time)
{
	if(g_Unix < time)
	{
		SetPlayerDrunkLevel(playerid, 4900);
		return 1;
	}
	Timer_Stop(g_DrinkTimer[playerid]);
	return 1;
}

// ------------------------------ /anim ------------------------------

enum AnimationEnum
{
	SPECIAL_ACTION:animationAction, // instead of an animation, when it is not SPECIAL_ACTION_NONE
	animationLibrary[13],
	animationName[18],
	Float:animationDelta,
	animationLoop,
	animationLockX,
	animationLockY,
	animationFreeze,
	animationTime
};

// In the order of the menu
static const ANIMATIONS[][AnimationEnum] =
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

stock Animation_Stop(playerid)
{
	g_IsAnimating[playerid] = 0;
	ClearAnimations(playerid, SYNC_ALL);
	ApplyAnimation_R(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
}

static stock bool:Animation_IsAllowed(playerid)
{
	return GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && g_WashroomTimer[playerid] == -1
		&& g_PlayerInfo[playerid][pCuffed] != 1 && g_PlayerInfo[playerid][pRope] != 1
		&& g_CalledStudio[playerid] == 0 && g_Mobile[playerid] == INVALID_PLAYER_ID;
}

// Numbers from 1, as in the menu; 0 stops the animation
stock Animation_Play(playerid, number)
{
	if(!Animation_IsAllowed(playerid)) return;
	if(number == 0)
	{
		Animation_Stop(playerid);
		return;
	}
	if(!(1 <= number <= sizeof(ANIMATIONS))) return;

	number--;
	if(ANIMATIONS[number][animationAction] != SPECIAL_ACTION_NONE) SetPlayerSpecialAction_R(playerid, ANIMATIONS[number][animationAction]);
	else ApplyAnimation_R(playerid, ANIMATIONS[number][animationLibrary], ANIMATIONS[number][animationName], ANIMATIONS[number][animationDelta], ANIMATIONS[number][animationLoop], ANIMATIONS[number][animationLockX], ANIMATIONS[number][animationLockY], ANIMATIONS[number][animationFreeze], ANIMATIONS[number][animationTime]);
	PlayerPlaySound(playerid, 1058, 0.0, 0.0, 0.0);
	g_IsAnimating[playerid] = 1;
}

CMD:anim(playerid, params[])
{
	if(!Animation_IsAllowed(playerid)) return 1;
	new number;
	if(!sscanf(params, "i", number)) Animation_Play(playerid, number);
	else Dialog_Open(playerid, Dialog:Animations, DIALOG_STYLE_LIST, "Анимации", "[1] Отдать честь\n[2] Сесть\n[3] Танец 1\n[4] Танец 2\n[5] Стриптиз\n[6] Руки вверх\n[7] Сесть\n[8] Встать\n[9] Замереть\n[10] Смирно\n[11] Рукопожатие\n[12] Привет кулаками\n[13] Пузом в пузо\n[14] Стоять\n[15] Facepalm\n[16] Встать на колени\n[17] Крэк (сидеть)\n[18] Спать\n[19] Сидеть\n[20] Стоять на руках\n[21] Dealer\n[22] Гопник\n[23] Лежать\n[24] Отталкивать\n[25] Пьяная походка", "Выбрать", "Отмена");
	return 1;
}

// The document in the hand for a second
stock Gesture_ShowCard(playerid)
{
	new const faction = g_PlayerInfo[playerid][pMember];
	// a gang shows its bandana, the others a card
	if(12 <= faction <= 22) SetPlayerAttachedObject_R(playerid, 2, 18909, 5, 0.125999, 0.047999, -0.020000, -18.000097, 47.700019, 109.699905, 0.359999, 1.093999, 1.278999, TEAM_BANDANAS[faction], TEAM_BANDANAS[faction]);
	else SetPlayerAttachedObject_R(playerid, 2, 1581, 5, 0.092000, 0.030999, -0.006000, 15.399999, 82.499771, 178.099761, 0.195999, 0.114999, 0.221000, TEAM_BANDANAS[faction], TEAM_BANDANAS[faction]);
	Timer_Stop(g_HideObjHands[playerid]);
	g_HideObjHands[playerid] = SetTimerEx("HideObjectsHands", 1255, false, "ii", playerid, 2);
}
