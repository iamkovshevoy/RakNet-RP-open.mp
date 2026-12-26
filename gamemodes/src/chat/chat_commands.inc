#if defined _chat_chat_commands_included
	#endinput
#endif
#define _chat_chat_commands_included

// Chat by commands: shouting, actions, foreign languages, the common chat and questions to administrators.

const TALK_MAX = 125; // the longest text of these commands, with the end of the string
const Float:TALK_DISTANCE = 20.0;
const Float:TALK_ACTION_DISTANCE = 30.0;
const Float:TALK_SHOUT_DISTANCE = 60.0;
const TALK_DESCRIPTION_COLOR = 0x6CA6CDC8;

// The text of a command, when the player may speak and the text may be shown
static stock bool:TalkRead(playerid, const params[], const usage[], text[TALK_MAX], limit = TALK_MAX)
{
	if(SpeechIsBlocked(playerid))
		return false;


	if(strlen(params) >= limit)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");

	else if(sscanf(params, "s[125]", text))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);

	else
		return !IsMessageAdvert(playerid, text);


	return false;
}


CMD:s(playerid, params[])
{
	new
		text[TALK_MAX],
		message[LEN_LONG_MESSAGE];

	if(!TalkRead(playerid, params, "/s [текст]", text))
		return 1;


	if(g_is_animating[playerid] == 1)
		AnimationStop(playerid);


	format(message, sizeof message, "%s кричит: %s", g_player_info[playerid][pi_name], text);
	SendNearbyMessage(TALK_SHOUT_DISTANCE, playerid, message, COLOR_WHITE);
	ApplyAnimationEx(playerid, "ON_LOOKERS", "shout_01", 1000.0, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "%s", COLOR_NOTICE, TALK_SHOUT_DISTANCE, 10000, text);


	return 1;
}


// ------------------------------ out of the role ------------------------------

static stock TalkOutOfRole(playerid, const params[], const usage[])
{
	new
		text[TALK_MAX],
		message[LEN_LONG_MESSAGE];

	if(!TalkRead(playerid, params, usage, text, 108))
		return 1;


	format(message, sizeof message, "%s: (( %s ))", g_player_info[playerid][pi_name], text);
	SendNearbyMessage(TALK_DISTANCE, playerid, message, COLOR_WHITE);


	return 1;
}


CMD:n(playerid, params[]) return TalkOutOfRole(playerid, params, "/n [NonRP сообщение]");
CMD:b(playerid, params[]) return TalkOutOfRole(playerid, params, "/b [NonRP сообщение]");

CMD:ooc(playerid, params[])
{
	if(!g_ooc)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Общий чат отключён");


	if(g_unix < g_flood_tick2[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Попробуйте повторить через пару секунд.");


	new
		text[TALK_MAX],
		message[LEN_LONG_MESSAGE];

	if(!TalkRead(playerid, params, "/ooc [текст]", text, 80))
		return 1;


	format(message, sizeof message, "<< %s[%i]: %s >>", g_player_info[playerid][pi_name], playerid, text);
	SendOocMessage(message, -1);
	g_flood_tick2[playerid] = g_unix + 10;


	return 1;
}


// ------------------------------ actions ------------------------------

// Over the head everybody near sees it anyway; in the chat - those around or only the player
static stock TalkAction(playerid, const params[], const usage[], const pattern[], colour, bool:only_bubble)
{
	new
		text[TALK_MAX],
		message[LEN_LONG_MESSAGE];

	if(!TalkRead(playerid, params, usage, text))
		return 1;


	format(message, sizeof message, pattern, g_player_info[playerid][pi_name], text);

	if(only_bubble)
		ChatSend(playerid, colour, message);
	else
		SendNearbyMessage(TALK_ACTION_DISTANCE, playerid, message, colour);


	SetPlayerChatBubble(playerid, "%s", colour, RADIUS_TAG, 10000, text);


	return 1;
}


CMD:me(playerid, params[]) return TalkAction(playerid, params, "/me [действие]", "%s %s", COLOR_PURPLE, false);
CMD:ame(playerid, params[]) return TalkAction(playerid, params, "/ame [действие]", "%s %s", COLOR_PURPLE, true);
CMD:do(playerid, params[]) return TalkAction(playerid, params, "/do [действие от 3-го лица]", "* %s - %s", TALK_DESCRIPTION_COLOR, false);
CMD:ado(playerid, params[]) return TalkAction(playerid, params, "/ado [действие от 3-го лица]", "* %s - %s", TALK_DESCRIPTION_COLOR, true);

CMD:try(playerid, params[])
{
	new text[TALK_MAX];

	if(!TalkRead(playerid, params, "/try [действие]", text, 80))
		return 1;


	if(random(2))
		PlayerTryYes(playerid, text);
	else
		PlayerTryNo(playerid, text);


	return 1;
}


// ------------------------------ foreign languages ------------------------------

// The one who does not know the language hears that it is spoken and learns a little
static stock LanguageHear(playerid, speakerid, language, const message[])
{
	new const E_PLAYER_INFO:skill = LANGUAGES[language][lng_skill];

	if(g_player_info[playerid][skill] >= LANGUAGE_SKILL_MAX)
	{
		ChatSend(playerid, -1, message);

		return;
	}


	g_player_info[playerid][skill]++;
	SendClientMessage(playerid, -1, "%s что-то говорит на %s языке", g_player_info[speakerid][pi_name], LANGUAGES[language][lng_spoken]);
	GameTextForPlayer(playerid, "~y~%s %i/%i", 1000, 1, LANGUAGES[language][lng_label], g_player_info[playerid][skill], LANGUAGE_SKILL_MAX);
}


static stock LanguageSpeak(playerid, const params[], language)
{
	new const E_PLAYER_INFO:skill = LANGUAGES[language][lng_skill];

	if(g_player_info[playerid][skill] != LANGUAGE_SKILL_MAX)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не говорите на %s", LANGUAGES[language][lng_spoken]);


	new
		text[TALK_MAX],
		message[LEN_LONG_MESSAGE],
		usage[16];

	format(usage, sizeof usage, "/%s [текст]", LANGUAGES[language][lng_command]);

	if(!TalkRead(playerid, params, usage, text))
		return 1;


	format(message, sizeof message, "%s [%s]: %s", g_player_info[playerid][pi_name], LANGUAGES[language][lng_name], text);
	ChatSend(playerid, -1, message);

	foreach(new i: g_streamed_players[playerid])
	{
		if(GetPlayerDistanceFromPoint(i, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) < TALK_ACTION_DISTANCE)
			LanguageHear(i, playerid, language, message);
	}


	TalkAnimationStart(playerid, strlen(text));


	return 1;
}


CMD:it(playerid, params[]) return LanguageSpeak(playerid, params, LANGUAGE_ITALIAN);
CMD:is(playerid, params[]) return LanguageSpeak(playerid, params, LANGUAGE_SPANISH);
CMD:ja(playerid, params[]) return LanguageSpeak(playerid, params, LANGUAGE_JAPANESE);
CMD:ru(playerid, params[]) return LanguageSpeak(playerid, params, LANGUAGE_RUSSIAN);
CMD:ne(playerid, params[]) return LanguageSpeak(playerid, params, LANGUAGE_GERMAN);

// ------------------------------ questions to administrators ------------------------------

CMD:report(playerid, params[])
{
	if(g_unix < g_flood_report[playerid])
		return SendClientMessage(playerid, COLOR_DANGER, "Вы уже отправили сообщение Администрации, попробуйте позже");


	new
		text[120],
		message[256];

	if(strlen(params) >= sizeof text)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(sscanf(params, "s[120]", text))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /report [текст]");


	g_flood_report[playerid] = g_unix + 60;
	SendClientMessage(playerid, 0x0080C0C8, "Жалоба: %s", text);
	SendClientMessage(playerid, 0x0072A8C8, "Ваша жалоба отправлена, ждите ответа");
	format(message, sizeof message, "[PM] Жалоба от %s[%i]: %s", g_player_info[playerid][pi_name], playerid, text);
	AdminMessage(message, 0x009393C8);


	return 1;
}


// The answer of an administrator
CMD:pm(playerid, params[])
{
	if(!g_has_access[playerid])
		return 1;


	new
		targetid,
		text[LEN_REASON],
		message[LEN_LONG_MESSAGE];

	if(sscanf(params, "us["#LEN_REASON"]", targetid, text))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /pm [id] [текст]");


	if(strlen(text) >= 90)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	SendClientMessage(targetid, 0x499494C8, "%s ответил на ваш вопрос: %s", g_player_info[playerid][pi_name], text);
	format(
		message,
		sizeof message,
		"[PM] %s[%i] ответил: %s[%i]: %s",
		g_player_info[playerid][pi_name],
		playerid,
		g_player_info[targetid][pi_name],
		targetid,
		text
	);
	AdminMessage(message, 0x8CFF9BC8);


	return 1;
}
