#if defined _db_bans_included
	#endinput
#endif
#define _db_bans_included

forward GetBanIp(playerid,SessionToken:session);
forward GetBanAccount(playerAccountId,playerid,SessionToken:session);
forward UnBanPlayers(playerAccountId,playerid,unbanname[],SessionToken:session);
forward PlayerOFFban(playerAccountId,playerid,day,nick[],reason[],SessionToken:session);

// What the banned player sees before the kick. The administrator is known only when the ban has just been given.
static stock Ban_KickWithInfo(playerid, const title[], const what[], const admin[], from, until, const reason[])
{
	new text[512], by[48];
	if(admin[0] != EOS) format(by, sizeof(by), "Администратор: %s\n", admin);
	format(text, sizeof(text), "\
		%s заблокирован\n\
		%s\
		Дата блокировки: %s\n\
		Дата снятия блокировки: %s\n\
		Причина: %s\n\
		\n\
		После снятия блокировки, просим не нарушать правила сервера\n\
		Вы можете подать апелляцию на снятие блокировки в спец.разделе на форуме",
		what, by, timestamp_to_date(from), timestamp_to_date(until), reason);
	Dialog_Message(playerid, title, text, "Отмена");
	Kick_R(playerid, KICK_SILENT);
}

// The answer with the last ban. Returns false if there is none or it is over.
static stock bool:Ban_CheckRow(playerid, const title[], const what[])
{
	new rows;
	cache_get_row_count(rows);
	if(!rows) return false;

	new const until = Cache_GetInt(0, "udate");
	if(g_Unix >= until) return false;

	new reason[60];
	cache_get_value_name(0, "reason", reason, sizeof(reason));
	Ban_KickWithInfo(playerid, title, what, "", Cache_GetInt(0, "bdate"), until, reason);
	return true;
}

static stock Ban_WriteLog(adminId, targetId, until, const reason[], const ip[])
{
	new query[261];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO banlog (aid,tid,bdate,udate,reason,ip) VALUES (%i,%i,%i,%i,'%e','%e')", adminId, targetId, g_Unix, until, reason, ip);
	mysql_tquery(g_SQL, query, "", "");
}

stock Ban_R(playerid, banplayerid, day, const reason[])
{
	new what[40], until = g_Unix + day * 86400;
	Ban_WriteLog(g_PlayerInfo[playerid][pID], g_PlayerInfo[banplayerid][pID], until, reason, g_PlayerInfo[banplayerid][pIP]);
	format(what, sizeof(what), "Аккаунт %s", g_PlayerInfo[banplayerid][pName]);
	Ban_KickWithInfo(banplayerid, "Доступ заблокирован", what, g_PlayerInfo[playerid][pName], g_Unix, until, reason);
	return 1;
}

stock Ban_R_IP(playerid, banplayerid, day, const reason[])
{
	new query[261], until = g_Unix + day * 86400;
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO baniplog (aid,tid,bip,bdate,udate,reason) VALUES (%i,%i,'%e',%i,%i,'%e')", g_PlayerInfo[playerid][pID], g_PlayerInfo[banplayerid][pID], g_PlayerInfo[banplayerid][pIP], g_Unix, until, reason);
	mysql_tquery(g_SQL, query, "", "");
	Ban_KickWithInfo(banplayerid, "Доступ заблокирован", "Ваш IP адрес", g_PlayerInfo[playerid][pName], g_Unix, until, reason);
	return 1;
}

public GetBanIp(playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;

	new what[40];
	format(what, sizeof(what), "IP адрес %s", g_PlayerInfo[playerid][pName]);
	if(Ban_CheckRow(playerid, "IP адрес заблокирован", what)) return 1;

	new checkQuery[192];
	mysql_format(g_SQL, checkQuery, sizeof(checkQuery), "SELECT member_id,members_pass_hash,members_pass_salt,members_pass_bcrypt,code,Admin FROM members WHERE name='%e' LIMIT 0,1", g_PlayerInfo[playerid][pName]);
	mysql_tquery(g_SQL, checkQuery, "OnPlayerRequestDetect","sii",g_PlayerInfo[playerid][pName],playerid, _:Session_Get(playerid));
	return 1;
}

public GetBanAccount(playerAccountId,playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new what[40];
	format(what, sizeof(what), "Аккаунт %s", g_PlayerInfo[playerid][pName]);
	if(Ban_CheckRow(playerid, "Аккаунт заблокирован", what)) return 1;

	Auth_ShowLogin(playerid);
	return 1;
}

public UnBanPlayers(playerAccountId,playerid,unbanname[],SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows, text[135];
	cache_get_row_count(rows);
	if(!rows) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким именем не найден");

	new const account = Cache_GetInt(0, "member_id");
	format(text, sizeof(text), "INSERT INTO unbanlog (aid,tid,unblocktime) VALUES (%i,%i,%i)", g_PlayerInfo[playerid][pID], account, g_Unix);
	mysql_tquery(g_SQL, text, "", "");
	format(text, sizeof(text), "UPDATE banlog SET udate=%i WHERE tid=%i", g_Unix, account);
	mysql_tquery(g_SQL, text, "", "");
	format(text, sizeof(text), "UPDATE baniplog SET udate=%i WHERE tid=%i", g_Unix, account);
	mysql_tquery(g_SQL, text, "", "");

	format(text, sizeof(text), "[R] Администратор %s разблокировал игрока %s", g_PlayerInfo[playerid][pName], unbanname);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, text);
	return 1;
}

public PlayerOFFban(playerAccountId,playerid,day,nick[],reason[],SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if(!rows) return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот ник не зарегистрирован");
	if(Cache_GetInt(0, "Admin") >= g_PlayerInfo[playerid][pAdminLevel]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Уровень этого администратора не ниже вашего");

	Ban_WriteLog(g_PlayerInfo[playerid][pID], Cache_GetInt(0, "member_id"), g_Unix + day * 86400, reason, "NaN");
	new message[190];
	format(message, sizeof(message), "[R] Администратор %s заблокировал игрока %s(-) на %i дней. Причина: %s", g_PlayerInfo[playerid][pName], nick, day, reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	return 1;
}
