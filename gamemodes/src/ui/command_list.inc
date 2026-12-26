#if defined _ui_command_list_included
	#endinput
#endif
#define _ui_command_list_included

// The commands of a player, the second row of /menu.

const LEN_COMMAND_HELP = 96;

// Rows of the dialog
static enum
{
	COMMANDS_MAIN,
	COMMANDS_FACTION,
	COMMANDS_LEADER,
	COMMANDS_CHAT,
	COMMANDS_LANGUAGES,
	COMMANDS_HOUSE,
	COMMANDS_VEHICLE,
	COMMANDS_JOB,
	COMMANDS_BUSINESS
}

// Who sees the line: a bit for every faction, the number of the bit is the number in FACTION_NAMES
const HELP_CITY = 1 << 1 | 1 << 2 | 1 << 3;
const HELP_POLICE = 1 << 4 | 1 << 5 | 1 << 6;
const HELP_MEDICS = 1 << 7 | 1 << 8;
const HELP_ARMY = 1 << 9 | 1 << 10;
const HELP_FBI = 1 << 11;
const HELP_STATE = HELP_CITY | HELP_POLICE | HELP_MEDICS | HELP_ARMY | HELP_FBI;
const HELP_GANGS = 1 << 12 | 1 << 13 | 1 << 14 | 1 << 15 | 1 << 16;
const HELP_MAFIA = 1 << 17 | 1 << 18 | 1 << 19 | 1 << 20;
const HELP_BIKERS = 1 << 21 | 1 << 22;
const HELP_NEWS = 1 << 23;
const HELP_STREET = HELP_GANGS | HELP_MAFIA | HELP_BIKERS | HELP_NEWS;
const HELP_ALL_FACTIONS = HELP_STATE | HELP_STREET;

static enum E_COMMAND_HELP
{
	ch_page,
	ch_factions, // HELP_*, -1 for everyone
	ch_colour,
	ch_text[LEN_COMMAND_HELP]
}

static const COMMAND_HELP[][E_COMMAND_HELP] =
{
	{COMMANDS_MAIN, -1, 0x69A561C8, "/menu - меню управления персонажем"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/hm - меню управления домом"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/rm - меню управления арендованным транспортом"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/bm - меню управления бизнесом"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/am - меню управления АЗС"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/lm - меню управления фракцией"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/time - посмотреть время"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/gps - GPS-навигатор"},
	{COMMANDS_MAIN, -1, 0x69A561C8, "/leaders - лидеры онлайн"},
	{COMMANDS_FACTION, HELP_STATE, 0xC0C0C0C8, "[РАНГ 1+] /fbankput - положить в банк фракции деньги"},
	{COMMANDS_FACTION, HELP_FBI, 0xC0C0C0C8, "[РАНГ 1+] /arrest - посадить игрока в тюрьму"},
	{COMMANDS_FACTION, HELP_STATE, 0xC0C0C0C8, "[РАНГ 1+] /members - члены организации онлайн"},
	{COMMANDS_FACTION, HELP_STATE, 0xC0C0C0C8, "[РАНГ 1+] /r - рация"},
	{COMMANDS_FACTION, HELP_CITY, 0xC0C0C0C8, "[РАНГ 7 - Адвокат] /free - выпустить игрока из тюрьмы"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 1+] /cput - засунуть игрока в транспорт"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 1+] /m - мегафон/громкоговоритель"},
	{COMMANDS_FACTION, HELP_POLICE, 0xC0C0C0C8, "[РАНГ 1+] /arrest - посадить игрока в тюрьму"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 1+] /search - обыск"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 1+] /cpp - бортовой компьютер"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 3+] /su - дать розыск"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 3+] /clear - снять розыск"},
	{COMMANDS_FACTION, HELP_FBI, 0xC0C0C0C8, "[РАНГ 4+] /gag - засунуть/вытащить кляп | заткнуть игрока"},
	{COMMANDS_FACTION, HELP_POLICE | HELP_FBI, 0xC0C0C0C8, "[РАНГ 4+] /take - забрать что-либо у игрока"},
	{COMMANDS_FACTION, HELP_ARMY, 0xC0C0C0C8, "[РАНГ 4+] /skip - выдать пропуск"},
	{COMMANDS_FACTION, HELP_MEDICS, 0xC0C0C0C8, "[РАНГ 5+] /d - рация департамента"},
	{COMMANDS_FACTION, HELP_POLICE, 0xC0C0C0C8, "[РАНГ 7+] /d - рация департамента"},
	{COMMANDS_FACTION, HELP_CITY | HELP_FBI, 0xC0C0C0C8, "[РАНГ 8+] /d - рация департамента"},
	{COMMANDS_FACTION, HELP_ARMY, 0xC0C0C0C8, "[РАНГ 10+] /d - рация департамента"},
	{COMMANDS_FACTION, HELP_FBI, 0xC0C0C0C8, "[РАНГ 10+] /demote - управление отделами гос. организаций"},
	{COMMANDS_FACTION, HELP_STREET, 0xC0C0C0C8, "[РАНГ 1+] /r - рация"},
	{COMMANDS_FACTION, HELP_STREET, 0xC0C0C0C8, "[РАНГ 1+] /members - члены организации онлайн"},
	{COMMANDS_FACTION, HELP_STREET, 0xC0C0C0C8, "[РАНГ 1+] /fbankput - положить в банк фракции деньги"},
	{COMMANDS_FACTION, HELP_GANGS, 0xC0C0C0C8, "[РАНГ 3+] /capture - захват территории гетто"},
	{COMMANDS_FACTION, HELP_MAFIA, 0xC0C0C0C8, "[РАНГ 4+] /gag - кляп | заткнуть игрока"},
	{COMMANDS_FACTION, HELP_NEWS, 0xC0C0C0C8, "[РАНГ 1+] /admenu - новостная станция"},
	{COMMANDS_LEADER, HELP_GANGS, 0x7CBEBEC8, "[РАНГ З|Л] /sellzone - продать территорию"},
	{COMMANDS_LEADER, HELP_ALL_FACTIONS, 0x7CBEBEC8, "[РАНГ З|Л] /invite - приём во фракцию"},
	{COMMANDS_LEADER, HELP_ALL_FACTIONS, 0x7CBEBEC8, "[РАНГ З|Л] /uninvite - увольнение из фракции"},
	{COMMANDS_LEADER, HELP_ALL_FACTIONS, 0x7CBEBEC8, "[РАНГ З|Л] /giverank - изменить ранг игрока"},
	{COMMANDS_LEADER, HELP_ALL_FACTIONS, 0x7CBEBEC8, "[РАНГ З|Л] /lm - меню лидера"},
	{COMMANDS_LEADER, HELP_STATE, 0x7CBEBEC8, "[РАНГ З|Л] /gov - государственные новости"},
	{COMMANDS_LEADER, HELP_FBI, 0xC0C0C0C8, "[РАНГ З|Л] /demote - управление отделами гос. организаций"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/n - OOC чат | нон-РП чат | Пример: /n У меня клавиатура залагала"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/me - действие | Пример: /me Подобрал монету"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/ame - действие | сообщение только над головой | Пример: /ame Подобрал монету"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/try - действие с исходом 'Удачно' или 'Неудачно' | Пример: /try разобрал пистолет"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/do - действие от 3-го лица"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/ado - действие от 3-го лица | сообщение только над головой"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/s - кричать | Пример: /s Помогите!"},
	{COMMANDS_CHAT, -1, 0xA8B76AC8, "/ooc - общий чат | Пример: /ooc Привет всем"},
	{COMMANDS_LANGUAGES, -1, 0xA8B76AC8, "/it - итальянский"},
	{COMMANDS_LANGUAGES, -1, 0xA8B76AC8, "/is - испанский"},
	{COMMANDS_LANGUAGES, -1, 0xA8B76AC8, "/ja - японский"},
	{COMMANDS_LANGUAGES, -1, 0xA8B76AC8, "/ru - русский"},
	{COMMANDS_LANGUAGES, -1, 0xA8B76AC8, "/ne - немецкий"},
	{COMMANDS_HOUSE, -1, 0xD5A08EC8, "/hm - меню управления домом"},
	{COMMANDS_HOUSE, -1, 0xD5A08EC8, "/sellhouse - продать дом"},
	{COMMANDS_HOUSE, -1, 0xD5A08EC8, "/hlock - закрыть | открыть дом"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/lock - закрыть | открыть | Num 4"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/en - завести двигатель |Num 2"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/limiter - вкл|откл ограничитель скорости |Num 6"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/light - вкл|откл фары |Num 8"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/rm - меню управления арендой"},
	{COMMANDS_VEHICLE, -1, 0xC5C2DAC8, "/eject - высадить игрока из транспорта"},
	{COMMANDS_JOB, -1, 0xC5C2DAC8, "/job - начать работу | 2"},
	{COMMANDS_JOB, -1, 0xC5C2DAC8, "/lock - закрыть | открыть | Num 4"},
	{COMMANDS_BUSINESS, -1, 0xC5C2DAC8, "/bm - меню управления бизнесом"},
	{COMMANDS_BUSINESS, -1, 0xC5C2DAC8, "/am - меню управления АЗС"}
};

DialogResponse:CommandList(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const member = g_player_info[playerid][pi_member];

	if(listitem == COMMANDS_FACTION && member == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "Вы не состоите во фракции");


	if(listitem == COMMANDS_LEADER && !IsDeputy(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не лидер фракции");


	for(new i = 0; i < sizeof COMMAND_HELP; i++)
	{
		if(COMMAND_HELP[i][ch_page] != listitem)
			continue;


		if(!(COMMAND_HELP[i][ch_factions] & 1 << member))
			continue;


		SendClientMessage(playerid, COMMAND_HELP[i][ch_colour], "%s", COMMAND_HELP[i][ch_text]);
	}


	return 1;
}
