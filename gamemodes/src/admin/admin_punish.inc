#if defined _admin_admin_punish_included
	#endinput
#endif
#define _admin_admin_punish_included

// Punishments: jail, warnings, mute, kick, bans, and checks of a suspicious player.

const WARN_HOURS = 15;
const WARNS_TO_BAN = 3;
const WARN_BAN_DAYS = 7;
const ADMIN_BAN_MAX_DAYS = 30;
const ADMIN_JAIL_MAX_MINUTES = 60;
const ADMIN_REASON_MAX = 80;
const ADMIN_FLOOD_SECONDS = 10; // between commands that write to the database

// ------------------------------ checks, also used by the menu of spectating ------------------------------

stock Admin_ToggleFreeze(playerid, targetid)
{
	new bool:frozen = g_LegalDistance[targetid] == ON_FREEZE_DISTANCE, message[120];
	TogglePlayerControllable_R(targetid, frozen ? 1 : 0);
	format(message, sizeof(message), "[r] %s был %s Администратором %s", g_PlayerInfo[targetid][pName], frozen ? "разморожен" : "заморожен", g_PlayerInfo[playerid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_3);
}

// An explosion next to the player: with the cheat for immortality the health stays the same.
stock Admin_TestImmortality(playerid, targetid)
{
	new Float:x, Float:y, Float:z, message[120];
	GetPlayerPos(targetid, x, y, z);
	CreateExplosion(x, y, z, 5, 0.5);
	format(message, sizeof(message), "[r] %s | проверен на GM администратором %s", g_PlayerInfo[targetid][pName], g_PlayerInfo[playerid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_3);
}

stock Admin_Slap(targetid)
{
	new Float:health, Float:x, Float:y, Float:z;
	GetPlayerHealth(targetid, health);
	SetPlayerHealth_R(targetid, health - 5);
	GetPlayerPos(targetid, x, y, z);
	SetPlayerPos_R(targetid, x, y, z + 5);
	PlayerPlaySound(targetid, 1130, x, y, z + 5);
	SendClientMessage(targetid, COLOR_NEON_STAGE_3, "- Вы были предупреждены Администратором");
}

CMD:freeze(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid = Admin_ReadJunior(playerid, params, "/freeze [id]");
	if(targetid != INVALID_PLAYER_ID) Admin_ToggleFreeze(playerid, targetid);
	return 1;
}

CMD:gm(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	new targetid = Admin_ReadJunior(playerid, params, "/gm [id]");
	if(targetid != INVALID_PLAYER_ID) Admin_TestImmortality(playerid, targetid);
	return 1;
}

CMD:slap(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid = Admin_ReadJunior(playerid, params, "/slap [id]");
	if(targetid != INVALID_PLAYER_ID) Admin_Slap(targetid);
	return 1;
}

// ------------------------------ jail ------------------------------

CMD:morgan(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid, minutes, reason[40];
	if(sscanf(params, "uis[40]", targetid, minutes, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /morgan [игрок] [минуты] [причина]");
	if(minutes > ADMIN_JAIL_MAX_MINUTES || minutes < 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Максимум %i минут минимум 1", ADMIN_JAIL_MAX_MINUTES);
	if(targetid == INVALID_PLAYER_ID || !Admin_IsJunior(playerid, targetid)) return 1;

	new message[202];
	format(message, sizeof(message), "[R] Администратор %s посадил в деморган %s(%i) на %i минут. Причина: %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], targetid, minutes, reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);

	SetPlayerVirtualWorld_R(targetid, targetid);
	SetPlayerPos_R(targetid, 348.4100, 308.2050, 999.1484);
	SetPlayerInterior_R(targetid, 6);
	SetCameraBehindPlayer(targetid);
	g_PlayerInfo[targetid][pJailPlace] = 4;
	g_PlayerInfo[targetid][pJailedTime] = minutes * 60;
	Cuffs_TakeOff(targetid);

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы посадили в деморган %s время пребывания %i минут", g_PlayerInfo[targetid][pName], minutes);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Вас посадил в деморган %s время пребывания %i минут", g_PlayerInfo[playerid][pName], minutes);
	return 1;
}

CMD:unmorgan(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/unmorgan [игрок]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(g_PlayerInfo[targetid][pJailedTime] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в тюрьме");

	g_PlayerInfo[targetid][pJailedTime] = 1; // the timer of the second releases the player
	new message[190];
	format(message, sizeof(message), "[r] Администратор %s выпустил из деморгана %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_3);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "%s вас выпустил из деморгана", g_PlayerInfo[playerid][pName]);
	return 1;
}

// ------------------------------ warnings ------------------------------

static stock Warn_Save(targetid)
{
	mysql_player_update_int(targetid, "Warns", g_PlayerInfo[targetid][pWarns]);
	mysql_player_update_int(targetid, "WarnsNumeric", g_PlayerInfo[targetid][pWarnsNumeric]);
}

static stock Warn_Ban(playerid, targetid, const reason[])
{
	new message[200];
	format(message, sizeof(message), "[R][БАН %i дней] Администратор %s выдал warn %i/%i %s. Причина: %s", WARN_BAN_DAYS, g_PlayerInfo[playerid][pName], WARNS_TO_BAN, WARNS_TO_BAN, g_PlayerInfo[targetid][pName], reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);

	g_PlayerInfo[targetid][pWarns] = g_PlayerInfo[targetid][pWarnsNumeric] = 0;
	Warn_Save(targetid);
	Ban_R(playerid, targetid, WARN_BAN_DAYS, "3/3 WARN");
}

static stock Warn_Give(playerid, targetid, const reason[])
{
	new warns = ++g_PlayerInfo[targetid][pWarns], message[200];
	format(message, sizeof(message), "[R][%i/%i] Администратор %s выдал warn %s. Причина: %s", warns, WARNS_TO_BAN, g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);

	if(warns == 1) g_PlayerInfo[targetid][pWarnsNumeric] = 0;
	g_PlayerInfo[targetid][pWarnsNumeric] += WARN_HOURS;
	SendClientMessage(targetid, COLOR_NEON_STAGE_3, "- %s выдал Вам warn. Причина: %s", g_PlayerInfo[playerid][pName], reason);
	SendClientMessage(targetid, -1, "- Warn - автоматически снимется через %i Часов", g_PlayerInfo[targetid][pWarnsNumeric]);
	SendClientMessage(targetid, -1, "- На данный момент у Вас warnов: %i/%i", warns, WARNS_TO_BAN);
	if(warns == 1)
	{
		SendClientMessage(targetid, -1, "- Вы были уволены из фракции");
		Faction_Leave(targetid);
		g_PlayerInfo[targetid][pJob] = 0;
	}
	Warn_Save(targetid);
}

CMD:warn(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	new targetid, reason[127];
	if(sscanf(params, "us[127]", targetid, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /warn [id] [причина]");
	if(strlen(reason) >= ADMIN_REASON_MAX) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(targetid == INVALID_PLAYER_ID || !Admin_IsJunior(playerid, targetid)) return 1;

	if(g_PlayerInfo[targetid][pWarns] >= WARNS_TO_BAN - 1) Warn_Ban(playerid, targetid, reason);
	else Warn_Give(playerid, targetid, reason);
	return 1;
}

CMD:unwarn(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/unwarn [id]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(g_PlayerInfo[targetid][pWarns] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет варнов");

	g_PlayerInfo[targetid][pWarnsNumeric] = g_PlayerInfo[targetid][pWarns] = 0;
	new message[130];
	format(message, sizeof(message), "[R] Администратор %s снял warnы %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	Warn_Save(targetid);
	return 1;
}

// ------------------------------ mute ------------------------------

CMD:mute(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid, seconds, reason[80];
	if(sscanf(params, "uis[80]", targetid, seconds, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /mute [id] [время] [Причина]");
	if(targetid == INVALID_PLAYER_ID || g_PlayerInfo[targetid][pMuteTime] > 0 || !Admin_IsJunior(playerid, targetid)) return 1;

	g_PlayerInfo[targetid][pMuteTime] = seconds;
	new message[250];
	format(message, sizeof(message), "[R] Администратор %s заблокировал чат игрока %s, на %i секунд. Причина: %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], seconds, reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	Muted(targetid);
	return 1;
}

CMD:unmute(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/unmute [id]");
	if(targetid == INVALID_PLAYER_ID || g_PlayerInfo[targetid][pMuteTime] <= 0) return 1;

	g_PlayerInfo[targetid][pMuteTime] = 0;
	new message[130];
	format(message, sizeof(message), "[R] Администратор %s разблокировал чат игроку %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_3);
	SendClientMessage(targetid, COLOR_NEON_STAGE_3, "[!] Вам разблокировали доступ в чат");
	return 1;
}

// ------------------------------ kick ------------------------------

static stock Admin_Kick(playerid, const params[], const usage[], bool:announce)
{
	new targetid, reason[127];
	if(sscanf(params, "us[127]", targetid, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	if(strlen(reason) >= ADMIN_REASON_MAX) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(targetid == INVALID_PLAYER_ID || !Admin_IsJunior(playerid, targetid)) return 1;

	new message[180];
	format(message, sizeof(message), "%s Администратор %s кикнул игрока %s. Причина: %s", announce ? "[R]" : "[r]", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], reason);
	if(announce) AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	else AdminMessage(message, COLOR_NEON_STAGE_3);
	Kick_R(targetid, KICK_SILENT);
	return 1;
}

CMD:kick(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	return Admin_Kick(playerid, params, "/kick [id] [причина]", true);
}

CMD:skick(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	return Admin_Kick(playerid, params, "/skick [id] [причина]", false);
}

// ------------------------------ bans of the game ------------------------------

static stock bool:Ban_AreDaysValid(playerid, days)
{
	if(1 <= days <= ADMIN_BAN_MAX_DAYS) return true;
	SendClientMessage(playerid, COLOR_WARNING, "[!] Максимум %i дней минимум 1", ADMIN_BAN_MAX_DAYS);
	return false;
}

static stock bool:Ban_Read(playerid, const params[], const usage[], &targetid, &days, reason[30])
{
	if(g_Unix < g_FloodTickMYSQL[playerid]) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно банили игрока, попробуйте позже");
	else if(sscanf(params, "uis[30]", targetid, days, reason)) SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	else if(targetid == INVALID_PLAYER_ID) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключен к серверу");
	else if(Ban_AreDaysValid(playerid, days) && Admin_IsJunior(playerid, targetid))
	{
		g_FloodTickMYSQL[playerid] = g_Unix + ADMIN_FLOOD_SECONDS;
		return true;
	}
	return false;
}

CMD:ban(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	new targetid, days, reason[30];
	if(!Ban_Read(playerid, params, "/ban [id игрок] [дней] [причина]", targetid, days, reason)) return 1;

	new message[190];
	format(message, sizeof(message), "[R] Администратор %s заблокировал игрока %s(%i) на %i дней. Причина: %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], targetid, days, reason);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	Ban_R(playerid, targetid, days, reason);
	return 1;
}

CMD:banip(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	new targetid, days, reason[30];
	if(!Ban_Read(playerid, params, "/banip [id игрок] [дней] [причина]", targetid, days, reason)) return 1;

	new message[190];
	format(message, sizeof(message), "[r][IP] Администратор %s заблокировал игрока %s(%i) на %i дней. Причина: %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName], targetid, days, reason);
	AdminMessage(message, COLOR_NEON_STAGE_3);
	Ban_R_IP(playerid, targetid, days, reason);
	return 1;
}

// A player who is not on the server; the answer comes to PlayerOFFban
CMD:aban(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	if(g_Unix < g_FloodTickMYSQL[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно банили игрока, попробуйте позже");

	new name[MAX_PLAYER_NAME], days, reason[30];
	if(sscanf(params, "s[24]is[30]", name, days, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /aban [ник игрока] [дней] [причина]");
	if(!Ban_AreDaysValid(playerid, days)) return 1;
	if(strcmp(g_PlayerInfo[playerid][pName], name, true) == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой Ник");
	if(!validname(name) || !validreason(reason) || GetPlayerID_NAME(name) != INVALID_PLAYER_ID) return 1;

	g_FloodTickMYSQL[playerid] = g_Unix + ADMIN_FLOOD_SECONDS;
	new query[96];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `member_id`,`Admin` FROM members WHERE name='%e' LIMIT 0,1", name);
	mysql_tquery(g_SQL, query, "PlayerOFFban", "iiissi", g_PlayerInfo[playerid][pID], playerid, days, name, reason, _:Session_Get(playerid));
	return 1;
}

// The answer comes to UnBanPlayers
CMD:unban(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	if(g_Unix < g_FloodTickMYSQL[playerid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы недавно использовали эту функцию, попробуйте позже");
	if(strlen(params) >= MAX_PLAYER_NAME) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");

	new name[MAX_PLAYER_NAME];
	if(sscanf(params, "s[24]", name)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /unban [Ник]");
	if(!validname(name)) return 1;

	g_FloodTickMYSQL[playerid] = g_Unix + ADMIN_FLOOD_SECONDS;
	new query[76];
	mysql_format(g_SQL, query, sizeof(query), "SELECT `member_id` FROM `members` WHERE name='%e'", name);
	mysql_tquery(g_SQL, query, "UnBanPlayers", "iisi", g_PlayerInfo[playerid][pID], playerid, name, _:Session_Get(playerid));
	return 1;
}

// ------------------------------ bans of the server itself ------------------------------

CMD:banipsvr(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new address[30], message[80];
	if(sscanf(params, "s[30]", address)) return SendClientMessage(playerid, COLOR_WHITE, "Использование: /banipsvr [IP адрес]");

	SendRconCommand("banip %s", address);
	SendRconCommand("reloadbans");
	format(message, sizeof(message), "%s заблокировал IP: %s", g_PlayerInfo[playerid][pName], address);
	AdminMessage(message, COLOR_WARNING);
	return 1;
}

CMD:unbanipsvr(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new address[30], message[80];
	if(strlen(params) >= sizeof(address)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(sscanf(params, "s[30]", address)) return SendClientMessage(playerid, COLOR_WHITE, "Использование: /unbanipsvr [IP адрес]");

	SendRconCommand("unbanip %s", address);
	SendRconCommand("reloadbans");
	format(message, sizeof(message), "%s разблокировал IP: %s", g_PlayerInfo[playerid][pName], address);
	AdminMessage(message, COLOR_NEON_STAGE_1);
	return 1;
}

CMD:reloadbansvr(playerid)
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new message[68];
	SendRconCommand("reloadbans");
	format(message, sizeof(message), "%s обновил banlist", g_PlayerInfo[playerid][pName]);
	AdminMessage(message, COLOR_NEON_STAGE_2);
	return 1;
}
