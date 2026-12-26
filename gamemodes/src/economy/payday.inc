#if defined _economy_payday_included
	#endinput
#endif
#define _economy_payday_included

static g_level_exp = 4;

#include <YSI_Coding\y_hooks>

// Every hour: income of gang zones, salaries, warnings running out and experience.

const PAYDAY_AFK_MAX = 10; // longer away - neither money nor experience
const PAYDAY_SESSION_MINUTES = 30;
const PAYDAY_NEWBIE_LEVEL = 1; // up to this level experience does not depend on the time in the game
const UNEMPLOYMENT_BENEFIT = 5;
const GANG_ZONE_INCOME = 20;

// Values of FACTION_SALARY that are not a sum
const SALARY_NONE = 0;
const SALARY_GANG_ZONES = 1;

static enum E_LEVEL_GIFT
{
	lg_level,
	lg_item
}

static const LEVEL_GIFTS[][E_LEVEL_GIFT] =
{
	{5, 541},
	{10, 542},
	{15, 542},
	{20, 543},
	{25, 543},
	{30, 543},
	{35, 543},
	{40, 543}
};

stock LevelGetNeededExp(level)
{
	return (level + 1) * g_level_exp;
}


stock SessionGetMinutes(playerid)
{
	return (g_unix - g_player_info[playerid][pi_login_date]) / 60;
}


// ------------------------------ money ------------------------------

static stock PaydayCountZones(zones[MAX_GANGS])
{
	for(new i = 0; i < sizeof g_zone_info; i++)
	{
		new const gang = g_zone_info[i][gz_team] - TEAM_GROVE;

		if(!(0 <= gang < MAX_GANGS))
			continue;


		g_faction_info[g_zone_info[i][gz_team]][fi_treasury] += GANG_ZONE_INCOME;
		zones[gang]++;
	}
}


static stock PaydayPaySalary(playerid, const zones[MAX_GANGS])
{
	new const faction = g_player_info[playerid][pi_member];
	new salary = FACTION_SALARY[faction][g_player_info[playerid][pi_rank]];

	SendClientMessage(playerid, COLOR_WARNING, "----============ [ КЛИЕНТ БАНКА SA ] ============----");

	switch(salary)
	{
		case SALARY_NONE:
		{
			if(g_player_info[playerid][pi_job] == 0)
			{
				salary = UNEMPLOYMENT_BENEFIT;
				SendClientMessage(playerid, COLOR_WHITE, "- Пособие по безработице: +%i$", salary);
			}
		}

		case SALARY_GANG_ZONES:
		{
			new const count = zones[faction - TEAM_GROVE];

			salary = count * GANG_ZONE_INCOME;
			SendClientMessage(playerid, TEAM_ZONE_COLORS[faction], "- Ваша банда контролирует %i/%i территорий гетто", count, sizeof g_zone_info);
			SendClientMessage(playerid, TEAM_ZONE_COLORS[faction], "- Ваш личный доход с территорий +%i$", salary);
		}

		default:
			SendClientMessage(playerid, COLOR_WHITE, "- Вы получили зарплату в размере: %i$", salary);
	}


	g_player_info[playerid][pi_bank] += salary;
	AccountUpdateInt(playerid, "Bank", g_player_info[playerid][pi_bank]);
	SendClientMessage(playerid, COLOR_WHITE, "- Текущий баланс в банке: %i$", g_player_info[playerid][pi_bank]);
	SendClientMessage(playerid, COLOR_WARNING, "----==========================================----");
}


// ------------------------------ warnings ------------------------------

static stock PaydayReduceWarns(playerid)
{
	if(g_player_info[playerid][pi_warns_numeric] > 0)
		g_player_info[playerid][pi_warns_numeric]--;


	if(g_player_info[playerid][pi_warns_numeric] != 0)
		return;


	if(g_player_info[playerid][pi_warns] == 0)
		return;


	g_player_info[playerid][pi_warns] = 0;
	SendClientMessage(playerid, COLOR_SUCCESS, "Warn автоматически снят. Поздравляем! | WARN 0/3");
}


// ------------------------------ experience ------------------------------

static stock LevelGiveGift(playerid)
{
	if(g_player_info[playerid][pi_level] < LEVEL_GIFTS[0][lg_level])
	{
		SendClientMessage(playerid, COLOR_NOTICE, "- При достижении уровня %i вы получите подарок!", LEVEL_GIFTS[0][lg_level]);

		return;
	}


	for(new i = 0; i < sizeof LEVEL_GIFTS; i++)
	{
		if(LEVEL_GIFTS[i][lg_level] != g_player_info[playerid][pi_level])
			continue;


		if(GiveInventory(playerid, 1, LEVEL_GIFTS[i][lg_item]))
			SendClientMessage(playerid, COLOR_NOTICE, "- Поздравляем, вы получили ваш подарок!");
		else
		{
			g_player_info[playerid][pi_waiting_gift] = LEVEL_GIFTS[i][lg_item];
			AccountUpdateInt(playerid, "WaitingGift", g_player_info[playerid][pi_waiting_gift]);
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Инвентарь переполнен, нет места для подарка");
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Освободите место, и вы получите подарок в течение минуты");
		}


		if(i + 1 < sizeof LEVEL_GIFTS)
			SendClientMessage(playerid, COLOR_NOTICE, "- При достижении уровня %i вы получите подарок!", LEVEL_GIFTS[i + 1][lg_level]);


		return;
	}
}


// Every minute, until there is a free cell
stock LevelGiveWaitingGift(playerid)
{
	if(g_player_info[playerid][pi_waiting_gift] == 0)
		return;


	if(!GiveInventory(playerid, 1, g_player_info[playerid][pi_waiting_gift]))
		return;


	g_player_info[playerid][pi_waiting_gift] = 0;
	InventorySavePlayer(playerid); // together with the gift, or it is given again after a crash
	AccountUpdateInt(playerid, "WaitingGift", 0);
	SendClientMessage(playerid, COLOR_NOTICE, "- Поздравляем, вы получили ваш подарок!");
}


// The answer comes to OnReferRewardLoaded, it sets pi_refer_id to -1. 0 - nobody has invited the player
static stock ReferAskReward(playerid)
{
	new query[108];

	format(query, sizeof query, "SELECT * FROM `"TBL_MEMBERS"` WHERE `member_id` = '%i'", g_player_info[playerid][pi_refer_id]);
	mysql_tquery(
		g_sql,
		query,
		"OnReferRewardLoaded",
		"iiiiii",
		g_player_info[playerid][pi_id],
		playerid,
		g_player_info[playerid][pi_refer_id],
		REFER_REWARD,
		REFER_REWARD,
		_:SessionGet(playerid)
	);
}


static stock PaydayGiveExp(playerid)
{
	if(SessionGetMinutes(playerid) < PAYDAY_SESSION_MINUTES && g_player_info[playerid][pi_level] > PAYDAY_NEWBIE_LEVEL)
	{
		GameTextForPlayer(playerid, "~r~PayDay", 5000, 1);
		SendClientMessage(playerid, COLOR_DANGER, "Вы не получаете EXP");
		SendClientMessage(playerid, COLOR_DANGER, "(( Время сеанса слишком мало для получения PayDay ))");

		return;
	}


	GameTextForPlayer(playerid, "~y~PayDay", 5000, 1);

	if(g_player_info[playerid][pi_exp] >= LevelGetNeededExp(g_player_info[playerid][pi_level]))
	{
		g_player_info[playerid][pi_level]++;
		g_player_info[playerid][pi_exp] = 0;
	}


	g_player_info[playerid][pi_exp]++;

	if(g_player_info[playerid][pi_level] < 2)
		return;


	if(g_player_info[playerid][pi_exp] != 1)
		return;


	SendClientMessage(playerid, COLOR_SUCCESS, "Поздравляем, уровень персонажа повысился");
	SetPlayerScore(playerid, g_player_info[playerid][pi_level]);

	if(g_player_info[playerid][pi_level] >= REFER_REWARD_LEVEL && g_player_info[playerid][pi_refer_id] > 0)
		ReferAskReward(playerid);


	LevelGiveGift(playerid);
}


stock PaydayStart()
{
	new zones[MAX_GANGS];

	PaydayCountZones(zones);

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(!(-1 <= g_player_info[i][pi_afk] <= PAYDAY_AFK_MAX))
		{
			SendClientMessage(i, COLOR_DANGER, "Вам не начислен EXP, так как вы были АФК");
			continue;
		}


		PaydayPaySalary(i, zones);
		PaydayReduceWarns(i);
		PaydayGiveExp(i);
	}
}
