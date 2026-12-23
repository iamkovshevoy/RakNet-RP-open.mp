#if defined _gang_gang_commands_included
	#endinput
#endif
#define _gang_gang_commands_included

const CAPTURE_MIN_RANK = 3;

// When a war can be started: only during this minute
static const CAPTURE_TIMES[][2] = // hour, minute
{
	{0, 0}, {2, 0}, {4, 0}, {5, 15}, {7, 0}, {9, 0}, {11, 0}, {13, 0}, {15, 0}, {17, 0}, {19, 0}, {20, 0}, {21, 0}, {23, 0}
};

static const GANG_BASES[] = {5, 56, 72, 108, 111}; // zones that can not be captured

static stock bool:Capture_IsTime()
{
	for(new i; i < sizeof(CAPTURE_TIMES); i++)
	{
		if(g_Tmphour == CAPTURE_TIMES[i][0] && g_Tmpminute == CAPTURE_TIMES[i][1]) return true;
	}
	return false;
}

static stock bool:Capture_IsBase(zoneid)
{
	for(new i; i < sizeof(GANG_BASES); i++)
	{
		if(GANG_BASES[i] == zoneid) return true;
	}
	return false;
}

// The zone of the ghetto the player is in, -1 if there is none
static stock Capture_FindZone(playerid)
{
	for(new i; i < sizeof(g_ZoneInfo); i++)
	{
		if(Gang_IsInZone(playerid, i)) return i;
	}
	return -1;
}

static stock bool:Capture_CanAttack(playerid, zoneid)
{
	new gang = g_PlayerInfo[playerid][pMember], enemy = g_ZoneInfo[zoneid][zTeam];
	if(Capture_IsBase(zoneid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя захватить базу банды");
	else if(!IsGangOnline(enemy)) SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Никого из банды, чью зону вы хотите атаковать, нет в сети");
	else if(enemy == gang) SendClientMessage(playerid, COLOR_WARNING, "[!] Это территория вашей банды, вы не можете захватить её");
	else return bool:!Gang_IsWarOn(playerid);
	return false;
}

// The war starts: the protectors have to kill as many as there are attackers in the zone now
static stock Capture_Start(playerid, zoneid)
{
	new gang = g_PlayerInfo[playerid][pMember], enemy = g_ZoneInfo[zoneid][zTeam], own = gang - TEAM_GROVE, other = enemy - TEAM_GROVE, attackers;
	foreach(new i: Player)
	{
		if(g_PlayerInfo[i][pMember] == gang && Gang_IsInZone(i, zoneid)) attackers++;
	}
	g_GangStats[other][3] = attackers;
	g_GangStats[own][0] = g_GangStats[other][0] = zoneid;
	g_GangStats[own][1] = g_GangStats[other][1] = 0;
	g_GangStats[own][2] = enemy;
	g_GangStats[other][2] = gang;

	new text[90];
	format(text, sizeof(text), "%s спровоцировал(а) войну за территорию против %s", g_PlayerInfo[playerid][pName], FACTION_NAMES[enemy]);
	FMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "Чтобы отстоять им нужно убить: %i бандитов %s", attackers, FACTION_NAMES[gang]);
	FMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "На вашу территорию напала банда %s", FACTION_NAMES[gang]);
	FMessage(enemy, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "Чтобы отстоять территорию вам нужно убить: %i бандитов %s", attackers, FACTION_NAMES[gang]);
	FMessage(enemy, BOX_COLOR_GLOBAL_2, text);

	GangZoneFlashForAll(g_ZoneIDs[zoneid], TEAM_ZONE_COLORS[gang]);
	Timer_Stop(g_CaptureTimer);
	g_CaptureTimer = SetTimerEx("EndOfCapture", 30000, false, "iii", gang, enemy, 2);
}

CMD:capture(playerid)
{
	if(!(TEAM_GROVE <= g_PlayerInfo[playerid][pMember] <= TEAM_RIFA)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Захватывать могут только банды");
	if(g_PlayerInfo[playerid][pRank] < CAPTURE_MIN_RANK) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Начать захват можно только с %i ранга", CAPTURE_MIN_RANK);
	if(!Capture_IsTime()) return SendClientMessage(playerid, COLOR_WARNING, "[!] Время не наступило");

	new zoneid = Capture_FindZone(playerid);
	if(zoneid == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в гетто");
	if(Capture_CanAttack(playerid, zoneid)) Capture_Start(playerid, zoneid);
	return 1;
}

CMD:sellzone(playerid, params[])
{
	new const gang = g_PlayerInfo[playerid][pMember];
	new targetid, price;
	if(!IsDeputy(playerid) || !(TEAM_GROVE <= gang <= TEAM_RIFA)) return 1;
	if(sscanf(params, "ui", targetid, price)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /sellzone [id игрока] [цена]");
	if(targetid == INVALID_PLAYER_ID) return 1;

	new const buyers = g_PlayerInfo[targetid][pMember];
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");
	if(gang == buyers) return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя продать своей банде");
	if(!IsDeputy(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Продавать зону можно только Лидеру/Заместитлю");
	if(!(1000 <= price <= 10000)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена должна быть от 1000 до 10000");
	if(Gang_IsWarOn(playerid)) return 1;

	new const zoneid = Capture_FindZone(playerid);
	if(zoneid == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в гетто");
	if(Capture_IsBase(zoneid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя продать базу");
	if(g_ZoneInfo[zoneid][zTeam] != gang) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это территория не вашей банды");

	g_PlayerSell[targetid] = playerid;
	g_PlayerSellSession[targetid] = Session_Get(playerid);
	g_MoneySell[targetid] = price;
	g_ZoneSellId[targetid] = zoneid;

	new text[90];
	format(text, sizeof(text), "%s предложил(а) %s купить территорию за %i$", FACTION_NAMES[gang], FACTION_NAMES[buyers], price);
	FMessage(gang, BOX_COLOR_GLOBAL_2, text);
	FMessage(buyers, BOX_COLOR_GLOBAL_2, text);
	return SendClientMessage(targetid, BOX_COLOR_GLOBAL_2, "Введите /accept для подверждения сделки");
}
