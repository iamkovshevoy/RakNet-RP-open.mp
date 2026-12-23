#if defined _gang_gang_included
	#endinput
#endif
#define _gang_gang_included

// Loading and saving territories, the end of a war.

forward LoadGangZone();
forward EndOfCapture(attackers, protectors, status);// Timer

public LoadGangZone()
{
	new rows,loadedZones;
	cache_get_row_count(rows);
	for(new z; z < sizeof(g_ZoneInfo); z++)
	{
		if(rows)
		{
			g_ZoneInfo[z][zTeam] = Cache_GetInt(z, "fracvlad");
			g_ZoneIDs[z] = GangZoneCreate(g_ZoneInfo[z][zMinX],g_ZoneInfo[z][zMinY],g_ZoneInfo[z][zMaxX], g_ZoneInfo[z][zMaxY]);
			loadedZones ++;
		}
		else printf("Ошибка Зона %i",z);
	}
	print("===============================");
	print("Результат загрузки ТЕРРЕТОРИЙ:");
	printf("Найдено строк в БД:		[%i]",rows);
	if(loadedZones == sizeof(g_ZoneInfo)) printf("Загружены строк: [%i/%i]	[ГОТОВО]",loadedZones,sizeof(g_ZoneInfo));
	else printf("Загружены строк: [%i/%i]	[ОШИБКА]",loadedZones,sizeof(g_ZoneInfo));
	
	return 1;
}

stock SaveGangZone(zoneid)
{
	new zoneQuery[61];
	format(zoneQuery, sizeof(zoneQuery), "UPDATE gangzone SET fracvlad=%i WHERE id=%i",g_ZoneInfo[zoneid][zTeam],zoneid);
	mysql_tquery(g_SQL, zoneQuery, "", "");
	return 1;
}

stock IsGangOnline(bandid)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
		if(g_PlayerInfo[i][pMember] == bandid || g_PlayerInfo[i][pLeader] == bandid)
		return 1;
	}
	return 0;
}

// The war of the two gangs is over
static stock Gang_ClearWar(gang, enemy)
{
	new own = gang - TEAM_GROVE, other = enemy - TEAM_GROVE;
	g_GangStats[own][3] = g_GangStats[other][3] = 0;
	g_GangStats[own][0] = g_GangStats[own][2] = g_GangStats[other][0] = g_GangStats[other][2] = -1;
	g_GangStats[own][1] = g_GangStats[other][1] = 0;
}

static stock Gang_LoseWar(loser, winner, const mark[])
{
	new text[91];
	format(text, sizeof(text), "%s%s проиграла войну за территорию банде %s", mark, FACTION_NAMES[loser], FACTION_NAMES[winner]);
	FMessage(loser, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "Банда %s проиграла войну, вы отстояли территорию", FACTION_NAMES[loser]);
	FMessage(winner, BOX_COLOR_GLOBAL_2, text);
	GangZoneStopFlashForAll(g_ZoneIDs[g_GangStats[loser - TEAM_GROVE][0]]);
	Gang_ClearWar(loser, winner);
}

stock bool:Gang_IsInZone(playerid, zoneid)
{
	return bool:IsPlayerInSquare(playerid, g_ZoneInfo[zoneid][zMinX], g_ZoneInfo[zoneid][zMinY], g_ZoneInfo[zoneid][zMaxX], g_ZoneInfo[zoneid][zMaxY]);
}

// Only one war at a time: tells the player that they have to wait for the end of it
stock Gang_IsWarOn(playerid)
{
	new own = g_PlayerInfo[playerid][pMember] - TEAM_GROVE;
	for(new i; i < MAX_GANGS; i++)
	{
		if(g_GangStats[i][0] == -1) continue;
		if(0 <= own < MAX_GANGS && g_GangStats[own][0] != -1) SendClientMessage(playerid, COLOR_WARNING, "[!] Ваша банда участвует в войне");
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Одна из банд начала войну за территорию, ждите завершения");
		return 1;
	}
	return 0;
}

// g_GangStats: 0 the zone of the war, 1 the kills, 2 the enemy, 3 the kills to end the war, only the protectors have them
stock Gang_OnKill(killerid, playerid)
{
	new gang = g_PlayerInfo[killerid][pMember], enemy = g_PlayerInfo[playerid][pMember], own = gang - TEAM_GROVE;
	if(gang < TEAM_GROVE || gang > TEAM_RIFA || enemy < TEAM_GROVE || enemy > TEAM_RIFA) return;
	if(g_GangStats[own][0] == -1 || g_GangStats[own][2] != enemy || g_GangStats[own][3] <= 0) return;
	if(!Gang_IsInZone(killerid, g_GangStats[own][0])) return;
	if(++g_GangStats[own][1] < g_GangStats[own][3]) return;

	Timer_Stop(g_CaptureTimer);
	Gang_LoseWar(enemy, gang, "- ");
}

// Every 30 seconds: the attackers lose if nobody of them is in the zone, and win after the last check
public EndOfCapture(attackers, protectors, status)
{
	if(g_CaptureTimer <= -1) return 1;

	new zoneid = g_GangStats[attackers - TEAM_GROVE][0];
	if(status < 9)
	{
		new inside;
		foreach(new i: Player)
		{
			if(g_PlayerInfo[i][pOnline] && g_PlayerInfo[i][pMember] == attackers && Gang_IsInZone(i, zoneid)) inside++;
		}
		if(inside == 0)
		{
			Gang_LoseWar(attackers, protectors, "*");
			return 1;
		}
		Timer_Stop(g_CaptureTimer);
		g_CaptureTimer = SetTimerEx("EndOfCapture", 30000, false, "iii", attackers, protectors, status+1);
		return 1;
	}

	new text[80];
	format(text, sizeof(text), "%s захватила территорию банды %s", FACTION_NAMES[attackers], FACTION_NAMES[protectors]);
	FMessage(attackers, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "Банда %s захватила вашу территорию", FACTION_NAMES[attackers]);
	FMessage(protectors, BOX_COLOR_GLOBAL_2, text);

	GangZoneStopFlashForAll(g_ZoneIDs[zoneid]);
	GangZoneHideForAll(g_ZoneIDs[zoneid]);
	g_ZoneInfo[zoneid][zTeam] = attackers;
	GangZoneShowForAll(g_ZoneIDs[zoneid], TEAM_ZONE_COLORS[attackers]);
	SaveGangZone(zoneid);
	Gang_ClearWar(attackers, protectors);
	g_CaptureTimer = -1;
	return 1;
}

// Boxes on the area 51: gangs get parts of weapons and ammo, mafia gets parts for crafting.
stock Gang_TakeArmyMaterial(playerid)
{
	new const GANG_PARTS[] =
	{
		24, // Рукоятка для оружия
		606, // Коробка с Патронами(12 mm)
		607, // Коробка с Патронами(9х19 mm)
		608 // Коробка с Патронами(16 mm)
	};
	new const MAFIA_PARTS[] =
	{
		25, // Пластины для бронежилета
		26, // Коробка с деталями для MP5
		27, // Коробка с деталями для Дробовика
		28, // Коробка с деталями для АК47
		29 // Коробка с деталями для М4
	};

	new item;
	switch(g_PlayerInfo[playerid][pMember])
	{
		case 12..16: item = GANG_PARTS[random(sizeof(GANG_PARTS))];
		case 17..20: item = MAFIA_PARTS[random(sizeof(MAFIA_PARTS))];
		default: return SendClientMessage(playerid,COLOR_WARNING,"[!] Вы не бандит и не мафиози");
	}
	if(GiveHandsEx(playerid, 1, item)) ShowMessageTD(playerid, "+", 1, item, 1);
	return 1;
}

stock Gang_Init()
{
	Timer_Stop(g_CaptureTimer);
	g_ArmyZones[0] = GangZoneCreate(6,1716,396,2106); // area 51
	g_ArmyZones[1] = GangZoneCreate(-1548,462,-1206,540); // aircraft carrier
	g_ArmyZones[2] = GangZoneCreate(-1508.0, 1441.0, -1327.0, 1539.0);
	for(new i; i < MAX_GANGS; i++) g_GangStats[i][0] = g_GangStats[i][2] = -1;
}
