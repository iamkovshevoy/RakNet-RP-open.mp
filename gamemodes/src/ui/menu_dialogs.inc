#if defined _ui_menu_dialogs_included
	#endinput
#endif
#define _ui_menu_dialogs_included

const LEN_SWITCH_NAME = 24;
const LEN_SWITCH_STATE = 40;

static const REPORT_TEXT[] = "\
	Вы собираетесь написать сообщение Администрации\n\
	Перед тем как отправить сообщение, убедитесь,\n\
	что ни один из пунктов помощи не дал вам ответа на ваш вопрос\n\n\
	Запрещено:\n\
	1. Флуд, оскорбления, офтоп\n\
	2. Просьбы (Дайте денег, дайте лидерку, дайте дайте...)\n\
	3. Ложные сообщения\n\n\
	За нарушение правил администрация может:\n\
	1. Предупредить (Warn)\n\
	2. Выкинуть с сервера (Kick)\n\
	3. Заблокировать аккаунт (Ban)\n\
	4. Удалить аккаунт (Del)\n\n\
	Помните!\n\
	Мы всегда готовы помочь, если вы соблюдаете правила\n\
	Спасибо за понимание, с уважением Администрация RakNet\n\n\
";

static const DONATE_TEXT[] = "\
	Пополнить счёт игрового аккаунта\n\
	Вы можете в считанные минуты пополнить\n\
	счёт на нашем сайте raknet.ru\n\n\
	~VIP~\n\
	Выдаётся при пополнении счёта игрового аккаунта:\n\
	- Bronze VIP - от 200р\n\
	- Silver VIP - от 400р\n\
	- Gold VIP - от 800р\n\n\
	Привилегии VIP статуса:\n\
	- Возможность посещать VIP-казино Клоунс Покет\n\
	- Зарабатывать больше на начальных работах\n\n\
	~Дисконтные карты скидок~\n\
	Выдаётся при пополнении счёта игрового аккаунта:\n\
	- Bronze Card 3% - от 500р\n\
	- Silver Card 5% - от 1500р\n\
	- Gold Card 7% - от 3000р\n\
	- Platinum Card 10% - от 6000р\n\n\
	Привилегии дисконтной карты:\n\
	- Возможность пополнять счёт игрового аккаунта со скидкой\n\n\
	~R-Shop~\n\
	Вам доступен магазин R-Shop на нашем сайте raknet.ru\n\
	Не забудьте посетить его, мы вам приготовили лучшие товары!\n\n\
	Спасибо за поддержку команды RAKNET\n\
	Мы всегда будем делать то, чего другие не могут!\
";

static const GIFTS_TEXT[] = "\
	Подарки за уровни и за ежедневный вход получают все игроки,\n\
	указывать пригласившего друга для этого не нужно.\n\n\
	- Бонусные уровни (для всех):\n\n\
	5 уровень - подарок с одеждой класса \"Эконом\"\n\
	10 уровень - подарок с одеждой класса \"Средний\"\n\
	15 уровень - подарок с одеждой класса \"Средний\"\n\
	20 уровень - подарок с одеждой класса \"Люкс\"\n\
	25 уровень - подарок с одеждой класса \"Люкс\"\n\
	30 уровень - подарок с одеждой класса \"Люкс\"\n\
	35 уровень - подарок с одеждой класса \"Люкс\"\n\
	40 уровень - подарок с одеждой класса \"Люкс\"\n\n\
	- Каждый день я онлайн (для всех):\n\n\
	Первый подарок выдаётся через сутки после первого входа,\n\
	каждый следующий - через сутки после предыдущего.\n\
	1-4 подарки - одежда класса \"Эконом\"\n\
	5-7 подарки - одежда класса \"Средний\"\n\
	8 подарок - одежда класса \"Люкс\", затем всё сначала\n\
	Если не заходить трое суток, отсчёт начнётся заново.\n\n\
	- Рефералы (дополнительно):\n\n\
	Если вас пригласил друг, введите его ник в /menu - Настройки до 3 уровня.\n\
	Когда вы достигнете 3 уровня, вы и ваш друг получите по 50 000$.\n\n\
	Спасибо за поддержку команды RAKNET\n\
	Мы всегда будем делать то, чего другие не могут!\
";

// Rows of the settings that are switched on and off, from the third one. In the account 1 is off.
static enum E_SWITCH
{
	E_PLAYER_INFO:sw_field,
	sw_name[LEN_SWITCH_NAME],
	sw_off[LEN_SWITCH_STATE],
	sw_on[LEN_SWITCH_STATE]
}

const SETTINGS_FIRST_SWITCH = 2;

static const SETTINGS_SWITCHES[][E_SWITCH] =
{
	{pi_news_chat, "новости", "[!] Новости отключены", "[!] Новости включены"},
	{pi_faction_chat, "чат фракции", "[!] Чат фракции отключён", "[!] Чат фракции включён"},
	{pi_admin_chat, "чат администрации", "[!] Чат Администрации отключён", "[!] Чат Администрации включён"},
	{pi_ooc_chat, "общий чат", "[!] Общий чат отключён", "[!] Общий чат включён"}
};

static stock SettingsAddRefer(playerid, body[], size = sizeof body)
{
	new line[80] = "- Вас пригласили в игру? Получите деньги!";

	if(g_player_info[playerid][pi_refer_id] == -1)
		format(line, sizeof line, "- Меня пригласил: {A6DB82}%s [Выдан]", g_player_info[playerid][pi_refer]);

	else if(g_player_info[playerid][pi_refer][0] != EOS)
	{
		format(
			line,
			sizeof line,
			"- Меня пригласил: {A6DB82}%s [%i/%i]",
			g_player_info[playerid][pi_refer],
			g_player_info[playerid][pi_level],
			REFER_REWARD_LEVEL
		);
	}


	strcat(body, line, size);
	strcat(body, "\n", size);
}


static stock SettingsOpen(playerid)
{
	new
		body[450],
		line[80];

	format(body, sizeof body, "1. Защита аккаунта %s\n2. Сменить цвет ника {%06x}[Цвет]\n",
		strlen(g_player_info[playerid][pi_code]) >= 5 ? "{A6DB82}[Включена]" : "{EE6F6F}[Отключена]", GetPlayerColor(playerid) >>> 8);

	for(new i = 0; i < sizeof SETTINGS_SWITCHES; i++)
	{
		new bool:on = g_player_info[playerid][SETTINGS_SWITCHES[i][sw_field]] == 0;

		format(
			line,
			sizeof line,
			"%i. %s %s %s\n",
			i + SETTINGS_FIRST_SWITCH + 1,
			on ? "Отключить" : "Включить",
			SETTINGS_SWITCHES[i][sw_name],
			on ? "{A6DB82}[Включена]" : "{EE6F6F}[Отключена]"
		);
		strcat(body, line);
	}


	SettingsAddRefer(playerid, body);


	return Dialog_Open(playerid, Dialog:Settings, DIALOG_STYLE_LIST, "Мои настройки", body, "Выбрать", "Отмена");
}


static stock SettingsSwitch(playerid, index)
{
	new const E_PLAYER_INFO:field = SETTINGS_SWITCHES[index][sw_field];
	new bool:was_on = g_player_info[playerid][field] == 0;

	g_player_info[playerid][field] = was_on;

	// not by ?: - of a string from a table it passes only the first letter
	if(was_on)
		SendClientMessage(playerid, COLOR_WARNING, "%s", SETTINGS_SWITCHES[index][sw_off]);
	else
		SendClientMessage(playerid, COLOR_WARNING, "%s", SETTINGS_SWITCHES[index][sw_on]);
}


static stock ReferOpenInput(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FriendGift,
		DIALOG_STYLE_INPUT,
		"Приглашение",
		"Введите ник игрока, который вас пригласил.\nПри достижении вами 3 уровня вы и ваш друг получите по 50 000$.\n\n- Ник друга можно изменять до достижения 3 уровня",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:MainMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			ShowStats(playerid, playerid);

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:CommandList,
				DIALOG_STYLE_LIST,
				"Мои команды",
				"1. Основные\n2. Фракция\n3. Лидер фракции\n4. Чат\n5. Языки\n6. Дом\n7. Транспорт\n8. Работа\n9. Бизнес",
				"Принять",
				"Отмена"
			);
		}

		case 2:
		{
			if(g_unix < g_flood_report[playerid])
				return SendClientMessage(playerid, COLOR_DANGER, "Вы уже отправили сообщение Администрации, попробуйте позже");


			Dialog_Open(playerid, Dialog:AdminMessage, DIALOG_STYLE_INPUT, "Администрация", REPORT_TEXT, "Отправить", "Отмена");
		}

		case 3:
			SettingsOpen(playerid);

		case 4:
			Dialog_Message(playerid, "Спасибо RAKNET", DONATE_TEXT, "ОК");

		case 5:
			Dialog_Message(playerid, "Спасибо RAKNET", GIFTS_TEXT, "ОК");

		case 6:
			JobHelpOpen(playerid);
	}


	return 1;
}


DialogResponse:StatsBack(playerid, response, listitem, inputtext[])
{
	if(!response)
		ShowStats(playerid, playerid);

	return 1;
}


DialogResponse:MyProperty(playerid, response, listitem, inputtext[])
{
	if(!response)
		return GpsOpenMenu(playerid);


	switch(listitem)
	{
		case 0:
		{
			if(g_player_info[playerid][pi_house] == -1)
				return SendClientMessage(playerid, COLOR_WARNING, "У вас нет дома");
			else
			{
				GpsStart(
					playerid,
					1,
					g_house_info[g_player_info[playerid][pi_house]][hi_entrancex],
					g_house_info[g_player_info[playerid][pi_house]][hi_entrancey],
					g_house_info[g_player_info[playerid][pi_house]][hi_entrancez],
					0.0,
					0.0,
					0.0,
					8
				);
			}
		}

		case 1:
		{
			if(g_player_info[playerid][pi_business] == -1)
				return SendClientMessage(playerid, COLOR_WARNING, "У вас нет бизнеса");
			else
			{
				GpsStart(
					playerid,
					1,
					g_business_info[g_player_info[playerid][pi_business]][bi_entrance_x],
					g_business_info[g_player_info[playerid][pi_business]][bi_entrance_y],
					g_business_info[g_player_info[playerid][pi_business]][bi_entrance_z],
					0.0,
					0.0,
					0.0,
					8
				);
			}
		}

		case 2:
		{
			if(g_player_info[playerid][pi_gas_station] == -1)
				return SendClientMessage(playerid, COLOR_WARNING, "У вас нет автозаправки");
			else
			{
				GpsStart(
					playerid,
					1,
					g_gas_station_info[g_player_info[playerid][pi_gas_station]][gs_fill_x],
					g_gas_station_info[g_player_info[playerid][pi_gas_station]][gs_fill_y],
					g_gas_station_info[g_player_info[playerid][pi_gas_station]][gs_fill_z],
					0.0,
					0.0,
					0.0,
					8
				);
			}
		}
	}


	return 1;
}


DialogResponse:Settings(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			if(g_unix < g_flood_tick_pass[playerid])
				return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы уже меняли код, смена будет доступна через 5 минут");


			AuthChangeCode(playerid);
		}

		case 1:
			callcmd::clist(playerid);

		case SETTINGS_FIRST_SWITCH..SETTINGS_FIRST_SWITCH + sizeof SETTINGS_SWITCHES - 1:
			SettingsSwitch(playerid, listitem - SETTINGS_FIRST_SWITCH);

		case SETTINGS_FIRST_SWITCH + sizeof SETTINGS_SWITCHES:
			ReferOpenInput(playerid);
	}


	return 1;
}


DialogResponse:FriendGift(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;

	else if(g_unix < g_flood_tick_mysql[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно использовали эту функцию, попробуйте позже");

	else if(g_player_info[playerid][pi_refer_id] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы и ваш друг уже получили деньги за приглашение");

	else if(g_player_info[playerid][pi_level] >= 3)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы уже достигли 3 уровня, вы не можете использовать систему рефералов");

	else
	{
		if(!IsValidName(inputtext))
		{
			ReferOpenInput(playerid);

			return SendClientMessage(playerid, COLOR_WARNING, "[!] Неверно введён ник игрока | Пример: James_Braga");
		}

		else if(strfind(g_player_info[playerid][pi_name], inputtext, true) != -1)
		{
			ReferOpenInput(playerid);

			return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ник");
		}


		new query2[106];

		mysql_format(g_sql, query2, sizeof query2, "SELECT * FROM `"TBL_MEMBERS"` WHERE `name` = '%e'", inputtext);
		mysql_tquery(g_sql, query2, "OnReferLoaded", "siii", inputtext, g_player_info[playerid][pi_id], playerid, _:SessionGet(playerid));
		g_flood_tick_mysql[playerid] = g_unix + 10;


		return 1;
	}
}


DialogResponse:Animations(playerid, response, listitem, inputtext[])
{
	if(response)
		AnimationPlay(playerid, listitem + 1);

	return 1;
}
