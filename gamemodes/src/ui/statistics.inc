#if defined _ui_statistics_included
	#endinput
#endif
#define _ui_statistics_included

// The window with everything about a player.

static const SEX_NAMES[2][8] =
{
	"Женщина",
	"Мужчина"
};

static const VIP_NAMES[4][11] =
{
	"Нет",
	"BRONZE VIP",
	"SILVER VIP",
	"GOLD VIP"
};

stock Stats_GetJob(playerid, name[19])
{
	new const job = g_PlayerInfo[playerid][pJob];
	switch(job)
	{
		case 1: name = "Водитель автобуса";
		case 2: name = "Таксист";
		case 3: name = "Авто механик";
		case 4: name = "Дальнобойщик";
		default:
		{
			if(job < 5) name = "Безработный";
			else if(5 <= g_BusinessInfo[job][bClass] <= 10) format(name, sizeof(name), "Ферма № %i", job);
		}
	}
}

static stock Stats_GetProperty(id, text[14])
{
	if(id == -1) text = "Нет";
	else format(text, sizeof(text), "№ %i", id);
}

static stock Stats_AddPerson(playerid, text[], size)
{
	new const minutes = Session_GetMinutes(playerid);
	new part[320];
	format(part, sizeof(part), "\n\tУровень:\t\t\t\t%i\n\tВремя в игре:\t\t\t\t%i ч\n\tВремя сеанса:   \t\t\t%i м%s\n\tEXP:\t\t\t\t\t%i / %i\n\tПол:\t\t\t\t\t%s\n\tСтатус VIP:\t\t\t\t%s\n\tНомер аккаунта:\t\t\t%i\n\n",
		g_PlayerInfo[playerid][pLevel],
		g_PlayerInfo[playerid][pTotalDate] / 3600,
		minutes, minutes >= PAYDAY_SESSION_MINUTES ? " (PD)" : "",
		g_PlayerInfo[playerid][pExp], Level_GetNeededExp(g_PlayerInfo[playerid][pLevel]),
		SEX_NAMES[g_PlayerInfo[playerid][pSex]],
		VIP_NAMES[g_PlayerInfo[playerid][pDonate_Rank]],
		g_PlayerInfo[playerid][pID]);
	strcat(text, part, size);

	if(g_PlayerInfo[playerid][pAdminLevel] < 1) return;
	format(part, sizeof(part), "\tАдминистратор:\t\t\t%i уровня\n", g_PlayerInfo[playerid][pAdminLevel]);
	strcat(text, part, size);
}

static stock Stats_AddWork(playerid, text[], size)
{
	new const faction = g_PlayerInfo[playerid][pMember];
	new const rank = g_PlayerInfo[playerid][pRank];
	new part[240], job[19];
	Stats_GetJob(playerid, job);
	format(part, sizeof(part), "\tРабота:   \t\t\t\t%s\n\tОрганизация:\t\t\t\t%s\n\tРанг:\t\t\t\t\t%d/%d - %s\n\tДенег с собой:   \t\t\t%i$\n\n",
		job, FACTION_NAMES[faction], rank, FACTION_RANK_QUANTITY[faction], FACTION_RANKS[faction][rank], g_PlayerInfo[playerid][pRCash]);
	strcat(text, part, size);
}

static stock Stats_AddProperty(playerid, text[], size)
{
	new part[200], house[14], business[14], station[14];
	Stats_GetProperty(g_PlayerInfo[playerid][pHouse1], house);
	Stats_GetProperty(g_PlayerInfo[playerid][pBiz], business);
	Stats_GetProperty(g_PlayerInfo[playerid][pBiz2], station);
	format(part, sizeof(part), "\tДом:\t\t\t\t\t%s\n\tБизнес:   \t\t\t\t%s\n\tБизнес АЗС:\t\t\t\t%s\n\tНомер телефона:\t\t\t%i\n\tСчёт телефона:\t\t\t%i\n\n",
		house, business, station, g_PlayerInfo[playerid][pPhoneNumber], g_PlayerInfo[playerid][pMobile]);
	strcat(text, part, size);
}

static stock Stats_AddLanguage(playerid, PlayerEnum:skill, const name[], text[], size)
{
	new part[40];
	format(part, sizeof(part), "\t%s:\t\t\t\t%s\n", name, g_PlayerInfo[playerid][skill] == LANGUAGE_SKILL_MAX ? "Владеет" : "Не знает");
	strcat(text, part, size);
}

static stock Stats_AddWeapons(playerid, text[], size)
{
	new part[140];
	format(part, sizeof(part), "\n\tDeagle:   \t\t\t\t%i%%\n\tShotGun:\t\t\t\t%i%%\n\tMP5\t\t\t\t\t%i%%\n\tM4A1:\t\t\t\t\t%i%%\n\tAK47:\t\t\t\t\t%i%%\n\n",
		g_PlayerInfo[playerid][pGunSkill][1], g_PlayerInfo[playerid][pGunSkill][2], g_PlayerInfo[playerid][pGunSkill][3], g_PlayerInfo[playerid][pGunSkill][5], g_PlayerInfo[playerid][pGunSkill][4]);
	strcat(text, part, size);
}

stock ShowStats(playerid, targetid)
{
	if(!g_PlayerInfo[playerid][pOnline] || !g_PlayerInfo[targetid][pOnline]) return 1;

	new title[54], text[1024];
	Stats_AddPerson(targetid, text, sizeof(text));
	Stats_AddWork(targetid, text, sizeof(text));
	Stats_AddProperty(targetid, text, sizeof(text));
	Stats_AddLanguage(targetid, pItalian, "Итальянский", text, sizeof(text));
	Stats_AddLanguage(targetid, pSpanish, "Испанский", text, sizeof(text));
	Stats_AddLanguage(targetid, pJapanese, "Японский", text, sizeof(text));
	Stats_AddLanguage(targetid, pRussian, "Русский", text, sizeof(text));
	Stats_AddLanguage(targetid, pGerman, "Немецкий", text, sizeof(text));
	Stats_AddWeapons(targetid, text, sizeof(text));

	format(title, sizeof(title), "Статистика: %s", g_PlayerInfo[targetid][pName]);
	Dialog_Message(playerid, title, text, "Закрыть");
	return 1;
}
