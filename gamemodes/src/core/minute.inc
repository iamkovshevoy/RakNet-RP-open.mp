#if defined _core_minute_included
	#endinput
#endif
#define _core_minute_included

// What happens every minute: the needs and the drugs of the players, the stocks, the information in the chat.

static g_StockMinutes, g_InfoMinutes, g_BargeMinutes;

static stock Minute_Needs(playerid)
{
	if(g_PlayerInfo[playerid][pEat] > 0)
	{
		if(--g_PlayerInfo[playerid][pEat] == 10) SendClientMessage(playerid, -1, "[Потребность] Ваш персонаж проголодался");
	}
	else Need_Hurt(playerid);

	if(g_PlayerInfo[playerid][pDrink] > 0)
	{
		if(--g_PlayerInfo[playerid][pDrink] == 10) SendClientMessage(playerid, -1, "[Потребность] Ваш пресонаж хочет пить");
	}
	else Need_Hurt(playerid);

	if(g_PlayerInfo[playerid][pHygiene] > 0)
	{
		g_PlayerInfo[playerid][pHygiene]--;
		if(g_PlayerInfo[playerid][pHygiene] == 0) Need_UpdateSkin(playerid);
		else if(g_PlayerInfo[playerid][pHygiene] == 10) SendClientMessage(playerid, -1, "[Потребность] Ваш персонаж становится грязным");
	}
}

// The first 15 minutes nothing is seen, then the player falls down every minute, then loses health
static stock Minute_Withdrawal(playerid)
{
	new minutes = g_PlayerInfo[playerid][pWithdrawal];
	if(minutes >= WITHDRAWAL_END)
	{
		g_PlayerInfo[playerid][pWithdrawal] = 0;
		Need_ShowWithdrawal(playerid);
		TogglePlayerControllable_R(playerid, 1);
	}
	else if(minutes >= 0)
	{
		g_PlayerInfo[playerid][pWithdrawal]++;
		Need_ShowWithdrawal(playerid);
		if(minutes >= WITHDRAWAL_START && !IsPlayerInAnyVehicle(playerid)) ApplyAnimation_R(playerid,"CRACK","crckdeth2",4.1,0,1,1,1,1,1);
	}
}

static stock Minute_Player(playerid)
{
	if(g_Mobile[playerid] != INVALID_PLAYER_ID && g_Mobile[g_Mobile[playerid]] == playerid) GivePlayerMoneyPHONE_J(playerid, -5); // only after the answer
	if(++g_PlayerTickCount[playerid] >= 4)
	{
		Minute_Needs(playerid);
		g_PlayerTickCount[playerid] = 0;
	}

	if(g_PlayerInfo[playerid][pHealthUse] > 0) g_PlayerInfo[playerid][pHealthUse]--;
	if(g_PlayerInfo[playerid][pDrugUse] > 0 && --g_PlayerInfo[playerid][pDrugUse] == 0)
	{
		SetPlayerWeather(playerid, g_Tmpweather);
		return;
	}
	if(g_PlayerInfo[playerid][pUnDrugUse] > 0 && --g_PlayerInfo[playerid][pUnDrugUse] == 0)
	{
		g_PlayerInfo[playerid][pWithdrawal] = 0;
		return;
	}
	if(g_PlayerInfo[playerid][pJobCash] > 1000) Minute_Withdrawal(playerid);
	if(g_PlayerInfo[playerid][pInterior] == 0 && g_Death[playerid] == 0) SetPlayerTime(playerid, g_Tmphour, g_Tmpminute);
}

static stock Minute_AddStock(stockIndex, amount)
{
	if(g_LoadingStock[stockIndex] < 100000) Stock_Change(stockIndex, amount);
}

// One thing a minute, the others wait for the next one
static stock Minute_Server()
{
	g_StockMinutes++;
	g_InfoMinutes++;
	g_BargeMinutes++;

	if(g_StockMinutes > 5)
	{
		Minute_AddStock(STOCK_FOOD, 1);
		Minute_AddStock(STOCK_ORE, 1);
		Minute_AddStock(STOCK_WOOD, 1);
		g_StockMinutes = 0;
	}
	else if(g_InfoMinutes > 10)
	{
		SendClientMessageToAll(COLOR_NEON_STAGE_1,"======================= [ Информация ] =======================");
		SendClientMessageToAll(COLOR_NEON_STAGE_1," Получение дополнительных денежных средств: www.raknet.ru");
		SendClientMessageToAll(COLOR_NEON_STAGE_1," Для связи с администрацией введите: /menu");
		SendClientMessageToAll(COLOR_NEON_STAGE_1,"============================================================");
		g_InfoMinutes = 0;
	}
	else if(g_BargeMinutes > 15)
	{
		Minute_AddStock(STOCK_BARGE_WEAPONS, 5);
		g_BargeMinutes = 0;
	}
}

stock Minutes()
{
	foreach(new playerid: Player)
	{
		if(!g_PlayerInfo[playerid][pOnline]) continue;
		Level_GiveWaitingGift(playerid);
		Minute_Player(playerid);
	}
	Minute_Server();
	Restart_Daily();
}
