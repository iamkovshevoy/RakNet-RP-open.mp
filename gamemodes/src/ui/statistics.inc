#if defined _ui_statistics_included
	#endinput
#endif
#define _ui_statistics_included

// The window with everything about a player.

const LEN_PROPERTY_TEXT = 14;

const LEN_SEX_NAME = 8;
const LEN_VIP_NAME = 11;

static const SEX_NAMES[MAX_SEXES][LEN_SEX_NAME] =
{
	"Женщина",
	"Мужчина"
};

static const VIP_NAMES[][LEN_VIP_NAME] =
{
	"Нет",
	"BRONZE VIP",
	"SILVER VIP",
	"GOLD VIP"
};

stock StatsGetJob(playerid, name[19])
{
	new const job = g_player_info[playerid][pi_job];

	switch(job)
	{
		case 1:
			name = "Водитель автобуса";

		case 2:
			name = "Таксист";

		case 3:
			name = "Авто механик";

		case 4:
			name = "Дальнобойщик";

		default:
		{
			if(job < 5)
				name = "Безработный";

			else if(5 <= g_business_info[job][bi_class] <= 10)
				format(name, sizeof name, "Ферма № %i", job);
		}
	}
}


static stock StatsGetProperty(id, text[14])
{
	if(id == -1)
		text = "Нет";
	else
		format(text, sizeof text, "№ %i", id);
}


static stock StatsAddPerson(playerid, text[], size)
{
	new const minutes = SessionGetMinutes(playerid);
	new part[320];

	format(part, sizeof part, "\n\tУровень:\t\t\t\t%i\n\tВремя в игре:\t\t\t\t%i ч\n\tВремя сеанса:   \t\t\t%i м%s\n\tEXP:\t\t\t\t\t%i / %i\n\tПол:\t\t\t\t\t%s\n\tСтатус VIP:\t\t\t\t%s\n\tНомер аккаунта:\t\t\t%i\n\n",
		g_player_info[playerid][pi_level],
		g_player_info[playerid][pi_total_date] / 3600,
		minutes, minutes >= PAYDAY_SESSION_MINUTES ? " (PD)" : "",
		g_player_info[playerid][pi_exp], LevelGetNeededExp(g_player_info[playerid][pi_level]),
		SEX_NAMES[g_player_info[playerid][pi_sex]],
		VIP_NAMES[g_player_info[playerid][pi_donate_rank]],
		g_player_info[playerid][pi_id]);
	strcat(text, part, size);

	if(g_player_info[playerid][pi_admin_level] < 1)
		return;


	format(part, sizeof part, "\tАдминистратор:\t\t\t%i уровня\n", g_player_info[playerid][pi_admin_level]);
	strcat(text, part, size);
}


static stock StatsAddWork(playerid, text[], size)
{
	new const faction = g_player_info[playerid][pi_member];
	new const rank = g_player_info[playerid][pi_rank];
	new
		part[240],
		job[LEN_JOB_NAME];

	StatsGetJob(playerid, job);
	format(part, sizeof part, "\tРабота:   \t\t\t\t%s\n\tОрганизация:\t\t\t\t%s\n\tРанг:\t\t\t\t\t%i/%i - %s\n\tДенег с собой:   \t\t\t%i$\n\n",
		job, FACTION_NAMES[faction], rank, FACTION_RANK_QUANTITY[faction], FACTION_RANKS[faction][rank], g_player_info[playerid][pi_cash]);
	strcat(text, part, size);
}


static stock StatsAddProperty(playerid, text[], size)
{
	new
		part[200],
		house[LEN_PROPERTY_TEXT],
		business[LEN_PROPERTY_TEXT],
		station[LEN_PROPERTY_TEXT];

	StatsGetProperty(g_player_info[playerid][pi_house], house);
	StatsGetProperty(g_player_info[playerid][pi_business], business);
	StatsGetProperty(g_player_info[playerid][pi_gas_station], station);
	format(part, sizeof part, "\tДом:\t\t\t\t\t%s\n\tБизнес:   \t\t\t\t%s\n\tБизнес АЗС:\t\t\t\t%s\n\tНомер телефона:\t\t\t%i\n\tСчёт телефона:\t\t\t%i\n\n",
		house, business, station, g_player_info[playerid][pi_phone_number], g_player_info[playerid][pi_mobile]);
	strcat(text, part, size);
}


static stock StatsAddLanguage(playerid, E_PLAYER_INFO:skill, const name[], text[], size)
{
	new part[40];

	format(part, sizeof part, "\t%s:\t\t\t\t%s\n", name, g_player_info[playerid][skill] == LANGUAGE_SKILL_MAX ? "Владеет" : "Не знает");
	strcat(text, part, size);
}


static stock StatsAddWeapons(playerid, text[], size)
{
	new part[140];

	format(part, sizeof part, "\n\tDeagle:   \t\t\t\t%i%%\n\tShotGun:\t\t\t\t%i%%\n\tMP5\t\t\t\t\t%i%%\n\tM4A1:\t\t\t\t\t%i%%\n\tAK47:\t\t\t\t\t%i%%\n\n",
		g_player_info[playerid][pi_gun_skill][1], g_player_info[playerid][pi_gun_skill][2], g_player_info[playerid][pi_gun_skill][3], g_player_info[playerid][pi_gun_skill][5], g_player_info[playerid][pi_gun_skill][4]);
	strcat(text, part, size);
}


stock ShowStats(playerid, targetid)
{
	if(g_player_info[playerid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	new
		title[54],
		text[LEN_STATISTICS];

	StatsAddPerson(targetid, text, sizeof text);
	StatsAddWork(targetid, text, sizeof text);
	StatsAddProperty(targetid, text, sizeof text);
	StatsAddLanguage(targetid, pi_italian, "Итальянский", text, sizeof text);
	StatsAddLanguage(targetid, pi_spanish, "Испанский", text, sizeof text);
	StatsAddLanguage(targetid, pi_japanese, "Японский", text, sizeof text);
	StatsAddLanguage(targetid, pi_russian, "Русский", text, sizeof text);
	StatsAddLanguage(targetid, pi_german, "Немецкий", text, sizeof text);
	StatsAddWeapons(targetid, text, sizeof text);

	format(title, sizeof title, "Статистика: %s", g_player_info[targetid][pi_name]);
	Dialog_Message(playerid, title, text, "Закрыть");


	return 1;
}
