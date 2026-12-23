#if defined _ui_menu_dialogs_included
	#endinput
#endif
#define _ui_menu_dialogs_included

static const REPORT_TEXT[] = "\
	Вы собираетесь написать сообщение Администрации\n\
	Перед тем как отправить сообщение убедитесь\n\
	что не один из пунктов помощи не дал вам ответа на ваш вопрос\n\n\
	Запрещено:\n\
	1. Флуд,оскорбления,оффтоп\n\
	2. Просьбы (Дайте денег, дайте лидерку, дайте дайте..)\n\
	3. Ложные сообщения\n\n\
	За нарушения правил администрация может:\n\
	1. Предупредить (Warn)\n\
	2. Выкинуть с сервера (Kick)\n\
	3. Заблокировать аккаунт (Ban)\n\
	4. Удалить аккаунт (Dell)\n\n\
	Помните!\n\
	Мы всегда готовы помочь если вы соблюдайте правила\n\
	Спасибо за понимание, с уважением Администрация RakNet\n\n\
";

static const DONATE_TEXT[] = "\
	Пополнить счет игрового аккаунта\n\
	Вы можете в считанные минуты пополнить\n\
	счет на нашем сайте raknet.ru\n\n\
	~VIP~\n\
	Выдается при пополнении счета игрового аккаунта:\n\
	- Bronze VIP - от 200р\n\
	- Silver VIP - от 400р\n\
	- Gold VIP - от 800р\n\n\
	Привилегии VIP статуса:\n\
	- Возможность посещать VIP казино Клоунс Покет\n\
	- Зарабатывать больше на начальных работах\n\n\
	~Дисконтные карты скидок~\n\
	Выдается при пополнении счета игрового аккаунта:\n\
	- Bronze Card 3% - от 500р\n\
	- Silver Card 5% - от 1500р\n\
	- Gold Card 7% - от 3000р\n\
	- Platinum Card 10% - от 6000р\n\n\
	Привилегии Дисконтной карты:\n\
	- Возможность пополнять счет игрового аккаунта со скидкой\n\n\
	~R-Shop~\n\
	Вам доступен магазин R-Shop на нашем сайте raknet.ru\n\
	Не забудьте посетить его, мы вам приготовили лучшие товары!\n\n\
	Спасибо за поддержку команды RAKNET\n\
	Мы всегда будем делать то что другие не могут!\
";

static const GIFTS_TEXT[] = "\
	Подарки за уровни и за ежедневный вход получают все игроки,\n\
	указывать пригласившего друга для этого не нужно.\n\n\
	- Бонусные уровни (для всех):\n\n\
	5 уровень - подарок с одеждой \"Класса Эконом\"\n\
	10 уровень - подарок с одеждой \"Класса Средний\"\n\
	15 уровень - подарок с одеждой \"Класса Средний\"\n\
	20 уровень - подарок с одеждой \"Класса Люкс\"\n\
	25 уровень - подарок с одеждой \"Класса Люкс\"\n\
	30 уровень - подарок с одеждой \"Класса Люкс\"\n\
	35 уровень - подарок с одеждой \"Класса Люкс\"\n\
	40 уровень - подарок с одеждой \"Класса Люкс\"\n\n\
	- Каждый день я онлайн (для всех):\n\n\
	Первый подарок выдаётся через сутки после первого входа,\n\
	каждый следующий - через сутки после предыдущего.\n\
	1-4 подарок - одежда \"Класса Эконом\"\n\
	5-7 подарок - одежда \"Класса Средний\"\n\
	8 подарок - одежда \"Класса Люкс\", затем всё сначала\n\
	Если не заходить трое суток, отсчёт начнётся заново.\n\n\
	- Рефералы (дополнительно):\n\n\
	Если вас пригласил друг, введите его ник в /menu - Настройки до 3 уровня.\n\
	Когда вы достигнете 3 уровня, вы и ваш друг получите по 50000$.\n\n\
	Спасибо за поддержку команды RAKNET\n\
	Мы всегда будем делать то что другие не могут!\
";

// Rows of the settings that are switched on and off, from the third one. In the account 1 is off.
enum SwitchEnum
{
	PlayerEnum:swField,
	swName[24],
	swOff[40],
	swOn[40]
};

const SETTINGS_FIRST_SWITCH = 2;

static const SETTINGS_SWITCHES[][SwitchEnum] =
{
	{pNewsChat, "новости", "[!] Новости отключены", "[!] Новости включены"},
	{pFactionChat, "чат фракции", "[!] Чат фракции отключен", "[!] Чат фракции включен"},
	{pAdminChat, "чат администрации", "[!] Чат Администрации отключен", "[!] Чат Администрации включен"},
	{pOOCChat, "общий чат", "[!] Общий чат отключен", "[!] Общий чат включен"}
};

static stock Settings_AddRefer(playerid, body[], size = sizeof(body))
{
	new line[80] = "- Вас пригласили в игру? Получите деньги!";
	if(g_PlayerInfo[playerid][pRefer_ID] == -1) format(line, sizeof(line), "- Меня пригласил: {A6DB82}%s [Выдан]", g_PlayerInfo[playerid][pRefer]);
	else if(strlen(g_PlayerInfo[playerid][pRefer]) > 0) format(line, sizeof(line), "- Меня пригласил: {A6DB82}%s [%i/%i]", g_PlayerInfo[playerid][pRefer], g_PlayerInfo[playerid][pLevel], REFER_REWARD_LEVEL);
	strcat(body, line, size);
	strcat(body, "\n", size);
}

static stock Settings_Open(playerid)
{
	new body[450], line[80];
	format(body, sizeof(body), "1. Защита аккаунта %s\n2. Сменить цвет ника {%06x}[Цвет]\n",
		strlen(g_PlayerInfo[playerid][pCode]) >= 5 ? "{A6DB82}[Включена]" : "{EE6F6F}[Отключена]", GetPlayerColor(playerid) >>> 8);
	for(new i; i < sizeof(SETTINGS_SWITCHES); i++)
	{
		new bool:on = g_PlayerInfo[playerid][SETTINGS_SWITCHES[i][swField]] == 0;
		format(line, sizeof(line), "%i. %s %s %s\n", i + SETTINGS_FIRST_SWITCH + 1, on ? "Отключить" : "Включить", SETTINGS_SWITCHES[i][swName], on ? "{A6DB82}[Включена]" : "{EE6F6F}[Отключена]");
		strcat(body, line);
	}
	Settings_AddRefer(playerid, body);
	return Dialog_Open(playerid, Dialog:Settings, DIALOG_STYLE_LIST, "Мои настройки", body, "Выбрать", "Отмена");
}

static stock Settings_Switch(playerid, index)
{
	new const PlayerEnum:field = SETTINGS_SWITCHES[index][swField];
	new bool:wasOn = g_PlayerInfo[playerid][field] == 0;
	g_PlayerInfo[playerid][field] = wasOn;
	// not by ?: - of a string from a table it passes only the first letter
	if(wasOn) SendClientMessage(playerid, COLOR_WARNING, "%s", SETTINGS_SWITCHES[index][swOff]);
	else SendClientMessage(playerid, COLOR_WARNING, "%s", SETTINGS_SWITCHES[index][swOn]);
}

static stock Refer_OpenInput(playerid)
{
	return Dialog_Open(playerid, Dialog:FriendGift, DIALOG_STYLE_INPUT, "Приглашение", "Введите [Ник] игрока, который вас пригласил.\nПри достижении вами 3 уровня, вы и ваш друг получите по 50000$.\n\n- Ник друга можно изменять до достижения 3 уровня", "Выбрать", "Отмена");
}

DialogResponse:MainMenu(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0: ShowStats(playerid, playerid);
		case 1: Dialog_Open(playerid, Dialog:CommandList, DIALOG_STYLE_LIST, "Мои команды", "1. Основные\n2. Фракция\n3. Лидер фракции\n4. Чат\n5. Языки\n6. Дом\n7. Транспорт\n8. Работа\n9. Бизнес", "Принять", "Отмена");
		case 2:
		{
			if(g_Unix < g_FloodReport[playerid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы уже отправили сообщение Администрации, попробуйте позже");
			Dialog_Open(playerid, Dialog:AdminMessage, DIALOG_STYLE_INPUT, "Администрация", REPORT_TEXT, "Отправить", "Отмена");
		}
		case 3: Settings_Open(playerid);
		case 4: Dialog_Message(playerid, "Спасибо RAKNET", DONATE_TEXT, "ОК");
		case 5: Dialog_Message(playerid, "Спасибо RAKNET", GIFTS_TEXT, "ОК");
		case 6: JobHelp_Open(playerid);
	}
	return 1;
}

DialogResponse:StatsBack(playerid, response, listitem, inputtext[])
{
	if(!response) ShowStats(playerid,playerid);
	return 1;
}

DialogResponse:MyProperty(playerid, response, listitem, inputtext[])
{
	if (!response) return Gps_OpenMenu(playerid);
	switch(listitem)
	{
		case 0:
		{
			if(g_PlayerInfo[playerid][pHouse1] == -1)return SendClientMessage(playerid, COLOR_WARNING, "У вас нет дома");
			else GPS_ON(playerid,1,g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hEntrancex], g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hEntrancey], g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hEntrancez],0.0,0.0,0.0,8);
		}
		case 1:
		{
			if(g_PlayerInfo[playerid][pBiz] == -1)return SendClientMessage(playerid, COLOR_WARNING, "У вас нет бизнеса");
			else GPS_ON(playerid,1,g_BusinessInfo[g_PlayerInfo[playerid][pBiz]][bEntranceX], g_BusinessInfo[g_PlayerInfo[playerid][pBiz]][bEntranceY], g_BusinessInfo[g_PlayerInfo[playerid][pBiz]][bEntranceZ],0.0,0.0,0.0,8);
		}
		case 2:
		{
			if(g_PlayerInfo[playerid][pBiz2] == -1)return SendClientMessage(playerid, COLOR_WARNING, "У вас нет автозаправки");
			else GPS_ON(playerid,1,g_GasStationInfo[g_PlayerInfo[playerid][pBiz2]][b2Fill_X],g_GasStationInfo[g_PlayerInfo[playerid][pBiz2]][b2Fill_Y],g_GasStationInfo[g_PlayerInfo[playerid][pBiz2]][b2Fill_Z],0.0,0.0,0.0,8);
		}
	}
	return 1;
}

DialogResponse:Settings(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0:
		{
			if(g_Unix < g_FloodTickPASS[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы уже меняли код смена будет доступна через 5 минут");
			Auth_ChangeCode(playerid);
		}
		case 1: callcmd::clist(playerid);
		case SETTINGS_FIRST_SWITCH..SETTINGS_FIRST_SWITCH + sizeof(SETTINGS_SWITCHES) - 1: Settings_Switch(playerid, listitem - SETTINGS_FIRST_SWITCH);
		case SETTINGS_FIRST_SWITCH + sizeof(SETTINGS_SWITCHES): Refer_OpenInput(playerid);
	}
	return 1;
}

DialogResponse:FriendGift(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	else if(g_Unix < g_FloodTickMYSQL[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно использовали эту функцию, попробуйте позже");
	else if(g_PlayerInfo[playerid][pRefer_ID] == -1) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы и ваш друг уже получили деньги за приглашение");
	else if(g_PlayerInfo[playerid][pLevel] >= 3) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы уже достигли 3 уровня вы не можете использовать систему рефералов");
	else
	{
		if(!validname(inputtext))
		{
			Refer_OpenInput(playerid);
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Не корректно введен ник игрока | Пример: James_Braga");
		}
		else if(strfind(g_PlayerInfo[playerid][pName], inputtext, true) != -1)
		{
			Refer_OpenInput(playerid);
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ник");
		}
		
		new query2[100];
		mysql_format(g_SQL, query2,sizeof(query2),"SELECT * FROM members WHERE name='%e'",inputtext);
		mysql_tquery(g_SQL, query2, "GetReferNameInDB","siii",inputtext,g_PlayerInfo[playerid][pID],playerid, _:Session_Get(playerid));
		g_FloodTickMYSQL[playerid] = g_Unix+10;
		return 1;
	}
}

DialogResponse:Animations(playerid, response, listitem, inputtext[])
{
	if(response) Animation_Play(playerid, listitem + 1);
	return 1;
}
