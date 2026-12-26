#if defined _admin_admin_tools_included
	#endinput
#endif
#define _admin_admin_tools_included

// Everyday tools of administrators: chat, health, items, weather, the server and its network.

const LEN_NETWORK_STATS = 500;


#define LEN_NEW_NAME 21 // is glued into the format of sscanf

const CHAT_CLEAR_LINES = 90;
const ADMIN_CHAT_MAX = 80;

// ------------------------------ chat ------------------------------

static stock bool:AdminChatRead(playerid, const params[], const usage[], text[ADMIN_CHAT_MAX])
{
	if(strlen(params) >= ADMIN_CHAT_MAX)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");

	else if(sscanf(params, "s[80]", text))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);

	else
		return true;

	return false;
}


CMD:a(playerid, params[])
{
	if(!g_has_access[playerid])
		return 1;


	new
		text[ADMIN_CHAT_MAX],
		message[LEN_LONG_MESSAGE];

	if(!AdminChatRead(playerid, params, "/a [текст]", text))
		return 1;


	format(message, sizeof message, "[A(%i)] %s: %s", g_player_info[playerid][pi_admin_level], g_player_info[playerid][pi_name], text);
	AdminMessage(message, 0xFF8083C8);


	return 1;
}


CMD:aad(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new
		text[ADMIN_CHAT_MAX],
		message[130];

	if(!AdminChatRead(playerid, params, "/aad [текст]", text))
		return 1;


	format(message, sizeof message, "[R] Администратор %s: %s", g_player_info[playerid][pi_name], text);
	SendAdminMessage(COLOR_DANGER, message);


	return 1;
}


CMD:aadr(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new
		text[ADMIN_CHAT_MAX],
		message[130];

	if(!AdminChatRead(playerid, params, "/aadr [текст]", text))
		return 1;


	format(message, sizeof message, "RAKNET: {ffffff}%s", text);
	SendAdminMessage(COLOR_WARNING, message);


	return 1;
}


CMD:setooc(playerid)
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	g_ooc = !g_ooc;


	return SendClientMessage(playerid, COLOR_WARNING, g_ooc ? "[!] Вы включили общий чат" : "[!] Вы отключили общий чат");
}


CMD:cc(playerid)
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	for(new i = 0; i < CHAT_CLEAR_LINES; i++)
		SendClientMessageToAll(COLOR_WHITE, " ");


	return 1;
}


CMD:cp(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/cp [id игрока]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	for(new i = 0; i < CHAT_CLEAR_LINES; i++)
		SendClientMessage(targetid, COLOR_WHITE, " ");


	return 1;
}


// Speaks instead of a player: to the phone, to the air or aloud, wherever the player speaks now
CMD:raknet(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	if(g_player_info[playerid][pi_admin_level] != 8)
		return 1;


	new
		targetid,
		text[LEN_REPORT];

	if(sscanf(params, "is["#LEN_REPORT"]", targetid, text))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /raknet [id] [текст]");


	if(!(0 <= targetid < MAX_PLAYERS) || !IsPlayerConnected(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");


	if(g_player_info[targetid][pi_mute_time] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Чат игрока заблокирован");


	if(g_player_info[targetid][pi_faction_duty] == 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока кляп во рту");


	SpeechSay(targetid, text);


	return 1;
}


// ------------------------------ health and look ------------------------------

CMD:hp(playerid)
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	if(IsPlayerInAnyVehicle(playerid))
		SetVehicleHealthEx(GetPlayerVehicleID(playerid), 1000);


	SetPlayerHealthEx(playerid, 255.0);


	return 1;
}


// Also repairs the car of the administrator
CMD:sethp(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new
		targetid,
		Float:health;

	if(sscanf(params, "uf", targetid, health))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /sethp [id] [количество]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(IsPlayerInAnyVehicle(playerid))
		SetVehicleHealthEx(GetPlayerVehicleID(playerid), 1000);


	SetPlayerHealthEx(targetid, health);


	return 1;
}


CMD:sp(playerid)
{
	if(AdminHasLevel(playerid, 2))
		SetPlayerHealthEx(playerid, 0);

	return 1;
}


CMD:changeskin(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new skin;

	if(sscanf(params, "i", skin) || skin <= 0 || !IsValidSkin(skin))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /changeskin [1-311, кроме 74]");


	g_player_info[playerid][pi_skin] = skin;
	g_player_info[playerid][pi_skin_wear] = 100;
	SetPlayerSkin(playerid, skin);


	return 1;
}


CMD:changerakname(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new name[LEN_NEW_NAME];

	if(strlen(params) >= sizeof name)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(sscanf(params, "s["#LEN_NEW_NAME"]", name))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /changerakname [Ник]");


	switch(SetPlayerName(playerid, name))
	{
		case -1:
			SendClientMessage(playerid, COLOR_DANGER, "Такой ник уже на сервере");

		case 0:
			SendClientMessage(playerid, COLOR_DANGER, "Ваш ник совпадает");

		case 1:
			SendClientMessage(playerid, COLOR_DANGER, "Вы сменили ваш ник");
	}


	return 1;
}


// ------------------------------ items ------------------------------

// Things that do not add up are given by one
CMD:give(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new
		item,
		amount;

	if(sscanf(params, "ii", item, amount))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /give [ид предмета] [количество]");


	if(!(1 <= item < sizeof ITEM_INFO))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] ID предмета должен быть от 1 до %i", sizeof ITEM_INFO - 1);


	if(amount < 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Количество должно быть не меньше 1");


	if(ITEM_INFO[item][ii_type] != 0)
		amount = 1;


	if(GiveInventory(playerid, amount, item))
		ShowMessageTd(playerid, "+", 1, item, amount);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");


	return 1;
}


CMD:clearinventory(playerid, params[])
{
	if(!AdminHasLevel(playerid, 6))
		return 1;


	new targetid;

	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /clearinventory [ид игрока]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	HidePlayerInventory(targetid);

	for(new i = 0; i < INV_CELLS; i++)
		g_inventory_slot_object[targetid][0][isl_item][i] = g_inventory_slot_object[targetid][0][isl_amount][i] = 0;


	for(new i = CRAFT_LEFT; i <= CRAFT_RESULT; i++)
		g_left_inventory[targetid][li_item][i] = g_left_inventory[targetid][li_amount][i] = 0;


	if(g_carry_anim[targetid] != 0)
	{
		g_carry_anim[targetid] = 0;
		SetPlayerSpecialActionEx(targetid, SPECIAL_ACTION_NONE);
	}


	ResetPlayerGun(targetid); // the hands

	SendClientMessage(targetid, COLOR_SUCCESS, "Администратор %s очистил ваш инвентарь", g_player_info[playerid][pi_name]);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы очистили инвентарь игрока %s", g_player_info[targetid][pi_name]);


	return 1;
}


// Shows how a model turns in the picture of a message
CMD:test8(playerid, params[])
{
	if(!AdminHasLevel(playerid, 9))
		return 1;


	new
		model,
		Float:x,
		Float:y,
		Float:z,
		Float:zoom;

	if(sscanf(params, "iffff", model, x, y, z, zoom))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /test8 [ид объекта] [xyzr]");


	PlayerTextDrawSetPreviewModel(playerid, g_gui_infobox[playerid][1], model);
	PlayerTextDrawSetPreviewRot(playerid, g_gui_infobox[playerid][1], x, y, z, zoom);
	PlayerTextDrawShow(playerid, g_gui_infobox[playerid][0]);
	PlayerTextDrawShow(playerid, g_gui_infobox[playerid][1]);
	PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);


	return 1;
}


// ------------------------------ world and server ------------------------------

CMD:weather(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new weather;

	if(sscanf(params, "i", weather) || !(1 <= weather <= 50))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /weather [погода: 1-50]");


	SetWeather(weather);
	g_weather = weather;


	return 1;
}


CMD:settime(playerid, params[])
{
	if(!AdminHasLevel(playerid, 9))
		return 1;


	new
		hour,
		minute;

	if(sscanf(params, "ii", hour, minute))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /settime [час] [минуты]");


	SetPlayerTime(playerid, hour, minute);


	return 1;
}


CMD:scars(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new vehicleid;

	if(sscanf(params, "i", vehicleid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /scars [id авто]");


	if(!IsValidVehicle(vehicleid))
		return SendClientMessage(playerid, COLOR_DANGER, "Ошибка: транспорт не существует");


	SetVehicleToRespawnEx(vehicleid);
	SendClientMessage(playerid, COLOR_DANGER, "Транспорт возвращён на место: ID %i", vehicleid);


	return 1;
}


CMD:endserverwork(playerid)
{
	if(AdminHasLevel(playerid, 9))
		SendRconCommand("exit");

	return 1;
}


CMD:restart(playerid)
{
	if(g_player_info[playerid][pi_admin_level] != 8)
		return 1;


	if(!g_has_access[playerid])
		return AdminAskPassword(playerid);


	RestartKickPlayers(". | restart");
	TimerStop(g_timers_unix);
	RestartSaveTreasuries(1, 3);
	RestartSaveTreasuries(12, 16);
	RestartSaveCityTaxes();
	RestartSaveInventories();


	return 1;
}


// ------------------------------ information ------------------------------

CMD:ss(playerid, params[])
{
	if(!g_has_access[playerid])
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/ss [ID игрока]");

	if(targetid != INVALID_PLAYER_ID)
		ShowStats(playerid, targetid);


	return 1;
}


CMD:ip(playerid, params[])
{
	if(!AdminHasLevel(playerid, 8))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/ip [id]");

	if(targetid != INVALID_PLAYER_ID)
		SendClientMessage(playerid, COLOR_DANGER, "[%s] %s", g_player_info[targetid][pi_name], g_player_info[targetid][pi_ip]);


	return 1;
}


CMD:svrnt(playerid)
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new stats[LEN_NETWORK_STATS];

	GetNetworkStats(stats, sizeof stats);
	Dialog_Message(playerid, "Server Network Stats", stats, "Close");


	return 1;
}


CMD:plrnt(playerid, params[])
{
	if(!AdminHasLevel(playerid, 2))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/plrnt [ид игрока]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	new stats[LEN_NETWORK_STATS];

	GetPlayerNetworkStats(targetid, stats, sizeof stats);
	Dialog_Message(playerid, g_player_info[targetid][pi_name], stats, "Okay");


	return 1;
}


CMD:strtr(playerid)
{
	if(AdminHasLevel(playerid, 2))
		SendClientMessage(playerid, COLOR_WARNING, "streamer tick rate %i", Streamer_GetTickRate());

	return 1;
}
