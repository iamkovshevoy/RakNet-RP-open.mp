#if defined _core_dialog_included
	#endinput
#endif
#define _core_dialog_included

// Dialogs are made with mdialog:
//   Dialog_Open(playerid, Dialog:HouseBuy, DIALOG_STYLE_MSGBOX, ...) shows a dialog,
//   DialogResponse:HouseBuy(playerid, response, listitem, inputtext[]) gets the answer,
//   Dialog_Message(playerid, caption, info, button) shows a text that needs no answer.
// A name is not longer than 27 characters.
#define MDIALOG_GUARD
#define MDIALOG_TEXT_PREFIX "{ffffff}"
#include <mdialog>

const DIALOG_FLOOD_MS = 200;
const Float:DIALOG_MAX_MOVE = 5.0;

static g_DialogFlood[MAX_PLAYERS];
static Float:g_DialogPos[MAX_PLAYERS][3];
static g_DialogPartner[MAX_PLAYERS] = {INVALID_PLAYER_ID, ...};
static SessionToken:g_DialogPartnerSession[MAX_PLAYERS];

// Login, registration and quest dialogs may be answered after the player has been moved.
static const DIALOGS_IGNORE_MOVE[][] = {
	"Login", "Register", "Email", "EmailCode", "AdminPassword", "TheoryQuestion", "JimmyMeet", "JimmyArmy"
};

// Dialog_Hide leaves these on the screen.
static const DIALOGS_KEEP[][] = {"AdminPassword", "JimmyArmy", "JimmyCall", "RentOffer"};

DialogResponse:Message(playerid, response, listitem, inputtext[]) return 1;

// Call in OnPlayerConnect.
stock Dialog_Reset(playerid)
{
	Dialog_Close(playerid, "", false);
	g_DialogPartner[playerid] = INVALID_PLAYER_ID;
}

// Called by mdialog. A dialog is not shown while another one is waiting for an answer.
stock Dialog_OnOpen(playerid)
{
	if (Dialog_IsOpen(playerid)) return 0;

	g_DialogPartner[playerid] = INVALID_PLAYER_ID;
	GetPlayerPos(playerid, g_DialogPos[playerid][0], g_DialogPos[playerid][1], g_DialogPos[playerid][2]);
	return 1;
}

static stock bool:Dialog_IgnoresMove(playerid)
{
	for (new i; i < sizeof(DIALOGS_IGNORE_MOVE); i++)
	{
		if (Dialog_IsOpen(playerid, DIALOGS_IGNORE_MOVE[i])) return true;
	}
	return false;
}

// Called by mdialog before the answer is handled; 0 means the answer must be ignored.
stock Dialog_OnAnswer(playerid, inputtext[])
{
	new tick = GetTickCount();
	if (g_DialogFlood[playerid] > tick) return 0;
	g_DialogFlood[playerid] = tick + DIALOG_FLOOD_MS;

	if (g_PlayerInfo[playerid][pOnline] && !IsPlayerInAnyVehicle(playerid) && !Dialog_IgnoresMove(playerid)
		&& GetPlayerDistanceFromPoint(playerid, g_DialogPos[playerid][0], g_DialogPos[playerid][1], g_DialogPos[playerid][2]) > DIALOG_MAX_MOVE)
	{
		return 0;
	}

	// Passwords were saved after the same cleaning, so it must not change.
	new pos;
	while ((pos = strfind(inputtext, "%s", true)) != -1) strdel(inputtext, pos, pos + 2);
	while ((pos = strfind(inputtext, "%", true)) != -1) strdel(inputtext, pos, pos + 2);

	if (g_IsAnimating[playerid] == 1) g_IsAnimating[playerid] = 0;
	return 1;
}

// Shows a dialog about another player (an offer, a transfer) and remembers that player's session.
// Returns false if playerid is busy with another dialog; the caller must not record the offer then.
stock bool:Dialog_OpenPartner(playerid, partnerid, const function[], DIALOG_STYLE:style, const caption[], const info[], const button1[], const button2[])
{
	if (Dialog_IsOpen(playerid)) return false;

	Dialog_Open(playerid, function, style, caption, info, button1, button2);
	g_DialogPartner[playerid] = partnerid;
	g_DialogPartnerSession[playerid] = Session_Get(partnerid);
	return true;
}

// The player the answered dialog was about, or INVALID_PLAYER_ID if that player has left since.
// Read it before showing the next dialog to playerid.
stock Dialog_GetPartner(playerid)
{
	if (!Session_IsValid(g_DialogPartner[playerid], g_DialogPartnerSession[playerid])) return INVALID_PLAYER_ID;
	return g_DialogPartner[playerid];
}

stock Dialog_Hide(playerid)
{
	for (new i; i < sizeof(DIALOGS_KEEP); i++)
	{
		if (Dialog_IsOpen(playerid, DIALOGS_KEEP[i])) return 1;
	}
	Dialog_Close(playerid);
	return 1;
}

// Reads a player id typed into a dialog. Returns INVALID_PLAYER_ID unless it is a number of a connected player.
stock Dialog_ReadPlayerId(const inputtext[])
{
	new targetid;
	if (sscanf(inputtext, "i", targetid)) return INVALID_PLAYER_ID;
	if (!(0 <= targetid < MAX_PLAYERS) || !IsPlayerConnected(targetid)) return INVALID_PLAYER_ID;
	return targetid;
}

// The player in the game whose name was typed. If there is none, says why and returns INVALID_PLAYER_ID.
stock Dialog_ReadPlayerName(playerid, const input[])
{
	if(!validname(input))
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Не корректно введен ник игрока | Пример: James_Braga");
		return INVALID_PLAYER_ID;
	}
	new const targetid = GetPlayerID_NAME(input);
	if(targetid != INVALID_PLAYER_ID && g_PlayerInfo[targetid][pOnline]) return targetid;

	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Игрок не найден");
	return INVALID_PLAYER_ID;
}

// The name of a player who is away, for the commands that look for him in the database. Says what is wrong.
stock bool:Offline_ReadName(playerid, const params[], const usage[], const online_command[], name[25])
{
	if(g_Unix < g_FloodTickMYSQL[playerid]) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы недавно использовали эту функцию, попробуйте позже");
	else if(strlen(params) >= sizeof(name)) SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	else if(sscanf(params, "s[25]", name)) SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	else if(strcmp(g_PlayerInfo[playerid][pName], name, true) == 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой Ник");
	else if(GetPlayerID_NAME(name) != INVALID_PLAYER_ID) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок на сервере, используйте %s", online_command);
	else if(!validname(name)) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Не корректно введен ник игрока | Пример: James_Braga");
	else
	{
		g_FloodTickMYSQL[playerid] = g_Unix + 10;
		return true;
	}
	return false;
}
