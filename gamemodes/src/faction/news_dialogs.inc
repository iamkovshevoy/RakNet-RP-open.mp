#if defined _faction_news_dialogs_included
	#endinput
#endif
#define _faction_news_dialogs_included

const NEWS_FACTION = 23;
const NEWS_VAN = 182; // the kind of the vehicle with a station
const NEWS_MIN_RANK = 3;

static g_AdDraft[MAX_PLAYERS][AD_MAX_LENGTH + 1]; // the advert that waits for the agreement with its price

static stock bool:News_IsInStudio(playerid)
{
	return bool:IsPlayerInRangeOfPoint(playerid, 10.0, -1273.8051, 1043.5762, 2855.8232);
}

static stock bool:News_IsInVan(playerid)
{
	return IsPlayerInAnyVehicle(playerid) && g_VehicleInfo[GetPlayerVehicleID(playerid)][Faction] == NEWS_VAN;
}

// A free place for an advert or -1
static stock Ad_FindFree(playerid)
{
	for(new i; i < AD_SLOTS; i++)
	{
		if(g_Ad[i][AdReal] == 0) return i;
	}
	SendClientMessage(playerid, COLOR_WHITE, "[!] Все редакции забиты рекламой, подождите 10 минут");
	return -1;
}

static stock bool:Ad_CanPay(playerid, price)
{
	if(g_PlayerInfo[playerid][pRCash] >= price) return true;
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Для отправки нужно: %i$", price);
	return false;
}

DialogResponse:AdText(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const length = strlen(inputtext), price = length * g_NewsMoney;
	if(!(AD_MIN_LENGTH <= length <= AD_MAX_LENGTH))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Текст должен быть от %i до %i символов", AD_MIN_LENGTH, AD_MAX_LENGTH);
		return Dialog_Open(playerid, Dialog:AdText, DIALOG_STYLE_INPUT, "Подача объявления: SA NEWS", "      Введите ваше объявление      ", "Выбрать", "Отмена");
	}
	if(g_PlayerInfo[playerid][pLevel] < 2) return SendClientMessage(playerid, COLOR_WARNING, "[!] Объявление можно подать с 2 уровня");
	if(g_PlayerInfo[playerid][pMuteTime] > 0) return Muted(playerid);
	if(g_PlayerInfo[playerid][pFDuty] == 1) return GagNotice(playerid);
	if(!Ad_CanPay(playerid, price) || Ad_FindFree(playerid) == -1) return 1;

	format(g_AdDraft[playerid], sizeof(g_AdDraft[]), "%s", inputtext);
	new text[275];
	format(text, sizeof(text), "Вы собираетесь отправить объявление\n\nРедакция: SA NEWS\nСтоимость объявления: %i$\nКоличество символов: %i\nСтоимость за 1 символ: %i$\n\n- Вы увидите ваше объявление после проверки в редакции", price, length, g_NewsMoney);
	return Dialog_Open(playerid, Dialog:AdSend, DIALOG_STYLE_MSGBOX, "Подача объявления: SA NEWS", text, "Отправить", "Отмена");
}

DialogResponse:AdSend(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const price = strlen(g_AdDraft[playerid]) * g_NewsMoney;
	if(!Ad_CanPay(playerid, price)) return 1;
	new const ad = Ad_FindFree(playerid);
	if(ad == -1) return 1;

	g_Ad[ad][AdReal] = 1;
	g_Ad[ad][SenderPhone] = g_PlayerInfo[playerid][pPhoneNumber];
	format(g_Ad[ad][Text], AD_MAX_LENGTH + 1, "%s", g_AdDraft[playerid]);
	format(g_Ad[ad][Sendername], MAX_PLAYER_NAME, "%s", g_PlayerInfo[playerid][pName]);

	new text[116];
	format(text, sizeof(text), "[Объявление]: %s. Прислал: %s[%i]", g_AdDraft[playerid], g_PlayerInfo[playerid][pName], playerid);
	FMessage(NEWS_FACTION, COLOR_NEWS, text);
	FMessage(NEWS_FACTION, 0xBA7474C8, "/admenu - отредактировать");
	GivePlayerMoney_J(playerid, -price);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "- Ваше объявление отправлено");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "- Объявление в редакции, ждёт проверки");
	return 1;
}

DialogResponse:InterviewOffer(playerid, response, listitem, inputtext[])
{
	new const reporter = Dialog_GetPartner(playerid);
	if(reporter == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");
	if(response) g_CalledStudio[playerid] = 3;
	return SendClientMessage(reporter, COLOR_NEON_STAGE_1, "%s %s интервью", g_PlayerInfo[playerid][pName], response ? "согласился на" : "отказался от");
}

static stock Interview_AskInvite(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewInvite, DIALOG_STYLE_INPUT, "Интервью", "Введите ник", "Интервью", "Отмена");
}

static stock Interview_AskEnd(playerid)
{
	return Dialog_Open(playerid, Dialog:InterviewEnd, DIALOG_STYLE_INPUT, "Интервью", "Введите ник", "Интервью", "Отмена");
}

DialogResponse:InterviewInvite(playerid, response, listitem, inputtext[])
{
	if(!response) return callcmd::admenu(playerid);
	new const id = Dialog_ReadPlayerName(playerid, inputtext);
	if(id == INVALID_PLAYER_ID) return Interview_AskInvite(playerid);
	if(News_IsInStudio(playerid))
	{
		if(!ProxDetectorS(8.0, playerid, id)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");
	}
	else if(!News_IsInVan(playerid)) return 1;
	else if(GetPlayerVehicleID(id) != GetPlayerVehicleID(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок должен находиться в транспортe");

	if(!Dialog_OpenPartner(id, playerid, Dialog:InterviewOffer, DIALOG_STYLE_MSGBOX, "Интервью", "У вас хотят взять интервью\nВы согласны дать интервью?", "Да", "Нет")) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы пригласили %s на интервью, ждите подтверждения игрока", g_PlayerInfo[id][pName]);
}

static g_AdRows[MAX_PLAYERS][AD_SLOTS]; // which advert is in the row of the list

static stock Ad_OpenList(playerid)
{
	new body[AD_SLOTS * 60], count;
	for(new i; i < AD_SLOTS; i++)
	{
		if(g_Ad[i][AdReal] == 0) continue;
		g_AdRows[playerid][count++] = i;
		format(body, sizeof(body), "%s- Прислал: %s. Тел: %i\n", body, g_Ad[i][Sendername], g_Ad[i][SenderPhone]);
	}
	if(count == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Список объявлений пуст");
	return Dialog_Open(playerid, Dialog:AdList, DIALOG_STYLE_LIST, "Объявления", body, "Выбрать", "Отмена");
}

static stock Ad_OpenActions(playerid)
{
	return Dialog_Open(playerid, Dialog:AdAction, DIALOG_STYLE_LIST, "Действие", "- Просмотреть\n- Отправить\n- Редактировать\n- Удалить\n- Отправить Администрации", "Выбрать", "Отмена");
}

static stock Ad_OpenText(playerid, bool:edit)
{
	new text[160];
	format(text, sizeof(text), "Запрещено:\n\n1. Отправка без тегов\n2. Мат\n3. Ошибки в тексте\n\n{59ACFF}%s", g_Ad[g_AdId[playerid]][Text]);
	if(edit) return Dialog_Open(playerid, Dialog:NewsEditor, DIALOG_STYLE_INPUT, "Редактор", text, "Отправить", "Отмена");
	return Dialog_Open(playerid, Dialog:AdView, DIALOG_STYLE_MSGBOX, "Просмотр", text, "Отправить", "Отмена");
}

static stock Ad_Format(ad, text[], size = sizeof(text))
{
	format(text, size, "[Объявление]: %s Прислал: %s. Тел:%i", g_Ad[ad][Text], g_Ad[ad][Sendername], g_Ad[ad][SenderPhone]);
}

static stock Ad_Remove(ad)
{
	g_Ad[ad][AdReal] = 0;
	g_Ad[ad][Sendername][0] = g_Ad[ad][Text][0] = 0;
}

// The advert goes to all players, a half of its price to the treasury of the news
static stock Ad_Publish(playerid)
{
	new const ad = g_AdId[playerid], faction = g_PlayerInfo[playerid][pMember], income = strlen(g_Ad[ad][Text]) * g_NewsMoney / 2;
	new text[144];
	Ad_Format(ad, text);
	foreach(new i: Player)
	{
		if(g_PlayerInfo[i][pNewsChat]) continue;
		SendClientMessage(i, 0xFFC820C8, "%s", text);
		SendClientMessage(i, 0xFFC820C8, "   Отредактировал сотрудник SA NEWS: %s", g_PlayerInfo[playerid][pName]);
	}
	Ad_Remove(ad);

	g_FactionInfo[faction][fTreasury] += income;
	Faction_SaveTreasury(faction);
	GameTextForPlayer(playerid, "~b~FBank ~w~+%i$", 5000, 1, income);
	return 1;
}

static stock Ad_SendToAdmins(playerid)
{
	new text[144];
	Ad_Format(g_AdId[playerid], text);
	AdminMessage(text, 0xFF4242C8);
	format(text, sizeof(text), "	Сообщил сотрудник SA NEWS: %s", g_PlayerInfo[playerid][pName]);
	AdminMessage(text, 0xFF4242C8);
	Ad_Remove(g_AdId[playerid]);
}

// Another worker may have already sent or deleted it
static stock bool:Ad_IsGone(playerid)
{
	if(g_Ad[g_AdId[playerid]][AdReal] != 0) return false;
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[!] Объявление уже отправлено либо удалено");
	return true;
}

DialogResponse:NewsStation(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(listitem != 1 && g_PlayerInfo[playerid][pRank] < NEWS_MIN_RANK) // everyone may leave the air
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Ошибка, доступ с %i ранга", NEWS_MIN_RANK);
		return callcmd::admenu(playerid);
	}
	switch(listitem)
	{
		case 0:
		{
			if(g_StudioOnAir == 0) return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Прямой эфир отключён, обратитесь к Редактору");
			g_CalledStudio[playerid] = 3;
			SetPlayerChatBubble(playerid, "Подключился к прямому эфиру", COLOR_PURPLE, RADIUS_TAG, 10000);
		}
		case 1:
		{
			g_CalledStudio[playerid] = 0;
			SetPlayerChatBubble(playerid, "Покинул прямой эфир", COLOR_PURPLE, RADIUS_TAG, 10000);
		}
		case 2: Interview_AskInvite(playerid);
		case 3: Interview_AskEnd(playerid);
		case 4: Ad_OpenList(playerid);
		case 5: Dialog_Open(playerid, Dialog:NewsSettings, DIALOG_STYLE_LIST, "Настройка", "- Установить цену за объявление\n- Включить прямой эфир\n- Выключить прямой эфир\n- Включить приём звонков\n- Выключить приём звонков", "Выбрать", "Отмена");
	}
	return 1;
}

DialogResponse:InterviewEnd(playerid, response, listitem, inputtext[])
{
	if(!response) return callcmd::admenu(playerid);
	new const id = Dialog_ReadPlayerName(playerid, inputtext);
	if(id == INVALID_PLAYER_ID) return Interview_AskEnd(playerid);
	if(g_CalledStudio[id] != 3) return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не в прямом эфире");

	g_CalledStudio[id] = 0;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы завершили интервью с %s", g_PlayerInfo[id][pName]);
	if(id != playerid) SendClientMessage(id, COLOR_NEON_STAGE_1, "Интервью завершено, вы больше не в прямом эфире");
	return 1;
}

static stock News_OpenPrice(playerid)
{
	new text[134];
	format(text, sizeof(text), "Цена объявления:%i\nУстановите цену за объявление\n\n- Цена устанавливается за 1 символ в тексте объявления", g_NewsMoney);
	return Dialog_Open(playerid, Dialog:AdPrice, DIALOG_STYLE_INPUT, "Цена объявления", text, "Выбрать", "Отмена");
}

DialogResponse:AdPrice(playerid, response, listitem, inputtext[])
{
	if(!response) return callcmd::admenu(playerid);

	new price;
	if(sscanf(inputtext, "i", price)) return News_OpenPrice(playerid);
	if(!(2 <= price <= 4))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Неверное значение, введите сумму от 2 до 4$");
		return News_OpenPrice(playerid);
	}
	g_NewsMoney = price;
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Цена за объявление составляет: %i$", price);
}

// The workers of the news are told who has switched it
static stock News_ReportSwitch(playerid, const what[])
{
	new text[MAX_PLAYER_NAME + 30];
	format(text, sizeof(text), "%s %s", g_PlayerInfo[playerid][pName], what);
	FMessage(NEWS_FACTION, COLOR_NEWS, text);
}

DialogResponse:NewsSettings(playerid, response, listitem, inputtext[])
{
	if(!response) return callcmd::admenu(playerid);
	switch(listitem)
	{
		case 0: News_OpenPrice(playerid);
		case 1:
		{
			g_StudioOnAir = 1;
			News_ReportSwitch(playerid, "включил прямой эфир");
		}
		case 2:
		{
			g_StudioOnAir = 0;
			News_ReportSwitch(playerid, "отключил прямой эфир");
			foreach(new i: Player)
			{
				if(!g_PlayerInfo[i][pOnline] || g_CalledStudio[i] == 0) continue;
				g_CalledStudio[i] = 0;
				SendClientMessage(i, COLOR_NEWS, "Прямой эфир отключён");
			}
		}
		case 3:
		{
			g_CallStudio = 1;
			News_ReportSwitch(playerid, "включил приём звонков");
		}
		case 4:
		{
			g_CallStudio = 0;
			News_ReportSwitch(playerid, "отключил приём звонков");
		}
	}
	return 1;
}

DialogResponse:AdList(playerid, response, listitem, inputtext[])
{
	if(!response || !(0 <= listitem < AD_SLOTS)) return 1;
	g_AdId[playerid] = g_AdRows[playerid][listitem];
	return Ad_OpenActions(playerid);
}

DialogResponse:AdAction(playerid, response, listitem, inputtext[])
{
	if(!response) return Ad_OpenList(playerid);
	if(Ad_IsGone(playerid)) return 1;
	switch(listitem)
	{
		case 0: Ad_OpenText(playerid, false);
		case 1: Ad_Publish(playerid);
		case 2: Ad_OpenText(playerid, true);
		case 3: Ad_Remove(g_AdId[playerid]);
		case 4: Ad_SendToAdmins(playerid);
	}
	return 1;
}

DialogResponse:AdView(playerid, response, listitem, inputtext[])
{
	if(!response) return Ad_OpenActions(playerid);
	return Ad_IsGone(playerid) ? 1 : Ad_Publish(playerid);
}

DialogResponse:NewsEditor(playerid, response, listitem, inputtext[])
{
	if(!response || Ad_IsGone(playerid)) return 1;
	if(!(AD_MIN_LENGTH <= strlen(inputtext) <= AD_MAX_LENGTH)) return Ad_OpenText(playerid, true);

	format(g_Ad[g_AdId[playerid]][Text], AD_MAX_LENGTH + 1, "%s", inputtext);
	return Ad_Publish(playerid);
}

CMD:admenu(playerid)
{
	if(g_PlayerInfo[playerid][pMember] != NEWS_FACTION) return 1;
	if(!News_IsInStudio(playerid) && !News_IsInVan(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в студии или в транспорте с борт станцией");
	Dialog_Open(playerid, Dialog:NewsStation, DIALOG_STYLE_LIST, "Станция", "- Прямой эфир\n- Покинуть прямой эфир\n- Взять интервью\n- Завершить интервью\n- Объявления\n- Настройки станции", "Выбрать", "Отмена");
	SetPlayerChatBubble(playerid, "Использует новостную станцию", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}
