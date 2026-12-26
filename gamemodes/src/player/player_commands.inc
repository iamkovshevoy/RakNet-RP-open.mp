#if defined _player_player_commands_included
	#endinput
#endif
#define _player_player_commands_included

// Commands every player has: the menu, the clock, search of players, leaving a building.

static const MONTH_NAMES[MAX_MONTHS][] =
{
	"January",
	"February",
	"March",
	"April",
	"May",
	"June",
	"July",
	"August",
	"September",
	"October",
	"November",
	"December"
};

CMD:menu(playerid)
{
	new title[70];

	format(
		title,
		sizeof title,
		"[id:%i] Личное меню | Уровень: %i | WARN: %i - %i ч",
		playerid,
		g_player_info[playerid][pi_level],
		g_player_info[playerid][pi_warns],
		g_player_info[playerid][pi_warns_numeric]
	);
	Dialog_Open(
		playerid,
		Dialog:MainMenu,
		DIALOG_STYLE_LIST,
		title,
		"1. » Моя статистика\n2. » Мои команды\n3. » Связь с Администрацией\n4. » Мои настройки\n5. » Пополнить счёт\n6. » Подарки\n7. » Помощь по работам",
		"Выбрать",
		"Отмена"
	);

	return 1;
}


CMD:mm(playerid) return callcmd::menu(playerid);
CMD:help(playerid) return callcmd::menu(playerid);

// Old commands: they only tell where the thing is now
CMD:add(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для подачи объявления используйте ближайший банкомат");
CMD:ad(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для отправки новостей используйте банкомат");
CMD:pay(playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Для передачи денег используйте инвентарь");

static stock PlayerShowId(playerid, targetid)
{
	SendClientMessage(
		playerid,
		COLOR_WHITE,
		"[%i] %s | LVL: %i | PING: %i",
		targetid,
		g_player_info[targetid][pi_name],
		g_player_info[targetid][pi_level],
		GetPlayerPing(targetid)
	);
}


CMD:id(playerid, params[])
{
	if(isnull(params))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /id [ник|id]");


	if(IsNumberString(params) && IsPlayerConnected(strval(params)))
	{
		PlayerShowId(playerid, strval(params));

		return 1;
	}


	if(strlen(params) < 3)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите минимум 3 символа для поиска");


	new bool:found;

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0 || strfind(g_player_info[i][pi_name], params, true) == -1)
			continue;


		PlayerShowId(playerid, i);
		found = true;
	}


	if(!found)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не найден");


	return 1;
}


CMD:time(playerid)
{
	if(g_is_animating[playerid] != 1 && GetPlayerState(playerid) == PLAYER_STATE_ONFOOT)
		ApplyAnimationEx(playerid, "COP_AMBIENT", "Coplook_watch", 4.1, 0, 0, 0, 0, 0, 1);


	SetPlayerChatBubble(playerid, "взглянул(а) на часы", COLOR_PURPLE, RADIUS_TAG, 10000);

	new
		mute[20] = "_~n~",
		jail[20] = "_";

	if(g_player_info[playerid][pi_mute_time] > 0)
		format(mute, sizeof mute, "mute %i~n~", g_player_info[playerid][pi_mute_time]);


	if(g_player_info[playerid][pi_jailed_time] > 0)
		format(jail, sizeof jail, "jail %i", g_player_info[playerid][pi_jailed_time]);


	GameTextForPlayer(
		playerid,
		"~w~RakNet~n~%02d ~w~%s~n~~y~%02d:%02d~n~%i~n~%s%s",
		4000,
		1,
		g_day,
		MONTH_NAMES[g_month - 1],
		g_hour,
		g_minute,
		g_year - 20,
		mute,
		jail
	);

	switch(g_player_info[playerid][pi_member])
	{
		case 12..16:
		{
			SendClientMessage(
				playerid,
				COLOR_SUCCESS,
				"Захват территории: 05:15 | 07:00 | 09:00 | 11:00 | 13:00 | 15:00 | 17:00 | 19:00 | 20:00 | 21:00 | 23:00 | 00:00 | 02:00 | 04:00"
			);
		}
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

	Dialog_Open(playerid, Dialog:NickColor, DIALOG_STYLE_LIST, "Цвет ника", listitems, "Выбрать", "Отмена");

	return 1;
}


// Out of the building at whose door the player stands
CMD:exit(playerid, params[])
{
	new area = g_player_area_id[playerid];

	if(area == -1)
		return 1;


	switch(g_area_type[area])
	{
		case AREA_TYPE_HOUSE_EXIT:
			HouseExit(playerid, g_area_id[area]);

		case AREA_TYPE_BUSINESS_EXIT:
			BusinessExit(playerid, g_area_id[area]);

		case AREA_TYPE_GARAGE_TO_HOUSE:
			HouseExitGarage(playerid, g_area_id[area]);

		case AREA_TYPE_GARAGE_EXIT:
			GarageExitVehicle(playerid, g_area_id[area]);

		case AREA_TYPE_WASHROOM:
			WashCancel(playerid, g_area_id[area]);
	}


	return 1;
}
