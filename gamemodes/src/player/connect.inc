#if defined _player_connect_included
	#endinput
#endif
#define _player_connect_included

#include <YSI_Coding\y_hooks>

// A player comes to the server: what is refused, what is prepared before the login. The login itself is in auth.inc.

static stock bool:ConnectIsAllowed(playerid, const version[])
{
	if(strfind(version, CLIENT_VERSION_R, true) == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Клиент: {b9c7be}%s | {aac5e3}Требуется: {b9c7be}"CLIENT_VERSION_R"", version);
		SendClientMessage(playerid, COLOR_WARNING, "[!] Ваш клиент устарел, новую версию можно скачать на сайте {b9c7be}raknet.ru");
		KickPlayer(playerid, KICK_SILENT);

		return false;
	}


	if(++g_player_info[playerid][pi_anti_attack] > 1) // connected again without leaving
	{
		g_player_info[playerid][pi_anti_attack] = 0;
		KickAtOnce(playerid, "[KICK_S] S4");

		return false;
	}


	return true;
}


static stock ConnectResetFlood(playerid)
{
	new tick = g_unix + 1;

	for(new i = 0; i < 5; i++) // chat, keys, flood_tick7, inventory, commands
		g_ticks_flood[playerid][i] = tick;
}


static stock ConnectResetNoclip(playerid)
{
	g_noclip_data[playerid][nc_cameramode] = CAMERA_MODE_NONE;
	g_noclip_data[playerid][nc_old_left_right] = g_noclip_data[playerid][nc_old_up_down] = g_noclip_data[playerid][nc_lastmove] = 0;
	g_noclip_data[playerid][nc_accelmul] = 0.0;
	g_is_cam_moving[playerid] = false;
}


static stock ConnectResetTemp(playerid)
{
	new const empty[E_PLAYER_TEMP] = {0.0, ...};

	g_player_temp[playerid] = empty;
}


hook OnPlayerConnect(playerid)
{
	SessionRenew(playerid);
	ConnectResetTemp(playerid);

	if(!g_server_access)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Происходит перезагрузка сервера {b9c7be}RAKNET");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Повторите вход через пару минут");
		KickPlayer(playerid, KICK_SILENT);

		return 0;
	}


	if(g_player_info[playerid][pi_online] != 0) // the slot is still in use
	{
		KickAtOnce(playerid, "[KICK_S] S111");

		return 0;
	}


	new version[LEN_CLIENT_VERSION];

	if(!GetPlayerVersion(playerid, version, sizeof version))
	{
		Kick(playerid);

		return 0;
	}


	if(!ConnectIsAllowed(playerid, version))
		return 0;


	GetPlayerName(playerid, g_player_info[playerid][pi_name], MAX_PLAYER_NAME);

	if(!IsValidName(g_player_info[playerid][pi_name]))
		KickPlayer(playerid, KICK_NAME);


	BuildingsRemove(playerid);
	strmid(g_player_info[playerid][pi_client_v], version, 0, strlen(version), sizeof version);

	AuthBegin(playerid);
	DialogReset(playerid);
	g_player_info[playerid][pi_afk] = -2;
	ConnectResetFlood(playerid);
	ConnectResetNoclip(playerid);

	EnablePlayerCameraTarget(playerid, true);
	SetPlayerInteriorEx(playerid, 0);
	SetPlayerVirtualWorldEx(playerid, 981);
	SendClientMessage(playerid, 0xAAC5E3FF, "Connected to AC version {b9c7be}RAC 6.1");


	return 1;
}


hook OnPlayerRequestClass(playerid, classid)
{
	if(g_request_class[playerid] == 1) // the client asks only once
		return KickPlayer(playerid, KICK_SILENT);


	g_request_class[playerid] = 1;

	if(g_player_info[playerid][pi_online] != 0)
	{
		KickAtOnce(playerid, "[KICK_S] S1");

		return 0;
	}


	SetPlayerHealth(playerid, 100);
	TextDrawShowForPlayer(playerid, g_site_textdraw);
	g_airbreak_wait[playerid] = g_unix + 5;
	SetPlayerCameraPos(playerid, -2770.5613, 2126.1594, 160.1641);
	SetPlayerCameraLookAt(playerid, -2707.2617, 1851.1492, 110.6356);
	TogglePlayerControllableEx(playerid, 0);
	InventoryCreateTextdraws(playerid);
	ScreenCreateTextdraws(playerid);

	GetPlayerIp(playerid, g_player_info[playerid][pi_ip], 16);

	new query[120];

	mysql_format(g_sql, query, sizeof query, "SELECT * FROM `"TBL_BANIPLOG"` WHERE `bip` = '%e' ORDER BY `id` DESC LIMIT 1", g_player_info[playerid][pi_ip]);
	mysql_tquery(g_sql, query, "OnBanIpLoaded", "ii", playerid, _:SessionGet(playerid));


	return 1;
}
