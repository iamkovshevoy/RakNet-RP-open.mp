#if defined _core_minute_included
	#endinput
#endif
#define _core_minute_included

// What happens every minute: the needs and the drugs of the players, the stocks, the information in the chat.

static g_stock_minutes;
static g_info_minutes;
static g_barge_minutes;

static stock MinuteNeeds(playerid)
{
	if(g_player_info[playerid][pi_eat] > 0)
	{
		if(--g_player_info[playerid][pi_eat] == 10)
			SendClientMessage(playerid, -1, "[Потребность] Ваш персонаж проголодался");
	}
	else
		NeedHurt(playerid);


	if(g_player_info[playerid][pi_drink] > 0)
	{
		if(--g_player_info[playerid][pi_drink] == 10)
			SendClientMessage(playerid, -1, "[Потребность] Ваш персонаж хочет пить");
	}
	else
		NeedHurt(playerid);


	if(g_player_info[playerid][pi_hygiene] > 0)
	{
		g_player_info[playerid][pi_hygiene]--;

		if(g_player_info[playerid][pi_hygiene] == 0)
			NeedUpdateSkin(playerid);

		else if(g_player_info[playerid][pi_hygiene] == 10)
			SendClientMessage(playerid, -1, "[Потребность] Ваш персонаж становится грязным. Примите ванну в доме (/hm), иначе надетая одежда пропадёт");
	}
}


// The first 15 minutes nothing is seen, then the player falls down every minute, then loses health
static stock MinuteWithdrawal(playerid)
{
	new minutes = g_player_info[playerid][pi_withdrawal];

	if(minutes >= WITHDRAWAL_END)
	{
		g_player_info[playerid][pi_withdrawal] = 0;
		NeedShowWithdrawal(playerid);
		TogglePlayerControllableEx(playerid, 1);
	}

	else if(minutes >= 0)
	{
		g_player_info[playerid][pi_withdrawal]++;
		NeedShowWithdrawal(playerid);

		if(minutes >= WITHDRAWAL_START && !IsPlayerInAnyVehicle(playerid))
			ApplyAnimationEx(playerid, "CRACK", "crckdeth2", 4.1, 0, 1, 1, 1, 1, 1);
	}
}


static stock MinutePlayer(playerid)
{
	InventoryStoreSave(playerid);

	if(g_mobile[playerid] != INVALID_PLAYER_ID && g_mobile[g_mobile[playerid]] == playerid) // only after the answer
		MoneyGivePhone(playerid, -5);


	if(++g_player_tick_count[playerid] >= 4)
	{
		MinuteNeeds(playerid);
		g_player_tick_count[playerid] = 0;
	}


	if(g_player_info[playerid][pi_health_use] > 0)
		g_player_info[playerid][pi_health_use]--;


	if(g_player_info[playerid][pi_drug_use] > 0 && --g_player_info[playerid][pi_drug_use] == 0)
	{
		SetPlayerWeather(playerid, g_weather);

		return;
	}


	if(g_player_info[playerid][pi_un_drug_use] > 0 && --g_player_info[playerid][pi_un_drug_use] == 0)
	{
		g_player_info[playerid][pi_withdrawal] = 0;

		return;
	}


	if(g_player_info[playerid][pi_job_cash] > 1000)
		MinuteWithdrawal(playerid);


	if(g_player_info[playerid][pi_interior] == 0 && g_death[playerid] == 0)
		SetPlayerTime(playerid, g_hour, g_minute);
}


static stock MinuteAddStock(stock_index, amount)
{
	if(g_loading_stock[stock_index] < 100000)
		StockChange(stock_index, amount);
}


// One thing a minute, the others wait for the next one
static stock MinuteServer()
{
	g_stock_minutes++;
	g_info_minutes++;
	g_barge_minutes++;

	if(g_stock_minutes > 5)
	{
		MinuteAddStock(STOCK_FOOD, 1);
		MinuteAddStock(STOCK_ORE, 1);
		MinuteAddStock(STOCK_WOOD, 1);
		g_stock_minutes = 0;
	}

	else if(g_info_minutes > 10)
	{
		SendClientMessageToAll(COLOR_SUCCESS, "======================= [ Информация ] =======================");
		SendClientMessageToAll(COLOR_SUCCESS, " Получение дополнительных денежных средств: www.raknet.ru");
		SendClientMessageToAll(COLOR_SUCCESS, " Для связи с администрацией введите: /menu");
		SendClientMessageToAll(COLOR_SUCCESS, "============================================================");
		g_info_minutes = 0;
	}

	else if(g_barge_minutes > 15)
	{
		MinuteAddStock(STOCK_BARGE_WEAPONS, 5);
		g_barge_minutes = 0;
	}
}


stock Minutes()
{
	foreach(new playerid: Player)
	{
		if(g_player_info[playerid][pi_online] == 0)
			continue;


		LevelGiveWaitingGift(playerid);
		MinutePlayer(playerid);
	}


	MinuteServer();
	RestartDaily();
}
