#if defined _casino_casino_dialogs_included
	#endinput
#endif
#define _casino_casino_dialogs_included

static stock Casino_AskBet(playerid)
{
	new betPromptText[147], tableid = g_CasinoTableId[playerid], field = g_CasinoSectorKey[playerid];
	format(betPromptText, sizeof(betPromptText), "%s\nВаша ставка умножается на х%i\n\nСколько хотите поставить?\nот %i$ до %i$",
		SCAN_NEXT_SECTOR[field][Info], SCAN_NEXT_SECTOR[field][Price_Win], g_CasinoPlay[tableid][min_price], g_CasinoPlay[tableid][max_price]);
	Dialog_Open(playerid, Dialog:CasinoBet, DIALOG_STYLE_INPUT, "Ставка", betPromptText, "Готово", "Отмена");
}

// The key of sprint at a table: to sit down or to make a bet.
stock Casino_OnPlayKey(playerid)
{
	new tableid = g_CasinoTableId[playerid];
	if(g_StatusGame[playerid] == 0)
	{
		new joinText[73];
		format(joinText, sizeof(joinText), "Хотите сыграть?\nМинимальная ставка за столом от %i$ до %i$", g_CasinoPlay[tableid][min_price], g_CasinoPlay[tableid][max_price]);
		Dialog_Open(playerid, Dialog:CasinoJoin, DIALOG_STYLE_MSGBOX, "Вход за столик", joinText, "Выбрать", "Отмена");
	}
	else if(g_StatusGame[playerid] == 1)
	{
		if(g_CasinoPlay[tableid][status_table] == 1) SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Ставки больше не принимаются");
		else Casino_AskBet(playerid);
	}
}

static const CASINO_CHIPS[] = {1902, 1921, 1903, 1901, 1904, 1911}; // by the seat, they lie on the field instead of the marker

// The marker turns into a chip on the same field
static stock Casino_PlaceChip(playerid, tableid, seat)
{
	new field = g_CasinoSectorKey[playerid];
	DestroyObject(g_ObjectId[playerid]);
	g_ObjectType[playerid] = CASINO_CHIPS[seat];
	g_ObjectId[playerid] = CreateObject(g_ObjectType[playerid], 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
	AttachObjectToObject(g_ObjectId[playerid], g_CasinoPlay[tableid][object_id][0], X_AND_Y_COORDS[field][X_Coords], X_AND_Y_COORDS[field][Y_Coords], -0.17, 0.0, 0.0, 0.0, true);
}

// The first bet at the table starts the countdown to the spin
static stock Casino_OnBet(tableid)
{
	new bets;
	for(new seat; seat < 6; seat++)
	{
		if(g_CasinoPlay[tableid][Slot_On_Player_Sector][seat] != -1) bets++;
	}
	if(bets != 1) return;

	for(new seat; seat < 6; seat++)
	{
		if(g_CasinoPlay[tableid][Slot_On_Player][seat] != -1) SendClientMessage(g_CasinoPlay[tableid][Slot_On_Player][seat], COLOR_NEON_STAGE_2, "Первая ставка, через 10 секунд будет раскручена рулетка");
	}
	Timer_Stop(g_CasinoPlay[tableid][Casino_Timer_2]);
	g_CasinoPlay[tableid][Casino_Timer_2] = SetTimerEx("CasinoGet", 10200, true, "i", tableid);
}

DialogResponse:CasinoBet(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new tableid = g_CasinoTableId[playerid], field = g_CasinoSectorKey[playerid], bet = strval(inputtext);
	if(g_CasinoPlay[tableid][status_table] == 1) return SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Ставки больше не принимаются");
	if(!strlen(inputtext) || !(g_CasinoPlay[tableid][min_price] <= bet <= g_CasinoPlay[tableid][max_price]))
	{
		Casino_AskBet(playerid);
		return 1;
	}
	if(g_PlayerInfo[playerid][pRCash] < bet)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");
		Casino_AskBet(playerid);
		return 1;
	}

	new seat = Casino_FindSeat(tableid, playerid);
	if(seat == -1) return 1;

	Casino_PlaceChip(playerid, tableid, seat);
	g_StatusGame[playerid] = 2;
	GivePlayerMoney_J(playerid, -bet);
	g_CasinoPlay[tableid][Slot_On_Player_Sector][seat] = field;
	g_CasinoPlay[tableid][Slot_On_Player_Cash][seat] = bet;
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Ваша ставка %i$ | Возможный выигрыш %i$", bet, bet * SCAN_NEXT_SECTOR[field][Price_Win]);
	ApplyAnimation_R(playerid, "CASINO", "Roulette_bet", 4.1, 0, 0, 0, 0, 0, 1);
	Casino_OnBet(tableid);
	return 1;
}

DialogResponse:CasinoJoin(playerid, response, listitem, inputtext[])
{
	new tableid = g_CasinoTableId[playerid];
	if(!response || tableid <= 0 || g_StatusGame[playerid] != 0) return 1;

	new seat = Casino_FindSeat(tableid, -1);
	if(seat == -1) return SendClientMessage(playerid, COLOR_NEON_STAGE_2, "За столиком нет свободных мест");

	g_CasinoPlay[tableid][Slot_On_Player][seat] = playerid;
	g_CasinoPlay[tableid][Slot_On_Player_Sector][seat] = g_CasinoPlay[tableid][Slot_On_Player_Cash][seat] = -1;
	g_CasinoSectorKey[playerid] = 0;
	g_StatusGame[playerid] = 1;
	TogglePlayerControllable_R(playerid, 0);

	// The camera is above the table, on the side of the players
	new Float:x = g_CasinoPlay[tableid][table_X], Float:y = g_CasinoPlay[tableid][table_Y], Float:z = g_CasinoPlay[tableid][table_Z];
	if(g_CasinoPlay[tableid][table_R] == 0) SetPlayerCameraPos(playerid, x - 1.0, y, z + 4.0);
	else SetPlayerCameraPos(playerid, x, y - 1.0, z + 4.0);
	SetPlayerCameraLookAt(playerid, x, y, z);
	Casino_CreateMarker(playerid, tableid, seat);
	return 1;
}

DialogResponse:CasinoLeave(playerid, response, listitem, inputtext[])
{
	if(!response || !Casino_FreeSeat(playerid)) return 1;

	g_CasinoSectorKey[playerid] = g_StatusGame[playerid] = 0;
	TogglePlayerControllable_R(playerid,1);
	SetCameraBehindPlayer(playerid);
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	return 1;
}
