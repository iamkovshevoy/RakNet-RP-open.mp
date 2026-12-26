#if defined _db_bans_included
	#endinput
#endif
#define _db_bans_included

const LEN_BAN_WHAT = 40;
const LEN_BAN_REASON = 60;
const LEN_BAN_AUTHOR = 48;


forward OnBanIpLoaded(playerid, SessionToken:session);
forward OnBanAccountLoaded(player_account_id, playerid, SessionToken:session);
forward OnUnbanLoaded(player_account_id, playerid, unbanname[], SessionToken:session);
forward OnOfflineBanLoaded(player_account_id, playerid, day, nick[], reason[], SessionToken:session);

// What the banned player sees before the kick. The administrator is known only when the ban has just been given.
static stock BanKickWithInfo(playerid, const title[], const what[], const admin[], from, until, const reason[])
{
	new
		text[512],
		by[LEN_BAN_AUTHOR],
		from_date[LEN_DATE],
		until_date[LEN_DATE];

	if(admin[0] != EOS)
		format(by, sizeof by, "Администратор: %s\n", admin);


	FormatDate(from, from_date);
	FormatDate(until, until_date);
	format(text, sizeof text, "\
		%s заблокирован\n\
		%s\
		Дата блокировки: %s\n\
		Дата снятия блокировки: %s\n\
		Причина: %s\n\
		\n\
		После снятия блокировки просим не нарушать правила сервера\n\
		Вы можете подать апелляцию на снятие блокировки в специальном разделе форума",
		what, by, from_date, until_date, reason);
	Dialog_Message(playerid, title, text, "Отмена");
	KickPlayer(playerid, KICK_SILENT);
}


// The answer with the last ban. Returns false if there is none or it is over.
static stock bool:BanCheckRow(playerid, const title[], const what[])
{
	if(cache_num_rows() == 0)
		return false;


	new const until = CacheGetInt(0, "udate");

	if(g_unix >= until)
		return false;


	new reason[LEN_BAN_REASON];

	cache_get_value_name(0, "reason", reason, sizeof reason);
	BanKickWithInfo(playerid, title, what, "", CacheGetInt(0, "bdate"), until, reason);


	return true;
}


static stock BanWriteLog(admin_id, target_id, until, const reason[], const ip[])
{
	new query[293];

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"INSERT INTO `"TBL_BANLOG"` (`aid`, `tid`, `bdate`, `udate`, `reason`, `ip`) \
			VALUES ('%i', '%i', '%i', '%i', '%e', '%e')",
		admin_id,
		target_id,
		g_unix,
		until,
		reason,
		ip
	);
	mysql_tquery(g_sql, query, "", "");
}


stock BanPlayer(playerid, banplayerid, day, const reason[])
{
	new
		what[LEN_BAN_WHAT],
		until = g_unix + day * 86400;

	BanWriteLog(g_player_info[playerid][pi_id], g_player_info[banplayerid][pi_id], until, reason, g_player_info[banplayerid][pi_ip]);
	format(what, sizeof what, "Аккаунт %s", g_player_info[banplayerid][pi_name]);
	BanKickWithInfo(banplayerid, "Доступ заблокирован", what, g_player_info[playerid][pi_name], g_unix, until, reason);

	return 1;
}


stock BanPlayerIp(playerid, banplayerid, day, const reason[])
{
	new
		query[293],
		until = g_unix + day * 86400;

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"INSERT INTO `"TBL_BANIPLOG"` (`aid`, `tid`, `bip`, `bdate`, `udate`, `reason`) \
			VALUES ('%i', '%i', '%e', '%i', '%i', '%e')",
		g_player_info[playerid][pi_id],
		g_player_info[banplayerid][pi_id],
		g_player_info[banplayerid][pi_ip],
		g_unix,
		until,
		reason
	);
	mysql_tquery(g_sql, query, "", "");
	BanKickWithInfo(banplayerid, "Доступ заблокирован", "Ваш IP адрес", g_player_info[playerid][pi_name], g_unix, until, reason);

	return 1;
}


public OnBanIpLoaded(playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	new what[LEN_BAN_WHAT];

	format(what, sizeof what, "IP адрес %s", g_player_info[playerid][pi_ip]);

	if(BanCheckRow(playerid, "IP адрес заблокирован", what))
		return 1;


	new
		check_query[420],
		lower_name[LEN_PLAYER_NAME];

	strcat(lower_name, g_player_info[playerid][pi_name]);
	StringToLower(lower_name);

	// `name` is case-sensitive, but the sites see Ivan_Petrov and ivan_petrov as one nick.
	// The exact one goes first: old accounts may differ only in case.
	mysql_format(
		g_sql,
		check_query,
		sizeof check_query,
		"SELECT `member_id`, `name`, `members_pass_hash`, `members_pass_salt`, `members_pass_bcrypt`, `code`, `Admin` \
			FROM `"TBL_MEMBERS"` \
			WHERE `name` = '%e' OR `members_l_username` = '%e' \
			ORDER BY `name` = '%e' DESC LIMIT 1",
		g_player_info[playerid][pi_name],
		lower_name,
		g_player_info[playerid][pi_name]
	);
	mysql_tquery(g_sql, check_query, "OnAccountFound", "sii", g_player_info[playerid][pi_name], playerid, _:SessionGet(playerid));


	return 1;
}


public OnBanAccountLoaded(player_account_id, playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new what[LEN_BAN_WHAT];

	format(what, sizeof what, "Аккаунт %s", g_player_info[playerid][pi_name]);

	if(BanCheckRow(playerid, "Аккаунт заблокирован", what))
		return 1;


	AuthShowLogin(playerid);


	return 1;
}


public OnUnbanLoaded(player_account_id, playerid, unbanname[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new
		rows = cache_num_rows(),
		text[153];

	if(rows == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким именем не найден");


	new const account = CacheGetInt(0, "member_id");

	format(
		text,
		sizeof text,
		"INSERT INTO `"TBL_UNBANLOG"` (`aid`, `tid`, `unblocktime`) VALUES ('%i', '%i', '%i')",
		g_player_info[playerid][pi_id],
		account,
		g_unix
	);
	mysql_tquery(g_sql, text, "", "");
	format(text, sizeof text, "UPDATE `"TBL_BANLOG"` SET `udate` = '%i' WHERE `tid` = '%i'", g_unix, account);
	mysql_tquery(g_sql, text, "", "");
	format(text, sizeof text, "UPDATE `"TBL_BANIPLOG"` SET `udate` = '%i' WHERE `tid` = '%i'", g_unix, account);
	mysql_tquery(g_sql, text, "", "");

	format(text, sizeof text, "[R] Администратор %s разблокировал игрока %s", g_player_info[playerid][pi_name], unbanname);
	SendAdminMessage(COLOR_DANGER, text);


	return 1;
}


public OnOfflineBanLoaded(player_account_id, playerid, day, nick[], reason[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот ник не зарегистрирован");


	if(CacheGetInt(0, "Admin") >= g_player_info[playerid][pi_admin_level])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Уровень этого администратора не ниже вашего");


	BanWriteLog(g_player_info[playerid][pi_id], CacheGetInt(0, "member_id"), g_unix + day * 86400, reason, "NaN");

	new message[190];

	format(
		message,
		sizeof message,
		"[R] Администратор %s заблокировал игрока %s(-) (дней: %i). Причина: %s",
		g_player_info[playerid][pi_name],
		nick,
		day,
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);


	return 1;
}
