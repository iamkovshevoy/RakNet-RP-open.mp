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
static stock bool:Talk_Read(playerid, const params[], const usage[], text[TALK_MAX], limit = TALK_MAX)
{
	if(Speech_IsBlocked(playerid)) return false;
	if(strlen(params) >= limit) SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	else if(sscanf(params, "s[125]", text)) SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	else return !IsMessageAdvert(playerid, text);
	return false;
}

CMD:s(playerid, params[])
{
	new text[TALK_MAX], message[180];
	if(!Talk_Read(playerid, params, "/s [крик!]", text)) return 1;
	if(g_IsAnimating[playerid] == 1) Animation_Stop(playerid);

	format(message, sizeof(message), "%s кричит: %s", g_PlayerInfo[playerid][pName], text);
	ProxDetector(TALK_SHOUT_DISTANCE, playerid, message, COLOR_WHITE);
	ApplyAnimation_R(playerid, "ON_LOOKERS", "shout_01", 1000.0, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "%s", COLOR_NEON_STAGE_2, TALK_SHOUT_DISTANCE, 10000, text);
	return 1;
}

// ------------------------------ out of the role ------------------------------

static stock Talk_OutOfRole(playerid, const params[], const usage[])
{
	new text[TALK_MAX], message[180];
	if(!Talk_Read(playerid, params, usage, text, 108)) return 1;
	format(message, sizeof(message), "%s: (( %s ))", g_PlayerInfo[playerid][pName], text);
	ProxDetector(TALK_DISTANCE, playerid, message, COLOR_WHITE);
	return 1;
}

CMD:n(playerid, params[]) return Talk_OutOfRole(playerid, params, "/n [NonRP сообщение]");
CMD:b(playerid, params[]) return Talk_OutOfRole(playerid, params, "/b [NonRP сообщение]");

CMD:ooc(playerid, params[])
{
	if(!g_Ooc) return SendClientMessage(playerid, COLOR_WARNING, "[!] Общий чат отключен");
	if(g_Unix < g_FloodTick2[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Попробуйте повторить через пару секунд.");
	new text[TALK_MAX], message[180];
	if(!Talk_Read(playerid, params, "/ooc [текст]", text, 80)) return 1;

	format(message, sizeof(message), "<< %s[%i]: %s >>", g_PlayerInfo[playerid][pName], playerid, text);
	OOCOff(message, -1);
	g_FloodTick2[playerid] = g_Unix + 10;
	return 1;
}

// ------------------------------ actions ------------------------------

// Over the head everybody near sees it anyway; in the chat - those around or only the player
static stock Talk_Action(playerid, const params[], const usage[], const pattern[], colour, bool:only_bubble)
{
	new text[TALK_MAX], message[180];
	if(!Talk_Read(playerid, params, usage, text)) return 1;
	format(message, sizeof(message), pattern, g_PlayerInfo[playerid][pName], text);
	if(only_bubble) Chat_Send(playerid, colour, message);
	else ProxDetector(TALK_ACTION_DISTANCE, playerid, message, colour);
	SetPlayerChatBubble(playerid, "%s", colour, RADIUS_TAG, 10000, text);
	return 1;
}

CMD:me(playerid, params[]) return Talk_Action(playerid, params, "/me [действие]", "%s %s", COLOR_PURPLE, false);
CMD:ame(playerid, params[]) return Talk_Action(playerid, params, "/ame [действие]", "%s %s", COLOR_PURPLE, true);
CMD:do(playerid, params[]) return Talk_Action(playerid, params, "/do [действие от 3го лица]", "* %s - %s", TALK_DESCRIPTION_COLOR, false);
CMD:ado(playerid, params[]) return Talk_Action(playerid, params, "/ado [действие от 3го лица]", "* %s - %s", TALK_DESCRIPTION_COLOR, true);

CMD:try(playerid, params[])
{
	new text[TALK_MAX];
	if(!Talk_Read(playerid, params, "/try [действие]", text, 80)) return 1;
	if(random(2)) Player_Try_Yes(playerid, text);
	else Player_Try_No(playerid, text);
	return 1;
}

// ------------------------------ foreign languages ------------------------------

// The one who does not know the language hears that it is spoken and learns a little
static stock Language_Hear(playerid, speakerid, language, const message[])
{
	new const PlayerEnum:skill = LANGUAGES[language][languageSkill];
	if(g_PlayerInfo[playerid][skill] >= LANGUAGE_SKILL_MAX)
	{
		Chat_Send(playerid, -1, message);
		return;
	}
	g_PlayerInfo[playerid][skill]++;
	SendClientMessage(playerid, -1, "%s что-то говорит на %s языке", g_PlayerInfo[speakerid][pName], LANGUAGES[language][languageSpoken]);
	GameTextForPlayer(playerid, "~y~%s %i/%i", 1000, 1, LANGUAGES[language][languageLabel], g_PlayerInfo[playerid][skill], LANGUAGE_SKILL_MAX);
}

static stock Language_Speak(playerid, const params[], language)
{
	new const PlayerEnum:skill = LANGUAGES[language][languageSkill];
	if(g_PlayerInfo[playerid][skill] != LANGUAGE_SKILL_MAX) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не говорите на %s", LANGUAGES[language][languageSpoken]);

	new text[TALK_MAX], message[180], usage[16];
	format(usage, sizeof(usage), "/%s [текст]", LANGUAGES[language][languageCommand]);
	if(!Talk_Read(playerid, params, usage, text)) return 1;

	format(message, sizeof(message), "%s [%s]: %s", g_PlayerInfo[playerid][pName], LANGUAGES[language][languageName], text);
	Chat_Send(playerid, -1, message);
	foreach(new i: g_OnPlayersStream[playerid])
	{
		if(GetPlayerDistanceFromPoint(i, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) < TALK_ACTION_DISTANCE) Language_Hear(i, playerid, language, message);
	}
	settalk(playerid, strlen(text));
	return 1;
}

CMD:it(playerid, params[]) return Language_Speak(playerid, params, LANGUAGE_ITALIAN);
CMD:is(playerid, params[]) return Language_Speak(playerid, params, LANGUAGE_SPANISH);
CMD:ja(playerid, params[]) return Language_Speak(playerid, params, LANGUAGE_JAPANESE);
CMD:ru(playerid, params[]) return Language_Speak(playerid, params, LANGUAGE_RUSSIAN);
CMD:ne(playerid, params[]) return Language_Speak(playerid, params, LANGUAGE_GERMAN);

// ------------------------------ questions to administrators ------------------------------

CMD:report(playerid, params[])
{
	if(g_Unix < g_FloodReport[playerid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы уже отправили сообщение Администрации, попробуйте позже");
	new text[120], message[256];
	if(strlen(params) >= sizeof(text)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(sscanf(params, "s[120]", text)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /report [текст]");

	g_FloodReport[playerid] = g_Unix + 60;
	SendClientMessage(playerid, 0x0080C0C8, "Жалоба: %s", text);
	SendClientMessage(playerid, 0x0072A8C8, "Ваша жалоба отправлена, ждите ответа");
	format(message, sizeof(message), "[PM] Жалоба от %s[%i]: %s", g_PlayerInfo[playerid][pName], playerid, text);
	AdminMessage(message, 0x009393C8);
	return 1;
}

// The answer of an administrator
CMD:pm(playerid, params[])
{
	if(!g_HasAccess[playerid]) return 1;
	new targetid, text[127], message[180];
	if(sscanf(params, "us[127]", targetid, text)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /pm [id] [текст]");
	if(strlen(text) >= 90) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(targetid == INVALID_PLAYER_ID) return 1;

	SendClientMessage(targetid, 0x499494C8, "%s ответил на Ваш вопрос: %s", g_PlayerInfo[playerid][pName], text);
	format(message, sizeof(message), "[PM] %s[%i] Ответил: %s[%i]: %s", g_PlayerInfo[playerid][pName], playerid, g_PlayerInfo[targetid][pName], targetid, text);
	AdminMessage(message, 0x8CFF9BC8);
	return 1;
}
