#if defined _faction_news_dialogs_included
	#endinput
#endif
#define _faction_news_dialogs_included

static g_studio_on_air;

const AD_SLOTS = 12;
const AD_MIN_LENGTH = 10;
const AD_MAX_LENGTH = 60;

static enum E_AD
{
	ad_real,
	ad_text[AD_MAX_LENGTH + 1],
	ad_sendername[LEN_PLAYER_NAME],
	ad_sender_phone
};

static g_ad[AD_SLOTS][E_AD];

const NEWS_FACTION = 23;
const NEWS_VAN = 182; // the kind of the vehicle with a station
const NEWS_MIN_RANK = 3;

static g_ad_draft[MAX_PLAYERS][AD_MAX_LENGTH + 1]; // the advert that waits for the agreement with its price

static stock bool:NewsIsInStudio(playerid)
{
	return bool:IsPlayerInRangeOfPoint(playerid, 10.0, -1273.8051, 1043.5762, 2855.8232);
}


static stock bool:NewsIsInVan(playerid)
{
	return IsPlayerInAnyVehicle(playerid) && g_vehicle_info[GetPlayerVehicleID(playerid)][vi_faction] == NEWS_VAN;
}


// A free place for an advert or -1
static stock AdFindFree(playerid)
{
	for(new i = 0; i < AD_SLOTS; i++)
	{
		if(g_ad[i][ad_real] == 0)
			return i;
	}


	SendClientMessage(playerid, COLOR_WHITE, "[!] Все редакции забиты рекламой, подождите 10 минут");


	return -1;
}


static stock bool:AdCanPay(playerid, price)
{
	if(g_player_info[playerid][pi_cash] >= price)
		return true;


	SendClientMessage(playerid, COLOR_INFO, "Для отправки нужно: %i$", price);


	return false;
}


DialogResponse:AdText(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const
		length = strlen(inputtext),
		price = length * g_news_money;

	if(!(AD_MIN_LENGTH <= length <= AD_MAX_LENGTH))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Текст должен быть от %i до %i символов", AD_MIN_LENGTH, AD_MAX_LENGTH);

		return Dialog_Open(
			playerid,
			Dialog:AdText,
			DIALOG_STYLE_INPUT,
			"Подача объявления: SA NEWS",
			"      Введите ваше объявление      ",
			"Выбрать",
			"Отмена"
		);
	}


	if(g_player_info[playerid][pi_level] < 2)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Объявление можно подать с 2 уровня");


	if(g_player_info[playerid][pi_mute_time] > 0)
		return SendMuteNotice(playerid);


	if(g_player_info[playerid][pi_faction_duty] == 1)
		return SendGagNotice(playerid);


	if(!AdCanPay(playerid, price))
		return 1;


	if(AdFindFree(playerid) == -1)
		return 1;


	format(g_ad_draft[playerid], sizeof g_ad_draft[], "%s", inputtext);

	new text[275];

	format(
		text,
		sizeof text,
		"Вы собираетесь отправить объявление\n\nРедакция: SA NEWS\nСтоимость объявления: %i$\nКоличество символов: %i\nСтоимость за 1 символ: %i$\n\n- Вы увидите ваше объявление после проверки в редакции",
		price,
		length,
		g_news_money
	);


	return Dialog_Open(playerid, Dialog:AdSend, DIALOG_STYLE_MSGBOX, "Подача объявления: SA NEWS", text, "Отправить", "Отмена");
}


DialogResponse:AdSend(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const price = strlen(g_ad_draft[playerid]) * g_news_money;

	if(!AdCanPay(playerid, price))
		return 1;


	new const ad = AdFindFree(playerid);

	if(ad == -1)
		return 1;


	g_ad[ad][ad_real] = 1;
	g_ad[ad][ad_sender_phone] = g_player_info[playerid][pi_phone_number];
	format(g_ad[ad][ad_text], AD_MAX_LENGTH + 1, "%s", g_ad_draft[playerid]);
	format(g_ad[ad][ad_sendername], LEN_PLAYER_NAME, "%s", g_player_info[playerid][pi_name]);

	new text[116];

	format(text, sizeof text, "[Объявление]: %s. Прислал: %s[%i]", g_ad_draft[playerid], g_player_info[playerid][pi_name], playerid);
	SendFactionMessage(NEWS_FACTION, COLOR_NEWS, text);
	SendFactionMessage(NEWS_FACTION, 0xBA7474C8, "/admenu - открыть меню станции");
	MoneyGiveCash(playerid, -price);
	SendClientMessage(playerid, COLOR_SUCCESS, "- Ваше объявление отправлено");
	SendClientMessage(playerid, COLOR_SUCCESS, "- Объявление в редакции, ждёт проверки");


	return 1;
}


DialogResponse:InterviewOffer(playerid, response, listitem, inputtext[])
{
	new const reporter = DialogGetPartner(playerid);

	if(reporter == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");


	if(response)
		g_called_studio[playerid] = 3;


	return SendClientMessage(reporter, COLOR_SUCCESS, "%s %s интервью", g_player_info[playerid][pi_name], response ? "согласился на" : "отказался от");
}


static stock InterviewAskInvite(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewInvite, DIALOG_STYLE_INPUT, "Интервью", "Введите ник", "Интервью", "Отмена");
}


static stock InterviewAskEnd(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewEnd, DIALOG_STYLE_INPUT, "Интервью", "Введите ник", "Интервью", "Отмена");
}


DialogResponse:InterviewInvite(playerid, response, listitem, inputtext[])
{
	if(!response)
		return callcmd::admenu(playerid);


	new const id = DialogReadPlayerName(playerid, inputtext);

	if(id == INVALID_PLAYER_ID)
		return InterviewAskInvite(playerid);


	if(NewsIsInStudio(playerid))
	{
		if(!IsPlayerNearPlayer(8.0, playerid, id))
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	}

	else if(!NewsIsInVan(playerid))
		return 1;

	else if(GetPlayerVehicleID(id) != GetPlayerVehicleID(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок должен находиться в транспорте");


	if(!DialogOpenPartner(id, playerid, Dialog:InterviewOffer, DIALOG_STYLE_MSGBOX, "Интервью", "У вас хотят взять интервью\nВы согласны дать интервью?", "Да", "Нет"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	return SendClientMessage(playerid, COLOR_SUCCESS, "Вы пригласили %s на интервью, ждите подтверждения игрока", g_player_info[id][pi_name]);
}


static g_ad_rows[MAX_PLAYERS][AD_SLOTS]; // which advert is in the row of the list

static stock AdOpenList(playerid)
{
	new
		body[AD_SLOTS * 60],
		count;

	for(new i = 0; i < AD_SLOTS; i++)
	{
		if(g_ad[i][ad_real] == 0)
			continue;


		g_ad_rows[playerid][count++] = i;
		format(body, sizeof body, "%s- Прислал: %s. Тел: %i\n", body, g_ad[i][ad_sendername], g_ad[i][ad_sender_phone]);
	}


	if(count == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Список объявлений пуст");


	return Dialog_Open(playerid, Dialog:AdList, DIALOG_STYLE_LIST, "Объявления", body, "Выбрать", "Отмена");
}


static stock AdOpenActions(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:AdAction,
		DIALOG_STYLE_LIST,
		"Действие",
		"- Просмотреть\n- Отправить\n- Редактировать\n- Удалить\n- Отправить Администрации",
		"Выбрать",
		"Отмена"
	);
}


static stock AdOpenText(playerid, bool:edit)
{
	new text[160];

	format(text, sizeof text, "Запрещено:\n\n1. Отправка без тегов\n2. Мат\n3. Ошибки в тексте\n\n{59ACFF}%s", g_ad[g_ad_id[playerid]][ad_text]);

	if(edit)
		return Dialog_Open(playerid, Dialog:NewsEditor, DIALOG_STYLE_INPUT, "Редактор", text, "Отправить", "Отмена");

	return Dialog_Open(playerid, Dialog:AdView, DIALOG_STYLE_MSGBOX, "Просмотр", text, "Отправить", "Отмена");
}


static stock AdFormat(ad, text[], size = sizeof text)
{
	format(text, size, "[Объявление]: %s. Прислал: %s. Тел: %i", g_ad[ad][ad_text], g_ad[ad][ad_sendername], g_ad[ad][ad_sender_phone]);
}


static stock AdRemove(ad)
{
	g_ad[ad][ad_real] = 0;
	g_ad[ad][ad_sendername][0] = g_ad[ad][ad_text][0] = 0;
}


// The advert goes to all players, a half of its price to the treasury of the news
static stock AdPublish(playerid)
{
	new const
		ad = g_ad_id[playerid],
		faction = g_player_info[playerid][pi_member],
		income = strlen(g_ad[ad][ad_text]) * g_news_money / 2;
	new text[LEN_MESSAGE];

	AdFormat(ad, text);

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_news_chat] != 0)
			continue;


		SendClientMessage(i, 0xFFC820C8, "%s", text);
		SendClientMessage(i, 0xFFC820C8, "   Отредактировал сотрудник SA NEWS: %s", g_player_info[playerid][pi_name]);
	}


	AdRemove(ad);

	g_faction_info[faction][fi_treasury] += income;
	FactionSaveTreasury(faction);
	GameTextForPlayer(playerid, "~b~FBank ~w~+%i$", 5000, 1, income);


	return 1;
}


static stock AdSendToAdmins(playerid)
{
	new text[LEN_MESSAGE];

	AdFormat(g_ad_id[playerid], text);
	AdminMessage(text, 0xFF4242C8);
	format(text, sizeof text, "	Сообщил сотрудник SA NEWS: %s", g_player_info[playerid][pi_name]);
	AdminMessage(text, 0xFF4242C8);
	AdRemove(g_ad_id[playerid]);
}


// Another worker may have already sent or deleted it
static stock bool:AdIsGone(playerid)
{
	if(g_ad[g_ad_id[playerid]][ad_real] != 0)
		return false;


	SendClientMessage(playerid, COLOR_INFO, "[!] Объявление уже отправлено либо удалено");


	return true;
}


DialogResponse:NewsStation(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(listitem != 1 && g_player_info[playerid][pi_rank] < NEWS_MIN_RANK) // everyone may leave the air
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Ошибка, доступ с %i ранга", NEWS_MIN_RANK);

		return callcmd::admenu(playerid);
	}


	switch(listitem)
	{
		case 0:
		{
			if(g_studio_on_air == 0)
				return SendClientMessage(playerid, COLOR_SUCCESS, "Прямой эфир отключён, обратитесь к редактору");


			g_called_studio[playerid] = 3;
			SetPlayerChatBubble(playerid, "Подключился к прямому эфиру", COLOR_PURPLE, RADIUS_TAG, 10000);
		}

		case 1:
		{
			g_called_studio[playerid] = 0;
			SetPlayerChatBubble(playerid, "Покинул прямой эфир", COLOR_PURPLE, RADIUS_TAG, 10000);
		}

		case 2:
			InterviewAskInvite(playerid);

		case 3:
			InterviewAskEnd(playerid);

		case 4:
			AdOpenList(playerid);

		case 5:
		{
			Dialog_Open(
				playerid,
				Dialog:NewsSettings,
				DIALOG_STYLE_LIST,
				"Настройка",
				"- Установить цену за объявление\n- Включить прямой эфир\n- Выключить прямой эфир\n- Включить приём звонков\n- Выключить приём звонков",
				"Выбрать",
				"Отмена"
			);
		}
	}


	return 1;
}


DialogResponse:InterviewEnd(playerid, response, listitem, inputtext[])
{
	if(!response)
		return callcmd::admenu(playerid);


	new const id = DialogReadPlayerName(playerid, inputtext);

	if(id == INVALID_PLAYER_ID)
		return InterviewAskEnd(playerid);


	if(g_called_studio[id] != 3)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не в прямом эфире");


	g_called_studio[id] = 0;
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы завершили интервью с %s", g_player_info[id][pi_name]);

	if(id != playerid)
		SendClientMessage(id, COLOR_SUCCESS, "Интервью завершено, вы больше не в прямом эфире");


	return 1;
}


static stock NewsOpenPrice(playerid)
{
	new text[134];

	format(text, sizeof text, "Цена объявления: %i$\nУстановите цену за объявление\n\n- Цена устанавливается за 1 символ в тексте объявления", g_news_money);

	return Dialog_Open(playerid, Dialog:AdPrice, DIALOG_STYLE_INPUT, "Цена объявления", text, "Выбрать", "Отмена");
}


DialogResponse:AdPrice(playerid, response, listitem, inputtext[])
{
	if(!response)
		return callcmd::admenu(playerid);


	new price;

	if(sscanf(inputtext, "i", price))
		return NewsOpenPrice(playerid);


	if(!(2 <= price <= 4))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Неверное значение, введите сумму от 2 до 4$");

		return NewsOpenPrice(playerid);
	}


	g_news_money = price;


	return SendClientMessage(playerid, COLOR_SUCCESS, "Цена за объявление составляет: %i$", price);
}


// The workers of the news are told who has switched it
static stock NewsReportSwitch(playerid, const what[])
{
	new text[LEN_PLAYER_NAME + 30];

	format(text, sizeof text, "%s %s", g_player_info[playerid][pi_name], what);
	SendFactionMessage(NEWS_FACTION, COLOR_NEWS, text);
}


DialogResponse:NewsSettings(playerid, response, listitem, inputtext[])
{
	if(!response)
		return callcmd::admenu(playerid);


	switch(listitem)
	{
		case 0:
			NewsOpenPrice(playerid);

		case 1:
		{
			g_studio_on_air = 1;
			NewsReportSwitch(playerid, "включил прямой эфир");
		}

		case 2:
		{
			g_studio_on_air = 0;
			NewsReportSwitch(playerid, "отключил прямой эфир");

			foreach(new i: Player)
			{
				if(g_player_info[i][pi_online] == 0)
					continue;


				if(g_called_studio[i] == 0)
					continue;


				g_called_studio[i] = 0;
				SendClientMessage(i, COLOR_NEWS, "Прямой эфир отключён");
			}
		}

		case 3:
		{
			g_call_studio = 1;
			NewsReportSwitch(playerid, "включил приём звонков");
		}

		case 4:
		{
			g_call_studio = 0;
			NewsReportSwitch(playerid, "отключил приём звонков");
		}
	}


	return 1;
}


DialogResponse:AdList(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!(0 <= listitem < AD_SLOTS))
		return 1;


	g_ad_id[playerid] = g_ad_rows[playerid][listitem];


	return AdOpenActions(playerid);
}


DialogResponse:AdAction(playerid, response, listitem, inputtext[])
{
	if(!response)
		return AdOpenList(playerid);


	if(AdIsGone(playerid))
		return 1;


	switch(listitem)
	{
		case 0:
			AdOpenText(playerid, false);

		case 1:
			AdPublish(playerid);

		case 2:
			AdOpenText(playerid, true);

		case 3:
			AdRemove(g_ad_id[playerid]);

		case 4:
			AdSendToAdmins(playerid);
	}


	return 1;
}


DialogResponse:AdView(playerid, response, listitem, inputtext[])
{
	if(!response)
		return AdOpenActions(playerid);

	return AdIsGone(playerid) ? 1 : AdPublish(playerid);
}


DialogResponse:NewsEditor(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(AdIsGone(playerid))
		return 1;


	if(!(AD_MIN_LENGTH <= strlen(inputtext) <= AD_MAX_LENGTH))
		return AdOpenText(playerid, true);


	format(g_ad[g_ad_id[playerid]][ad_text], AD_MAX_LENGTH + 1, "%s", inputtext);


	return AdPublish(playerid);
}


CMD:admenu(playerid)
{
	if(g_player_info[playerid][pi_member] != NEWS_FACTION)
		return 1;


	if(!NewsIsInStudio(playerid) && !NewsIsInVan(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в студии или в транспорте с бортовой станцией");


	Dialog_Open(
		playerid,
		Dialog:NewsStation,
		DIALOG_STYLE_LIST,
		"Станция",
		"- Прямой эфир\n- Покинуть прямой эфир\n- Взять интервью\n- Завершить интервью\n- Объявления\n- Настройки станции",
		"Выбрать",
		"Отмена"
	);
	SetPlayerChatBubble(playerid, "Использует новостную станцию", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}
