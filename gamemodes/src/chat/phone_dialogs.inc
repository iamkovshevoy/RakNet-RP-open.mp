#if defined _chat_phone_dialogs_included
	#endinput
#endif
#define _chat_phone_dialogs_included

const PHONE_NUMBER_JIMMY = 555333;
const PHONE_NUMBER_NEWS = 444555;

static const PHONE_SERVICES[][PAIR_SIZE] = // the number, the service
{
	{888555, SERVICE_POLICE},
	{999555, SERVICE_MEDICS},
	{222555, SERVICE_TAXI},
	{333555, SERVICE_MECHANIC},
	{999888, SERVICE_CLEANERS}
};

const SMS_ONE_LINE = 85; // a longer text does not fit into one message together with the name

static stock PhoneAskNumber(playerid)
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


static stock PhoneAskSmsNumber(playerid, const hint[])
{
	return Dialog_Open(playerid, Dialog:PhoneSmsNumber, DIALOG_STYLE_INPUT, "Введите номер", hint, "Выбрать", "Отмена");
}


static stock PhoneAskSmsText(playerid, const hint[])
{
	return Dialog_Open(playerid, Dialog:PhoneSmsText, DIALOG_STYLE_INPUT, "Введите сообщение", hint, "Отправить", "Отмена");
}


static stock PhoneDial(playerid, number)
{
	for(new i = 0; i < sizeof PHONE_SERVICES; i++)
	{
		if(PHONE_SERVICES[i][0] != number)
			continue;


		ServiceCall(playerid, PHONE_SERVICES[i][1]);


		return;
	}


	switch(number)
	{
		case PHONE_NUMBER_JIMMY:
			CallJimmy(playerid);

		case PHONE_NUMBER_NEWS:
			CallNews(playerid);

		default:
			CallPlayers(playerid, number);
	}
}


// other - the sender for the one who gets it, the receiver for the one who sends it
static stock PhoneShowSms(playerid, const text[], const role[], other)
{
	if(strlen(text) <= SMS_ONE_LINE)
	{
		SendClientMessage(playerid, COLOR_NOTICE, "SMS: %s. %s: %s (%i)", text, role, g_player_info[other][pi_name], g_player_info[other][pi_phone_number]);

		return;
	}


	SendClientMessage(playerid, COLOR_NOTICE, "SMS: %s", text);
	SendClientMessage(playerid, COLOR_NOTICE, "%s: %s (%i)", role, g_player_info[other][pi_name], g_player_info[other][pi_phone_number]);
}


DialogResponse:PhoneMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			PhoneAskNumber(playerid);

		case 1:
			PhoneAskSmsNumber(playerid, "Введите номер");

		case 2:
		{
			g_phone_off[playerid] = g_phone_off[playerid] == 0 ? 1 : 0; // 1 - the phone is on

			if(g_phone_off[playerid] != 0)
				SendClientMessage(playerid, COLOR_SUCCESS, "Телефон включён");
			else
				SendClientMessage(playerid, COLOR_DANGER, "Телефон выключен");
		}
	}


	return 1;
}


DialogResponse:PhoneCall(playerid, response, listitem, inputtext[])
{
	new number;

	if(!response)
		return 1;


	if(g_phone_off[playerid] == 0)
		return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Телефон выключен");


	if(strlen(inputtext) < 4)
		return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Ошиблись номером");


	if(sscanf(inputtext, "i", number))
		return PhoneAskNumber(playerid);


	if(number <= 0) // 0 is a player without a phone
		return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Ошиблись номером");


	switch(g_called_studio[playerid])
	{
		case 1:
			return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Вы уже звоните");

		case 2:
			return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Вы уже разговариваете");

		case 3:
			return SendClientMessage(playerid, COLOR_INFO, "[Телефон] В данный момент вы в эфире, телефон вам недоступен");
	}


	if(number == g_player_info[playerid][pi_phone_number])
		return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Линия занята");


	if(g_player_info[playerid][pi_mobile] <= 0)
		return SendClientMessage(playerid, COLOR_INFO, "[Телефон] Недостаточно денег на балансе");


	PhoneDial(playerid, number);


	return 1;
}


DialogResponse:PhoneSmsNumber(playerid, response, listitem, inputtext[])
{
	new number;

	if(!response)
		return 1;


	if(g_phone_off[playerid] == 0)
		return PhoneAskSmsNumber(playerid, "Абонент недоступен в данный момент");


	if(sscanf(inputtext, "i", number))
		return PhoneAskSmsNumber(playerid, "Введите номер");


	if(number <= 0) // 0 is a player without a phone
		return PhoneAskSmsNumber(playerid, "Неверный номер телефона");


	if(number == g_player_info[playerid][pi_phone_number])
		return PhoneAskSmsNumber(playerid, "Нельзя отправить сообщение самому себе");


	g_number_of_sms[playerid] = number;


	return PhoneAskSmsText(playerid, "Цена сообщения 1$");
}


DialogResponse:PhoneSmsText(playerid, response, listitem, inputtext[])
{
	new text[LEN_REPORT];

	if(!response)
		return 1;


	if(sscanf(inputtext, "s["#LEN_REPORT"]", text))
		return PhoneAskSmsText(playerid, "Введите текст сообщения");


	if(g_player_info[playerid][pi_mobile] < 1)
		return PhoneAskSmsText(playerid, "Недостаточно средств для отправки SMS");


	if(IsMessageAdvert(playerid, text))
		return 1;


	if(g_player_info[playerid][pi_mute_time] > 0)
		return SendMuteNotice(playerid);


	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_info[i][pi_phone_number] != g_number_of_sms[playerid])
			continue;


		if(g_phone_off[i] == 0)
			return PhoneAskSmsText(playerid, "Абонент недоступен в данный момент");


		PlayerPlaySound(i, 1052, 0.0, 0.0, 0.0);
		PlayerPlaySound(playerid, 1052, 0.0, 0.0, 0.0);
		PhoneShowSms(i, text, "Отправитель", playerid);
		PhoneShowSms(playerid, text, "Получатель", i);
		MoneyGivePhone(playerid, -1);
		SetPlayerChatBubble(playerid, "%s достаёт мобильный телефон", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[playerid][pi_name]);


		return PhoneAskSmsText(playerid, "Введите текст сообщения");
	}


	return SendClientMessage(playerid, COLOR_WARNING, "[Телефон] Неверный номер телефона");
}
