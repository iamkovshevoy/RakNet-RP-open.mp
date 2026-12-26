#if defined _police_police_included
	#endinput
#endif
#define _police_police_included

// Wanted level, evidence at a crime scene.

forward OnOfflineWantedLoaded(player_account_id, playerid, member_id, SessionToken:session);
forward EvidenceCleanTimer(playerid, time); // Timer
forward EvidenceStudyTimer(playerid, time); // Timer

stock IsLawFaction(playerid)
{
	switch(g_player_info[playerid][pi_member])
	{
		case 4..6, 11:
			return 1;
	}

	return 0;
}


// The records are read by the site. An issuer or a city of -1 is the server itself, the level 0 clears the records.
static stock PoliceWriteRecord(account, issuer, city, const reason[], level)
{
	new query[282];

	if(level > 0)
	{
		mysql_format(
			g_sql,
			query,
			sizeof query,
			"INSERT INTO `"TBL_POLICE"` (`userid`, `toid`, `city`, `reason`, `value`, `date`) \
				VALUES ('%i', '%i', '%i', '%e', '%i', '%i')",
			account,
			issuer,
			city,
			reason,
			level,
			g_unix
		);
	}
	else
		format(query, sizeof query, "DELETE FROM `"TBL_POLICE"` WHERE `userid` = '%i'", account);


	mysql_tquery(g_sql, query, "", "");
}


// issuer -1 - the server
stock SetPlayerWantedLevelEx(playerid, level, issuer, const reason[])
{
	g_player_info[playerid][pi_wanted_points] = level;
	SetPlayerWantedLevel(playerid, level);

	if(issuer == -1)
		PoliceWriteRecord(g_player_info[playerid][pi_id], -1, -1, reason, level);
	else
		PoliceWriteRecord(g_player_info[playerid][pi_id], g_player_info[issuer][pi_id], g_player_info[issuer][pi_member], reason, level);
}


// The one who left the evidence is not on the server
public OnOfflineWantedLoaded(player_account_id, playerid, member_id, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() == 0)
		return 1;


	new const points = CacheGetInt(0, "WantedPoints");

	if(points >= 6)
		return 1;


	new query[94];

	format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `WantedPoints` = '%i' WHERE `member_id` = '%i'", points + 1, member_id);
	mysql_tquery(g_sql, query, "", "");
	PoliceWriteRecord(member_id, g_player_info[playerid][pi_id], g_player_info[playerid][pi_member], "Найдены улики", points + 1);


	return 1;
}


const ITEM_CLEANER_CASE = 739;
const ITEM_POLICE_PDA = 740;

// The evidence where the player stands with this thing in the hands, -1 - none
static stock EvidenceFind(playerid, item)
{
	new const area = g_player_area_id[playerid];

	if(area == -1)
		return -1;


	if(g_area_type[area] != AREA_TYPE_ITEM)
		return -1;


	if(g_left_inventory[playerid][li_item][1] != item)
		return -1;


	return g_ground_item_type[g_area_id[area]] == 0 ? g_area_id[area] : -1;
}


static stock EvidenceStart(playerid, &timer, const callback[], time)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	TimerStop(timer);
	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	timer = SetTimerEx(callback, 2000, true, "ii", playerid, g_unix + time);


	return 1;
}


static stock EvidenceExamine(playerid, id)
{
	new const
		account = g_ground_item_number_id[id],
		criminal = FindPlayerByAccount(account);

	if(criminal == INVALID_PLAYER_ID)
	{
		new query[94];

		format(query, sizeof query, "SELECT `WantedPoints` FROM `"TBL_MEMBERS"` WHERE `member_id` = '%i' LIMIT 1", account);
		mysql_tquery(g_sql, query, "OnOfflineWantedLoaded", "iiii", g_player_info[playerid][pi_id], playerid, account, _:SessionGet(playerid));
	}

	else if(g_player_info[criminal][pi_wanted_points] < 6)
		SetPlayerWantedLevelEx(criminal, g_player_info[criminal][pi_wanted_points] + 1, playerid, "Найдены отпечатки на месте преступления");


	ShowMessageTd(playerid, "+", 1, g_ground_item_item_id[id], account);
	PlayCrimeReportForPlayer(playerid, 0, 16);
	SendClientMessage(playerid, COLOR_DANGER, "Отпечатки совпали, номер отпечатка в базе №%i", account);
	SendClientMessage(playerid, COLOR_DANGER, " Преступник был добавлен в базу данных");
	SetPlayerChatBubble(playerid, "нашёл улики", COLOR_DANGER, RADIUS_TAG, 10000);
}


// The one who left the evidence pays for it
static stock EvidenceDestroy(playerid, id)
{
	new const
		account = g_ground_item_number_id[id],
		criminal = FindPlayerByAccount(account);

	if(criminal == INVALID_PLAYER_ID)
	{
		new query[110];

		format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `Bank` = `Bank` - 800 WHERE `member_id` = '%i' AND `Bank` > '800'", account);
		mysql_tquery(g_sql, query, "OnOfflineMoneyTaken", "iiii", g_player_info[playerid][pi_id], playerid, 800, _:SessionGet(playerid));
	}
	else
	{
		if(g_player_info[criminal][pi_bank] > 800)
		{
			MoneyGiveBank(criminal, -800);
			MoneyGiveBank(playerid, 800);
		}


		SendClientMessage(criminal, COLOR_DANGER, "Ваши улики на месте преступления были уничтожены");
	}


	SendClientMessage(playerid, COLOR_DANGER, "Вы уничтожили улики");
	SetPlayerChatBubble(playerid, "уничтожил(а) улики", COLOR_DANGER, RADIUS_TAG, 10000);
}


// Every 2 seconds until the time is over or the player goes away. Returns the evidence when it is ready.
static stock EvidenceOnTimer(playerid, &timer, item, time)
{
	new const id = EvidenceFind(playerid, item);

	if(id != -1 && g_unix < time)
	{
		ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);

		return -1;
	}


	if(id != -1)
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);


	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(timer);


	return id;
}


stock EvidenceStudyStart(playerid, time)
{
	return EvidenceStart(playerid, g_evidence_study_timer[playerid], "EvidenceStudyTimer", time);
}

public EvidenceStudyTimer(playerid, time)
{
	new const id = EvidenceOnTimer(playerid, g_evidence_study_timer[playerid], ITEM_POLICE_PDA, time);

	if(id == -1)
		return 1;


	EvidenceExamine(playerid, id);
	GroundItemRemove(g_player_area_id[playerid], id);


	return 1;
}


stock EvidenceCleanStart(playerid, time)
{
	return EvidenceStart(playerid, g_evidence_clean_timer[playerid], "EvidenceCleanTimer", time);
}

public EvidenceCleanTimer(playerid, time)
{
	new const id = EvidenceOnTimer(playerid, g_evidence_clean_timer[playerid], ITEM_CLEANER_CASE, time);

	if(id == -1)
		return 1;


	EvidenceDestroy(playerid, id);
	GroundItemRemove(g_player_area_id[playerid], id);


	return 1;
}


// The handcuffs are off, if there were any
stock CuffsTakeOff(playerid)
{
	if(g_player_info[playerid][pi_cuffed] != 1)
		return;


	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	RemovePlayerAttachedObjectEx(playerid, 8);
	g_player_info[playerid][pi_cuffed] = 0;
	AccountUpdateInt(playerid, "Cuffed", 0);
}
