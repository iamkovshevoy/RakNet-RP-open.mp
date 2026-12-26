#if defined _jobs_farm_included
	#endinput
#endif
#define _jobs_farm_included

// Plants: sowing, growing, gathering and stealing.

static const Float:RANDOM_ROTATION[] = {0.0, 32.0, 64.0, 128.0, 256.0};

static g_ground_item_object_id_2[MAX_GROUND_ITEMS];

static Float:g_ground_item_coords[MAX_GROUND_ITEMS][MAX_COORDS_ANGLE];

forward StealHarvestTimer(playerid, time); // Timer

// What a plant is, ii_type_used of its seed
const PLANT_BUSH = 1;
const PLANT_TREE = 2;
const PLANT_WHEAT = 5;

const PLANT_INSECTS = 18698;

// The care a plant needs before it is ripe. A stage has a new model of the plant, or puts flowers on it instead.
static enum E_PLANT_STAGE
{
	ps_kind,
	ps_stage,
	ps_wait, // seconds to the next stage
	ps_model, // 0 - the old one stays
	ps_extra, // insects or flowers
	Float:ps_extra_z
}

static const PLANT_STAGES[][E_PLANT_STAGE] =
{
	{PLANT_BUSH, 1, 100, 757, 0, 0.0}, // watering
	{PLANT_BUSH, 2, 100, 759, PLANT_INSECTS, 0.0},
	{PLANT_BUSH, 3, 100, 0, 753, 0.0},
	{PLANT_TREE, 1, 50, 681, 0, 0.0}, // fertilizer
	{PLANT_TREE, 2, 50, 882, 0, 0.0}, // watering
	{PLANT_TREE, 3, 50, 657, PLANT_INSECTS, 0.0},
	{PLANT_TREE, 4, 50, 0, 754, 2.0}
};

static stock PlantAnimateGround(playerid)
{
	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);
}


static stock PlantAnimateHands(playerid)
{
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}


static stock PlantPaintLeaves(objectid, index)
{
	SetDynamicObjectMaterial(objectid, index, 825, "gta_proc_bigbush", "veg_bush4", 0xFFB4C557);
}


static stock PlantPaintTrunk(objectid)
{
	SetDynamicObjectMaterial(objectid, 0, 8136, "vgsbikeschool", "gravelground128", 0xFF786057);
}


// Moves the plant to the next stage, row is the one of PLANT_STAGES
static stock PlantGrow(playerid, id, row)
{
	new
		world_id = g_player_info[playerid][pi_virtual_world],
		interior_id = g_player_info[playerid][pi_interior];
	new
		Float:x = g_ground_item_coords[id][0],
		Float:y = g_ground_item_coords[id][1],
		Float:z = g_ground_item_coords[id][2],
		Float:angle = g_ground_item_coords[id][3];
	new
		model = PLANT_STAGES[row][ps_model],
		extra = PLANT_STAGES[row][ps_extra];

	g_ground_item_expire_time[id] = g_unix + PLANT_STAGES[row][ps_wait];
	g_ground_item_ammo[id]++;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);

	if(model != 0)
	{
		DestroyDynamicObject(g_ground_item_object_id[id]);
		g_ground_item_object_id[id] = CreateDynamicObject(model, x, y, z - 1, 0.0, 0.0, angle, world_id, interior_id, -1, 200.0, 200.0);

		if(PLANT_STAGES[row][ps_kind] == PLANT_TREE)
			PlantPaintTrunk(g_ground_item_object_id[id]);
		else
			PlantPaintLeaves(g_ground_item_object_id[id], 0);


		if(model != 757) // the young bush has one texture
			PlantPaintLeaves(g_ground_item_object_id[id], 1);


		PlantAnimateGround(playerid);
	}
	else
	{
		DestroyDynamicObject(g_ground_item_object_id_2[id]); // the insects
		PlantAnimateHands(playerid);
	}


	if(extra == 0)
		return;


	new Float:distance = (extra == PLANT_INSECTS) ? 20.0 : 10.0;

	g_ground_item_object_id_2[id] = CreateDynamicObject(
		extra,
		x,
		y,
		z + PLANT_STAGES[row][ps_extra_z],
		0.0,
		0.0,
		angle,
		world_id,
		interior_id,
		-1,
		distance,
		distance
	);

	if(extra != PLANT_INSECTS)
		SetDynamicObjectMaterial(g_ground_item_object_id_2[id], 0, 2895, "law_coffinfl", "hot_flowers1", COLOR_WHITE);
}


static stock bool:PlantIsRipe(kind, stage)
{
	switch(kind)
	{
		case PLANT_BUSH:
			return stage == 4;

		case PLANT_TREE:
			return stage == 5 || stage == 6; // the fruit, then the wood

		case PLANT_WHEAT:
			return stage == 1;
	}

	return false;
}


// Gives the harvest of a ripe plant; a tree without fruit dries, the others are gone. Returns 0 if there is no space for it.
static stock PlantHarvest(playerid, areaid)
{
	new
		id = g_area_id[areaid],
		kind = ITEM_INFO[g_ground_item_item_id[id]][ii_type_used],
		stage = g_ground_item_ammo[id];
	new
		item = ITEM_INFO[g_ground_item_item_id[id]][ii_gun_id],
		amount = 1;

	if(kind == PLANT_BUSH)
		amount = 4;

	else if(kind == PLANT_WHEAT)
		amount = 2;

	else if(stage == 6)
		item = ITEM_WOODEN;


	if(GiveHandsEx(playerid, amount, item) == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return 0;
	}


	ShowMessageTd(playerid, "+", 1, item, amount);

	if(kind == PLANT_WHEAT)
		PlantAnimateGround(playerid);
	else
		PlantAnimateHands(playerid);


	if(kind == PLANT_TREE)
		PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	if(kind == PLANT_BUSH || kind == PLANT_TREE && stage == 5) // the flowers
		DestroyDynamicObject(g_ground_item_object_id_2[id]);


	if(kind == PLANT_TREE && stage == 5)
	{
		g_ground_item_ammo[id] = 6;
		PlantPaintTrunk(g_ground_item_object_id[id]);
		SetDynamicObjectMaterial(g_ground_item_object_id[id], 1, 1692, "moregenroofstuff", "airvent_shadowT_gz", 0xFF786057);

		return 1;
	}


	GroundItemRemove(areaid, id);


	return 1;
}


static stock bool:PlantCanSow(playerid, item)
{
	new os = g_player_area_id[playerid];

	if(os != -1)
	{
		if(g_player_temp[playerid][pt_area_id] > 0)
			return false;


		if(g_area_type[os] == AREA_TYPE_PLANT) // another plant is here
			return false;
	}


	if(os == -1 || g_area_type[os] != AREA_TYPE_FARM_FIELD)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться на ферме");

	else if(g_business_info[g_area_id[os]][bi_locked] == 1 || g_business_info[g_area_id[os]][bi_owned] == -1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Поля закрыты для посева");

	else if(g_ground_item_count >= MAX_GROUND_ITEMS)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Объекты]");

	else if(ITEM_INFO[item][ii_gun_damage] != 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ещё не научились выращивать это растение");

	else
		return true;


	return false;
}


static stock PlantCreateSprout(kind, Float:x, Float:y, Float:z, Float:angle, world, interior)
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


stock PlantIsSeed(item)
{
	new const kind = ITEM_INFO[item][ii_type_used];

	return kind == PLANT_BUSH || kind == PLANT_TREE || kind == PLANT_WHEAT;
}


// A plant grows out of a seed: a bush, a tree or wheat. Returns 1 if the seed was used.
stock PlantSeed(playerid, item)
{
	if(!PlantIsSeed(item))
		return 0;


	if(!PlantCanSow(playerid, item))
		return 0;


	new
		kind = ITEM_INFO[item][ii_type_used],
		Float:x,
		Float:y,
		Float:z,
		Float:angle = RANDOM_ROTATION[random(sizeof RANDOM_ROTATION)];
	new
		interior = g_player_info[playerid][pi_interior],
		world = g_player_info[playerid][pi_virtual_world];

	GetPlayerPos(playerid, x, y, z);

	new area = CreateDynamicSphere(x, y, z, 3.0, world, interior);

	if(area >= MAX_AREAS)
	{
		DestroyDynamicArea(area);
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Стример]");

		return 0;
	}


	new id = g_ground_item_id[g_ground_item_count]; // the next free index

	g_ground_item_id[g_ground_item_count++] = 0;
	g_area_type[area] = AREA_TYPE_PLANT;
	g_area_id[area] = id;

	g_ground_item_owner_id[id] = g_player_info[playerid][pi_id];
	g_ground_item_number_id[id] = g_player_info[playerid][pi_phone_number];
	g_ground_item_ammo[id] = 1;
	g_ground_item_type[id] = 2;
	g_ground_item_item_id[id] = item;
	g_ground_item_expire_time[id] = g_unix + (kind == PLANT_WHEAT ? 600 : 300);
	g_ground_item_coords[id][0] = x;
	g_ground_item_coords[id][1] = y;
	g_ground_item_coords[id][2] = z;
	g_ground_item_coords[id][3] = angle;
	g_ground_item_object_id[id] = PlantCreateSprout(kind, x, y, z, angle, world, interior);
	Streamer_Update(playerid); // to see it at once

	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	return 1;
}


// Takes care of the plant near the player, or gathers it if it is ripe
stock GroundItemPlant(playerid)
{
	if(g_flood_drop_pick[playerid] == g_unix)
		return 0;


	g_flood_drop_pick[playerid] = g_unix;

	new areaid = g_player_area_id[playerid];

	if(areaid == -1)
		return 1;


	new id = g_area_id[areaid];

	if(g_ground_item_type[id] != 2)
		return 1;


	if(g_unix < g_ground_item_expire_time[id])
		return 0;


	new
		kind = ITEM_INFO[g_ground_item_item_id[id]][ii_type_used],
		stage = g_ground_item_ammo[id];

	for(new row = 0; row < sizeof PLANT_STAGES; row++)
	{
		if(PLANT_STAGES[row][ps_kind] != kind)
			continue;


		if(PLANT_STAGES[row][ps_stage] != stage)
			continue;


		PlantGrow(playerid, id, row);


		return 1;
	}


	if(!PlantIsRipe(kind, stage))
		return 1;


	if(g_ground_item_owner_id[id] == g_player_info[playerid][pi_id])
		return PlantHarvest(playerid, areaid);


	Dialog_Open(
		playerid,
		Dialog:FarmSteal,
		DIALOG_STYLE_MSGBOX,
		"Воровство",
		"Вы уверены, что хотите украсть это?\nПолиция будет искать вас!",
		"Выбрать",
		"Отмена"
	);


	return 1;
}


// The theft is over: gathers the plant of another player. Returns 1 if it was gathered.
static stock GroundItemPlantFinish(playerid)
{
	new areaid = g_player_area_id[playerid];

	if(areaid == -1)
		return 0;


	if(GetPlayerState(playerid) != PLAYER_STATE_ONFOOT)
		return 0;


	if(g_area_type[areaid] != AREA_TYPE_PLANT)
		return 0;


	new id = g_area_id[areaid];

	if(g_ground_item_type[id] != 2)
		return 0;


	if(g_unix < g_ground_item_expire_time[id])
		return 0;


	if(!PlantIsRipe(ITEM_INFO[g_ground_item_item_id[id]][ii_type_used], g_ground_item_ammo[id]))
		return 0;


	return PlantHarvest(playerid, areaid);
}


stock StealHarvestStart(playerid, time)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	TimerStop(g_steal_harvest_timer[playerid]);
	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	g_steal_harvest_timer[playerid] = SetTimerEx("StealHarvestTimer", 2000, true, "ii", playerid, g_unix + time);


	return 1;
}


static stock bool:TheftIsAtPlant(playerid)
{
	new const areaid = g_player_area_id[playerid];

	return areaid != -1 && g_area_type[areaid] == AREA_TYPE_PLANT && g_ground_item_type[g_area_id[areaid]] == 2;
}


public StealHarvestTimer(playerid, time)
{
	new const bool:at_plant = TheftIsAtPlant(playerid);

	if(at_plant && g_unix < time)
	{
		PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
		ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);

		return 1;
	}


	if(at_plant && GroundItemPlantFinish(playerid))
	{
		if(g_player_info[playerid][pi_interior] == 0) // the evidence
		{
			GroundItemObject(
				737,
				g_player_info[playerid][pi_id],
				1,
				g_old_pos[playerid][0],
				g_old_pos[playerid][1],
				g_old_pos[playerid][2],
				g_player_info[playerid][pi_interior],
				g_player_info[playerid][pi_virtual_world]
			);
		}


		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
		SetPlayerChatBubble(playerid, "что-то украл(а)", COLOR_DANGER, RADIUS_TAG, 10000);
	}


	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(g_steal_harvest_timer[playerid]);


	return 1;
}
