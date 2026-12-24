#if defined _casino_casino_included
	#endinput
#endif
#define _casino_casino_included

// Roulette: waiting for the bets, the spin and the payout.

forward CasinoStartWheel(tableid); // Timer
forward CasinoTurnWheel(tableid); // Timer

// The time for bets is over: the wheel turns if somebody has made one
public CasinoStartWheel(tableid)
{
	TimerStop(g_casino_play[tableid][ct_timer_bets]);

	for(new i = 0; i < MAX_CASINO_SEATS; i++)
	{
		if(g_casino_play[tableid][ct_seat_sector][i] == -1)
			continue;


		g_casino_play[tableid][ct_status] = 1;
		TimerStop(g_casino_play[tableid][ct_timer]);
		g_casino_play[tableid][ct_timer] = SetTimerEx("CasinoTurnWheel", 200, true, "i", tableid);
		break;
	}

	return 1;
}


// The seat of the player at the table, or the first free one for playerid -1. Returns -1 if there is none.
stock CasinoFindSeat(tableid, playerid)
{
	for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
	{
		if(g_casino_play[tableid][ct_seat_player][seat] == playerid)
			return seat;
	}

	return -1;
}


// The marker of a player on the field where the cursor is, every seat has its own colour.
stock CasinoCreateMarker(playerid, tableid, seat)
{
	new field = g_casino_sector_key[playerid];

	g_object_type[playerid] = 1934 + seat;
	g_object_id[playerid] = CreateObject(g_object_type[playerid], 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
	AttachObjectToObject(
		g_object_id[playerid],
		g_casino_play[tableid][ct_object_id][0],
		X_AND_Y_COORDS[field][cc_x],
		X_AND_Y_COORDS[field][cc_y],
		CASINO_HEIGHT
	);
}


// The arrows move the marker while the player chooses a field. Called 8 times in a second, see clock.inc
stock CasinoMoveMarker(playerid)
{
	new
		KEY:keys,
		ud,
		lr,
		field = g_casino_sector_key[playerid];

	GetPlayerKeys(playerid, keys, ud, lr);

	if(ud == KEY_UP)
		field = SCAN_NEXT_SECTOR[field][cs_key_up];

	else if(ud == KEY_DOWN)
		field = SCAN_NEXT_SECTOR[field][cs_key_down];

	else if(lr == KEY_LEFT)
		field = SCAN_NEXT_SECTOR[field][cs_key_left];

	else if(lr == KEY_RIGHT)
		field = SCAN_NEXT_SECTOR[field][cs_key_right];

	else
		return;


	g_casino_sector_key[playerid] = field;
	AttachObjectToObject(
		g_object_id[playerid],
		g_casino_play[g_casino_table_id[playerid]][ct_object_id][0],
		X_AND_Y_COORDS[field][cc_x],
		X_AND_Y_COORDS[field][cc_y],
		CASINO_HEIGHT
	);
}


// The place at the table is free again. True if the player had one.
stock bool:CasinoFreeSeat(playerid)
{
	new
		tableid = g_casino_table_id[playerid],
		bool:seated;

	for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
	{
		if(g_casino_play[tableid][ct_seat_player][seat] != playerid)
			continue;


		g_casino_play[tableid][ct_seat_player][seat] = g_casino_play[tableid][ct_seat_sector][seat] = g_casino_play[tableid][ct_seat_cash][seat] = -1;
		seated = true;
	}


	if(seated)
		DestroyObject(g_object_id[playerid]);


	return seated;
}


// Fields 0-36 are the numbers themselves, the others have a list of numbers that ends with zeros.
static stock bool:CasinoIsWinningField(field, number)
{
	if(field == number)
		return true;


	if(number == 0)
		return false;


	for(new E_CASINO_SECTOR:i = cs_number_0; i <= cs_number_18; i++)
	{
		if(SCAN_NEXT_SECTOR[field][i] == number)
			return true;
	}


	return false;
}


// Tells the player the result, pays the prize and lets make a new bet.
static stock CasinoFinishSeat(tableid, seat, number)
{
	new
		playerid = g_casino_play[tableid][ct_seat_player][seat],
		field = g_casino_play[tableid][ct_seat_sector][seat];

	if(field == -1)
	{
		SendClientMessage(playerid, COLOR_NOTICE, "Выпало: %i", number);
		PlayerPlaySound(playerid, 33402, 0.0, 0.0, 0.0);

		return;
	}


	new
		bet = g_casino_play[tableid][ct_seat_cash][seat],
		bool:won = CasinoIsWinningField(field, number);

	if(won)
	{
		new prize = bet * SCAN_NEXT_SECTOR[field][cs_price_win];

		SendClientMessage(playerid, COLOR_NOTICE, "Выпало: %i | Вы выиграли | Выигрыш: %i$", number, prize);
		MoneyGiveCash(playerid, prize);
	}
	else
		SendClientMessage(playerid, COLOR_NOTICE, "Выпало: %i | Вы проиграли | Проигрыш: %i$", number, bet);


	g_casino_play[tableid][ct_seat_sector][seat] = g_casino_play[tableid][ct_seat_cash][seat] = -1;
	g_status_game[playerid] = 1;

	DestroyObject(g_object_id[playerid]);
	CasinoCreateMarker(playerid, tableid, seat);
	PlayerPlaySound(playerid, 33402, 0.0, 0.0, 0.0);
	ApplyAnimationEx(playerid, "CASINO", won ? "Roulette_win" : "Roulette_lose", 4.1, 0, 0, 0, 0, 0, 1);
}


// Shows a new number 5 times a second, the 100th one is the result.
public CasinoTurnWheel(tableid)
{
	new bool:last = ++g_casino_play[tableid][ct_timer_count] >= 100;
	new
		number = random(37),
		number_text[8],
		colour = 'w';

	switch(SCAN_NEXT_SECTOR[number][ii_color])
	{
		case 0:
			colour = 'y';

		case 1:
			colour = 'r';
	}


	format(number_text, sizeof number_text, "~%c~%i", colour, number);

	for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
	{
		new playerid = g_casino_play[tableid][ct_seat_player][seat];

		if(playerid == -1)
			continue;


		PlayerPlaySound(playerid, last ? 0 : 33400, 0.0, 0.0, 0.0);
		GameTextForPlayer(playerid, "%s", last ? 5000 : 200, 4, number_text);

		if(last)
			CasinoFinishSeat(tableid, seat, number);
	}


	if(last)
	{
		g_casino_play[tableid][ct_timer_count] = g_casino_play[tableid][ct_status] = 0;
		TimerStop(g_casino_play[tableid][ct_timer]);
	}


	return 1;
}


stock CasinoCreateTables()
{
	for(new table = 1; table < sizeof g_casino_play; table++)
	{
		new
			Float:x = CASINO_TBL_ID[table - 1][ctp_x],
			Float:y = CASINO_TBL_ID[table - 1][ctp_y],
			Float:z = CASINO_TBL_ID[table - 1][ctp_z];
		new class = CASINO_TBL_ID[table - 1][ctp_class];

		g_casino_play[table][ct_id] = table;
		g_casino_play[table][ct_table_x] = x;
		g_casino_play[table][ct_table_y] = y;
		g_casino_play[table][ct_table_z] = z;
		g_casino_play[table][ct_rotation] = CASINO_TBL_ID[table - 1][ctp_rotation];
		g_casino_play[table][ct_min_price] = CASINO_CLASS_PRICES[class][0];
		g_casino_play[table][ct_max_price] = CASINO_CLASS_PRICES[class][1];

		g_casino_play[table][ct_object_id][0] = CreateObject(1978, x, y, z, 0.0, 0.0, g_casino_play[table][ct_rotation] ? 90.0 : 0.0);
		g_casino_play[table][ct_object_id][1] = CreateObject(1979, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
		AttachObjectToObject(g_casino_play[table][ct_object_id][1], g_casino_play[table][ct_object_id][0], -0.192260, 1.346069, -0.019995, 0.0, 0.0, 0.0, true); // the wheel

		new area = CreateDynamicSphere(x, y, z, 2.0, -1, -1, -1);

		g_area_type[area] = AREA_TYPE_CASINO_TABLE;
		g_area_id[area] = table;

		for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
		{
			g_casino_play[table][ct_seat_player][seat] = -1;
			g_casino_play[table][ct_seat_sector][seat] = -1;
			g_casino_play[table][ct_seat_cash][seat] = -1;
		}


		TimerStop(g_casino_play[table][ct_timer_bets]);
		TimerStop(g_casino_play[table][ct_timer]);
	}
}
