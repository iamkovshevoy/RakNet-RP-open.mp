#if defined _chat_phone_dialogs_included
	#endinput
#endif
#define _chat_phone_dialogs_included

const PHONE_NUMBER_JIMMY = 555333;
const PHONE_NUMBER_NEWS = 444555;

static const PHONE_SERVICES[][2] = // the number, the service
{
	{888555, SERVICE_POLICE},
	{999555, SERVICE_MEDICS},
	{222555, SERVICE_TAXI},
	{333555, SERVICE_MECHANIC},
	{999888, SERVICE_CLEANERS}
};

const SMS_ONE_LINE = 85; // a longer text does not fit into one message together with the name

static stock Phone_AskNumber(playerid)
{
	return Dialog_Open(playerid, Dialog:PhoneCall, DIALOG_STYLE_INPUT, "Введите номер",
	"- Записная книжка -\n\n\
	888555 - Полиция\n\
	999555 - Скорая помощь\n\
	\n\
	222555 - Служба такси\n\
	333555 - Служба ремонта\n\
	999888 - Уборка дома\n\
	555333 - Джимми\n\
	\n\
	444555 - Новости San Andreas\n",
	"Выбрать", "Отмена");
}

static stock Phone_AskSmsNumber(playerid, const hint[])
{
	return Dialog_Open(playerid, Dialog:PhoneSmsNumber, DIALOG_STYLE_INPUT, "Введите номер", hint, "Выбрать", "Отмена");
}

static stock Phone_AskSmsText(playerid, const hint[])
{
	return Dialog_Open(playerid, Dialog:PhoneSmsText, DIALOG_STYLE_INPUT, "Введите сообщение", hint, "Отправка", "Отмена");
}

static stock Phone_Dial(playerid, number)
{
	for(new i; i < sizeof(PHONE_SERVICES); i++)
	{
		if(PHONE_SERVICES[i][0] != number) continue;
		Service_Call(playerid, PHONE_SERVICES[i][1]);
		return;
	}
	switch(number)
	{
		case PHONE_NUMBER_JIMMY: CallJimmy(playerid);
		case PHONE_NUMBER_NEWS: CallNews(playerid);
		default: CallPlayers(playerid, number);
	}
}

// other - the sender for the one who gets it, the receiver for the one who sends it
static stock Phone_ShowSms(playerid, const text[], const role[], other)
{
	if(strlen(text) <= SMS_ONE_LINE)
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_2, "SMS: %s. %s: %s (%i)", text, role, g_PlayerInfo[other][pName], g_PlayerInfo[other][pPhoneNumber]);
		return;
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "SMS: %s", text);
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "%s: %s (%i)", role, g_PlayerInfo[other][pName], g_PlayerInfo[other][pPhoneNumber]);
}

DialogResponse:PhoneMenu(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0: Phone_AskNumber(playerid);
		case 1: Phone_AskSmsNumber(playerid, "Введите номер");
		case 2:
		{
			g_PhoneOff[playerid] = g_PhoneOff[playerid] == 0 ? 1 : 0; // 1 - the phone is on
			if(g_PhoneOff[playerid]) SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Телефон включен");
			else SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Телефон выключен");
		}
	}
	return 1;
}

DialogResponse:PhoneCall(playerid, response, listitem, inputtext[])
{
	new number;
	if(!response) return 1;
	if(g_PhoneOff[playerid] == 0) return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Телефон выключен");
	if(strlen(inputtext) < 4) return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Ошиблись номером");
	if(sscanf(inputtext, "i", number)) return Phone_AskNumber(playerid);
	if(number <= 0) return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Ошиблись номером"); // 0 is a player without a phone
	switch(g_CalledStudio[playerid])
	{
		case 1: return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Вы уже звоните");
		case 2: return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Вы уже разговариваете");
		case 3: return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] В данный момент вы в эфире, телефон вам не доступен");
	}
	if(number == g_PlayerInfo[playerid][pPhoneNumber]) return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Линия занята");
	if(g_PlayerInfo[playerid][pMobile] <= 0) return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[Телефон] Недостаточно денег на балансе");
	Phone_Dial(playerid, number);
	return 1;
}

DialogResponse:PhoneSmsNumber(playerid, response, listitem, inputtext[])
{
	new number;
	if(!response) return 1;
	if(g_PhoneOff[playerid] == 0) return Phone_AskSmsNumber(playerid, "Абонент не доступен в данный момент");
	if(sscanf(inputtext, "i", number)) return Phone_AskSmsNumber(playerid, "Введите номер");
	if(number <= 0) return Phone_AskSmsNumber(playerid, "Неверный номер телефона"); // 0 is a player without a phone
	if(number == g_PlayerInfo[playerid][pPhoneNumber]) return Phone_AskSmsNumber(playerid, "Ваш номер совпал с вводимым");

	g_NumberOFSMS[playerid] = number;
	return Phone_AskSmsText(playerid, "Цена сообщения 1$");
}

DialogResponse:PhoneSmsText(playerid, response, listitem, inputtext[])
{
	new text[128];
	if(!response) return 1;
	if(sscanf(inputtext, "s[128]", text)) return Phone_AskSmsText(playerid, "Введите текст сообщения");
	if(g_PlayerInfo[playerid][pMobile] < 1) return Phone_AskSmsText(playerid, "Не достаточно средств для отправки смс");
	if(IsMessageAdvert(playerid, text)) return 1;
	if(g_PlayerInfo[playerid][pMuteTime] > 0) return Muted(playerid);

	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || g_PlayerInfo[i][pPhoneNumber] != g_NumberOFSMS[playerid]) continue;
		if(g_PhoneOff[i] == 0) return Phone_AskSmsText(playerid, "Абонент не доступен в данный момент");

		PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		Phone_ShowSms(i, text, "Отправитель", playerid);
		Phone_ShowSms(playerid, text, "Получатель", i);
		GivePlayerMoneyPHONE_J(playerid, -1);
		SetPlayerChatBubble(playerid, "%s достает мобильный телефон", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[playerid][pName]);
		return Phone_AskSmsText(playerid, "Введите текст сообщения");
	}
	return SendClientMessage(playerid, COLOR_WARNING, "[Телефон] Неверный номер телефона");
}
