#if defined _db_rewards_included
	#endinput
#endif
#define _db_rewards_included

// Money and gifts that come with an answer of the database: the auction, the invited friends, offline accounts.

// Gifts for the invitation of a friend
const REFER_REWARD = 50000;
const REFER_REWARD_LEVEL = 3;

forward CashBack(playerAccountId,playerid,SessionToken:session);
forward GetReferNameInDB(name[],playerAccountId,playerid,SessionToken:session);
forward PlayerGiveGifts(playerAccountId,playerid,memberId,gifts_for_me,gifts_for_friends,SessionToken:session);
forward PlayerGiveMoneyOffline(playerAccountId,playerid,money,SessionToken:session);

// The money from the auction of the site
public CashBack(playerAccountId,playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows, cashText[11];
	cache_get_row_count(rows);
	if(rows) cache_get_value_name(0, "cnt", cashText, sizeof(cashText));

	new cash = strval(cashText);
	if(cash <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нечего забирать из аукциона");
		return 1;
	}

	GivePlayerMoneyBANK_J(playerid, cash);
	new query[128];
	format(query, sizeof(query), "DELETE FROM `cash_back` WHERE `c_member_id` = '%d'", g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

// Tells one of the two friends about the gifts for the invitation
static stock Refer_TellAboutGifts(toid, playerid)
{
	SendClientMessage(toid, COLOR_NEON_STAGE_2, "Деньги за приглашение зарезервированы на имя %s и на имя %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[playerid][pRefer]);
	SendClientMessage(toid, COLOR_NEON_STAGE_2, "Деньги будут выданы, когда %s достигнет 3 уровня, приятной игры!", g_PlayerInfo[playerid][pName]);
}

// The player has typed the nick of the one who invited him
public GetReferNameInDB(name[],playerAccountId,playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if(!rows || !validname(name))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Аккаунт с ником %s не найден", name);
		return 1;
	}

	g_PlayerInfo[playerid][pRefer_ID] = Cache_GetInt(0, "member_id");
	strmid(g_PlayerInfo[playerid][pRefer], name, 0, strlen(name), MAX_PLAYER_NAME);
	new query[120];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET Refer='%e',ReferID=%i WHERE member_id=%i", g_PlayerInfo[playerid][pRefer], g_PlayerInfo[playerid][pRefer_ID], g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");

	new id = GetPlayerID_NAME(g_PlayerInfo[playerid][pRefer]);
	if(id != INVALID_PLAYER_ID)
	{
		SendClientMessage(id, COLOR_NEON_STAGE_2, "Вы пригласили игрока %s", g_PlayerInfo[playerid][pName]);
		Refer_TellAboutGifts(id, playerid);
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "Вас пригласил %s", g_PlayerInfo[playerid][pRefer]);
	Refer_TellAboutGifts(playerid, playerid);
	return 1;
}

// The invited player has reached the level
public PlayerGiveGifts(playerAccountId,playerid,memberId,gifts_for_me,gifts_for_friends,SessionToken:session)
{
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if(!rows) return 1;

	g_PlayerInfo[playerid][pRefer_ID] = -1; // given only once
	new query[127];
	format(query, sizeof(query), "UPDATE members SET ReferID=%i WHERE member_id=%i", g_PlayerInfo[playerid][pRefer_ID], g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");

	new id = GetPlayerID_MID(memberId);
	if(id != INVALID_PLAYER_ID)
	{
		GivePlayerMoneyBANK_J(id, gifts_for_friends);
		SendClientMessage(id, COLOR_NEON_STAGE_2, "- Поздравляем, вы получили %d за приглашение игрока %s", gifts_for_friends, g_PlayerInfo[playerid][pName]);
	}
	else
	{
		format(query, sizeof(query), "UPDATE members SET Bank=Bank+%i WHERE member_id=%i", gifts_for_friends, memberId);
		mysql_tquery(g_SQL, query, "", "");
	}

	GivePlayerMoneyBANK_J(playerid, gifts_for_me);
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "- Поздравляем, вы и %s получили по %d$", g_PlayerInfo[playerid][pRefer], gifts_for_me);
	return 1;
}

// The query has already taken the money from the owner of the account
public PlayerGiveMoneyOffline(playerAccountId,playerid,money,SessionToken:session)
{
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	if(cache_affected_rows() == 1) GivePlayerMoneyBANK_J(playerid, money);
	return 1;
}
