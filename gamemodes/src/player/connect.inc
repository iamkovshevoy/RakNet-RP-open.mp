#if defined _player_connect_included
	#endinput
#endif
#define _player_connect_included

#include <YSI_Coding\y_hooks>

// A player comes to the server: what is refused, what is prepared before the login. The login itself is in auth.inc.

static stock bool:Connect_IsAllowed(playerid, const version[])
{
	if(strfind(version, CLIENT_VERSION_R, true) == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Клиент: {b9c7be}%s | {aac5e3}Требуется: {b9c7be}"CLIENT_VERSION_R"", version);
		SendClientMessage(playerid, COLOR_WARNING, "[!] Ваш клиент устарел, новую версию можно скачать на сайте {b9c7be}raknet.ru");
		Kick_R(playerid, KICK_SILENT);
		return false;
	}
	if(++g_PlayerInfo[playerid][pAntiAttack] > 1) // connected again without leaving
	{
		g_PlayerInfo[playerid][pAntiAttack] = 0;
		Kick_S(playerid, "[KICK_S] S4");
		return false;
	}
	return true;
}

static stock Connect_ResetFlood(playerid)
{
	new tick = g_Unix + 1;
	for(new i; i < 5; i++) g_TicksFlood[playerid][i] = tick; // chat, keys, flood_tick7, inventory, commands
}

static stock Connect_ResetNoclip(playerid)
{
	g_Noclipdata[playerid][cameramode] = CAMERA_MODE_NONE;
	g_Noclipdata[playerid][oldLeftRight] = g_Noclipdata[playerid][oldUpDown] = g_Noclipdata[playerid][lastmove] = 0;
	g_Noclipdata[playerid][accelmul] = 0.0;
	g_IsCreating[playerid] = false;
	g_IsCamMoving[playerid] = false;
}

hook OnPlayerConnect(playerid)
{
	Session_Renew(playerid);
	if(!g_ServerAccess)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Происходит перезагрузка сервера {b9c7be}RAKNET");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Повторите вход через пару минут");
		Kick_R(playerid, KICK_SILENT);
		return 0;
	}
	if(g_PlayerInfo[playerid][pOnline]) // the slot is still in use
	{
		Kick_S(playerid, "[KICK_S] S111");
		return 0;
	}

	new version[10];
	if(!GetPlayerVersion(playerid, version, sizeof(version)))
	{
		Kick(playerid);
		return 0;
	}
	if(!Connect_IsAllowed(playerid, version)) return 0;

	GetPlayerName(playerid, g_PlayerInfo[playerid][pName], MAX_PLAYER_NAME);
	if(!validname(g_PlayerInfo[playerid][pName])) Kick_R(playerid, KICK_NAME);
	Buildings_Remove(playerid);
	strmid(g_PlayerInfo[playerid][pClientV], version, 0, strlen(version), sizeof(version));

	Auth_Begin(playerid);
	Dialog_Reset(playerid);
	g_PlayerInfo[playerid][pAFK] = -2;
	Connect_ResetFlood(playerid);
	Connect_ResetNoclip(playerid);

	EnablePlayerCameraTarget(playerid, true);
	SetPlayerInterior_R(playerid, 0);
	SetPlayerVirtualWorld_R(playerid, 981);
	SendClientMessage(playerid, 0xAAC5E3FF, "Connected to AC version {b9c7be}RAC 6.1");
	return 1;
}

hook OnPlayerRequestClass(playerid, classid)
{
	if(g_RequestClass[playerid] == 1) return Kick_R(playerid, KICK_SILENT); // the client asks only once
	g_RequestClass[playerid] = 1;
	if(g_PlayerInfo[playerid][pOnline])
	{
		Kick_S(playerid, "[KICK_S] S1");
		return 0;
	}

	SetPlayerHealth(playerid, 100);
	TextDrawShowForPlayer(playerid, g_Textdrawsite);
	g_AirbreakWait[playerid] = g_Unix + 5;
	SetPlayerCameraPos(playerid, -2770.5613, 2126.1594, 160.1641);
	SetPlayerCameraLookAt(playerid, -2707.2617, 1851.1492, 110.6356);
	TogglePlayerControllable_R(playerid, 0);
	Load_TD(playerid);
	Load_All_TD(playerid);

	GetPlayerIp(playerid, g_PlayerInfo[playerid][pIP], 16);
	new query[120];
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM baniplog WHERE bip='%e' ORDER BY `baniplog`.`id` DESC LIMIT 0,1", g_PlayerInfo[playerid][pIP]);
	mysql_tquery(g_SQL, query, "GetBanIp", "ii", playerid, _:Session_Get(playerid));
	return 1;
}
