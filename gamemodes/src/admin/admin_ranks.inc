#if defined _admin_admin_ranks_included
	#endinput
#endif
#define _admin_admin_ranks_included

// Who is an administrator: the list, appointment and dismissal.

const ADMIN_APPOINT_MAX_LEVEL = 5; // higher levels are given only in the database

// Groups of the forum
const FORUM_GROUP_PLAYER = 3;
const FORUM_GROUP_HEAD_ADMIN = 6;
const FORUM_GROUP_ADMIN = 7;

static stock AdminSaveRank(targetid, group)
{
	AccountUpdateInt(targetid, "Dostup", g_player_info[targetid][pi_panel_code]);
	AccountUpdateInt(targetid, "Admin", g_player_info[targetid][pi_admin_level]);
	AccountUpdateInt(targetid, "member_group_id", group);
}


static stock AdminAppoint(playerid, targetid, level)
{
	SendClientMessage(playerid, COLOR_WHITE, "Вы выдали должность Администратора %i уровня игроку %s", level, g_player_info[targetid][pi_name]);
	g_player_info[targetid][pi_admin_level] = level;
	g_player_info[targetid][pi_panel_code] = 10000 + random(89999);
	// an administrator understands every language
	g_player_info[targetid][pi_italian] = LANGUAGE_SKILL_MAX;
	g_player_info[targetid][pi_spanish] = LANGUAGE_SKILL_MAX;
	g_player_info[targetid][pi_japanese] = LANGUAGE_SKILL_MAX;
	g_player_info[targetid][pi_russian] = LANGUAGE_SKILL_MAX;
	g_player_info[targetid][pi_german] = LANGUAGE_SKILL_MAX;
	g_has_access[targetid] = false; // the new password has to be entered first
	AdminSaveRank(targetid, level == ADMIN_APPOINT_MAX_LEVEL ? FORUM_GROUP_HEAD_ADMIN : FORUM_GROUP_ADMIN);

	new
		title[50],
		text[185];

	format(title, sizeof title, "Пароль от панели {DD4400}%i", g_player_info[targetid][pi_panel_code]);
	format(
		text,
		sizeof text,
		"Должность: администратор %i уровня\n\n[Важно] Чтобы сделать скриншот, нажмите F8\n[Важно] Без доступа вас не впустят на сервер!\n",
		level
	);
	Dialog_Open(targetid, Dialog:AdminRules, DIALOG_STYLE_MSGBOX, title, text, "Принять", "");
}


static stock AdminDismiss(playerid, targetid)
{
	SendClientMessage(playerid, COLOR_DANGER, "Вы сняли с должности игрока %s", g_player_info[targetid][pi_name]);
	SendClientMessage(targetid, COLOR_DANGER, "%s снял с вас должность, теперь вы игрок", g_player_info[playerid][pi_name]);
	g_has_access[targetid] = false;
	g_player_info[targetid][pi_panel_code] = g_player_info[targetid][pi_admin_level] = 0;
	AdminSaveRank(targetid, FORUM_GROUP_PLAYER);
}


static stock AdminSetLevel(playerid, targetid, level)
{
	if(level > 0)
		AdminAppoint(playerid, targetid, level);
	else
		AdminDismiss(playerid, targetid);
}


CMD:admins(playerid)
{
	if(!g_has_access[playerid])
		return 1;


	SendClientMessage(playerid, COLOR_SUCCESS, "Администраторы онлайн:");

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(!(1 <= g_player_info[i][pi_admin_level] <= ADMIN_APPOINT_MAX_LEVEL))
			continue;


		SendClientMessage(playerid, 0x1C8DFFC8, "(%s) Администратор %i уровня", g_player_info[i][pi_name], g_player_info[i][pi_admin_level]);
	}


	return 1;
}


CMD:setadmin(playerid, params[])
{
	if(!AdminHasLevel(playerid, 7))
		return 1;


	new
		targetid,
		level;

	if(sscanf(params, "ui", targetid, level))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /setadmin [игрок] [уровень | увольнение = 0]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsTargetOnline(playerid, targetid))
		return 1;


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(!(0 <= level <= ADMIN_APPOINT_MAX_LEVEL))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверное значение, введите от 0 до %i", ADMIN_APPOINT_MAX_LEVEL);


	AdminSetLevel(playerid, targetid, level);


	return 1;
}


// The same for the fifth level: only players who are not administrators yet
CMD:agiverank(playerid, params[])
{
	if(!AdminHasLevel(playerid, 5))
		return 1;


	new
		targetid,
		level;

	if(sscanf(params, "ui", targetid, level))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /agiverank [игрок] [уровень], снять администратора: /uvaladmin");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_player_info[targetid][pi_admin_level] >= 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже администратор, для снятия используйте /uvaladmin");


	if(!AdminIsTargetOnline(playerid, targetid))
		return 1;


	if(!(1 <= level < ADMIN_APPOINT_MAX_LEVEL))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверное значение, введите от 1 до %i", ADMIN_APPOINT_MAX_LEVEL - 1);


	AdminSetLevel(playerid, targetid, level);


	return 1;
}


CMD:uvaladmin(playerid, params[])
{
	if(!AdminHasLevel(playerid, 5))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/uvaladmin [playerid]");

	if(targetid != INVALID_PLAYER_ID)
		AdminDismiss(playerid, targetid);


	return 1;
}


// ------------------------------ players who are not on the server ------------------------------

CMD:alead(playerid, params[])
{
	if(!AdminHasLevel(playerid, 5))
		return 1;


	new
		name[LEN_PLAYER_NAME],
		query[230];

	if(!OfflineReadName(playerid, params, "/alead [имя_игрока]", "/uval", name))
		return 1;


	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` \
			SET `member_group_id` = IF(`Admin` > '0', `member_group_id`, '3'), `Leader` = '0', `Member` = '0', `Rank` = '0' \
			WHERE `name` = '%e' \
			AND `Member` > '0' \
			AND `Admin` < '%i'",
		name,
		g_player_info[playerid][pi_admin_level]
	);
	mysql_tquery(g_sql, query, "OnOfflineLeaderDismissed", "isi", playerid, name, _:SessionGet(playerid));


	return 1;
}


forward OnOfflineLeaderDismissed(playerid, name[], SessionToken:session);
public OnOfflineLeaderDismissed(playerid, name[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(cache_affected_rows() > 0)
		SendClientMessage(playerid, COLOR_DANGER, "Вы сняли лидера фракции %s", name);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] %s не во фракции или его уровень администратора не ниже вашего", name);


	return 1;
}


CMD:aadmin(playerid, params[])
{
	if(!AdminHasLevel(playerid, 5))
		return 1;


	new
		name[LEN_PLAYER_NAME],
		query[192];

	if(!OfflineReadName(playerid, params, "/aadmin [имя_игрока]", "/setadmin", name))
		return 1;


	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` \
			SET `member_group_id` = '3', `Admin` = '0', `Dostup` = '0' \
			WHERE `name` = '%e' \
			AND `Admin` > '0' \
			AND `Admin` < '%i'",
		name,
		g_player_info[playerid][pi_admin_level]
	);
	mysql_tquery(g_sql, query, "OnOfflineAdminDismissed", "isi", playerid, name, _:SessionGet(playerid));


	return 1;
}


forward OnOfflineAdminDismissed(playerid, name[], SessionToken:session);
public OnOfflineAdminDismissed(playerid, name[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(cache_affected_rows() > 0)
		SendClientMessage(playerid, COLOR_DANGER, "Вы сняли администратора %s", name);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] %s не администратор или его уровень не ниже вашего", name);


	return 1;
}
