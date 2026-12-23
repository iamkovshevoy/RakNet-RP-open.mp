#if defined _admin_admin_tools_included
	#endinput
#endif
#define _admin_admin_tools_included

// Everyday tools of administrators: chat, health, items, weather, the server and its network.

const CHAT_CLEAR_LINES = 90;
const ADMIN_CHAT_MAX = 80;

// ------------------------------ chat ------------------------------

static stock bool:AdminChat_Read(playerid, const params[], const usage[], text[ADMIN_CHAT_MAX])
{
	if(strlen(params) >= ADMIN_CHAT_MAX) SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	else if(sscanf(params, "s[80]", text)) SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	else return true;
	return false;
}

CMD:a(playerid, params[])
{
	if(!g_HasAccess[playerid]) return 1;
	new text[ADMIN_CHAT_MAX], message[180];
	if(!AdminChat_Read(playerid, params, "/a [текст]", text)) return 1;
	format(message, sizeof(message), "[A(%i)] %s: %s", g_PlayerInfo[playerid][pAdminLevel], g_PlayerInfo[playerid][pName], text);
	AdminMessage(message, 0xFF8083C8);
	return 1;
}

CMD:aad(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	new text[ADMIN_CHAT_MAX], message[130];
	if(!AdminChat_Read(playerid, params, "/aad [текст]", text)) return 1;
	format(message, sizeof(message), "[R] Администратор %s: %s", g_PlayerInfo[playerid][pName], text);
	AdminToPlayerALL(COLOR_NEON_STAGE_3, message);
	return 1;
}

CMD:aadr(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new text[ADMIN_CHAT_MAX], message[130];
	if(!AdminChat_Read(playerid, params, "/aadr [текст]", text)) return 1;
	format(message, sizeof(message), "RAKNET: {ffffff}%s", text);
	AdminToPlayerALL(COLOR_WARNING, message);
	return 1;
}

CMD:setooc(playerid)
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	g_Ooc = !g_Ooc;
	return SendClientMessage(playerid, COLOR_WARNING, g_Ooc ? "[!] Вы включили общий чат" : "[!] Вы отключили общий чат");
}

CMD:cc(playerid)
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	for(new i; i < CHAT_CLEAR_LINES; i++) SendClientMessageToAll(COLOR_WHITE, " ");
	return 1;
}

CMD:cp(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 3)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/cp [id игрока]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	for(new i; i < CHAT_CLEAR_LINES; i++) SendClientMessage(targetid, COLOR_WHITE, " ");
	return 1;
}

// Speaks instead of a player: to the phone, to the air or aloud, wherever the player speaks now
CMD:raknet(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8) || g_PlayerInfo[playerid][pAdminLevel] != 8) return 1;
	new targetid, text[128];
	if(sscanf(params, "is[128]", targetid, text)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /raknet [id] [текст]");
	if(!(0 <= targetid < MAX_PLAYERS) || !IsPlayerConnected(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");
	if(g_PlayerInfo[targetid][pMuteTime] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Чат игрока заблокирован");
	if(g_PlayerInfo[targetid][pFDuty] == 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока кляп во рту");
	Speech_Say(targetid, text);
	return 1;
}

// ------------------------------ health and look ------------------------------

CMD:hp(playerid)
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	if(IsPlayerInAnyVehicle(playerid)) SetVehicleHealth_R(GetPlayerVehicleID(playerid), 1000);
	SetPlayerHealth_R(playerid, 255.0);
	return 1;
}

// Also repairs the car of the administrator
CMD:sethp(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	new targetid, Float:health;
	if(sscanf(params, "uf", targetid, health)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /sethp [id] [количество]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(IsPlayerInAnyVehicle(playerid)) SetVehicleHealth_R(GetPlayerVehicleID(playerid), 1000);
	SetPlayerHealth_R(targetid, health);
	return 1;
}

CMD:sp(playerid)
{
	if(Admin_HasLevel(playerid, 2)) SetPlayerHealth_R(playerid, 0);
	return 1;
}

CMD:changeskin(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new skin;
	if(sscanf(params, "i", skin) || skin <= 0 || !IsValidSkin(skin)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /changeskin [1-311, кроме 74]");
	g_PlayerInfo[playerid][pSkin] = skin;
	g_PlayerInfo[playerid][pSkinWear] = 100;
	SetPlayerSkin(playerid, skin);
	return 1;
}

CMD:changerakname(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new name[21];
	if(strlen(params) >= sizeof(name)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(sscanf(params, "s[21]", name)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /changerakname [Ник]");
	switch(SetPlayerName(playerid, name))
	{
		case -1: SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Такой ник уже на сервере");
		case 0: SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Ваш ник совпадает");
		case 1: SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы сменили ваш ник");
	}
	return 1;
}

// ------------------------------ items ------------------------------

// Things that do not add up are given by one
CMD:give(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new item, amount;
	if(sscanf(params, "ii", item, amount)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /give [ид предмета] [количество]");
	if(!(1 <= item < sizeof(ITEM_INFO))) return SendClientMessage(playerid, COLOR_WARNING, "[!] от 1 до %i", sizeof(ITEM_INFO) - 1);
	if(ITEM_INFO[item][itemType] != 0) amount = 1;
	if(GiveInventory(playerid, amount, item)) ShowMessageTD(playerid, "+", 1, item, amount);
	return 1;
}

CMD:clearinventory(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 6)) return 1;
	new targetid;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /clearinventory [ид игрока]");
	if(targetid == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключен к серверу");
	if(!Admin_IsJunior(playerid, targetid)) return 1;

	HidePlayerInventory(targetid);
	for(new i; i <= 47; i++)
	{
		g_InventorySlotObject[targetid][0][SLOT_INVENTORY][i] = g_InventorySlotObject[targetid][0][SLOT_INVENTORY_VALUE][i] = 0;
	}
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Администратор %s очистил ваш инвентарь", g_PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы очистили инвентарь игрока %s", g_PlayerInfo[targetid][pName]);
	return 1;
}

// Shows how a model turns in the picture of a message
CMD:test8(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 9)) return 1;
	new model, Float:x, Float:y, Float:z, Float:zoom;
	if(sscanf(params, "iffff", model, x, y, z, zoom)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /test8 [ид обекта] [xyzr]");
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInfobox[playerid][1], model);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInfobox[playerid][1], x, y, z, zoom);
	PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][0]);
	PlayerTextDrawShow(playerid, g_GuiInfobox[playerid][1]);
	PlayerPlaySound(playerid, 30803, 0.0, 0.0, 0.0);
	return 1;
}

// ------------------------------ world and server ------------------------------

CMD:weather(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	new weather;
	if(sscanf(params, "i", weather) || !(1 <= weather <= 50)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /weather [Погоды: 1 - 50]");
	SetWeather(weather);
	g_Tmpweather = weather;
	return 1;
}

CMD:settime(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 9)) return 1;
	new hour, minute;
	if(sscanf(params, "ii", hour, minute)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /settime [час] [минуты]");
	SetPlayerTime(playerid, hour, minute);
	return 1;
}

CMD:scars(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 4)) return 1;
	new vehicleid;
	if(sscanf(params, "i", vehicleid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /scars [id авто]");
	if(vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Ошибка транспорт не существует");
	SetVehicleToRespawn_R(vehicleid);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Заспавнен транспорт: id %i", vehicleid);
	return 1;
}

CMD:endserverwork(playerid)
{
	if(Admin_HasLevel(playerid, 9)) SendRconCommand("exit");
	return 1;
}

CMD:restart(playerid)
{
	if(g_PlayerInfo[playerid][pAdminLevel] != 8) return 1;
	if(!g_HasAccess[playerid]) return Admin_AskPassword(playerid);
	Restart_KickPlayers(". | restart");
	Timer_Stop(g_TimersUnix);
	Restart_SaveTreasuries(1, 3);
	Restart_SaveTreasuries(12, 16);
	Restart_SaveCityTaxes();
	Restart_SaveInventories();
	return 1;
}

// ------------------------------ information ------------------------------

CMD:ss(playerid, params[])
{
	if(!g_HasAccess[playerid]) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/ss [ID игрока]");
	if(targetid != INVALID_PLAYER_ID) ShowStats(playerid, targetid);
	return 1;
}

CMD:ip(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 8)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/ip [id]");
	if(targetid != INVALID_PLAYER_ID) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[%s] %s", g_PlayerInfo[targetid][pName], g_PlayerInfo[targetid][pIP]);
	return 1;
}

CMD:svrnt(playerid)
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new stats[500];
	GetNetworkStats(stats, sizeof(stats));
	Dialog_Message(playerid, "Server Network Stats", stats, "Close");
	return 1;
}

CMD:plrnt(playerid, params[])
{
	if(!Admin_HasLevel(playerid, 2)) return 1;
	new targetid = Admin_ReadTarget(playerid, params, "/plrnt [ид игрока]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	new stats[500];
	GetPlayerNetworkStats(targetid, stats, sizeof(stats));
	Dialog_Message(playerid, g_PlayerInfo[targetid][pName], stats, "Okay");
	return 1;
}

CMD:strtr(playerid)
{
	if(Admin_HasLevel(playerid, 2)) SendClientMessage(playerid, COLOR_WARNING, "streamer tick rate %i", Streamer_GetTickRate());
	return 1;
}
