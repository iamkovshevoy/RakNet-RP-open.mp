#if defined _police_police_included
	#endinput
#endif
#define _police_police_included

// Wanted level, evidence at a crime scene.

forward PlayerGiveCrime(playerAccountId,playerid,memberId,SessionToken:session);
forward CLEARWANTEDTIMER(playerid,time);// Timer
forward SEARCHCOOPTIMER(playerid,time);// Timer

stock IsLawFaction(playerid)
{
	switch(g_PlayerInfo[playerid][pMember])
	{
		case 4..6,11:return 1;
	}
	return 0;
}

// The records are read by the site. An issuer or a city of -1 is the server itself, the level 0 clears the records.
static stock Police_WriteRecord(account, issuer, city, const reason[], level)
{
	new query[250];
	if(level > 0) mysql_format(g_SQL, query, sizeof(query), "INSERT INTO `police` (userid,toid,city,reason,value,date) VALUES (%i,%i,%i,'%e',%i,%i)", account, issuer, city, reason, level, g_Unix);
	else format(query, sizeof(query), "DELETE FROM `police` WHERE `userid`=%i", account);
	mysql_tquery(g_SQL, query, "", "");
}

// issuer -1 - the server
stock SetPlayerWantedLevel_R(playerid, level, issuer, const reason[])
{
	g_PlayerInfo[playerid][pWantedPoints] = level;
	SetPlayerWantedLevel(playerid, level);
	if(issuer == -1) Police_WriteRecord(g_PlayerInfo[playerid][pID], -1, -1, reason, level);
	else Police_WriteRecord(g_PlayerInfo[playerid][pID], g_PlayerInfo[issuer][pID], g_PlayerInfo[issuer][pMember], reason, level);
}

// The one who left the evidence is not on the server
public PlayerGiveCrime(playerAccountId,playerid,memberId,SessionToken:session)
{
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if(!rows) return 1;
	new const points = Cache_GetInt(0, "WantedPoints");
	if(points >= 6) return 1;

	new query[80];
	format(query, sizeof(query), "UPDATE members SET WantedPoints=%i WHERE member_id=%i", points + 1, memberId);
	mysql_tquery(g_SQL, query, "", "");
	Police_WriteRecord(memberId, g_PlayerInfo[playerid][pID], g_PlayerInfo[playerid][pMember], "Найдены улики", points + 1);
	return 1;
}

const ITEM_CLEANER_CASE = 739;
const ITEM_POLICE_PDA = 740;

// The evidence where the player stands with this thing in the hands, -1 - none
static stock Evidence_Find(playerid, item)
{
	new const area = g_PlayerAreaID[playerid];
	if(area == -1 || g_AreaType[area] != D_GUN_AREA_TYPE_1 || g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] != item) return -1;
	return g_DGunType[g_AreaId[area]] == 0 ? g_AreaId[area] : -1;
}

static stock Evidence_Start(playerid, &timer, const callback[], time)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix + 2;

	Timer_Stop(timer);
	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	timer = SetTimerEx(callback, 2000, true, "ii", playerid, g_Unix + time);
	return 1;
}

static stock Evidence_Examine(playerid, id)
{
	new const account = g_DGunNumberId[id], criminal = GetPlayerID_MID(account);
	if(criminal == INVALID_PLAYER_ID)
	{
		new query[88];
		format(query, sizeof(query), "SELECT `WantedPoints` FROM members WHERE member_id=%i LIMIT 0,1", account);
		mysql_tquery(g_SQL, query, "PlayerGiveCrime", "iiii", g_PlayerInfo[playerid][pID], playerid, account, _:Session_Get(playerid));
	}
	else if(g_PlayerInfo[criminal][pWantedPoints] < 6) SetPlayerWantedLevel_R(criminal, g_PlayerInfo[criminal][pWantedPoints] + 1, playerid, "Найдены отпечатки на месте преступления");

	ShowMessageTD(playerid, "+", 1, g_DGunItemId[id], account);
	PlayCrimeReportForPlayer(playerid, 0, 16);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Отпечатки совпали, номер отпечаток в базе №%i", account);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, " Преступник был добавлен в базу данных");
	SetPlayerChatBubble(playerid, "Нашел улики", COLOR_NEON_STAGE_3, RADIUS_TAG, 10000);
}

// The one who left the evidence pays for it
static stock Evidence_Destroy(playerid, id)
{
	new const account = g_DGunNumberId[id], criminal = GetPlayerID_MID(account);
	if(criminal == INVALID_PLAYER_ID)
	{
		new query[88];
		format(query, sizeof(query), "UPDATE members SET Bank=Bank-800 WHERE member_id=%i AND Bank>800", account);
		mysql_tquery(g_SQL, query, "PlayerGiveMoneyOffline", "iiii", g_PlayerInfo[playerid][pID], playerid, 800, _:Session_Get(playerid));
	}
	else
	{
		if(g_PlayerInfo[criminal][pBank] > 800)
		{
			GivePlayerMoneyBANK_J(criminal, -800);
			GivePlayerMoneyBANK_J(playerid, 800);
		}
		SendClientMessage(criminal, COLOR_NEON_STAGE_3, "Ваши улики на месте преступления были уничтожены");
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы уничтожили улики");
	SetPlayerChatBubble(playerid, "Уничтожил улики", COLOR_NEON_STAGE_3, RADIUS_TAG, 10000);
}

// Every 2 seconds until the time is over or the player goes away. Returns the evidence when it is ready.
static stock Evidence_OnTimer(playerid, &timer, item, time)
{
	new const id = Evidence_Find(playerid, item);
	if(id != -1 && g_Unix < time)
	{
		ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
		return -1;
	}
	if(id != -1) PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(timer);
	return id;
}

stock start_searchcoop(playerid, time)
{
	return Evidence_Start(playerid, g_SearchcoopTimer[playerid], "SEARCHCOOPTIMER", time);
}

public SEARCHCOOPTIMER(playerid,time)
{
	new const id = Evidence_OnTimer(playerid, g_SearchcoopTimer[playerid], ITEM_POLICE_PDA, time);
	if(id == -1) return 1;
	Evidence_Examine(playerid, id);
	DGun_Remove(g_PlayerAreaID[playerid], id);
	return 1;
}

stock start_clearwanted(playerid, time)
{
	return Evidence_Start(playerid, g_ClearwantedTimer[playerid], "CLEARWANTEDTIMER", time);
}

public CLEARWANTEDTIMER(playerid,time)
{
	new const id = Evidence_OnTimer(playerid, g_ClearwantedTimer[playerid], ITEM_CLEANER_CASE, time);
	if(id == -1) return 1;
	Evidence_Destroy(playerid, id);
	DGun_Remove(g_PlayerAreaID[playerid], id);
	return 1;
}

// The handcuffs are off, if there were any
stock Cuffs_TakeOff(playerid)
{
	if(g_PlayerInfo[playerid][pCuffed] != 1) return;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	RemovePlayerAttachedObject_R(playerid, 8);
	g_PlayerInfo[playerid][pCuffed] = 0;
	mysql_player_update_int(playerid, "Cuffed", 0);
}
