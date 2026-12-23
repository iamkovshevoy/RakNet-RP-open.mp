#if defined _jobs_farm_included
	#endinput
#endif
#define _jobs_farm_included

// Plants: sowing, growing, gathering and stealing.

forward STOLENTIMER_FARM(playerid,time);// Timer

// What a plant is, type_used of its seed
#define PLANT_BUSH					1
#define PLANT_TREE					2
#define PLANT_WHEAT					5

#define PLANT_INSECTS				18698

// The care a plant needs before it is ripe. A stage has a new model of the plant, or puts flowers on it instead.
enum PlantStageEnum
{
	psKind,
	psStage,
	psWait, // seconds to the next stage
	psModel, // 0 - the old one stays
	psExtra, // insects or flowers
	Float:psExtraZ
}

static const PLANT_STAGES[][PlantStageEnum] =
{
	{PLANT_BUSH, 1, 100, 757, 0, 0.0}, // watering
	{PLANT_BUSH, 2, 100, 759, PLANT_INSECTS, 0.0},
	{PLANT_BUSH, 3, 100, 0, 753, 0.0},
	{PLANT_TREE, 1, 50, 681, 0, 0.0}, // fertilizer
	{PLANT_TREE, 2, 50, 882, 0, 0.0}, // watering
	{PLANT_TREE, 3, 50, 657, PLANT_INSECTS, 0.0},
	{PLANT_TREE, 4, 50, 0, 754, 2.0}
};

static stock Plant_AnimateGround(playerid)
{
	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);
}

static stock Plant_AnimateHands(playerid)
{
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}

static stock Plant_PaintLeaves(objectid, index)
{
	SetDynamicObjectMaterial(objectid, index, 825, "gta_proc_bigbush", "veg_bush4", 0xFFB4C557);
}

static stock Plant_PaintTrunk(objectid)
{
	SetDynamicObjectMaterial(objectid, 0, 8136, "vgsbikeschool", "gravelground128", 0xFF786057);
}

// Moves the plant to the next stage, row is the one of PLANT_STAGES
static stock Plant_Grow(playerid, id, row)
{
	new worldId = g_PlayerInfo[playerid][pVirtualWorld], interiorId = g_PlayerInfo[playerid][pInterior];
	new Float:x = g_DGunCoords[id][0], Float:y = g_DGunCoords[id][1], Float:z = g_DGunCoords[id][2], Float:angle = g_DGunCoords[id][3];
	new model = PLANT_STAGES[row][psModel], extra = PLANT_STAGES[row][psExtra];

	g_DGunExpireTime[id] = g_Unix + PLANT_STAGES[row][psWait];
	g_DGunAmmo[id]++;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	if(model != 0)
	{
		DestroyDynamicObject(g_DGunObjectId[id]);
		g_DGunObjectId[id] = CreateDynamicObject(model, x, y, z - 1, 0.0, 0.0, angle, worldId, interiorId, -1, 200.0, 200.0);
		if(PLANT_STAGES[row][psKind] == PLANT_TREE) Plant_PaintTrunk(g_DGunObjectId[id]);
		else Plant_PaintLeaves(g_DGunObjectId[id], 0);
		if(model != 757) Plant_PaintLeaves(g_DGunObjectId[id], 1); // the young bush has one texture
		Plant_AnimateGround(playerid);
	}
	else
	{
		DestroyDynamicObject(g_DGunObjectId2[id]); // the insects
		Plant_AnimateHands(playerid);
	}
	if(extra == 0) return;

	new Float:distance = (extra == PLANT_INSECTS) ? 20.0 : 10.0;
	g_DGunObjectId2[id] = CreateDynamicObject(extra, x, y, z + PLANT_STAGES[row][psExtraZ], 0.0, 0.0, angle, worldId, interiorId, -1, distance, distance);
	if(extra != PLANT_INSECTS) SetDynamicObjectMaterial(g_DGunObjectId2[id], 0, 2895, "law_coffinfl", "hot_flowers1", COLOR_WHITE);
}

static stock bool:Plant_IsRipe(kind, stage)
{
	switch(kind)
	{
		case PLANT_BUSH: return stage == 4;
		case PLANT_TREE: return stage == 5 || stage == 6; // the fruit, then the wood
		case PLANT_WHEAT: return stage == 1;
	}
	return false;
}

// Gives the harvest of a ripe plant; a tree without fruit dries, the others are gone. Returns 0 if there is no space for it.
static stock Plant_Harvest(playerid, areaid)
{
	new id = g_AreaId[areaid], kind = ITEM_INFO[g_DGunItemId[id]][type_used], stage = g_DGunAmmo[id];
	new item = ITEM_INFO[g_DGunItemId[id]][gun_id], amount = 1;
	if(kind == PLANT_BUSH) amount = 4;
	else if(kind == PLANT_WHEAT) amount = 2;
	else if(stage == 6) item = D_WOODEN;

	if(GiveHandsEx(playerid, amount, item) == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");
		return 0;
	}
	ShowMessageTD(playerid, "+", 1, item, amount);
	if(kind == PLANT_WHEAT) Plant_AnimateGround(playerid);
	else Plant_AnimateHands(playerid);
	if(kind == PLANT_TREE) PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);

	if(kind == PLANT_BUSH || kind == PLANT_TREE && stage == 5) DestroyDynamicObject(g_DGunObjectId2[id]); // the flowers
	if(kind == PLANT_TREE && stage == 5)
	{
		g_DGunAmmo[id] = 6;
		Plant_PaintTrunk(g_DGunObjectId[id]);
		SetDynamicObjectMaterial(g_DGunObjectId[id], 1, 1692, "moregenroofstuff", "airvent_shadowT_gz", 0xFF786057);
		return 1;
	}
	DGun_Remove(areaid, id);
	return 1;
}

static stock bool:Plant_CanSow(playerid, item)
{
	new os = g_PlayerAreaID[playerid];
	if(os != -1)
	{
		if(GetPVarInt(playerid, "freezeid") > 0) return false;
		if(g_AreaType[os] == D_GUN_AREA_TYPE_14) return false; // another plant is here
	}
	if(os == -1 || g_AreaType[os] != D_GUN_AREA_TYPE_13) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться на ферме");
	else if(g_BusinessInfo[g_AreaId[os]][bLocked] == 1 || g_BusinessInfo[g_AreaId[os]][bOwned] == -1) SendClientMessage(playerid, COLOR_WARNING, "[!] Поля закрыты для посева");
	else if(g_DGunCount >= MAX_DGUNS) SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Объекты]");
	else if(ITEM_INFO[item][gun_damage] != 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ещё не научились выращивать это растение");
	else return true;
	return false;
}

static stock Plant_CreateSprout(kind, Float:x, Float:y, Float:z, Float:angle, world, interior)
{
	new object;
	if(kind == PLANT_WHEAT)
	{
		object = CreateDynamicObject(759, x, y, z, 0.0, 180.0, angle, world, interior, -1, 200.0, 200.0);
		SetDynamicObjectMaterial(object, 0, 14674, "civic02cj", "kb_balcony_ferns", 0xFFFCE190);
		SetDynamicObjectMaterial(object, 1, 14674, "civic02cj", "kb_balcony_ferns", 0xFFFCE190);
	}
	else
	{
		object = CreateDynamicObject(kind == PLANT_BUSH ? 754 : 679, x, y, z - 1, 0.0, 0.0, angle, world, interior, -1, 200.0, 200.0);
		SetDynamicObjectMaterial(object, 0, 825, "gta_proc_bigbush", "veg_bush4", 0xFFB4C557);
	}
	return object;
}

// A plant grows out of a seed: a bush, a tree or wheat. Returns 1 if the seed was used.
stock Plant_Seed(playerid, item)
{
	new kind = ITEM_INFO[item][type_used];
	if(kind != PLANT_BUSH && kind != PLANT_TREE && kind != PLANT_WHEAT || !Plant_CanSow(playerid, item)) return 0;

	new Float:x, Float:y, Float:z, Float:angle = RANDOM_ROTATION[random(sizeof(RANDOM_ROTATION))];
	new interior = g_PlayerInfo[playerid][pInterior], world = g_PlayerInfo[playerid][pVirtualWorld];
	GetPlayerPos(playerid, x, y, z);

	new area = CreateDynamicSphere(x, y, z, 3.0, world, interior);
	if(area >= MAX_AREAS)
	{
		DestroyDynamicArea(area);
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Стример]");
		return 0;
	}

	new id = g_DGunId[g_DGunCount]; // the next free index
	g_DGunId[g_DGunCount++] = 0;
	g_AreaType[area] = D_GUN_AREA_TYPE_14;
	g_AreaId[area] = id;

	g_DGunOwnerId[id] = g_PlayerInfo[playerid][pID];
	g_DGunNumberId[id] = g_PlayerInfo[playerid][pPhoneNumber];
	g_DGunAmmo[id] = 1;
	g_DGunType[id] = 2;
	g_DGunItemId[id] = item;
	g_DGunExpireTime[id] = g_Unix + (kind == PLANT_WHEAT ? 600 : 300);
	g_DGunCoords[id][0] = x;
	g_DGunCoords[id][1] = y;
	g_DGunCoords[id][2] = z;
	g_DGunCoords[id][3] = angle;
	g_DGunObjectId[id] = Plant_CreateSprout(kind, x, y, z, angle, world, interior);
	Streamer_Update(playerid); // to see it at once

	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	return 1;
}

// Takes care of the plant near the player, or gathers it if it is ripe
stock DGun_Plant(playerid)
{
	if(g_FloodDropPick[playerid] == g_Unix) return 0;
	g_FloodDropPick[playerid] = g_Unix;

	new areaid = g_PlayerAreaID[playerid];
	if(areaid == -1) return 1;
	new id = g_AreaId[areaid];
	if(g_DGunType[id] != 2) return 1;
	if(g_Unix < g_DGunExpireTime[id]) return 0;

	new kind = ITEM_INFO[g_DGunItemId[id]][type_used], stage = g_DGunAmmo[id];
	for(new row; row < sizeof(PLANT_STAGES); row++)
	{
		if(PLANT_STAGES[row][psKind] != kind || PLANT_STAGES[row][psStage] != stage) continue;
		Plant_Grow(playerid, id, row);
		return 1;
	}
	if(!Plant_IsRipe(kind, stage)) return 1;
	if(g_DGunOwnerId[id] == g_PlayerInfo[playerid][pID]) return Plant_Harvest(playerid, areaid);
	Dialog_Open(playerid, Dialog:FarmSteal, DIALOG_STYLE_MSGBOX, "Воровство", "Вы уверены что хотите украсть это?\nПолиция будет искать вас!", "Выбрать", "Отмена");
	return 1;
}

// The theft is over: gathers the plant of another player. Returns 1 if it was gathered.
stock DGun_PlantFinish(playerid)
{
	new areaid = g_PlayerAreaID[playerid];
	if(areaid == -1 || GetPlayerState(playerid) != PLAYER_STATE_ONFOOT || g_AreaType[areaid] != D_GUN_AREA_TYPE_14) return 0;

	new id = g_AreaId[areaid];
	if(g_DGunType[id] != 2 || g_Unix < g_DGunExpireTime[id]) return 0;
	if(!Plant_IsRipe(ITEM_INFO[g_DGunItemId[id]][type_used], g_DGunAmmo[id])) return 0;
	return Plant_Harvest(playerid, areaid);
}

stock stolen_object_farm(playerid,time)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;
	
	Timer_Stop(g_StolenTimerFarm[playerid]);
	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0,1);
	g_StolenTimerFarm[playerid] = SetTimerEx("STOLENTIMER_FARM", 2000, true, "ii", playerid,g_Unix + time);
	return 1;
}

static stock bool:Theft_IsAtPlant(playerid)
{
	new const areaid = g_PlayerAreaID[playerid];
	return areaid != -1 && g_AreaType[areaid] == D_GUN_AREA_TYPE_14 && g_DGunType[g_AreaId[areaid]] == 2;
}

public STOLENTIMER_FARM(playerid, time)
{
	new const bool:atPlant = Theft_IsAtPlant(playerid);
	if(atPlant && g_Unix < time)
	{
		PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
		ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
		return 1;
	}
	if(atPlant && DGun_PlantFinish(playerid))
	{
		if(g_PlayerInfo[playerid][pInterior] == 0) DGun_Object(737, g_PlayerInfo[playerid][pID], 1, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2], g_PlayerInfo[playerid][pInterior], g_PlayerInfo[playerid][pVirtualWorld]); // the evidence
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
		SetPlayerChatBubble(playerid, "Что-то украл", COLOR_NEON_STAGE_3, RADIUS_TAG, 10000);
	}
	ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(g_StolenTimerFarm[playerid]);
	return 1;
}
