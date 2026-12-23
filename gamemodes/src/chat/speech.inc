#if defined _chat_speech_included
	#endinput
#endif
#define _chat_speech_included

#include <YSI_Coding\y_hooks>

// What a player types in the chat: to the phone, to the air of the studio or to the people around.

const Float:SPEECH_DISTANCE = 20.0;
const SPEECH_MAX = 192; // the text of 128 characters with a nick and a prefix; Chat_Send divides it into lines

static stock bool:Speech_IsAllowed(playerid, text[])
{
	if(!g_PlayerInfo[playerid][pOnline] || g_DeathTimer[playerid] != -1) return false;
	if(g_Unix == g_TicksFlood[playerid][0]) return false;
	g_TicksFlood[playerid][0] = g_Unix;

	if(emptyMessage(text) || Speech_IsBlocked(playerid)) return false;
	return !IsMessageAdvert(playerid, text);
}

static stock Speech_ToPhone(playerid, const text[])
{
	new string[SPEECH_MAX], partner = g_Mobile[playerid];
	format(string, sizeof(string), "[Телефон] %s: %s", g_PlayerInfo[playerid][pName], text);
	ProxDetector(RADIUS_TAG, playerid, string, COLOR_WHITE);
	if(g_Mobile[partner] == playerid) Chat_Send(partner, COLOR_NEON_STAGE_2, string);
	else SendClientMessage(playerid, COLOR_WARNING, "[!] На второй линии ни кого нет");
}

static stock Speech_ToAir(const prefix[], playerid, const text[])
{
	new string[SPEECH_MAX];
	format(string, sizeof(string), "< SA News > %s%s: %s", prefix, g_PlayerInfo[playerid][pName], text);
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pNewsChat]) Chat_Send(i, COLOR_NEWS, string);
	}
}

static stock Speech_Aloud(playerid, const text[])
{
	new string[SPEECH_MAX];
	format(string, sizeof(string), "%s [%i]: %s", g_PlayerInfo[playerid][pName], playerid, text);
	ProxDetector(SPEECH_DISTANCE, playerid, string, COLOR_WHITE);
	SetPlayerChatBubble(playerid, "%s", COLOR_WHITE, RADIUS_TAG, 10000, text);
	if(!g_IsAnimating[playerid] && !g_Tazer[playerid] && !g_CarryAnim[playerid]) settalk(playerid, strlen(text));
}

// To the phone, to the air or aloud, wherever the player speaks now
stock Speech_Say(playerid, const text[])
{
	if(g_Mobile[playerid] != INVALID_PLAYER_ID)
	{
		Speech_ToPhone(playerid, text);
		return;
	}

	switch(g_CalledStudio[playerid])
	{
		case 1: SetPlayerChatBubble(playerid, "%s", COLOR_WHITE, RADIUS_TAG, 10000, text); // the editor has not answered yet
		case 2: Speech_ToAir("Тел: ", playerid, text);
		case 3: Speech_ToAir("", playerid, text); // the editor on the air
		default: Speech_Aloud(playerid, text);
	}
}

// Always 0: the mod shows the text itself
hook OnPlayerText(playerid, text[])
{
	if(Speech_IsAllowed(playerid, text)) Speech_Say(playerid, text);
	return 0;
}

// Commands are refused to the one who is not logged in, is away or lies wounded; one command in a second
// Pawn.CMD looks for this callback itself, so it is not a hook
public OnPlayerCommandReceived(playerid, cmd[], params[], flags)
{
	if(!g_PlayerInfo[playerid][pOnline] || g_PlayerInfo[playerid][pAFK] > 2 || g_DeathTimer[playerid] != -1) return 0;
	if(g_Unix == g_TicksFlood[playerid][4]) return 0;
	g_TicksFlood[playerid][4] = g_Unix;
	return 1;
}
