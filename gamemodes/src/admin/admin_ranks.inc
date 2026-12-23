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

static stock Admin_SaveRank(targetid, group)
{
	mysql_player_update_int(targetid, "Dostup", g_PlayerInfo[targetid][pPanelCode]);
	mysql_player_update_int(targetid, "Admin", g_PlayerInfo[targetid][pAdminLevel]);
	mysql_player_update_int(targetid, "member_group_id", group);
}

static stock Admin_Appoint(playerid, targetid, level)
{
	SendClientMessage(playerid, COLOR_WHITE, "Вы выдали должность Администратора %i уровня игроку %s", level, g_PlayerInfo[targetid][pName]);
	g_PlayerInfo[targetid][pAdminLevel] = level;
	g_PlayerInfo[targetid][pPanelCode] = 10000 + random(89999);
	// an administrator understands every language
	g_PlayerInfo[targetid][pItalian] = LANGUAGE_SKILL_MAX;
	g_PlayerInfo[targetid][pSpanish] = LANGUAGE_SKILL_MAX;
	g_PlayerInfo[targetid][pJapanese] = LANGUAGE_SKILL_MAX;
	g_PlayerInfo[targetid][pRussian] = LANGUAGE_SKILL_MAX;
	g_PlayerInfo[targetid][pGerman] = LANGUAGE_SKILL_MAX;
	g_HasAccess[targetid] = false; // the new password has to be entered first
	Admin_SaveRank(targetid, level == ADMIN_APPOINT_MAX_LEVEL ? FORUM_GROUP_HEAD_ADMIN : FORUM_GROUP_ADMIN);

	new title[50], text[185];
	format(title, sizeof(title), "Пароль от панели {DD4400}%i", g_PlayerInfo[targetid][pPanelCode]);
	format(text, sizeof(text), "Должность: Администратора %i уровня\n\n[Важно]Чтобы сделать скриншот нажмите F8\n[Важно]Без доступа вас не впустят на сервер!\n", level);
	Dialog_Open(targetid, Dialog:AdminRules, DIALOG_STYLE_MSGBOX, title, text, "Принять", "");
}

static stock Admin_Dismiss(playerid, targetid)
{
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы сняли с должности игрока %s", g_PlayerInfo[targetid][pName]);
	SendClientMessage(targetid, COLOR_NEON_STAGE_3, "%s снял с вас должность теперь вы Игрок", g_PlayerInfo[playerid][pName]);
	g_HasAccess[targetid] = false;
	g_PlayerInfo[targetid][pPanelCode] = g_PlayerInfo[targetid][pAdminLevel] = 0;
	Admin_SaveRank(targetid, FORUM_GROUP_PLAYER);
}

static stock Admin_SetLevel(playerid, targetid, level)
{
	if(level > 0) Admin_Appoint(playerid, targetid, level);
	else Admin_Dismiss(playerid, targetid);
}

CMD:admins(playerid)
{
	if(!g_HasAccess[playerid]) return 1;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Администраторы онлайн:");
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || !(1 <= g_PlayerInfo[i][pAdminLevel] <= ADMIN_APPOINT_MAX_LEVEL)) continue;
		SendClientMessage(playerid, 0x1C8DFFC8, "(%s) Администратор %i уровня", g_PlayerInfo[i][pName], g_PlayerInfo[i][pAdminLevel]);
	}
	return 1;
}

CMD:setadmin(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 7)) return 1;
	new targetid, level;
	if(sscanf(params, "ui", targetid, level)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /setadmin [игрок] [уровень |Увольнение = 0]");
	if(targetid == INVALID_PLAYER_ID || !Admin_IsTargetOnline(playerid, targetid) || !Admin_IsJunior(playerid, targetid)) return 1;
	if(!(0 <= level <= ADMIN_APPOINT_MAX_LEVEL)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверное значение, введите от 0 до %i", ADMIN_APPOINT_MAX_LEVEL);

	Admin_SetLevel(playerid, targetid, level);
	return 1;
}

// The same for the fifth level: only players who are not administrators yet
CMD:agiverank(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 5)) return 1;
	new targetid, level;
	if(sscanf(params, "ui", targetid, level)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /agiverank [игрок] [уровень | Увольнение = 0]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(g_PlayerInfo[targetid][pAdminLevel] >= 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете повысить игрока до администратора");
	if(!Admin_IsTargetOnline(playerid, targetid)) return 1;
	if(!(0 <= level < ADMIN_APPOINT_MAX_LEVEL)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверное значение, введите от 0 до %i", ADMIN_APPOINT_MAX_LEVEL - 1);

	Admin_SetLevel(playerid, targetid, level);
	return 1;
}

CMD:uvaladmin(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 5)) return 1;
	new targetid = Admin_ReadJunior(playerid, params, "/uvaladmin [playerid]");
	if(targetid != INVALID_PLAYER_ID) Admin_Dismiss(playerid, targetid);
	return 1;
}

// ------------------------------ players who are not on the server ------------------------------

CMD:alead(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 5)) return 1;
	new name[25], query[130];
	if(!Offline_ReadName(playerid, params, "/alead [имя_игрока]", "/uval", name)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET member_group_id='3',Leader='0',Member='0',Rank='0' WHERE name='%e'", name);
	mysql_tquery(g_SQL, query, "", "");
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы сняли Лидера фракции %s", name);
	return 1;
}

CMD:aadmin(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 5)) return 1;
	new name[25], query[160];
	if(!Offline_ReadName(playerid, params, "/aadmin [имя_игрока]", "/setadmin", name)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET member_group_id='3',Admin='0',Dostup='0' WHERE name='%e' AND Admin>0 AND Admin<%i", name, g_PlayerInfo[playerid][pAdminLevel]);
	mysql_tquery(g_SQL, query, "OnOfflineAdminDismissed", "isi", playerid, name, _:Session_Get(playerid));
	return 1;
}

forward OnOfflineAdminDismissed(playerid, name[], SessionToken:session);
public OnOfflineAdminDismissed(playerid, name[], SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(cache_affected_rows() > 0) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы сняли Администратора %s", name);
	else SendClientMessage(playerid, COLOR_WARNING, "[!] %s не администратор или его уровень не ниже вашего", name);
	return 1;
}
