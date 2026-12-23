#if defined _admin_anticheat_included
	#endinput
#endif
#define _admin_anticheat_included

// Punishments for what rakcheat finds. The checks themselves are in the library.
// Rules of the server itself (rent, green zone, ammo of the inventory) stay in Kick_R and Kick_S.

const RCON_BLOCK_MS = 600000;

static const CHEAT_NAMES[][] =
{
	"Airbreak пешком",
	"Airbreak в авто",
	"Телепорт пешком",
	"Телепорт в авто",
	"Телепорт в машину",
	"Телепорт машины к себе",
	"Телепорт к пикапам",
	"Полёт пешком",
	"Полёт в авто",
	"Спидхак пешком",
	"Спидхак в авто",
	"Здоровье авто",
	"Здоровье",
	"Броня",
	"Деньги",
	"Оружие",
	"Патроны",
	"Бесконечные патроны",
	"Спецдействие",
	"Бессмертие",
	"Бессмертие в авто",
	"Невидимость",
	"Подмена lagcomp",
	"Тюнинг",
	"Паркур",
	"Быстрый разворот",
	"Быстрая стрельба",
	"Ложный спавн",
	"Ложная смерть",
	"Pro Aim",
	"Бег CJ",
	"Стрельба из машины",
	"Угон машины",
	"Снятие заморозки",
	"AFK-призрак",
	"Полное прицеливание",
	"Ложный NPC",
	"Быстрый вход",
	"Высокий пинг",
	"Подмена диалога",
	"Лимит адреса",
	"Версия клиента",
	"Подбор RCON",
	"Краш тюнингом",
	"Краш местом в авто",
	"Краш диалогом",
	"Краш предметом",
	"Краш оружием",
	"Флуд подключениями",
	"Флуд действиями",
	"Флуд сменой мест",
	"DoS",
	"Отмена команд сервера",
	"Быстрое перемещение"
};

stock Anticheat_Name(code)
{
	new name[32] = "?";
	if (0 <= code < sizeof(CHEAT_NAMES)) strcopy(name, CHEAT_NAMES[code]);
	return name;
}

// The server moves the player itself: respawn, teleport, death.
static stock bool:Anticheat_IsMoveCheck(code)
{
	switch (code)
	{
		case 0..3, 7..10, 53: return true;
	}
	return false;
}

// These can crash other players, so nobody waits until the message is delivered.
static stock bool:Anticheat_IsCrasher(code) return (43 <= code <= 47);

static stock bool:Anticheat_IsAllowed(playerid, code, code2)
{
	if (Anticheat_IsMoveCheck(code) && g_Unix <= g_AirbreakWait[playerid]) return true;
	if (code == 7 && g_PlayerInfo[playerid][pAdminLevel]) return true;
	// ClearAnimations takes the phone, the handcuffs or the box away, and rakcheat does not know about it.
	return code == 18 && code2 == 1;
}

static stock Anticheat_TellKick(playerid, code, code2)
{
	new message[144];
	format(message, sizeof(message), "[RAC] %s[%i] кикнут %s {b9c7be}(Код:AC||%i/%i)", g_PlayerInfo[playerid][pName], playerid, Anticheat_Name(code), code, code2);
	AdminMessage(message, COLOR_WARNING);
	SendClientMessage(playerid, COLOR_WARNING, "[!] [RAC] Вы были кикнуты, в подозрении использовании чита {b9c7be}(Код:AC||%i/%i)", code, code2);
}

// Called by rakcheat. type is 1 when only the address is known (guessing the RCON password).
forward OnCheatDetected(playerid, const ip_address[], type, code, code2);
public OnCheatDetected(playerid, const ip_address[], type, code, code2)
{
	if (type)
	{
		BlockIpAddress(ip_address, RCON_BLOCK_MS);
		return 1;
	}
	if (!IsPlayerConnected(playerid) || g_Kicktime[playerid] != -1) return 1;

	if (code <= 35 || code >= 52)
	{
		if (!g_PlayerInfo[playerid][pOnline] || Anticheat_IsAllowed(playerid, code, code2)) return 1;
	}
	Anticheat_TellKick(playerid, code, code2);
	Kick_R(playerid, KICK_RAKCHEAT);
	if (Anticheat_IsCrasher(code)) Kick(playerid);
	return 1;
}
