#if defined _db_rewards_included
	#endinput
#endif
#define _db_rewards_included

// Money and gifts that come with an answer of the database: the auction, the invited friends, offline accounts.

// Gifts for the invitation of a friend
const REFER_REWARD = 50000;
const REFER_REWARD_LEVEL = 3;

forward OnCashBackLoaded(player_account_id, playerid, SessionToken:session);
forward OnReferLoaded(name[], player_account_id, playerid, SessionToken:session);
forward OnReferRewardLoaded(player_account_id, playerid, member_id, gifts_for_me, gifts_for_friends, SessionToken:session);
forward OnOfflineMoneyTaken(player_account_id, playerid, money, SessionToken:session);

// The money from the auction of the site
public OnCashBackLoaded(player_account_id, playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new
		rows = cache_num_rows(),
		cash_text[11];

	if(rows > 0)
		cache_get_value_name(0, "cnt", cash_text, sizeof cash_text);


	new cash = strval(cash_text);

	if(cash <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нечего забирать из аукциона");

		return 1;
	}


	new
		last_id,
		query[128];

	cache_get_value_name_int(0, "last_id", last_id);
	MoneyGiveBank(playerid, cash);

	// Only the counted rows: the site could have added a new one since then
	format(query, sizeof query, "DELETE FROM `"TBL_CASH_BACK"` WHERE `c_member_id` = '%i' AND `c_id` <= '%i'", g_player_info[playerid][pi_id], last_id);
	mysql_tquery(g_sql, query, "", "");


	return 1;
}


// Tells one of the two friends about the gifts for the invitation
static stock ReferTellAboutGifts(toid, playerid)
{
	SendClientMessage(
		toid,
		COLOR_NOTICE,
		"Деньги за приглашение зарезервированы на имя %s и на имя %s",
		g_player_info[playerid][pi_name],
		g_player_info[playerid][pi_refer]
	);
	SendClientMessage(toid, COLOR_NOTICE, "Деньги будут выданы, когда %s достигнет 3 уровня, приятной игры!", g_player_info[playerid][pi_name]);
}


// The player has typed the nick of the one who invited him
public OnReferLoaded(name[], player_account_id, playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new rows = cache_num_rows();

	if(rows == 0 || !IsValidName(name))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Аккаунт с ником %s не найден", name);

		return 1;
	}


	g_player_info[playerid][pi_refer_id] = CacheGetInt(0, "member_id");
	strmid(g_player_info[playerid][pi_refer], name, 0, strlen(name), MAX_PLAYER_NAME);

	new query[139];

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` SET `Refer` = '%e', `ReferID` = '%i' WHERE `member_id` = '%i'",
		g_player_info[playerid][pi_refer],
		g_player_info[playerid][pi_refer_id],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, query, "", "");

	new id = FindPlayerByName(g_player_info[playerid][pi_refer]);

	if(id != INVALID_PLAYER_ID)
	{
		SendClientMessage(id, COLOR_NOTICE, "Вы пригласили игрока %s", g_player_info[playerid][pi_name]);
		ReferTellAboutGifts(id, playerid);
	}


	SendClientMessage(playerid, COLOR_NOTICE, "Вас пригласил %s", g_player_info[playerid][pi_refer]);
	ReferTellAboutGifts(playerid, playerid);


	return 1;
}


// The invited player has reached the level
public OnReferRewardLoaded(player_account_id, playerid, member_id, gifts_for_me, gifts_for_friends, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() == 0)
		return 1;


	g_player_info[playerid][pi_refer_id] = -1; // given only once

	new query[143];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` SET `ReferID` = '%i' WHERE `member_id` = '%i'",
		g_player_info[playerid][pi_refer_id],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, query, "", "");

	new id = FindPlayerByAccount(member_id);

	if(id != INVALID_PLAYER_ID)
	{
		MoneyGiveBank(id, gifts_for_friends);
		SendClientMessage(id, COLOR_NOTICE, "- Поздравляем, вы получили %i за приглашение игрока %s", gifts_for_friends, g_player_info[playerid][pi_name]);
	}
	else
	{
		format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `Bank` = `Bank` + %i WHERE `member_id` = '%i'", gifts_for_friends, member_id);
		mysql_tquery(g_sql, query, "", "");
	}


	MoneyGiveBank(playerid, gifts_for_me);
	SendClientMessage(playerid, COLOR_NOTICE, "- Поздравляем, вы и %s получили по %i$", g_player_info[playerid][pi_refer], gifts_for_me);


	return 1;
}


// The query has already taken the money from the owner of the account
public OnOfflineMoneyTaken(player_account_id, playerid, money, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_affected_rows() == 1)
		MoneyGiveBank(playerid, money);


	return 1;
}
