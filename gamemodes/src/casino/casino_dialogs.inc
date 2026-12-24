#if defined _casino_casino_dialogs_included
	#endinput
#endif
#define _casino_casino_dialogs_included

static stock CasinoAskBet(playerid)
{
	new
		bet_prompt_text[147],
		tableid = g_casino_table_id[playerid],
		field = g_casino_sector_key[playerid];

	format(bet_prompt_text, sizeof bet_prompt_text, "%s\nВаша ставка умножается на х%i\n\nСколько хотите поставить?\nот %i$ до %i$",
		SCAN_NEXT_SECTOR[field][cs_info], SCAN_NEXT_SECTOR[field][cs_price_win], g_casino_play[tableid][ct_min_price], g_casino_play[tableid][ct_max_price]);
	Dialog_Open(playerid, Dialog:CasinoBet, DIALOG_STYLE_INPUT, "Ставка", bet_prompt_text, "Готово", "Отмена");
}


// The key of sprint at a table: to sit down or to make a bet.
stock CasinoOnPlayKey(playerid)
{
	new tableid = g_casino_table_id[playerid];

	if(g_status_game[playerid] == 0)
	{
		new join_text[73];

		format(
			join_text,
			sizeof join_text,
			"Хотите сыграть?\nМинимальная ставка за столом от %i$ до %i$",
			g_casino_play[tableid][ct_min_price],
			g_casino_play[tableid][ct_max_price]
		);
		Dialog_Open(playerid, Dialog:CasinoJoin, DIALOG_STYLE_MSGBOX, "Вход за столик", join_text, "Выбрать", "Отмена");
	}

	else if(g_status_game[playerid] == 1)
	{
		if(g_casino_play[tableid][ct_status] == 1)
			SendClientMessage(playerid, COLOR_NOTICE, "Ставки больше не принимаются");
		else
			CasinoAskBet(playerid);
	}
}


static const CASINO_CHIPS[] = {1902, 1921, 1903, 1901, 1904, 1911}; // by the seat, they lie on the field instead of the marker

// The marker turns into a chip on the same field
static stock CasinoPlaceChip(playerid, tableid, seat)
{
	new field = g_casino_sector_key[playerid];

	DestroyObject(g_object_id[playerid]);
	g_object_type[playerid] = CASINO_CHIPS[seat];
	g_object_id[playerid] = CreateObject(g_object_type[playerid], 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
	AttachObjectToObject(
		g_object_id[playerid],
		g_casino_play[tableid][ct_object_id][0],
		X_AND_Y_COORDS[field][cc_x],
		X_AND_Y_COORDS[field][cc_y],
		-0.17,
		0.0,
		0.0,
		0.0,
		true
	);
}


// The first bet at the table starts the countdown to the spin
static stock CasinoOnBet(tableid)
{
	new bets;

	for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
	{
		if(g_casino_play[tableid][ct_seat_sector][seat] != -1)
			bets++;
	}


	if(bets != 1)
		return;


	for(new seat = 0; seat < MAX_CASINO_SEATS; seat++)
	{
		if(g_casino_play[tableid][ct_seat_player][seat] != -1)
			SendClientMessage(g_casino_play[tableid][ct_seat_player][seat], COLOR_NOTICE, "Первая ставка, через 10 секунд будет раскручена рулетка");
	}


	TimerStop(g_casino_play[tableid][ct_timer_bets]);
	g_casino_play[tableid][ct_timer_bets] = SetTimerEx("CasinoStartWheel", 10200, true, "i", tableid);
}


DialogResponse:CasinoBet(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new
		tableid = g_casino_table_id[playerid],
		field = g_casino_sector_key[playerid],
		bet = strval(inputtext);

	if(g_casino_play[tableid][ct_status] == 1)
		return SendClientMessage(playerid, COLOR_NOTICE, "Ставки больше не принимаются");


	if(inputtext[0] == EOS || !(g_casino_play[tableid][ct_min_price] <= bet <= g_casino_play[tableid][ct_max_price]))
	{
		CasinoAskBet(playerid);

		return 1;
	}


	if(g_player_info[playerid][pi_cash] < bet)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");
		CasinoAskBet(playerid);

		return 1;
	}


	new seat = CasinoFindSeat(tableid, playerid);

	if(seat == -1)
		return 1;


	CasinoPlaceChip(playerid, tableid, seat);
	g_status_game[playerid] = 2;
	MoneyGiveCash(playerid, -bet);
	g_casino_play[tableid][ct_seat_sector][seat] = field;
	g_casino_play[tableid][ct_seat_cash][seat] = bet;
	SendClientMessage(playerid, COLOR_NOTICE, "Ваша ставка %i$ | Возможный выигрыш %i$", bet, bet * SCAN_NEXT_SECTOR[field][cs_price_win]);
	ApplyAnimationEx(playerid, "CASINO", "Roulette_bet", 4.1, 0, 0, 0, 0, 0, 1);
	CasinoOnBet(tableid);


	return 1;
}


DialogResponse:CasinoJoin(playerid, response, listitem, inputtext[])
{
	new tableid = g_casino_table_id[playerid];

	if(!response)
		return 1;


	if(tableid <= 0)
		return 1;


	if(g_status_game[playerid] != 0)
		return 1;


	new seat = CasinoFindSeat(tableid, -1);

	if(seat == -1)
		return SendClientMessage(playerid, COLOR_NOTICE, "За столиком нет свободных мест");


	g_casino_play[tableid][ct_seat_player][seat] = playerid;
	g_casino_play[tableid][ct_seat_sector][seat] = g_casino_play[tableid][ct_seat_cash][seat] = -1;
	g_casino_sector_key[playerid] = 0;
	g_status_game[playerid] = 1;
	TogglePlayerControllableEx(playerid, 0);

	// The camera is above the table, on the side of the players
	new
		Float:x = g_casino_play[tableid][ct_table_x],
		Float:y = g_casino_play[tableid][ct_table_y],
		Float:z = g_casino_play[tableid][ct_table_z];

	if(g_casino_play[tableid][ct_rotation] == 0)
		SetPlayerCameraPos(playerid, x - 1.0, y, z + 4.0);
	else
		SetPlayerCameraPos(playerid, x, y - 1.0, z + 4.0);


	SetPlayerCameraLookAt(playerid, x, y, z);
	CasinoCreateMarker(playerid, tableid, seat);


	return 1;
}


DialogResponse:CasinoLeave(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!CasinoFreeSeat(playerid))
		return 1;


	g_casino_sector_key[playerid] = g_status_game[playerid] = 0;
	TogglePlayerControllableEx(playerid, 1);
	SetCameraBehindPlayer(playerid);
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);


	return 1;
}
