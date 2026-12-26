#if defined _admin_admin_punish_included
	#endinput
#endif
#define _admin_admin_punish_included

// Punishments: jail, warnings, mute, kick, bans, and checks of a suspicious player.

// They are glued into the formats of sscanf
#define LEN_BAN_ADDRESS 30
#define LEN_REASON_JAIL 40
#define LEN_REASON_MUTE 80

const WARN_HOURS = 15;
const WARNS_TO_BAN = 3;
const WARN_BAN_DAYS = 7;
const ADMIN_BAN_MAX_DAYS = 30;
const ADMIN_JAIL_MAX_MINUTES = 60;
const ADMIN_MUTE_MAX_SECONDS = 86400;
const ADMIN_REASON_MAX = 80;
const ADMIN_FLOOD_SECONDS = 10; // between commands that write to the database

// ------------------------------ checks, also used by the menu of spectating ------------------------------

stock AdminToggleFreeze(playerid, targetid)
{
	new
		bool:frozen = g_legal_distance[targetid] == ON_FREEZE_DISTANCE,
		message[120];

	TogglePlayerControllableEx(targetid, frozen ? 1 : 0);
	format(
		message,
		sizeof message,
		"[r] %s был %s Администратором %s",
		g_player_info[targetid][pi_name],
		frozen ? "разморожен" : "заморожен",
		g_player_info[playerid][pi_name]
	);
	AdminMessage(message, COLOR_DANGER);
}


// An explosion next to the player: with the cheat for immortality the health stays the same.
stock AdminTestImmortality(playerid, targetid)
{
	new
		Float:x,
		Float:y,
		Float:z,
		message[120];

	GetPlayerPos(targetid, x, y, z);
	CreateExplosion(x, y, z, 5, 0.5);
	format(message, sizeof message, "[r] %s | проверен на GM администратором %s", g_player_info[targetid][pi_name], g_player_info[playerid][pi_name]);
	AdminMessage(message, COLOR_DANGER);
}


stock AdminSlap(targetid)
{
	new
		Float:health,
		Float:x,
		Float:y,
		Float:z;

	GetPlayerHealth(targetid, health);
	SetPlayerHealthEx(targetid, health - 5);
	GetPlayerPos(targetid, x, y, z);
	SetPlayerPosEx(targetid, x, y, z + 5);
	PlayerPlaySound(targetid, 1130, x, y, z + 5);
	SendClientMessage(targetid, COLOR_DANGER, "- Вы были предупреждены Администратором");
}


CMD:freeze(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/freeze [id]");

	if(targetid != INVALID_PLAYER_ID)
		AdminToggleFreeze(playerid, targetid);


	return 1;
}


CMD:gm(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/gm [id]");

	if(targetid != INVALID_PLAYER_ID)
		AdminTestImmortality(playerid, targetid);


	return 1;
}


CMD:slap(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/slap [id]");

	if(targetid != INVALID_PLAYER_ID)
		AdminSlap(targetid);


	return 1;
}


// ------------------------------ jail ------------------------------

CMD:morgan(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new
		targetid,
		minutes,
		reason[LEN_REASON_JAIL];

	if(sscanf(params, "uis["#LEN_REASON_JAIL"]", targetid, minutes, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /morgan [игрок] [минуты] [причина]");


	if(minutes > ADMIN_JAIL_MAX_MINUTES || minutes < 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Максимум %i минут, минимум 1", ADMIN_JAIL_MAX_MINUTES);


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(g_player_info[targetid][pi_jailed_time] > 0) // the new time would take the place of the old one
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже за решёткой, осталось %i секунд. Выпустить: /unmorgan", g_player_info[targetid][pi_jailed_time]);


	new message[202];

	format(
		message,
		sizeof message,
		"[R] Администратор %s посадил в деморган %s(%i) на %i минут. Причина: %s",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		targetid,
		minutes,
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);

	SetPlayerVirtualWorldEx(targetid, targetid);
	SetPlayerPosEx(targetid, 348.4100, 308.2050, 999.1484);
	SetPlayerInteriorEx(targetid, 6);
	SetCameraBehindPlayer(targetid);
	g_player_info[targetid][pi_jail_place] = 4;
	g_player_info[targetid][pi_jailed_time] = minutes * 60;
	CuffsTakeOff(targetid);

	SendClientMessage(playerid, COLOR_SUCCESS, "Вы посадили в деморган %s, время пребывания %i минут", g_player_info[targetid][pi_name], minutes);
	SendClientMessage(targetid, COLOR_SUCCESS, "Вас посадил в деморган %s, время пребывания %i минут", g_player_info[playerid][pi_name], minutes);


	return 1;
}


CMD:unmorgan(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/unmorgan [игрок]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(g_player_info[targetid][pi_jailed_time] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в тюрьме");


	g_player_info[targetid][pi_jailed_time] = 1; // the timer of the second releases the player

	new message[190];

	format(message, sizeof message, "[r] Администратор %s выпустил из деморгана %s", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	AdminMessage(message, COLOR_DANGER);
	SendClientMessage(targetid, COLOR_SUCCESS, "%s вас выпустил из деморгана", g_player_info[playerid][pi_name]);


	return 1;
}


// ------------------------------ warnings ------------------------------

static stock WarnSave(targetid)
{
	AccountUpdateInt(targetid, "Warns", g_player_info[targetid][pi_warns]);
	AccountUpdateInt(targetid, "WarnsNumeric", g_player_info[targetid][pi_warns_numeric]);
}


static stock WarnBan(playerid, targetid, const reason[])
{
	new message[200];

	format(
		message,
		sizeof message,
		"[R][БАН %i дней] Администратор %s выдал warn %i/%i %s. Причина: %s",
		WARN_BAN_DAYS,
		g_player_info[playerid][pi_name],
		WARNS_TO_BAN,
		WARNS_TO_BAN,
		g_player_info[targetid][pi_name],
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);

	g_player_info[targetid][pi_warns] = g_player_info[targetid][pi_warns_numeric] = 0;
	WarnSave(targetid);
	BanPlayer(playerid, targetid, WARN_BAN_DAYS, "3/3 WARN");
}


static stock WarnGive(playerid, targetid, const reason[])
{
	new
		warns = ++g_player_info[targetid][pi_warns],
		message[200];

	format(
		message,
		sizeof message,
		"[R][%i/%i] Администратор %s выдал warn %s. Причина: %s",
		warns,
		WARNS_TO_BAN,
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);

	if(warns == 1)
		g_player_info[targetid][pi_warns_numeric] = 0;


	g_player_info[targetid][pi_warns_numeric] += WARN_HOURS;
	SendClientMessage(targetid, COLOR_DANGER, "- %s выдал вам warn. Причина: %s", g_player_info[playerid][pi_name], reason);
	SendClientMessage(targetid, -1, "- Warn - автоматически будет снят через %i ч", g_player_info[targetid][pi_warns_numeric]);
	SendClientMessage(targetid, -1, "- На данный момент у вас варнов: %i/%i", warns, WARNS_TO_BAN);

	if(warns == 1)
	{
		SendClientMessage(targetid, -1, "- Вы были уволены из фракции");
		FactionLeave(targetid);
		g_player_info[targetid][pi_job] = 0;
	}


	WarnSave(targetid);
}


CMD:warn(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new
		targetid,
		reason[LEN_REASON];

	if(sscanf(params, "us["#LEN_REASON"]", targetid, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /warn [id] [причина]");


	if(strlen(reason) >= ADMIN_REASON_MAX)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(g_player_info[targetid][pi_warns] >= WARNS_TO_BAN - 1)
		WarnBan(playerid, targetid, reason);
	else
		WarnGive(playerid, targetid, reason);


	return 1;
}


CMD:unwarn(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/unwarn [id]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(g_player_info[targetid][pi_warns] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет варнов");


	g_player_info[targetid][pi_warns_numeric] = g_player_info[targetid][pi_warns] = 0;

	new message[130];

	format(message, sizeof message, "[R] Администратор %s снял варны с игрока %s", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendAdminMessage(COLOR_DANGER, message);
	WarnSave(targetid);


	return 1;
}


// ------------------------------ mute ------------------------------

CMD:mute(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new
		targetid,
		seconds,
		reason[LEN_REASON_MUTE];

	if(sscanf(params, "uis["#LEN_REASON_MUTE"]", targetid, seconds, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /mute [id] [секунды] [причина]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!(1 <= seconds <= ADMIN_MUTE_MAX_SECONDS))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Максимум %i секунд, минимум 1", ADMIN_MUTE_MAX_SECONDS);


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(g_player_info[targetid][pi_mute_time] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Чат игрока уже заблокирован, осталось %i секунд", g_player_info[targetid][pi_mute_time]);


	g_player_info[targetid][pi_mute_time] = seconds;

	new message[250];

	format(
		message,
		sizeof message,
		"[R] Администратор %s заблокировал чат игрока %s на %i секунд. Причина: %s",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		seconds,
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);
	SendMuteNotice(targetid);


	return 1;
}


CMD:unmute(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/unmute [id]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(g_player_info[targetid][pi_mute_time] <= 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Чат игрока не заблокирован");


	g_player_info[targetid][pi_mute_time] = 0;

	new message[130];

	format(message, sizeof message, "[R] Администратор %s разблокировал чат игроку %s", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	AdminMessage(message, COLOR_DANGER);
	SendClientMessage(targetid, COLOR_DANGER, "[!] Вам разблокировали доступ в чат");


	return 1;
}


// ------------------------------ kick ------------------------------

static stock AdminKick(playerid, const params[], const usage[], bool:announce)
{
	new
		targetid,
		reason[LEN_REASON];

	if(sscanf(params, "us["#LEN_REASON"]", targetid, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);


	if(strlen(reason) >= ADMIN_REASON_MAX)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	new message[LEN_LONG_MESSAGE];

	format(
		message,
		sizeof message,
		"%s Администратор %s кикнул игрока %s. Причина: %s",
		announce ? "[R]" : "[r]",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		reason
	);

	if(announce)
		SendAdminMessage(COLOR_DANGER, message);
	else
		AdminMessage(message, COLOR_DANGER);


	KickPlayer(targetid, KICK_SILENT);


	return 1;
}


CMD:kick(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;

	return AdminKick(playerid, params, "/kick [id] [причина]", true);
}


CMD:skick(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;

	return AdminKick(playerid, params, "/skick [id] [причина]", false);
}


// ------------------------------ bans of the game ------------------------------

static stock bool:BanAreDaysValid(playerid, days)
{
	if(1 <= days <= ADMIN_BAN_MAX_DAYS)
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Максимум %i дней, минимум 1", ADMIN_BAN_MAX_DAYS);


	return false;
}


static stock bool:BanRead(playerid, const params[], const usage[], &targetid, &days, reason[LEN_REASON_SHORT])
{
	if(g_unix < g_flood_tick_mysql[playerid])
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно банили игрока, попробуйте позже");

	else if(sscanf(params, "uis["#LEN_REASON_SHORT"]", targetid, days, reason))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);

	else if(targetid == INVALID_PLAYER_ID)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");

	else if(BanAreDaysValid(playerid, days) && AdminIsJunior(playerid, targetid))
	{
		g_flood_tick_mysql[playerid] = g_unix + ADMIN_FLOOD_SECONDS;

		return true;
	}

	return false;
}


CMD:ban(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new
		targetid,
		days,
		reason[LEN_REASON_SHORT];

	if(!BanRead(playerid, params, "/ban [id игрока] [дней] [причина]", targetid, days, reason))
		return 1;


	new message[190];

	format(
		message,
		sizeof message,
		"[R] Администратор %s заблокировал игрока %s(%i) (дней: %i). Причина: %s",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		targetid,
		days,
		reason
	);
	SendAdminMessage(COLOR_DANGER, message);
	BanPlayer(playerid, targetid, days, reason);


	return 1;
}


CMD:banip(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new
		targetid,
		days,
		reason[LEN_REASON_SHORT];

	if(!BanRead(playerid, params, "/banip [id игрока] [дней] [причина]", targetid, days, reason))
		return 1;


	new message[190];

	format(
		message,
		sizeof message,
		"[r][IP] Администратор %s заблокировал игрока %s(%i) (дней: %i). Причина: %s",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_name],
		targetid,
		days,
		reason
	);
	AdminMessage(message, COLOR_DANGER);
	BanPlayerIp(playerid, targetid, days, reason);


	return 1;
}


// A player who is not on the server; the answer comes to OnOfflineBanLoaded
CMD:aban(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	if(g_unix < g_flood_tick_mysql[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно банили игрока, попробуйте позже");


	new
		name[LEN_PLAYER_NAME],
		days,
		reason[LEN_REASON_SHORT];

	if(sscanf(params, "s["#LEN_PLAYER_NAME"]is["#LEN_REASON_SHORT"]", name, days, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /aban [ник игрока] [дней] [причина]");


	if(!BanAreDaysValid(playerid, days))
		return 1;


	if(strcmp(g_player_info[playerid][pi_name], name, true) == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ник");


	if(!IsValidName(name))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверный ник, пример: Carl_Johnson");


	if(!IsValidReason(reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В причине есть недопустимые символы");


	if(FindPlayerByName(name) != INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок сейчас на сервере, используйте /ban");


	g_flood_tick_mysql[playerid] = g_unix + ADMIN_FLOOD_SECONDS;

	new query[101];

	mysql_format(g_sql, query, sizeof query, "SELECT `member_id`, `Admin` FROM `"TBL_MEMBERS"` WHERE `name` = '%e' LIMIT 1", name);
	mysql_tquery(g_sql, query, "OnOfflineBanLoaded", "iiissi", g_player_info[playerid][pi_id], playerid, days, name, reason, _:SessionGet(playerid));


	return 1;
}


// The answer comes to OnUnbanLoaded
CMD:unban(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	if(g_unix < g_flood_tick_mysql[playerid])
		return SendClientMessage(playerid, COLOR_DANGER, "Вы недавно использовали эту функцию, попробуйте позже");


	if(strlen(params) >= LEN_PLAYER_NAME)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	new name[LEN_PLAYER_NAME];

	if(sscanf(params, "s["#LEN_PLAYER_NAME"]", name))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /unban [Ник]");


	if(!IsValidName(name))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверный ник, пример: Carl_Johnson");


	g_flood_tick_mysql[playerid] = g_unix + ADMIN_FLOOD_SECONDS;

	new query[80];

	mysql_format(g_sql, query, sizeof query, "SELECT `member_id` FROM `"TBL_MEMBERS"` WHERE `name` = '%e'", name);
	mysql_tquery(g_sql, query, "OnUnbanLoaded", "iisi", g_player_info[playerid][pi_id], playerid, name, _:SessionGet(playerid));


	return 1;
}


// ------------------------------ bans of the server itself ------------------------------

CMD:banipsvr(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new
		address[LEN_BAN_ADDRESS],
		message[80];

	if(sscanf(params, "s["#LEN_BAN_ADDRESS"]", address))
		return SendClientMessage(playerid, COLOR_WHITE, "Использование: /banipsvr [IP адрес]");


	SendRconCommand("banip %s", address);
	SendRconCommand("reloadbans");
	format(message, sizeof message, "%s заблокировал IP: %s", g_player_info[playerid][pi_name], address);
	AdminMessage(message, COLOR_WARNING);


	return 1;
}


CMD:unbanipsvr(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new
		address[LEN_BAN_ADDRESS],
		message[80];

	if(strlen(params) >= sizeof address)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(sscanf(params, "s["#LEN_BAN_ADDRESS"]", address))
		return SendClientMessage(playerid, COLOR_WHITE, "Использование: /unbanipsvr [IP адрес]");


	SendRconCommand("unbanip %s", address);
	SendRconCommand("reloadbans");
	format(message, sizeof message, "%s разблокировал IP: %s", g_player_info[playerid][pi_name], address);
	AdminMessage(message, COLOR_SUCCESS);


	return 1;
}


CMD:reloadbansvr(playerid)
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new message[68];

	SendRconCommand("reloadbans");
	format(message, sizeof message, "%s обновил banlist", g_player_info[playerid][pi_name]);
	AdminMessage(message, COLOR_NOTICE);


	return 1;
}
