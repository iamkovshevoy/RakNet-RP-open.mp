#if defined _gang_gang_commands_included
	#endinput
#endif
#define _gang_gang_commands_included

const CAPTURE_MIN_RANK = 3;

// When a war can be started: only during this minute
static const CAPTURE_TIMES[][PAIR_SIZE] = // hour, minute
{
	{0, 0}, {2, 0}, {4, 0}, {5, 15}, {7, 0}, {9, 0}, {11, 0}, {13, 0}, {15, 0}, {17, 0}, {19, 0}, {20, 0}, {21, 0}, {23, 0}
};

static const GANG_BASES[] = {5, 56, 72, 107, 111}; // zones that can not be captured

static stock bool:CaptureIsTime()
{
	for(new i = 0; i < sizeof CAPTURE_TIMES; i++)
	{
		if(g_hour == CAPTURE_TIMES[i][0] && g_minute == CAPTURE_TIMES[i][1])
			return true;
	}

	return false;
}


static stock bool:CaptureIsBase(zoneid)
{
	for(new i = 0; i < sizeof GANG_BASES; i++)
	{
		if(GANG_BASES[i] == zoneid)
			return true;
	}

	return false;
}


// The zone of the ghetto the player is in, -1 if there is none
static stock CaptureFindZone(playerid)
{
	for(new i = 0; i < sizeof g_zone_info; i++)
	{
		if(GangIsInZone(playerid, i))
			return i;
	}

	return -1;
}


static stock bool:CaptureCanAttack(playerid, zoneid)
{
	new
		gang = g_player_info[playerid][pi_member],
		enemy = g_zone_info[zoneid][gz_team];

	if(CaptureIsBase(zoneid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя захватить базу банды");

	else if(!IsGangOnline(enemy))
		SendClientMessage(playerid, COLOR_DANGER, "Никого из банды, чью зону вы хотите атаковать, нет в сети");

	else if(enemy == gang)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Это территория вашей банды, вы не можете захватить её");

	else
		return bool:!GangIsWarOn(playerid);

	return false;
}


// The war starts: the protectors have to kill as many as there are attackers in the zone now
static stock CaptureStart(playerid, zoneid)
{
	new
		gang = g_player_info[playerid][pi_member],
		enemy = g_zone_info[zoneid][gz_team],
		own = gang - TEAM_GROVE,
		other = enemy - TEAM_GROVE,
		attackers;

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_member] == gang && GangIsInZone(i, zoneid))
			attackers++;
	}


	g_gang_stats[other][3] = attackers;
	g_gang_stats[own][0] = g_gang_stats[other][0] = zoneid;
	g_gang_stats[own][1] = g_gang_stats[other][1] = 0;
	g_gang_stats[own][2] = enemy;
	g_gang_stats[other][2] = gang;

	new text[100];

	format(text, sizeof text, "%s спровоцировал(а) войну за территорию против %s", g_player_info[playerid][pi_name], FACTION_NAMES[enemy]);
	SendFactionMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "Чтобы отстоять её, им нужно убить бандитов %s: %i", attackers, FACTION_NAMES[gang]);
	SendFactionMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "На вашу территорию напала банда %s", FACTION_NAMES[gang]);
	SendFactionMessage(enemy, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "Чтобы отстоять территорию, вам нужно убить бандитов %s: %i", attackers, FACTION_NAMES[gang]);
	SendFactionMessage(enemy, BOX_COLOR_GLOBAL_2, text);

	GangZoneFlashForAll(g_zone_ids[zoneid], TEAM_ZONE_COLORS[gang]);
	TimerStop(g_capture_timer);
	g_capture_timer = SetTimerEx("EndOfCapture", 30000, false, "iii", gang, enemy, 2);
}


CMD:capture(playerid)
{
	if(!(TEAM_GROVE <= g_player_info[playerid][pi_member] <= TEAM_RIFA))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Захватывать могут только банды");


	if(g_player_info[playerid][pi_rank] < CAPTURE_MIN_RANK)
		return SendClientMessage(playerid, COLOR_DANGER, "Начать захват можно только с %i ранга", CAPTURE_MIN_RANK);


	if(!CaptureIsTime())
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Время не наступило");


	new zoneid = CaptureFindZone(playerid);

	if(zoneid == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в гетто");


	if(CaptureCanAttack(playerid, zoneid))
		CaptureStart(playerid, zoneid);


	return 1;
}


CMD:sellzone(playerid, params[])
{
	new const gang = g_player_info[playerid][pi_member];
	new
		targetid,
		price;

	if(!IsDeputy(playerid))
		return 1;


	if(!(TEAM_GROVE <= gang <= TEAM_RIFA))
		return 1;


	if(sscanf(params, "ui", targetid, price))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /sellzone [id игрока] [цена]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	new const buyers = g_player_info[targetid][pi_member];

	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(gang == buyers)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя продать своей банде");


	if(!IsDeputy(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Продавать зону можно только лидеру или заместителю");


	if(!(1000 <= price <= 10000))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена должна быть от 1000$ до 10 000$");


	if(GangIsWarOn(playerid))
		return 1;


	new const zoneid = CaptureFindZone(playerid);

	if(zoneid == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в гетто");


	if(CaptureIsBase(zoneid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя продать базу");


	if(g_zone_info[zoneid][gz_team] != gang)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не территория вашей банды");


	g_player_sell[targetid] = playerid;
	g_player_sell_session[targetid] = SessionGet(playerid);
	g_money_sell[targetid] = price;
	g_zone_sell_id[targetid] = zoneid;

	new text[100];

	format(text, sizeof text, "%s предложил(а) %s купить территорию за %i$", FACTION_NAMES[gang], FACTION_NAMES[buyers], price);
	SendFactionMessage(gang, BOX_COLOR_GLOBAL_2, text);
	SendFactionMessage(buyers, BOX_COLOR_GLOBAL_2, text);


	return SendClientMessage(targetid, BOX_COLOR_GLOBAL_2, "Введите /accept для подтверждения сделки");
}
