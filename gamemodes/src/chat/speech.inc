#if defined _chat_speech_included
	#endinput
#endif
#define _chat_speech_included

#include <YSI_Coding\y_hooks>

// What a player types in the chat: to the phone, to the air of the studio or to the people around.

const Float:SPEECH_DISTANCE = 20.0;
const SPEECH_MAX = 192; // the text of 128 characters with a nick and a prefix; ChatSend divides it into lines

static stock bool:SpeechIsAllowed(playerid, text[])
{
	if(g_player_info[playerid][pi_online] == 0)
		return false;


	if(g_death_timer[playerid] != -1)
		return false;


	if(g_unix == g_ticks_flood[playerid][0])
		return false;


	g_ticks_flood[playerid][0] = g_unix;

	if(IsMessageEmpty(text))
		return false;


	if(SpeechIsBlocked(playerid))
		return false;


	return !IsMessageAdvert(playerid, text);
}


static stock SpeechToPhone(playerid, const text[])
{
	new
		string[SPEECH_MAX],
		partner = g_mobile[playerid];

	format(string, sizeof string, "[Телефон] %s: %s", g_player_info[playerid][pi_name], text);
	SendNearbyMessage(RADIUS_TAG, playerid, string, COLOR_WHITE);

	if(g_mobile[partner] == playerid)
		ChatSend(partner, COLOR_NOTICE, string);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] На второй линии ни кого нет");
}


static stock SpeechToAir(const prefix[], playerid, const text[])
{
	new string[SPEECH_MAX];

	format(string, sizeof string, "< SA News > %s%s: %s", prefix, g_player_info[playerid][pi_name], text);

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_news_chat] == 0)
			ChatSend(i, COLOR_NEWS, string);
	}
}


static stock SpeechAloud(playerid, const text[])
{
	new string[SPEECH_MAX];

	format(string, sizeof string, "%s [%i]: %s", g_player_info[playerid][pi_name], playerid, text);
	SendNearbyMessage(SPEECH_DISTANCE, playerid, string, COLOR_WHITE);
	SetPlayerChatBubble(playerid, "%s", COLOR_WHITE, RADIUS_TAG, 10000, text);

	if(g_is_animating[playerid] == 0 && g_tazer[playerid] == 0 && g_carry_anim[playerid] == 0)
		TalkAnimationStart(playerid, strlen(text));
}


// To the phone, to the air or aloud, wherever the player speaks now
stock SpeechSay(playerid, const text[])
{
	if(g_mobile[playerid] != INVALID_PLAYER_ID)
	{
		SpeechToPhone(playerid, text);

		return;
	}


	switch(g_called_studio[playerid])
	{
		case 1:
			SetPlayerChatBubble(playerid, "%s", COLOR_WHITE, RADIUS_TAG, 10000, text); // the editor has not answered yet

		case 2:
			SpeechToAir("Тел: ", playerid, text);

		case 3:
			SpeechToAir("", playerid, text); // the editor on the air

		default:
			SpeechAloud(playerid, text);
	}
}


// Always 0: the mod shows the text itself
hook OnPlayerText(playerid, text[])
{
	if(SpeechIsAllowed(playerid, text))
		SpeechSay(playerid, text);

	return 0;
}


// Commands are refused to the one who is not logged in, is away or lies wounded; one command in a second
// Pawn.CMD looks for this callback itself, so it is not a hook
public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	if(g_player_info[playerid][pi_online] == 0)
		return 0;


	if(g_player_info[playerid][pi_afk] > 2)
		return 0;


	if(g_death_timer[playerid] != -1)
		return 0;


	if(g_unix == g_ticks_flood[playerid][4])
		return 0;


	g_ticks_flood[playerid][4] = g_unix;


	return 1;
}
