#if defined _economy_payday_included
	#endinput
#endif
#define _economy_payday_included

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

enum LevelGiftEnum
{
	levelGiftLevel,
	levelGiftItem
};

static const LEVEL_GIFTS[][LevelGiftEnum] =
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

static g_WaitingGift[MAX_PLAYERS]; // the item that did not fit into the inventory, 0 - none

hook OnPlayerConnect(playerid)
{
	g_WaitingGift[playerid] = 0;
	return 1;
}

stock Level_GetNeededExp(level)
{
	return (level + 1) * g_Levelexp;
}

stock Session_GetMinutes(playerid)
{
	return (g_Unix - g_PlayerInfo[playerid][pLoginDate]) / 60;
}

// ------------------------------ money ------------------------------

static stock Payday_CountZones(zones[MAX_GANGS])
{
	for(new i; i < sizeof(g_ZoneInfo); i++)
	{
		new const gang = g_ZoneInfo[i][zTeam] - TEAM_GROVE;
		if(!(0 <= gang < MAX_GANGS)) continue;
		g_FactionInfo[g_ZoneInfo[i][zTeam]][fTreasury] += GANG_ZONE_INCOME;
		zones[gang]++;
	}
}

static stock Payday_PaySalary(playerid, const zones[MAX_GANGS])
{
	new const faction = g_PlayerInfo[playerid][pMember];
	new salary = FACTION_SALARY[faction][g_PlayerInfo[playerid][pRank]];

	SendClientMessage(playerid, COLOR_WARNING, "----============ [ КЛИЕНТ БАНКА SA ] ============----");
	switch(salary)
	{
		case SALARY_NONE:
		{
			if(g_PlayerInfo[playerid][pJob] == 0)
			{
				salary = UNEMPLOYMENT_BENEFIT;
				SendClientMessage(playerid, COLOR_WHITE, "- Пособие по безработице: +%i$", salary);
			}
		}
		case SALARY_GANG_ZONES:
		{
			new const count = zones[faction - TEAM_GROVE];
			salary = count * GANG_ZONE_INCOME;
			SendClientMessage(playerid, TEAM_ZONE_COLORS[faction], "- Ваша банда контролирует %i/%i территории Гетто", count, sizeof(g_ZoneInfo));
			SendClientMessage(playerid, TEAM_ZONE_COLORS[faction], "- Ваш личный доход с территорий +%i$", salary);
		}
		default: SendClientMessage(playerid, COLOR_WHITE, "- Вы получили зарплату в размере: %i$", salary);
	}
	g_PlayerInfo[playerid][pBank] += salary;
	SendClientMessage(playerid, COLOR_WHITE, "- Текущий баланс в банке: %i$", g_PlayerInfo[playerid][pBank]);
	SendClientMessage(playerid, COLOR_WARNING, "----==========================================----");
}

// ------------------------------ warnings ------------------------------

static stock Payday_ReduceWarns(playerid)
{
	if(g_PlayerInfo[playerid][pWarnsNumeric] > 0) g_PlayerInfo[playerid][pWarnsNumeric]--;
	if(g_PlayerInfo[playerid][pWarnsNumeric] != 0 || g_PlayerInfo[playerid][pWarns] == 0) return;
	g_PlayerInfo[playerid][pWarns] = 0;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Warn автоматически снят. Поздравляем! | WARN 0/3");
}

// ------------------------------ experience ------------------------------

static stock Level_GiveGift(playerid)
{
	if(g_PlayerInfo[playerid][pLevel] < LEVEL_GIFTS[0][levelGiftLevel])
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_2, "- При достижении уровня %i, вы получите подарок!", LEVEL_GIFTS[0][levelGiftLevel]);
		return;
	}
	for(new i; i < sizeof(LEVEL_GIFTS); i++)
	{
		if(LEVEL_GIFTS[i][levelGiftLevel] != g_PlayerInfo[playerid][pLevel]) continue;
		if(GiveInventory(playerid, 1, LEVEL_GIFTS[i][levelGiftItem])) SendClientMessage(playerid, COLOR_NEON_STAGE_2, "- Поздравляем, вы получили ваш подарок!");
		else
		{
			g_WaitingGift[playerid] = LEVEL_GIFTS[i][levelGiftItem];
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Инвентарь переполнен, нет места для подарка");
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Освободите место, не выходя из игры, и вы получите подарок в течение минуты");
		}
		if(i + 1 < sizeof(LEVEL_GIFTS)) SendClientMessage(playerid, COLOR_NEON_STAGE_2, "- При достижении уровня %i, вы получите подарок!", LEVEL_GIFTS[i + 1][levelGiftLevel]);
		return;
	}
}

// Every minute, until there is a free cell
stock Level_GiveWaitingGift(playerid)
{
	if(g_WaitingGift[playerid] == 0 || !GiveInventory(playerid, 1, g_WaitingGift[playerid])) return;
	g_WaitingGift[playerid] = 0;
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "- Поздравляем, вы получили ваш подарок!");
}

// The answer comes to PlayerGiveGifts, it sets pRefer_ID to -1. 0 - nobody has invited the player
static stock Refer_AskReward(playerid)
{
	new query[100];
	format(query, sizeof(query), "SELECT * FROM members WHERE member_id=%i", g_PlayerInfo[playerid][pRefer_ID]);
	mysql_tquery(g_SQL, query, "PlayerGiveGifts", "iiiiii", g_PlayerInfo[playerid][pID], playerid, g_PlayerInfo[playerid][pRefer_ID], REFER_REWARD, REFER_REWARD, _:Session_Get(playerid));
}

static stock Payday_GiveExp(playerid)
{
	if(Session_GetMinutes(playerid) < PAYDAY_SESSION_MINUTES && g_PlayerInfo[playerid][pLevel] > PAYDAY_NEWBIE_LEVEL)
	{
		GameTextForPlayer(playerid, "~r~PayDay", 5000, 1);
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы не получаете exp");
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "(( Время сеанса в игре очень мал для получения PayDay. ))");
		return;
	}

	GameTextForPlayer(playerid, "~y~PayDay", 5000, 1);
	if(g_PlayerInfo[playerid][pExp] >= Level_GetNeededExp(g_PlayerInfo[playerid][pLevel]))
	{
		g_PlayerInfo[playerid][pLevel]++;
		g_PlayerInfo[playerid][pExp] = 0;
	}
	g_PlayerInfo[playerid][pExp]++;
	if(g_PlayerInfo[playerid][pLevel] < 2 || g_PlayerInfo[playerid][pExp] != 1) return;

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Поздравляем, Уровень персонажа повысился");
	SetPlayerScore(playerid, g_PlayerInfo[playerid][pLevel]);
	if(g_PlayerInfo[playerid][pLevel] >= REFER_REWARD_LEVEL && g_PlayerInfo[playerid][pRefer_ID] > 0) Refer_AskReward(playerid);
	Level_GiveGift(playerid);
}

stock Payday_Start()
{
	new zones[MAX_GANGS];
	Payday_CountZones(zones);
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline]) continue;
		if(!(-1 <= g_PlayerInfo[i][pAFK] <= PAYDAY_AFK_MAX))
		{
			SendClientMessage(i, COLOR_NEON_STAGE_3, "Вам не зачислились Exp, так как вы стояли АФК");
			continue;
		}
		Payday_PaySalary(i, zones);
		Payday_ReduceWarns(i);
		Payday_GiveExp(i);
	}
}
