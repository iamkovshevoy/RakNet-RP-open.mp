#if defined _inventory_inventory_ground_included
	#endinput
#endif
#define _inventory_inventory_ground_included

// Items lying on the ground: dropping, picking up and stealing.

forward StealItemTimer(playerid, time);

const ITEM_EVIDENCE = 737;
const ITEM_EVIDENCE_TABLET = 740; // the police studies evidence with it
const ITEM_EVIDENCE_CLEANER = 739; // the mafia destroys evidence with it

// Lays the item on the ground. Returns false if the streamer has no place for it.
static stock bool:GroundItemPlace(ownerid, number, item, amount, Float:x, Float:y, Float:z, Float:angle, world, interior)
{
	new areaid = CreateDynamicSphere(x, y, z, 1.5, world, interior);

	if(areaid >= MAX_AREAS)
	{
		DestroyDynamicArea(areaid);

		return false;
	}


	new id = g_ground_item_id[g_ground_item_count]; // the next free index

	g_ground_item_id[g_ground_item_count++] = 0;
	g_area_type[areaid] = AREA_TYPE_ITEM;
	g_area_id[areaid] = id;

	g_ground_item_owner_id[id] = ownerid;
	g_ground_item_number_id[id] = number;
	g_ground_item_item_id[id] = item;
	g_ground_item_ammo[id] = amount;
	g_ground_item_object_id[id] = CreateDynamicObject(
		ITEM_INFO[item][ii_drop_objectid],
		x,
		y,
		z + ITEM_INFO[item][ii_drop_coords_z],
		ITEM_INFO[item][ii_drop_coords_r],
		0.0,
		angle,
		world,
		interior
	);


	return true;
}


// Removes the item, its area and its object: the index is free again.
stock GroundItemRemove(areaid, id)
{
	g_ground_item_id[--g_ground_item_count] = id;
	DestroyDynamicArea(areaid);
	DestroyDynamicObject(g_ground_item_object_id[id]);
	g_area_type[areaid] = g_area_id[areaid] = g_ground_item_item_id[id] = g_ground_item_ammo[id] = g_ground_item_type[id] = g_ground_item_expire_time[id] = 0;
}


// An item that belongs to nobody, the number of evidence is the account of the criminal.
stock GroundItemObject(shop_item, owner_number, value, Float:x, Float:y, Float:z, inter, virt)
{
	if(g_ground_item_count < MAX_GROUND_ITEMS)
		GroundItemPlace(-1, owner_number, shop_item, value, x, y, z, 0.0, virt, inter);

	return 1;
}


static stock bool:GroundItemCanDrop(playerid)
{
	if(IsPlayerInAnyVehicle(playerid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы находитесь в транспорте");

	else if(g_ground_item_count >= MAX_GROUND_ITEMS)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Объекты]");

	else
		return g_player_info[playerid][pi_cuffed] != 1 && g_player_info[playerid][pi_rope] != 1;

	return false;
}


// Lays the item in front of the player
stock bool:GroundItemDrop(playerid, item, amount)
{
	new
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	x += 0.8 * floatsin(-angle, degrees);
	y += 0.8 * floatcos(-angle, degrees);

	if(!GroundItemPlace(g_player_info[playerid][pi_id], g_player_info[playerid][pi_phone_number], item, amount, x, y, z, angle, g_player_info[playerid][pi_virtual_world], g_player_info[playerid][pi_interior]))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Стример]");

		return false;
	}


	Streamer_Update(playerid); // to see it at once


	return true;
}


stock GroundItemDropInventory(playerid)
{
	new id = g_id_slot[playerid];

	if(g_flood_drop_pick[playerid] == g_unix)
		return 1;


	if(id == -1)
		return 1;


	if(!GroundItemCanDrop(playerid))
		return 1;


	g_flood_drop_pick[playerid] = g_unix;

	new
		list = g_old_list[playerid],
		cell = id - INV_TD_FIRST_SLOT;

	if(!GroundItemDrop(playerid, g_inventory_slot_object[playerid][list][isl_item][cell], g_inventory_slot_object[playerid][list][isl_amount][cell]))
		return 1;


	InventorySetCell(playerid, list, cell, 0, 0);
	UpdateInventorySlot(playerid, 0, id, list);
	g_id_slot[playerid] = -1;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	return 1;
}


// type: 0 - the player drops it, 1 - it falls out of the hands
stock GroundItemDropHands(playerid, type)
{
	new item = g_left_inventory[playerid][li_item][1];

	if(g_flood_drop_pick[playerid] == g_unix)
		return 1;


	if(item <= 0)
		return 1;


	if(type == 1 && IsPlayerInAnyVehicle(playerid)) // it does not fall out in a vehicle
		return 1;


	if(!GroundItemCanDrop(playerid))
		return 1;


	g_flood_drop_pick[playerid] = g_unix;

	if(type == 1)
		ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);

	else if(type == 0)
	{
		if(ITEM_INFO[item][ii_hands_type] == 1)
			ApplyAnimationEx(playerid, "CARRY", "putdwn", 6.1, 0, 0, 0, 0, 0, 1);
		else
			ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);
	}


	if(!GroundItemDrop(playerid, item, g_left_inventory[playerid][li_amount][1]))
		return 1;


	if(g_inventory_open[playerid] == 1)
	{
		InventoryFreeSlot(playerid, INV_TD_HANDS);
		PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_AMMO]);
	}


	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGun(playerid);
	g_carry_anim[playerid] = 0;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	g_id_slot[playerid] = -1;


	return 1;
}


// The item goes from the ground to the hands. Returns 0 if there is no space for what was in them.
static stock GroundItemTake(playerid, areaid, id)
{
	if(GiveHandsEx(playerid, g_ground_item_ammo[id], g_ground_item_item_id[id]) == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return 0;
	}


	ShowMessageTd(playerid, "+", 1, g_ground_item_item_id[id], g_ground_item_ammo[id]);
	GroundItemRemove(areaid, id);


	return 1;
}


// The police studies evidence, the mafia destroys it, the others call the police.
static stock EvidenceOnFound(playerid)
{
	new hands = g_left_inventory[playerid][li_item][1];

	if(IsLawFaction(playerid))
	{
		if(hands != ITEM_EVIDENCE_TABLET)
			SendClientMessage(playerid, COLOR_WARNING, "[!] [Улики] Чтобы изучить улики, вам нужен КПК");
		else
			Dialog_Open(playerid, Dialog:EvidenceStudy, DIALOG_STYLE_MSGBOX, "Улики", "Вы нашли улики!\nХотите изучить их?", "Ок", "Отмена");
	}

	else if(17 <= g_player_info[playerid][pi_member] <= 20)
	{
		if(hands != ITEM_EVIDENCE_CLEANER)
			SendClientMessage(playerid, COLOR_WARNING, "[!] [Улики] Чтобы уничтожить улики, вам нужен кейс чистильщика");
		else
			Dialog_Open(playerid, Dialog:EvidenceClean, DIALOG_STYLE_MSGBOX, "Улики", "Вы нашли улики!\nХотите уничтожить их?", "Ок", "Отмена");
	}

	else
		Dialog_Open(playerid, Dialog:EvidenceReport, DIALOG_STYLE_MSGBOX, "Улики", "Вы нашли улики!\nХотите вызвать полицию?", "Ок", "Отмена");
}


// Picks up what lies near: the police takes the things of others, for the rest it is a theft.
stock GroundItemPick(playerid)
{
	if(g_flood_drop_pick[playerid] == g_unix)
		return 0;


	g_flood_drop_pick[playerid] = g_unix;

	new areaid = g_player_area_id[playerid];

	if(areaid == -1)
		return 0;


	if(g_area_type[areaid] != AREA_TYPE_ITEM)
		return 0;


	new id = g_area_id[areaid];

	if(g_ground_item_type[id] != 0)
		return 0;


	if(g_ground_item_owner_id[id] != g_player_info[playerid][pi_id])
	{
		if(g_ground_item_item_id[id] == ITEM_EVIDENCE)
		{
			EvidenceOnFound(playerid);

			return 0;
		}


		if(!IsLawFaction(playerid))
		{
			Dialog_Open(
				playerid,
				Dialog:ItemSteal,
				DIALOG_STYLE_MSGBOX,
				"Воровство",
				"Вы уверены, что хотите украсть это?\nПолиция будет искать вас!",
				"Выбрать",
				"Отмена"
			);

			return 0;
		}
	}


	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0, 1);


	return GroundItemTake(playerid, areaid, id);
}


stock StealItemStart(playerid, time)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return 1;


	g_flood_enter_exit[playerid] = g_unix + 2;

	TimerStop(g_steal_timer[playerid]);
	ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);
	g_steal_timer[playerid] = SetTimerEx("StealItemTimer", 2000, true, "ii", playerid, g_unix + time);


	return 1;
}


static stock TheftStop(playerid)
{
	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(g_steal_timer[playerid]);
}


static stock TheftTakeItem(playerid, areaid, id)
{
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);

	if(!GroundItemTake(playerid, areaid, id))
		return;


	// evidence for the police
	if(g_player_info[playerid][pi_interior] == 0)
	{
		GroundItemObject(
			ITEM_EVIDENCE,
			g_player_info[playerid][pi_id],
			1,
			g_old_pos[playerid][0],
			g_old_pos[playerid][1],
			g_old_pos[playerid][2],
			g_player_info[playerid][pi_interior],
			g_player_info[playerid][pi_virtual_world]
		);
	}


	SetPlayerChatBubble(playerid, "что-то украл(а)", COLOR_DANGER, RADIUS_TAG, 10000);
}


public StealItemTimer(playerid, time)
{
	new areaid = g_player_area_id[playerid];

	if(areaid != -1 && g_area_type[areaid] == AREA_TYPE_ITEM && g_ground_item_type[g_area_id[areaid]] == 0)
	{
		if(g_unix < time)
		{
			PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
			ApplyAnimationEx(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0, 1);

			return 1;
		}


		TheftTakeItem(playerid, areaid, g_area_id[areaid]);
	}


	TheftStop(playerid);


	return 1;
}
