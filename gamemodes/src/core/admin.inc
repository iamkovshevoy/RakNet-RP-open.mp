#if defined _core_admin_included
	#endinput
#endif
#define _core_admin_included

// Rights of administrators. Included early: the commands of all systems ask here.

// The level counts only after the password of the panel
stock bool:AdminHasLevel(playerid, level)
{
	return g_has_access[playerid] && g_player_info[playerid][pi_admin_level] >= level;
}


// The level of the account behind the nick, known before the password; after it pi_admin_level counts
new g_account_level[MAX_PLAYERS];

// Punishments and dismissals work only on players of a lower level, and on the administrator personally
stock bool:AdminIsJunior(playerid, targetid)
{
	new const level = g_player_info[targetid][pi_online] ? g_player_info[targetid][pi_admin_level] : g_account_level[targetid];

	if(targetid == playerid)
		return true;


	if(level < g_player_info[playerid][pi_admin_level])
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Уровень этого администратора не ниже вашего");


	return false;
}


// The player from the only parameter of a command; INVALID_PLAYER_ID when the command has nobody to work with
stock AdminReadTarget(playerid, const params[], const usage[])
{
	new targetid;

	if(sscanf(params, "u", targetid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);

		return INVALID_PLAYER_ID;
	}


	if(targetid == INVALID_PLAYER_ID)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	return targetid;
}


// The same for punishments
stock AdminReadJunior(playerid, const params[], const usage[])
{
	new targetid = AdminReadTarget(playerid, params, usage);

	if(targetid != INVALID_PLAYER_ID && !AdminIsJunior(playerid, targetid))
		return INVALID_PLAYER_ID;

	return targetid;
}


// Messages, spectating and teleports work only with a player who has already entered the game
stock bool:AdminIsTargetOnline(playerid, targetid)
{
	if(g_player_info[targetid][pi_online] != 0)
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок сейчас недоступен, повторите команду через 30 секунд");


	return false;
}
