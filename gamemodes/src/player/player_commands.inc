#if defined _player_player_commands_included
	#endinput
#endif
#define _player_player_commands_included

// Commands every player has: the menu, the clock, search of players, leaving a building.

CMD:menu(playerid)
{
	new title[70];
	format(title, sizeof(title), "[id:%i] Личное меню | Лвл: %i | WARN: %i - %i Часов", playerid, g_PlayerInfo[playerid][pLevel], g_PlayerInfo[playerid][pWarns], g_PlayerInfo[playerid][pWarnsNumeric]);
	Dialog_Open(playerid, Dialog:MainMenu, DIALOG_STYLE_LIST, title, "1. » Моя статистика\n2. » Мои команды\n3. » Связь с Администрацией\n4. » Мои настройки\n5. » Пополнить счет\n6. » Подарки\n7. » Помощь по работам", "Выбрать", "Отмена");
	return 1;
}

CMD:mm(playerid) return callcmd::menu(playerid);
CMD:help(playerid) return callcmd::menu(playerid);

// Old commands: they only tell where the thing is now
CMD:add(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для подачи объявления используйте ближайший банкомат");
CMD:ad(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для отправки новостей используйте банкомат");
CMD:pay(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для передачи денег используйте инвентарь");

static stock Player_ShowId(playerid, targetid)
{
	SendClientMessage(playerid, COLOR_WHITE, "[%i] %s | LVL: %i | PING: %i", targetid, g_PlayerInfo[targetid][pName], g_PlayerInfo[targetid][pLevel], GetPlayerPing(targetid));
}

CMD:id(playerid, params[])
{
	if(isnull(params)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /id [Ник|id]");
	if(IsNumberString(params) && IsPlayerConnected(strval(params)))
	{
		Player_ShowId(playerid, strval(params));
		return 1;
	}
	if(strlen(params) < 3) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите минимум 3 символа для поиска");

	foreach(new i: Player)
	{
		if(g_PlayerInfo[i][pOnline] && strfind(g_PlayerInfo[i][pName], params, true) != -1) Player_ShowId(playerid, i);
	}
	return 1;
}

CMD:time(playerid)
{
	if(g_IsAnimating[playerid] != 1 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT) ApplyAnimation_R(playerid, "COP_AMBIENT", "Coplook_watch", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "взглянул(а) на часы", COLOR_PURPLE, RADIUS_TAG, 10000);

	new mute[20] = "_~n~", jail[20] = "_";
	if(g_PlayerInfo[playerid][pMuteTime] > 0) format(mute, sizeof(mute), "mute %i~n~", g_PlayerInfo[playerid][pMuteTime]);
	if(g_PlayerInfo[playerid][pJailedTime] > 0) format(jail, sizeof(jail), "jail %i", g_PlayerInfo[playerid][pJailedTime]);
	GameTextForPlayer(playerid, "~w~RakNet~n~%02d ~w~%s~n~~y~%02d:%02d~n~%i~n~%s%s", 4000, 1, g_Tmpday, MONTH_NAMES[g_Tmpmonth - 1], g_Tmphour, g_Tmpminute, g_Tmpyear - 20, mute, jail);

	switch(g_PlayerInfo[playerid][pMember])
	{
		case 12..16: SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Захват территории: 05:15 | 07:00 | 09:00 | 11:00 | 13:00 | 15:00 | 17:00 | 19:00 | 20:00 | 21:00 | 23:00 | 00:00 | 02:00 | 04:00");
	}
	return 1;
}

CMD:clist(playerid)
{
	static const listitems[] = "\
		\
	[-] Выключить цвет\n\
	{408080}[1] [ Мэрия ]\n\
	{0080FF}[2] [ LSPD ]\n\
	{0000FF}[3] [ SFPD ]\n\
	{0000A0}[4] [ LVPD ]\n\
	{008000}[5] [ Больница ]\n\
	{82D3E1}[6] [ Авианосец ]\n\
	{707038}[7] [ Зона 51 ]\n\
		\
	{828282}[8] [ FBI ]\n\
	{009700}[9] [ Грув ]\n\
	{B00058}[10] [ Баллас ]\n\
	{00EAEA}[11] [ Ацтек ]\n\
	{FDCD2B}[12] [ Вагос ]\n\
	{008080}[13] [ Рифа ]\n\
	{D3AA2C}[14] [ Русская мафия ]\n\
	{914848}[15] [ Итальянская мафия ]\n\
	{D7D700}[16] [ Якудза ]\n\
	{B50B0B}[17] [ Триада ]\n\
	{BF02C1}[18] [ Байкеры Hells Angels ]\n\
	{AA9800}[19] [ Байкеры Free Souls ]\n\
	{FFC5A8}[20] [ Новости ]\n\
	";
	Dialog_Open(playerid,Dialog:NickColor,DIALOG_STYLE_LIST,"Цвет Ника",listitems,"Выбрать","Отмена");
	return 1;
}

// Out of the building at whose door the player stands
CMD:exit(playerid, params[])
{
	new area = g_PlayerAreaID[playerid];
	if(area == -1) return 1;
	switch(g_AreaType[area])
	{
		case D_GUN_AREA_TYPE_27: exit_house(playerid, g_AreaId[area]);
		case D_GUN_AREA_TYPE_9: exit_business(playerid, g_AreaId[area]);
		case D_GUN_AREA_TYPE_30: exit_house_garage(playerid, g_AreaId[area]);
		case D_GUN_AREA_TYPE_26: car_exit_garage(playerid, g_AreaId[area]);
		case D_GUN_AREA_TYPE_29: cancel_wash(playerid, g_AreaId[area]);
	}
	return 1;
}
