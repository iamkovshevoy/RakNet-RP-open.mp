#if defined _core_admin_included
	#endinput
#endif
#define _core_admin_included

// Rights of administrators. Included early: the commands of all systems ask here.

// The level counts only after the password of the panel
stock bool:Admin_HasLevel(playerid, level)
{
	return g_HasAccess[playerid] && g_PlayerInfo[playerid][pAdminLevel] >= level;
}

// The level of the account behind the nick, known before the password; after it pAdminLevel counts
new g_AccountLevel[MAX_PLAYERS];

// Punishments and dismissals work only on players of a lower level, and on the administrator personally
stock bool:Admin_IsJunior(playerid, targetid)
{
	new const level = g_PlayerInfo[targetid][pOnline] ? g_PlayerInfo[targetid][pAdminLevel] : g_AccountLevel[targetid];
	if(targetid == playerid || level < g_PlayerInfo[playerid][pAdminLevel]) return true;
	SendClientMessage(playerid, COLOR_WARNING, "[!] Уровень этого администратора не ниже вашего");
	return false;
}

// The player from the only parameter of a command; INVALID_PLAYER_ID when the command has nobody to work with
stock Admin_ReadTarget(playerid, const params[], const usage[])
{
	new targetid;
	if(sscanf(params, "u", targetid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
		return INVALID_PLAYER_ID;
	}
	return targetid;
}

// The same for punishments
stock Admin_ReadJunior(playerid, const params[], const usage[])
{
	new targetid = Admin_ReadTarget(playerid, params, usage);
	if(targetid != INVALID_PLAYER_ID && !Admin_IsJunior(playerid, targetid)) return INVALID_PLAYER_ID;
	return targetid;
}

// Messages, spectating and teleports work only with a player who has already entered the game
stock bool:Admin_IsTargetOnline(playerid, targetid)
{
	if(g_PlayerInfo[targetid][pOnline]) return true;
	SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в данный момент не доступен,повторите команду через 30 секунд");
	return false;
}
