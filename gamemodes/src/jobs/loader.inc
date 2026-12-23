#if defined _jobs_loader_included
	#endinput
#endif
#define _jobs_loader_included

// Work on foot: a missed and a successful press of the asked key.

const JOB_STEPS = 5; // right answers before the player gets something
const JOB_LOOT_SIZE = 14;

enum FootJobEnum
{
	fjLoot[JOB_LOOT_SIZE], // each is equally likely, repeated to make it more frequent
	fjLootCount,
	fjStock, // the warehouse where the goods come from, they are given to the hands; -1 - none, to the inventory
	fjAnimLib[12],
	fjAnimName[16],
	Float:fjAnimDelta
};

static const FOOT_JOBS[MAX_FOOT_JOBS][FootJobEnum] =
{
	{{D_WOODEN, D_WOODEN, 33, D_WOODEN, D_WOODEN, 34, D_WOODEN, D_WOODEN, 177, D_WOODEN, D_WOODEN, 195, D_WOODEN, D_WOODEN}, 14, -1, "CHAINSAW", "weapon_csaw", 4.0},
	{{D_ROCK, D_ROCK, 33, D_ROCK, D_ROCK, 34, D_ROCK, D_ROCK, 177, D_ROCK, D_ROCK, 195, D_ROCK, D_ROCK}, 14, -1, "BASEBALL", "Bat_4", 4.0},
	{{35, 35, 33, 35, 35, 34, 35, 35, 177, 35, 35, 195, 35, 35}, 14, -1, "INT_SHOP", "shop_cashier", 4.0},
	{{599, 600, 601, 602, 603, 604, ARMOUR, 0, 0, 0, 0, 0, 0, 0}, 7, STOCK_BARGE_WEAPONS, "INT_HOUSE", "wash_up", 4.1},
	{{605, 606, 607, 608, 609, 610, D_ARMOUR_PLATES, 0, 0, 0, 0, 0, 0, 0}, 7, STOCK_WEAPON_PARTS, "INT_HOUSE", "wash_up", 4.1}
};

// -1 - the player does not work on foot
static stock Job_GetOnFoot(playerid)
{
	for(new i; i < MAX_FOOT_JOBS; i++)
	{
		if(g_PlayerUnofficialJob[playerid][i]) return i;
	}
	return -1;
}

stock bool:Job_IsOnFoot(playerid)
{
	return Job_GetOnFoot(playerid) != -1;
}

// Leaves the job, the key that was asked is not waited for any more
stock Job_ClearOnFoot(playerid)
{
	for(new i; i < MAX_FOOT_JOBS; i++) g_PlayerUnofficialJob[playerid][i] = false;
	g_PlayerJobCount[playerid] = g_PlayerEnterCheck[playerid] = g_PlayerJobKey[playerid] = 0;
}

// Says it to the player when there is nothing to carry
stock bool:Job_IsStockEmpty(playerid)
{
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_BARGE] && g_LoadingStock[STOCK_BARGE_WEAPONS] < 1)
	{
		SendClientMessage(playerid,COLOR_WARNING,"[!] Баржа пуста, завоз каждые 15 минут");
		return true;
	}
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_ARMS] && g_LoadingStock[STOCK_WEAPON_PARTS] < 1)
	{
		SendClientMessage(playerid,COLOR_WARNING,"[!] Склад пуст, ждите пока дальнобойщик завезёт детали");
		return true;
	}
	return false;
}

static stock Job_SetCheckpoint(playerid, const Float:points[][3], count, Float:size)
{
	new const i = random(count);
	SetPlayerCheckpoint(playerid, points[i][0], points[i][1], points[i][2], size);
}

// Marks a random place of the job
stock Job_NextPoint(playerid, job, Float:size)
{
	switch(job)
	{
		case FOOT_JOB_SAWMILL: Job_SetCheckpoint(playerid, JOB_SAWMILL_POINTS, sizeof(JOB_SAWMILL_POINTS), size);
		case FOOT_JOB_MINE: Job_SetCheckpoint(playerid, JOB_MINE_POINTS, sizeof(JOB_MINE_POINTS), size);
		case FOOT_JOB_FACTORY, FOOT_JOB_ARMS: Job_SetCheckpoint(playerid, JOB_FACTORY_POINTS, sizeof(JOB_FACTORY_POINTS), size);
		case FOOT_JOB_BARGE: Job_SetCheckpoint(playerid, JOB_BARGE_POINTS, sizeof(JOB_BARGE_POINTS), size);
	}
}

// The work at this place is over, well or not
static stock Job_FinishPoint(playerid, const text[])
{
	g_PlayerJobCount[playerid] = g_PlayerEnterCheck[playerid] = g_PlayerJobKey[playerid] = 0;
	GameTextForPlayer(playerid, text, 3000, 4);
	DisablePlayerCheckpoint(playerid);
	Job_NextPoint(playerid, Job_GetOnFoot(playerid), 1.0);
}

static stock Job_GetLootAmount(item)
{
	switch(item)
	{
		case D_WOODEN, D_ROCK, 33, 34, 35: return 1 + random(3);
		case ARMOUR: return 5 + random(95);
	}
	return 1;
}

static stock Job_GiveLoot(playerid, job)
{
	new const item = FOOT_JOBS[job][fjLoot][random(FOOT_JOBS[job][fjLootCount])], stockIndex = FOOT_JOBS[job][fjStock];
	new const amount = Job_GetLootAmount(item);
	if(!(stockIndex == -1 ? Inventory_GiveToPile(playerid, amount, item) : GiveHandsEx(playerid, amount, item)))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		return;
	}
	ShowMessageTD(playerid, "+", 1, item, amount);
	if(stockIndex != -1) Stock_Change(stockIndex, -1);
}

static stock Job_AskKey(playerid)
{
	g_PlayerJobKey[playerid] = random(2) + 1;
	if(g_PlayerJobKey[playerid] == 1) GameTextForPlayer(playerid, "~w~Press ~r~~k~~CONVERSATION_NO~", 5000, 3);
	else GameTextForPlayer(playerid, "~w~Press ~y~~k~~CONVERSATION_YES~", 5000, 3);
}

stock Job_OnWrongKey(playerid)
{
	if(!Job_IsStockEmpty(playerid)) Job_FinishPoint(playerid, "~r~Bad");
}

stock Job_OnRightKey(playerid)
{
	new const job = Job_GetOnFoot(playerid);
	if(g_PlayerJobCount[playerid] >= JOB_STEPS)
	{
		if(Job_IsStockEmpty(playerid)) return;
		Job_FinishPoint(playerid, "~y~Successfully");
		if(job != -1) Job_GiveLoot(playerid, job);
		return;
	}
	if(job != -1) ApplyAnimation_R(playerid, FOOT_JOBS[job][fjAnimLib], FOOT_JOBS[job][fjAnimName], FOOT_JOBS[job][fjAnimDelta], 0, 0, 0, 0, 0, 1);
	g_PlayerJobCount[playerid]++;
	Job_AskKey(playerid);
}
