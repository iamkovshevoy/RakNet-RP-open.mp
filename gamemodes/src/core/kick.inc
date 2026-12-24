#if defined _core_kick_included
	#endinput
#endif
#define _core_kick_included

// Kicks with a reason. The connection is closed a little later, so that the player can read the message.

const LEN_CHEAT_NAME = 19;
const LEN_CHEAT_CODE = 10;

const KICK_DELAY_MS = 900;

enum
{
	KICK_SILENT, // the message, if there is one, has already been sent
	KICK_RAKCHEAT, // the same, but the leaving is told to those around as a kick
	KICK_NAME,
	KICK_GREEN_ZONE,
	KICK_VEHICLE_REMOVED, // from here - cheats, in the order of KICK_CHEATS
	KICK_NO_RENT,
	KICK_AMMO,
	KICK_WEAPON,
	KICK_VEHICLE_JUMP
}

static enum E_KICK_CHEAT
{
	kc_name[LEN_CHEAT_NAME],
	kc_code[LEN_CHEAT_CODE],
	kc_values, // how many values administrators see
	bool:kc_disarm
}

static const KICK_CHEATS[][E_KICK_CHEAT] =
{
	{"NOOP AntiRemoveCar", "AN||RE2", 0, false},
	{"Езда без аренды", "AN||DUNRE", 0, false},
	{"оружие", "AN||GUN4", 1, true},
	{"оружие", "AN||GUN5", 2, true},
	{"Прыгнул в авто", "TP||IVUE", 0, false}
};

static stock KickTellCheat(playerid, cheat, value1, value2)
{
	new message[LEN_MESSAGE];

	format(
		message,
		sizeof message,
		"[RAC] %s кикнут %s {b9c7be}(Код:%s)",
		g_player_info[playerid][pi_name],
		KICK_CHEATS[cheat][kc_name],
		KICK_CHEATS[cheat][kc_code]
	);

	if(KICK_CHEATS[cheat][kc_values] >= 1)
		format(message, sizeof message, "%s | %i", message, value1);


	if(KICK_CHEATS[cheat][kc_values] >= 2)
		format(message, sizeof message, "%s | %i", message, value2);


	AdminMessage(message, COLOR_WARNING);
	SendClientMessage(playerid, COLOR_WARNING, "[!] [RAC] Вы были кикнуты, в подозрении использовании чита {b9c7be}(Код:%s)", KICK_CHEATS[cheat][kc_code]);

	if(KICK_CHEATS[cheat][kc_disarm])
		ResetPlayerGun(playerid);
}


stock KickPlayer(playerid, reason, value1 = -1, value2 = -1)
{
	if(playerid == INVALID_PLAYER_ID)
		return 1;


	if(g_kick_timer[playerid] != -1)
		return 1;


	switch(reason)
	{
		case KICK_SILENT, KICK_RAKCHEAT:
		{
		}

		case KICK_NAME:
		{
			SendClientMessage(playerid, COLOR_DANGER, "Вы были кикнуты сервером, Причина: НонРП ник");
			SendClientMessage(playerid, COLOR_SUCCESS, "Пример РП никнейма: Carl_Johnson, Katy_Johnson");
		}

		case KICK_GREEN_ZONE:
			Dialog_Message(playerid, "Зелёная зона", "Вы нарушили правило Зелёной зоны\nв наказании вы были кикнуты с сервера", "Выбрать");

		default:
			KickTellCheat(playerid, reason - KICK_VEHICLE_REMOVED, value1, value2);
	}


	if(reason != KICK_SILENT)
		g_player_info[playerid][pi_kicked] = 1;


	g_kick_timer[playerid] = SetTimerEx("KickTimer", KICK_DELAY_MS, false, "i", playerid);


	return 1;
}


// At once; the reason goes only to the log of the server
stock KickAtOnce(playerid, const reason[])
{
	Kick(playerid);
	print(reason);

	return 1;
}
