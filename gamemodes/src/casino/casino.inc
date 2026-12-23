#if defined _casino_casino_included
	#endinput
#endif
#define _casino_casino_included

// Roulette: waiting for the bets, the spin and the payout.

forward CasinoGet(tableid);// Timer
forward CasinoReady(tableid);// Timer

// The time for bets is over: the wheel turns if somebody has made one
public CasinoGet(tableid)
{
	Timer_Stop(g_CasinoPlay[tableid][Casino_Timer_2]);
	for(new i; i < 6; i++)
	{
		if(g_CasinoPlay[tableid][Slot_On_Player_Sector][i] == -1) continue;
		g_CasinoPlay[tableid][status_table] = 1;
		Timer_Stop(g_CasinoPlay[tableid][Casino_Timer]);
		g_CasinoPlay[tableid][Casino_Timer] = SetTimerEx("CasinoReady", 200, true, "i", tableid);
		break;
	}
	return 1;
}

// The seat of the player at the table, or the first free one for playerid -1. Returns -1 if there is none.
stock Casino_FindSeat(tableid, playerid)
{
	for(new seat; seat < 6; seat++)
	{
		if(g_CasinoPlay[tableid][Slot_On_Player][seat] == playerid) return seat;
	}
	return -1;
}

// The marker of a player on the field where the cursor is, every seat has its own colour.
stock Casino_CreateMarker(playerid, tableid, seat)
{
	new field = g_CasinoSectorKey[playerid];
	g_ObjectType[playerid] = 1934 + seat;
	g_ObjectId[playerid] = CreateObject(g_ObjectType[playerid], 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
	AttachObjectToObject(g_ObjectId[playerid], g_CasinoPlay[tableid][object_id][0], X_AND_Y_COORDS[field][X_Coords], X_AND_Y_COORDS[field][Y_Coords], CASINO_HEIGHT);
}

// The arrows move the marker while the player chooses a field. Called 8 times in a second, see clock.inc
stock Casino_MoveMarker(playerid)
{
	new KEY:keys, ud, lr, field = g_CasinoSectorKey[playerid];
	GetPlayerKeys(playerid, keys, ud, lr);

	if(ud == KEY_UP) field = SCAN_NEXT_SECTOR[field][Key_UP];
	else if(ud == KEY_DOWN) field = SCAN_NEXT_SECTOR[field][Key_DOWN];
	else if(lr == KEY_LEFT) field = SCAN_NEXT_SECTOR[field][Key_LEFT];
	else if(lr == KEY_RIGHT) field = SCAN_NEXT_SECTOR[field][Key_RIGHT];
	else return;

	g_CasinoSectorKey[playerid] = field;
	AttachObjectToObject(g_ObjectId[playerid], g_CasinoPlay[g_CasinoTableId[playerid]][object_id][0], X_AND_Y_COORDS[field][X_Coords], X_AND_Y_COORDS[field][Y_Coords], CASINO_HEIGHT);
}

// The place at the table is free again. True if the player had one.
stock bool:Casino_FreeSeat(playerid)
{
	new tableid = g_CasinoTableId[playerid], bool:seated;
	for(new seat; seat < 6; seat++)
	{
		if(g_CasinoPlay[tableid][Slot_On_Player][seat] != playerid) continue;
		g_CasinoPlay[tableid][Slot_On_Player][seat] = g_CasinoPlay[tableid][Slot_On_Player_Sector][seat] = g_CasinoPlay[tableid][Slot_On_Player_Cash][seat] = -1;
		seated = true;
	}
	if(seated) DestroyObject(g_ObjectId[playerid]);
	return seated;
}

// Fields 0-36 are the numbers themselves, the others have a list of numbers that ends with zeros.
static stock bool:Casino_IsWinningField(field, number)
{
	if(field == number) return true;
	if(number == 0) return false;
	for(new CasinoSectorEnum:i = number_0; i <= number_18; i++)
	{
		if(SCAN_NEXT_SECTOR[field][i] == number) return true;
	}
	return false;
}

// Tells the player the result, pays the prize and lets make a new bet.
static stock Casino_FinishSeat(tableid, seat, number)
{
	new playerid = g_CasinoPlay[tableid][Slot_On_Player][seat], field = g_CasinoPlay[tableid][Slot_On_Player_Sector][seat];
	if(field == -1)
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Выпало: %i", number);
		PlayerPlaySound(playerid, 33402, 0.0, 0.0, 0.0);
		return;
	}

	new bet = g_CasinoPlay[tableid][Slot_On_Player_Cash][seat], bool:won = Casino_IsWinningField(field, number);
	if(won)
	{
		new prize = bet * SCAN_NEXT_SECTOR[field][Price_Win];
		SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Выпало: %i | Вы выиграли | Выигрыш: %i$", number, prize);
		GivePlayerMoney_J(playerid, prize);
	}
	else SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Выпало: %i | Вы проиграли | Проигрыш: %i$", number, bet);

	g_CasinoPlay[tableid][Slot_On_Player_Sector][seat] = g_CasinoPlay[tableid][Slot_On_Player_Cash][seat] = -1;
	g_StatusGame[playerid] = 1;

	DestroyObject(g_ObjectId[playerid]);
	Casino_CreateMarker(playerid, tableid, seat);
	PlayerPlaySound(playerid, 33402, 0.0, 0.0, 0.0);
	ApplyAnimation_R(playerid, "CASINO", won ? "Roulette_win" : "Roulette_lose", 4.1, 0, 0, 0, 0, 0, 1);
}

// Shows a new number 5 times a second, the 100th one is the result.
public CasinoReady(tableid)
{
	new bool:last = ++g_CasinoPlay[tableid][Casino_Timer_Count] >= 100;
	new number = random(37), numberText[8], colour = 'w';
	switch(SCAN_NEXT_SECTOR[number][Color])
	{
		case 0: colour = 'y';
		case 1: colour = 'r';
	}
	format(numberText, sizeof(numberText), "~%c~%i", colour, number);

	for(new seat; seat < 6; seat++)
	{
		new playerid = g_CasinoPlay[tableid][Slot_On_Player][seat];
		if(playerid == -1) continue;

		PlayerPlaySound(playerid, last ? 0 : 33400, 0.0, 0.0, 0.0);
		GameTextForPlayer(playerid, "%s", last ? 5000 : 200, 4, numberText);
		if(last) Casino_FinishSeat(tableid, seat, number);
	}

	if(last)
	{
		g_CasinoPlay[tableid][Casino_Timer_Count] = g_CasinoPlay[tableid][status_table] = 0;
		Timer_Stop(g_CasinoPlay[tableid][Casino_Timer]);
	}
	return 1;
}

stock Casino_CreateTables()
{
	for(new table = 1; table < sizeof(g_CasinoPlay); table++)
	{
		new Float:x = CASINO_TBL_ID[table-1][X_COORD], Float:y = CASINO_TBL_ID[table-1][Y_COORD], Float:z = CASINO_TBL_ID[table-1][Z_COORD];
		new class = CASINO_TBL_ID[table-1][TABLE_CLASS];

		g_CasinoPlay[table][table_id] = table;
		g_CasinoPlay[table][table_X] = x;
		g_CasinoPlay[table][table_Y] = y;
		g_CasinoPlay[table][table_Z] = z;
		g_CasinoPlay[table][table_R] = CASINO_TBL_ID[table-1][R_COORD];
		g_CasinoPlay[table][min_price] = CASINO_CLASS_PRICES[class][0];
		g_CasinoPlay[table][max_price] = CASINO_CLASS_PRICES[class][1];

		g_CasinoPlay[table][object_id][0] = CreateObject(1978, x, y, z, 0.0, 0.0, g_CasinoPlay[table][table_R] ? 90.0 : 0.0);
		g_CasinoPlay[table][object_id][1] = CreateObject(1979, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
		AttachObjectToObject(g_CasinoPlay[table][object_id][1], g_CasinoPlay[table][object_id][0], -0.192260,1.346069,-0.019995, 0.0,0.0,0.0, true); // the wheel

		new area = CreateDynamicSphere(x, y, z, 2.0, -1, -1, -1);
		g_AreaType[area] = D_GUN_AREA_TYPE_5;
		g_AreaId[area] = table;

		for(new seat; seat < 6; seat++)
		{
			g_CasinoPlay[table][Slot_On_Player][seat] = -1;
			g_CasinoPlay[table][Slot_On_Player_Sector][seat] = -1;
			g_CasinoPlay[table][Slot_On_Player_Cash][seat] = -1;
		}
		Timer_Stop(g_CasinoPlay[table][Casino_Timer_2]);
		Timer_Stop(g_CasinoPlay[table][Casino_Timer]);
	}
}
