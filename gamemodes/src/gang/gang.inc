#if defined _gang_gang_included
	#endinput
#endif
#define _gang_gang_included

// Loading and saving territories, the end of a war.

forward OnGangZonesLoaded();
forward EndOfCapture(attackers, protectors, status); // Timer

public OnGangZonesLoaded()
{
	new
		rows = cache_num_rows(),
		loaded_zones;

	for(new z = 0; z < sizeof g_zone_info; z++)
	{
		if(rows > 0)
		{
			g_zone_info[z][gz_team] = CacheGetInt(z, "fracvlad");
			g_zone_ids[z] = GangZoneCreate(g_zone_info[z][gz_min_x], g_zone_info[z][gz_min_y], g_zone_info[z][gz_max_x], g_zone_info[z][gz_max_y]);
			loaded_zones ++;
		}
		else
			printf("Ошибка: зона %i", z);
	}


	print("===============================");
	print("Результат загрузки ТЕРРИТОРИЙ:");
	printf("Найдено строк в БД:		[%i]", rows);

	if(loaded_zones == sizeof g_zone_info)
		printf("Загружено строк: [%i/%i]	[ГОТОВО]", loaded_zones, sizeof g_zone_info);
	else
		printf("Загружено строк: [%i/%i]	[ОШИБКА]", loaded_zones, sizeof g_zone_info);


	return 1;
}


stock SaveGangZone(zoneid)
{
	new zone_query[80];

	format(zone_query, sizeof zone_query, "UPDATE `"TBL_GANGZONE"` SET `fracvlad` = '%i' WHERE `id` = '%i'", g_zone_info[zoneid][gz_team], zoneid);
	mysql_tquery(g_sql, zone_query, "", "");

	return 1;
}


stock IsGangOnline(bandid)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_info[i][pi_member] == bandid)
			return 1;


		if(g_player_info[i][pi_leader] == bandid)
			return 1;
	}

	return 0;
}


// The war of the two gangs is over
static stock GangClearWar(gang, enemy)
{
	new
		own = gang - TEAM_GROVE,
		other = enemy - TEAM_GROVE;

	g_gang_stats[own][3] = g_gang_stats[other][3] = 0;
	g_gang_stats[own][0] = g_gang_stats[own][2] = g_gang_stats[other][0] = g_gang_stats[other][2] = -1;
	g_gang_stats[own][1] = g_gang_stats[other][1] = 0;
}


static stock GangLoseWar(loser, winner, const mark[])
{
	new text[100];

	format(text, sizeof text, "%s%s проиграла войну за территорию банде %s", mark, FACTION_NAMES[loser], FACTION_NAMES[winner]);
	SendFactionMessage(loser, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "Банда %s проиграла войну, вы отстояли территорию", FACTION_NAMES[loser]);
	SendFactionMessage(winner, BOX_COLOR_GLOBAL_2, text);
	GangZoneStopFlashForAll(g_zone_ids[g_gang_stats[loser - TEAM_GROVE][0]]);
	GangClearWar(loser, winner);
}


stock bool:GangIsInZone(playerid, zoneid)
{
	return bool:IsPlayerInSquare(
		playerid,
		g_zone_info[zoneid][gz_min_x],
		g_zone_info[zoneid][gz_min_y],
		g_zone_info[zoneid][gz_max_x],
		g_zone_info[zoneid][gz_max_y]
	);
}


// Only one war at a time: tells the player that they have to wait for the end of it
stock GangIsWarOn(playerid)
{
	new own = g_player_info[playerid][pi_member] - TEAM_GROVE;

	for(new i = 0; i < MAX_GANGS; i++)
	{
		if(g_gang_stats[i][0] == -1)
			continue;


		if(0 <= own < MAX_GANGS && g_gang_stats[own][0] != -1)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Ваша банда участвует в войне");
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Одна из банд начала войну за территорию, ждите завершения");


		return 1;
	}

	return 0;
}


// g_gang_stats: 0 the zone of the war, 1 the kills, 2 the enemy, 3 the kills to end the war, only the protectors have them
stock GangOnKill(killerid, playerid)
{
	new
		gang = g_player_info[killerid][pi_member],
		enemy = g_player_info[playerid][pi_member],
		own = gang - TEAM_GROVE;

	if(gang < TEAM_GROVE || gang > TEAM_RIFA)
		return;


	if(enemy < TEAM_GROVE || enemy > TEAM_RIFA)
		return;


	if(g_gang_stats[own][0] == -1)
		return;


	if(g_gang_stats[own][2] != enemy)
		return;


	if(g_gang_stats[own][3] <= 0)
		return;


	if(!GangIsInZone(killerid, g_gang_stats[own][0]))
		return;


	if(++g_gang_stats[own][1] < g_gang_stats[own][3])
		return;


	TimerStop(g_capture_timer);
	GangLoseWar(enemy, gang, "- ");
}


// Every 30 seconds: the attackers lose if nobody of them is in the zone, and win after the last check
public EndOfCapture(attackers, protectors, status)
{
	if(g_capture_timer <= -1)
		return 1;


	new zoneid = g_gang_stats[attackers - TEAM_GROVE][0];

	if(status < 9)
	{
		new inside;

		foreach(new i: Player)
		{
			if(g_player_info[i][pi_online] != 0 && g_player_info[i][pi_member] == attackers && GangIsInZone(i, zoneid))
				inside++;
		}


		if(inside == 0)
		{
			GangLoseWar(attackers, protectors, "*");

			return 1;
		}


		TimerStop(g_capture_timer);
		g_capture_timer = SetTimerEx("EndOfCapture", 30000, false, "iii", attackers, protectors, status + 1);


		return 1;
	}


	new text[80];

	format(text, sizeof text, "%s захватила территорию банды %s", FACTION_NAMES[attackers], FACTION_NAMES[protectors]);
	SendFactionMessage(attackers, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "Банда %s захватила вашу территорию", FACTION_NAMES[attackers]);
	SendFactionMessage(protectors, BOX_COLOR_GLOBAL_2, text);

	GangZoneStopFlashForAll(g_zone_ids[zoneid]);
	GangZoneHideForAll(g_zone_ids[zoneid]);
	g_zone_info[zoneid][gz_team] = attackers;
	GangZoneShowForAll(g_zone_ids[zoneid], TEAM_ZONE_COLORS[attackers]);
	SaveGangZone(zoneid);
	GangClearWar(attackers, protectors);
	g_capture_timer = -1;


	return 1;
}


// Boxes on the area 51: gangs get parts of weapons and ammo, mafia gets parts for crafting.
stock GangTakeArmyMaterial(playerid)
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

	switch(g_player_info[playerid][pi_member])
	{
		case 12..16:
			item = GANG_PARTS[random(sizeof GANG_PARTS)];

		case 17..20:
			item = MAFIA_PARTS[random(sizeof MAFIA_PARTS)];

		default:
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не состоите в банде или мафии");
	}


	if(GiveHandsEx(playerid, 1, item))
		ShowMessageTd(playerid, "+", 1, item, 1);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");


	return 1;
}


stock GangInit()
{
	TimerStop(g_capture_timer);
	g_army_zones[0] = GangZoneCreate(6, 1716, 396, 2106); // area 51
	g_army_zones[1] = GangZoneCreate(-1548, 462, -1206, 540); // aircraft carrier
	g_army_zones[2] = GangZoneCreate(-1508.0, 1441.0, -1327.0, 1539.0);

	for(new i = 0; i < MAX_GANGS; i++)
		g_gang_stats[i][0] = g_gang_stats[i][2] = -1;
}
