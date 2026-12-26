#if defined _jobs_loader_included
	#endinput
#endif
#define _jobs_loader_included

// Work on foot: a missed and a successful press of the asked key.

const LEN_JOB_ANIM_LIB = 12;
const LEN_JOB_ANIM_NAME = 16;

const JOB_STEPS = 5; // right answers before the player gets something
const JOB_LOOT_SIZE = 14;

static enum E_FOOT_JOB
{
	fj_loot[JOB_LOOT_SIZE], // each is equally likely, repeated to make it more frequent
	fj_loot_count,
	fj_stock, // the warehouse where the goods come from, they are given to the hands; -1 - none, to the inventory
	fj_anim_lib[LEN_JOB_ANIM_LIB],
	fj_anim_name[LEN_JOB_ANIM_NAME],
	Float:fj_anim_delta
}

static const FOOT_JOBS[MAX_FOOT_JOBS][E_FOOT_JOB] =
{
	{{ITEM_WOODEN, ITEM_WOODEN, 33, ITEM_WOODEN, ITEM_WOODEN, 34, ITEM_WOODEN, ITEM_WOODEN, 177, ITEM_WOODEN, ITEM_WOODEN, 195, ITEM_WOODEN, ITEM_WOODEN}, 14, -1, "CHAINSAW", "weapon_csaw", 4.0},
	{{ITEM_ROCK, ITEM_ROCK, 33, ITEM_ROCK, ITEM_ROCK, 34, ITEM_ROCK, ITEM_ROCK, 177, ITEM_ROCK, ITEM_ROCK, 195, ITEM_ROCK, ITEM_ROCK}, 14, -1, "BASEBALL", "Bat_4", 4.0},
	{{35, 35, 33, 35, 35, 34, 35, 35, 177, 35, 35, 195, 35, 35}, 14, -1, "INT_SHOP", "shop_cashier", 4.0},
	{{599, 600, 601, 602, 603, 604, ITEM_ARMOUR_VEST, 0, 0, 0, 0, 0, 0, 0}, 7, STOCK_BARGE_WEAPONS, "INT_HOUSE", "wash_up", 4.1},
	{{605, 606, 607, 608, 609, 610, ITEM_ARMOUR_PLATES, 0, 0, 0, 0, 0, 0, 0}, 7, STOCK_WEAPON_PARTS, "INT_HOUSE", "wash_up", 4.1}
};

// -1 - the player does not work on foot
static stock JobGetOnFoot(playerid)
{
	for(new i = 0; i < MAX_FOOT_JOBS; i++)
	{
		if(g_player_unofficial_job[playerid][i])
			return i;
	}

	return -1;
}


stock bool:JobIsOnFoot(playerid)
{
	return JobGetOnFoot(playerid) != -1;
}


// Leaves the job, the key that was asked is not waited for any more
stock JobClearOnFoot(playerid)
{
	for(new i = 0; i < MAX_FOOT_JOBS; i++)
		g_player_unofficial_job[playerid][i] = false;


	g_player_job_count[playerid] = g_player_enter_check[playerid] = g_player_job_key[playerid] = 0;
}


// Says it to the player when there is nothing to carry
stock bool:JobIsStockEmpty(playerid)
{
	if(g_player_unofficial_job[playerid][FOOT_JOB_BARGE] && g_loading_stock[STOCK_BARGE_WEAPONS] < 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Баржа пуста, завоз каждые 15 минут");

		return true;
	}


	if(g_player_unofficial_job[playerid][FOOT_JOB_ARMS] && g_loading_stock[STOCK_WEAPON_PARTS] < 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Склад пуст, ждите, пока дальнобойщик завезёт детали");

		return true;
	}


	return false;
}


static stock JobSetCheckpoint(playerid, const Float:points[][3], count, Float:size)
{
	new const i = random(count);

	SetPlayerCheckpoint(playerid, points[i][0], points[i][1], points[i][2], size);
}


// Marks a random place of the job
stock JobNextPoint(playerid, job, Float:size)
{
	switch(job)
	{
		case FOOT_JOB_SAWMILL:
			JobSetCheckpoint(playerid, JOB_SAWMILL_POINTS, sizeof JOB_SAWMILL_POINTS, size);

		case FOOT_JOB_MINE:
			JobSetCheckpoint(playerid, JOB_MINE_POINTS, sizeof JOB_MINE_POINTS, size);

		case FOOT_JOB_FACTORY, FOOT_JOB_ARMS:
			JobSetCheckpoint(playerid, JOB_FACTORY_POINTS, sizeof JOB_FACTORY_POINTS, size);

		case FOOT_JOB_BARGE:
			JobSetCheckpoint(playerid, JOB_BARGE_POINTS, sizeof JOB_BARGE_POINTS, size);
	}
}


// The work at this place is over, well or not
static stock JobFinishPoint(playerid, const text[])
{
	g_player_job_count[playerid] = g_player_enter_check[playerid] = g_player_job_key[playerid] = 0;
	GameTextForPlayer(playerid, text, 3000, 4);
	DisablePlayerCheckpoint(playerid);
	JobNextPoint(playerid, JobGetOnFoot(playerid), 1.0);
}


static stock JobGetLootAmount(item)
{
	switch(item)
	{
		case ITEM_WOODEN, ITEM_ROCK, 33, 34, 35:
			return 1 + random(3);

		case ITEM_ARMOUR_VEST:
			return 5 + random(95);
	}

	return 1;
}


static stock JobGiveLoot(playerid, job)
{
	new const
		item = FOOT_JOBS[job][fj_loot][random(FOOT_JOBS[job][fj_loot_count])],
		stock_index = FOOT_JOBS[job][fj_stock];
	new const amount = JobGetLootAmount(item);

	if(!(stock_index == -1 ? InventoryGiveToPile(playerid, amount, item) : GiveHandsEx(playerid, amount, item)))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return;
	}


	ShowMessageTd(playerid, "+", 1, item, amount);

	if(stock_index != -1)
		StockChange(stock_index, -1);
}


static stock JobAskKey(playerid)
{
	g_player_job_key[playerid] = random(2) + 1;

	if(g_player_job_key[playerid] == 1)
		GameTextForPlayer(playerid, "~w~Press ~r~~k~~CONVERSATION_NO~", 5000, 3);
	else
		GameTextForPlayer(playerid, "~w~Press ~y~~k~~CONVERSATION_YES~", 5000, 3);
}


stock JobOnWrongKey(playerid)
{
	if(!JobIsStockEmpty(playerid))
		JobFinishPoint(playerid, "~r~Bad");
}


stock JobOnRightKey(playerid)
{
	new const job = JobGetOnFoot(playerid);

	if(g_player_job_count[playerid] >= JOB_STEPS)
	{
		if(JobIsStockEmpty(playerid))
			return;


		JobFinishPoint(playerid, "~y~Successfully");

		if(job != -1)
			JobGiveLoot(playerid, job);


		return;
	}


	if(job != -1)
		ApplyAnimationEx(playerid, FOOT_JOBS[job][fj_anim_lib], FOOT_JOBS[job][fj_anim_name], FOOT_JOBS[job][fj_anim_delta], 0, 0, 0, 0, 0, 1);


	g_player_job_count[playerid]++;
	JobAskKey(playerid);
}
