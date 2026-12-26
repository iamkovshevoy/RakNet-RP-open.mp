#if defined _inventory_inventory_equip_included
	#endinput
#endif
#define _inventory_inventory_equip_included

// The slots at the left of the inventory window: hands, ammunition, armour, crafting, and the parts of a vehicle.

const LEN_TUNING_TEXT = 48;

const ITEM_GOLF_CLUB = 1;
const ITEM_NIGHTSTICK = 2;
const ITEM_BASEBALL = 3;
const ITEM_SHOVEL = 4;
const ITEM_POOL = 5;
const ITEM_KATANA = 6;
const ITEM_TAZER = 7;
const ITEM_DEAGLE = 8;
const ITEM_MP5 = 9;
const ITEM_SHOT = 10;
const ITEM_AK = 11;
const ITEM_MK = 12;
const ITEM_GUN_GRIP = 24; // - рукоятка для оружия.
const ITEM_GUN_PARTS_MP5 = 26; // - коробка с деталями для мп5.
const ITEM_GUN_PARTS_SHOT = 27; // - коробка с деталями для шотгана.
const ITEM_GUN_PARTS_AK = 28; // - коробка с деталями для ак// - 47.
const ITEM_GUN_PARTS_M4 = 29; // - коробка с деталями для Мк14.
const ITEM_GUN_PARTS_DEAG = 30; // - коробка с деталями для дигла.

enum E_TUNING_SLOT
{
	ts_textdraw,
	CARMODTYPE:ts_type, // the index in vi_components as well
	ts_text[LEN_TUNING_TEXT]
}

stock const TUNING_SLOTS[][E_TUNING_SLOT] =
{
	{INV_TD_GPS, CARMODTYPE_FRONT_BUMPER, "[!] Слот для переднего бампера"},
	{INV_TD_DOCUMENTS, CARMODTYPE_REAR_BUMPER, "[!] Слот для заднего бампера"},
	{INV_TD_PHONE, CARMODTYPE_SIDESKIRT, "[!] Слот для боковых юбок"},
	{INV_TD_MONEY, CARMODTYPE_SPOILER, "[!] Слот для спойлера"},
	{INV_TD_ARMOUR, CARMODTYPE_ROOF, "[!] Слот для воздухозаборника на крыше"},
	{INV_TD_CLOCK, CARMODTYPE_WHEELS, "[!] Слот для колёс"}
};

// They are ready and can not be used for crafting.
static const CRAFTED_ITEMS[] =
{
	ITEM_TAZER, ITEM_DEAGLE, ITEM_SHOT, ITEM_MP5, ITEM_AK, ITEM_MK,
	ITEM_GOLF_CLUB, ITEM_NIGHTSTICK, ITEM_BASEBALL, ITEM_SHOVEL, ITEM_POOL, ITEM_KATANA,
	ITEM_WHITE, ITEM_ORANGE, ITEM_BLUE, ITEM_YELLOW, ITEM_GREEN, ITEM_RED,
	ITEM_HEALTH, ITEM_ADRENALINE
};

const MAX_GUN_ROUNDS = 200;

// The slot becomes chosen, the second click releases it.
static stock EquipToggle(playerid, id, bool:filled, limit = INV_LIST_FACTION)
{
	if(g_id_slot_left[playerid] == id)
		InventoryUnselectLeft(playerid);

	else if(filled)
	{
		if(g_old_list_over[playerid] >= limit)
			return;


		InventoryUnselectLeft(playerid);
		InventoryShowColour(playerid, id, PRESS_SLOT);
		g_id_slot_left[playerid] = id;
	}

	else
		return;


	g_old_list[playerid] = g_id_list[playerid];
}


// The chosen item leaves its slot of the 48.
static stock EquipTakeChosen(playerid, &item, &value)
{
	new
		list = g_old_list[playerid],
		id = g_id_slot[playerid],
		cell = id - INV_TD_FIRST_SLOT;

	item = g_inventory_slot_object[playerid][list][isl_item][cell];
	value = g_inventory_slot_object[playerid][list][isl_amount][cell];

	InventorySetCell(playerid, list, cell, 0, 0);

	if(list == g_id_list[playerid])
		InventoryFreeSlot(playerid, id);


	g_id_slot[playerid] = -1;
}


static stock EquipGetChosen(playerid)
{
	return g_inventory_slot_object[playerid][g_old_list[playerid]][isl_item][g_id_slot[playerid] - INV_TD_FIRST_SLOT];
}


static stock HandsPlayReload(playerid)
{
	switch(g_player_info[playerid][pi_weapon])
	{
		case WEAPON_SILENCED, WEAPON_DEAGLE:
			ApplyAnimationEx(playerid, "PYTHON", "python_reload", 4.1, 0, 0, 0, 0, 0, 1);

		case WEAPON_SHOTGUN:
			ApplyAnimationEx(playerid, "BUDDY", "buddy_reload", 4.1, 0, 0, 0, 0, 0, 1);

		case WEAPON_MP5, WEAPON_AK47, WEAPON_M4:
			ApplyAnimationEx(playerid, "UZI", "UZI_reload", 4.1, 0, 0, 0, 0, 0, 1);
	}
}


// ------------------------------------------------------------------ taking things off into an empty slot

static stock bool:TakeOffClothes(playerid, &item, &value)
{
	new skin = g_player_info[playerid][pi_skin];

	if(IsPlayerInAnyVehicle(playerid))
		return false;


	if(SKIN_DATA[skin][sk_wear] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя снять эту одежду");

		return false;
	}


	item = GetSkinItem(skin);
	value = g_player_info[playerid][pi_skin_wear];

	SkinTakeOff(playerid);
	g_player_info[playerid][pi_skin_wear] = 0;
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);


	return true;
}


static stock bool:TakeOffTuning(playerid, slot, &item, &value)
{
	new
		vehicleid = g_id_vehicle_inventory[playerid],
		component = _:TUNING_SLOTS[slot][ts_type];

	if(IsPlayerInAnyVehicle(playerid))
		return false;


	if(vehicleid == -1)
		return false;


	if(g_player_info[playerid][pi_job] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет может использовать только автомеханик");

		return false;
	}


	item = g_vehicle_info[vehicleid][vi_components][component];
	value = 1;
	RemoveVehicleComponent(vehicleid, ITEM_INFO[item][ii_objectid]);
	g_vehicle_info[vehicleid][vi_components][component] = 0;


	return true;
}


static stock TakeOffHands(playerid, &item, &value)
{
	item = g_left_inventory[playerid][li_item][1];
	value = g_left_inventory[playerid][li_amount][1];

	if(HANDS_COORDS[item][hn_object] <= 0)
	{
		item = value = 0;

		return;
	}


	g_carry_anim[playerid] = 0;
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGunEx(playerid);
	InventorySetFree(playerid, INV_TD_AMMO);
}


// The weapon without ammunition stays in the hands as another item.
static stock TakeOffAmmo(playerid, &item, &value)
{
	value = g_left_inventory[playerid][li_amount][1];
	HandsPlayReload(playerid);
	item = HandsUnloadGun(playerid);
}


// The chosen left slot is emptied into the slot id.
stock EquipTakeOff(playerid, id)
{
	new
		left = g_id_slot_left[playerid],
		list = g_old_list[playerid],
		item,
		value;

	switch(left)
	{
		case INV_TD_BIG_SLOT:
			if(!TakeOffClothes(playerid, item, value))
				return;

		case INV_TD_GPS..INV_TD_CLOCK:
		{
			if(list == INV_LIST_VEHICLE)
			{
				if(!TakeOffTuning(playerid, left - INV_TD_GPS, item, value))
					return;
			}

			else if(left == INV_TD_ARMOUR)
			{
				if(g_player_info[playerid][pi_armour] <= 0.0) // shot through while it was chosen
				{
					InventoryFreeSlot(playerid, left);
					g_id_slot_left[playerid] = -1;

					return;
				}

				item = ITEM_ARMOUR_VEST;
				value = max(floatround(g_player_info[playerid][pi_armour], floatround_round), 1); // 0% can not be put on or repaired
				g_player_info[playerid][pi_armour] = 0.0;
				SetPlayerArmourEx(playerid, 0.0);
				g_left_inventory[playerid][li_item][0] = g_left_inventory[playerid][li_amount][0] = 0;
			}

			else
				return;
		}

		case INV_TD_HANDS:
			TakeOffHands(playerid, item, value);

		case INV_TD_AMMO:
			TakeOffAmmo(playerid, item, value);

		case INV_TD_CRAFT_LEFT..INV_TD_CRAFT_RESULT:
		{
			item = g_left_inventory[playerid][li_item][left - INV_TD_AMMO];
			value = g_left_inventory[playerid][li_amount][left - INV_TD_AMMO];
			g_left_inventory[playerid][li_item][left - INV_TD_AMMO] = g_left_inventory[playerid][li_amount][left - INV_TD_AMMO] = 0;
		}

		default:
			return;
	}


	InventorySetCell(playerid, list, id - INV_TD_FIRST_SLOT, item, value);

	if(left == INV_TD_BIG_SLOT)
	{
		InventoryShowItem(playerid, left, GetSkinItem(g_player_info[playerid][pi_skin]));
		HandsPlayTake(playerid, g_left_inventory[playerid][li_item][1]);
	}
	else
	{
		InventoryFreeSlot(playerid, left);

		if(left == INV_TD_AMMO)
			InventoryShowColour(playerid, left, BOX_COLOR_ON_OVER_GLOBAL);
	}


	UpdateInventorySlot(playerid, item, id, list);
	g_id_slot[playerid] = g_id_slot_left[playerid] = -1;
}


// ------------------------------------------------------------------ clicks on the left slots

// The six parts of the vehicle whose boot is open.
stock TuningOnClick(playerid, slot)
{
	new
		id = TUNING_SLOTS[slot][ts_textdraw],
		vehicleid = g_id_vehicle_inventory[playerid],
		component = _:TUNING_SLOTS[slot][ts_type];

	if(g_player_info[playerid][pi_job] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет может использовать только автомеханик");

		return;
	}


	if(!VehicleIsWithinReach(playerid, vehicleid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко");

		return;
	}


	if(g_id_slot[playerid] == -1)
	{
		EquipToggle(playerid, id, g_vehicle_info[vehicleid][vi_components][component] > 0 && (id != INV_TD_ARMOUR || !IsPlayerInAnyVehicle(playerid)));

		return;
	}


	new
		item = EquipGetChosen(playerid),
		value;

	if(IsPlayerInAnyVehicle(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Выйдите из транспорта, чтобы установить деталь");

		return;
	}


	if(!(38 <= item <= 176))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет не деталь для транспорта");

		return;
	}


	new CARMODTYPE:type = GetVehicleComponentType(ITEM_INFO[item][ii_objectid]);

	// the bullbars have types that the vehicle does not keep
	if(type < CARMODTYPE_FRONT_BULLBAR && g_vehicle_info[vehicleid][vi_components][_:type] != 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала снимите такую же деталь с транспорта");

		return;
	}


	if(type != TUNING_SLOTS[slot][ts_type])
	{
		SendClientMessage(playerid, COLOR_WARNING, "%s", TUNING_SLOTS[slot][ts_text]);

		return;
	}


	if(!IsVehicleUpgradeCompatible(g_vehicle_info[vehicleid][vi_model], ITEM_INFO[item][ii_objectid]))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Эта деталь не подходит к этому транспорту");

		return;
	}


	ApplyAnimationEx(playerid, "COP_AMBIENT", "Copbrowse_shake", 4.1, 0, 0, 0, 0, 0, 1);
	PlayerPlaySound(playerid, 32000, 0.0, 0.0, 0.0);
	EquipTakeChosen(playerid, item, value);
	g_vehicle_info[vehicleid][vi_components][component] = item;
	g_player_temp[playerid][pt_store_changed] = true; // a part from the inventory changes the vehicle too
	AddVehicleComponent(vehicleid, ITEM_INFO[item][ii_objectid]);
	InventoryShowItem(playerid, id, item);
	g_id_slot_left[playerid] = -1;
}


// The clothes on the player.
stock ClothesOnClick(playerid)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] != INV_LIST_PLAYER)
		return;


	if(g_id_slot[playerid] != -1)
	{
		UseItemOnMyself(playerid);

		return;
	}


	if(g_id_slot_left[playerid] != INV_TD_BIG_SLOT)
	{
		if(g_old_list_over[playerid] >= 1)
			return;


		InventoryUnselectLeft(playerid);
	}


	EquipToggle(playerid, INV_TD_BIG_SLOT, true);
}


stock ArmourOnClick(playerid)
{
	if(g_id_slot[playerid] == -1)
	{
		EquipToggle(playerid, INV_TD_ARMOUR, g_player_info[playerid][pi_armour] > 0.0);

		return;
	}


	if(EquipGetChosen(playerid) != ITEM_ARMOUR_VEST)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Слот для бронежилета");

		return;
	}


	if(g_old_list[playerid] != INV_LIST_PLAYER)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала перенесите предмет в инвентарь");

		return;
	}


	if(g_player_info[playerid][pi_armour] != 0.0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Бронежилет ещё на вас");

		return;
	}


	if(InventoryGetAmount(playerid, INV_LIST_PLAYER, g_id_slot[playerid] - INV_TD_FIRST_SLOT) <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот бронежилет разбит, надеть его нельзя");

		return;
	}


	new
		item,
		value;

	EquipTakeChosen(playerid, item, value);
	g_left_inventory[playerid][li_item][0] = item;
	g_left_inventory[playerid][li_amount][0] = value;
	g_player_info[playerid][pi_armour] = value;
	SetPlayerArmourEx(playerid, g_player_info[playerid][pi_armour]);

	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][INV_TD_ARMOUR], BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][INV_TD_ARMOUR], ITEM_INFO[item][ii_objectid]);
	PlayerTextDrawSetPreviewRot(playerid, g_gui_inventory[playerid][INV_TD_ARMOUR], FLOATER_IN_ARMOUR);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_ARMOUR]);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}


// ii_hands_gun: 0 a thing, 1 a cold weapon, 2 a firearm, 3 ammunition, 4 a firearm without ammunition.
stock HandsOnClick(playerid)
{
	if(g_id_slot[playerid] == -1)
	{
		EquipToggle(playerid, INV_TD_HANDS, g_left_inventory[playerid][li_item][1] > 0);

		return;
	}


	new
		item = EquipGetChosen(playerid),
		value,
		kind = ITEM_INFO[item][ii_hands_gun];

	if(HANDS_COORDS[item][hn_object] <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет нельзя взять в руки");

		return;
	}


	if(g_old_list[playerid] != INV_LIST_PLAYER)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала перенесите предмет в инвентарь");

		return;
	}


	if(g_left_inventory[playerid][li_item][1] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала освободите руки");

		return;
	}


	if(!(0 <= kind <= 4))
		return;


	EquipTakeChosen(playerid, item, value);
	g_id_slot_left[playerid] = -1;
	g_left_inventory[playerid][li_item][1] = item;
	g_left_inventory[playerid][li_amount][1] = value;

	if(kind == 1 || kind == 2)
		HandsGiveWeapon(playerid, item, value);
	else
		HandsPlayTake(playerid, item);


	HandsAttach(playerid, item);
	InventoryShowItem(playerid, INV_TD_HANDS, item);

	if(HandsGiveCamera(playerid, item))
	{
		SetPlayerChatBubble(playerid, "зарядил(а) фотокамеру", COLOR_PURPLE, RADIUS_TAG, 10000);
		ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
		PlayerPlaySound(playerid, 31807, 0.0, 0.0, 0.0);
	}
	else
		PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	if(kind == 2 || kind == 4)
	{
		new ammo = (kind == 2 && value > 0) ? ITEM_INFO[item][ii_gun_ammo_id] : 0;

		if(ammo != 0)
			InventoryShowPreview(playerid, INV_TD_AMMO, ammo);
		else
		{
			InventorySetFree(playerid, INV_TD_AMMO);
			PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_AMMO]);
		}
	}
}


// Ammunition for the weapon in the hands.
stock AmmoOnClick(playerid)
{
	new weapon = g_left_inventory[playerid][li_item][1];

	if(g_id_slot[playerid] == -1)
	{
		EquipToggle(playerid, INV_TD_AMMO, ITEM_INFO[weapon][ii_hands_gun] == 2, INV_LIST_SHOP);

		return;
	}


	new
		ammo = EquipGetChosen(playerid),
		value;

	if(HANDS_COORDS[ammo][hn_object] <= 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет нельзя взять в руки");

		return;
	}


	if(g_old_list[playerid] != INV_LIST_PLAYER)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала перенесите предмет в инвентарь");

		return;
	}


	if(ITEM_INFO[ammo][ii_hands_gun] != 3)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Слот для патронов");

		return;
	}


	if(ITEM_INFO[weapon][ii_gun_ammo_id] != ITEM_INFO[ammo][ii_can_use])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Эти патроны не для этого оружия");

		return;
	}


	if(g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount][g_id_slot[playerid] - INV_TD_FIRST_SLOT] > MAX_GUN_ROUNDS)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] В оружие помещается не больше %i патронов, разделите их", MAX_GUN_ROUNDS);

		return;
	}


	if(ITEM_INFO[weapon][ii_hands_gun] != 4)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Оружие уже заряжено");

		return;
	}


	RemovePlayerAttachedObjectEx(playerid, HANDS_COORDS[weapon][hn_slot]);
	EquipTakeChosen(playerid, ammo, value);
	g_id_slot_left[playerid] = -1;

	weapon = ITEM_INFO[ammo][ii_gun_ammo_id];
	g_left_inventory[playerid][li_item][1] = weapon;
	g_left_inventory[playerid][li_amount][1] = value;
	HandsGiveWeapon(playerid, weapon, value);
	HandsAttach(playerid, weapon);

	InventoryShowItem(playerid, INV_TD_AMMO, ammo, BOX_COLOR_ON_OVER_GLOBAL);
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	HandsPlayReload(playerid);
}


// The two parts of what is crafted. A thing goes there whole, for the others the number is asked.
stock CraftOnPartClick(playerid, id)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] >= INV_LIST_SHOP)
		return;


	new part = id - INV_TD_AMMO;

	if(g_id_slot[playerid] == -1)
	{
		EquipToggle(playerid, id, g_left_inventory[playerid][li_item][part] > 0);

		return;
	}


	if(g_left_inventory[playerid][li_item][part] != 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Уберите предмет из слота");

		return;
	}


	new
		item = EquipGetChosen(playerid),
		value;

	for(new i = 0; i < sizeof CRAFTED_ITEMS; i++)
	{
		if(CRAFTED_ITEMS[i] != item)
			continue;


		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет уже готов");


		return;
	}


	if(ITEM_INFO[item][ii_type] != 1)
	{
		g_left_slot_id[playerid] = id;
		Dialog_Open(playerid, Dialog:ItemUseCount, DIALOG_STYLE_INPUT, "Количество", "Введите количество, которое хотите использовать", "Да", "Отмена");

		return;
	}


	EquipTakeChosen(playerid, item, value);
	g_left_inventory[playerid][li_item][part] = item;
	g_left_inventory[playerid][li_amount][part] = value;
	InventoryShowItem(playerid, id, item);
	g_id_slot_left[playerid] = -1;
	g_left_slot_id[playerid] = 0;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}


stock CraftOnResultClick(playerid)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] >= INV_LIST_SHOP)
		return;


	if(g_left_inventory[playerid][li_item][4] == 0)
		return;


	if(g_id_slot[playerid] != -1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сюда нельзя поместить предмет");
	else
		EquipToggle(playerid, INV_TD_CRAFT_RESULT, g_left_inventory[playerid][li_item][4] > 0);
}


// ------------------------------ recipes ------------------------------

const CRAFT_LEFT = 2; // cells of g_left_inventory
const CRAFT_RIGHT = 3;
const CRAFT_RESULT = 4;

static enum E_RECIPE
{
	rc_first,
	rc_first_count,
	rc_second,
	rc_second_count,
	rc_result,
	rc_result_count
}

// The two parts can lie in any order
static const RECIPES[][E_RECIPE] =
{
	{ITEM_WOODEN, 2, ITEM_ROCK, 2, ITEM_GUN_GRIP, 1},
	{568, 2, 569, 2, ITEM_GUN_GRIP, 1},
	{ITEM_GUN_GRIP, 1, ITEM_GUN_PARTS_SHOT, 10, ITEM_SHOT, 10},
	{ITEM_GUN_GRIP, 1, ITEM_GUN_PARTS_DEAG, 10, ITEM_DEAGLE, 10},
	{ITEM_GUN_GRIP, 1, ITEM_GUN_PARTS_MP5, 10, ITEM_MP5, 10},
	{ITEM_GUN_GRIP, 1, ITEM_GUN_PARTS_AK, 10, ITEM_AK, 10},
	{ITEM_GUN_GRIP, 1, ITEM_GUN_PARTS_M4, 10, ITEM_MK, 10}
};

// The craft slots are not saved: what is left there goes back to the inventory, or on the ground if it is full
stock CraftReturnItems(playerid)
{
	for(new cell = CRAFT_LEFT; cell <= CRAFT_RESULT; cell++)
	{
		new const
			item = g_left_inventory[playerid][li_item][cell],
			amount = g_left_inventory[playerid][li_amount][cell];

		if(item == 0)
			continue;


		if(!InventoryGiveToPile(playerid, amount, item) && g_ground_item_count < MAX_GROUND_ITEMS)
			GroundItemDrop(playerid, item, amount);


		g_left_inventory[playerid][li_item][cell] = g_left_inventory[playerid][li_amount][cell] = 0;
	}
}


static stock bool:CraftHasPart(playerid, cell, item, count)
{
	return g_left_inventory[playerid][li_item][cell] == item && g_left_inventory[playerid][li_amount][cell] >= count;
}


static stock bool:CraftTryRecipe(playerid, recipe, first, second)
{
	if(!CraftHasPart(playerid, first, RECIPES[recipe][rc_first], RECIPES[recipe][rc_first_count]))
		return false;


	if(!CraftHasPart(playerid, second, RECIPES[recipe][rc_second], RECIPES[recipe][rc_second_count]))
		return false;


	g_left_inventory[playerid][li_amount][first] -= RECIPES[recipe][rc_first_count];
	g_left_inventory[playerid][li_amount][second] -= RECIPES[recipe][rc_second_count];
	g_left_inventory[playerid][li_item][CRAFT_RESULT] = RECIPES[recipe][rc_result];
	g_left_inventory[playerid][li_amount][CRAFT_RESULT] = RECIPES[recipe][rc_result_count];


	return true;
}


// The states of both parts are added up to 100, the rest stays in the first one
static stock CraftJoin(playerid, result)
{
	new const sum = g_left_inventory[playerid][li_amount][CRAFT_LEFT] + g_left_inventory[playerid][li_amount][CRAFT_RIGHT];

	g_left_inventory[playerid][li_item][CRAFT_RESULT] = result;
	g_left_inventory[playerid][li_amount][CRAFT_RESULT] = min(sum, 100);
	g_left_inventory[playerid][li_amount][CRAFT_LEFT] = max(sum - 100, 0);
	g_left_inventory[playerid][li_item][CRAFT_RIGHT] = g_left_inventory[playerid][li_amount][CRAFT_RIGHT] = 0;
}


// One plate for one per cent, the plates that are not needed stay
static stock CraftRepairVest(playerid)
{
	new const
		vest = (g_left_inventory[playerid][li_item][CRAFT_LEFT] == ITEM_ARMOUR_VEST) ? CRAFT_LEFT : CRAFT_RIGHT,
		plates = (vest == CRAFT_LEFT) ? CRAFT_RIGHT : CRAFT_LEFT;
	new const used = min(g_left_inventory[playerid][li_amount][plates], 100 - g_left_inventory[playerid][li_amount][vest]);

	g_left_inventory[playerid][li_item][CRAFT_RESULT] = ITEM_ARMOUR_VEST;
	g_left_inventory[playerid][li_amount][CRAFT_RESULT] = g_left_inventory[playerid][li_amount][vest] + used;
	g_left_inventory[playerid][li_item][vest] = g_left_inventory[playerid][li_amount][vest] = 0;
	g_left_inventory[playerid][li_amount][plates] -= used;
}


static stock bool:CraftHasWholeVest(playerid)
{
	return CraftHasPart(playerid, CRAFT_LEFT, ITEM_ARMOUR_VEST, 100) || CraftHasPart(playerid, CRAFT_RIGHT, ITEM_ARMOUR_VEST, 100);
}


// Two of the same clothes and one of them needs no repair, a gift can have even more than 100
static stock bool:CraftHasWholeClothes(playerid)
{
	new const item = g_left_inventory[playerid][li_item][CRAFT_LEFT];

	if(item != g_left_inventory[playerid][li_item][CRAFT_RIGHT])
		return false;


	if(GetItemSkin(item) == -1)
		return false;


	return CraftHasPart(playerid, CRAFT_LEFT, item, 100) || CraftHasPart(playerid, CRAFT_RIGHT, item, 100);
}


static stock bool:CraftTryJoin(playerid)
{
	if((CraftHasPart(playerid, CRAFT_LEFT, ITEM_ARMOUR_PLATES, 1) && CraftHasPart(playerid, CRAFT_RIGHT, ITEM_ARMOUR_VEST, 1))
	|| (CraftHasPart(playerid, CRAFT_LEFT, ITEM_ARMOUR_VEST, 1) && CraftHasPart(playerid, CRAFT_RIGHT, ITEM_ARMOUR_PLATES, 1)))
	{
		CraftRepairVest(playerid);

		return true;
	}


	// two of the same clean clothes
	new
		item = g_left_inventory[playerid][li_item][CRAFT_LEFT],
		skin = GetItemSkin(item);

	if(item != g_left_inventory[playerid][li_item][CRAFT_RIGHT])
		return false;


	if(skin == -1)
		return false;


	if(SKIN_DATA[skin][sk_wear] != 0)
		return false;


	CraftJoin(playerid, item);


	return true;
}


static stock CraftMake(playerid)
{
	if(CraftHasWholeVest(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Бронежилет целый, чинить его не нужно");

		return;
	}


	if(CraftHasWholeClothes(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Эта одежда целая, чинить её не нужно");

		return;
	}


	new bool:made = CraftTryJoin(playerid);

	for(new i = 0; i < sizeof RECIPES && !made; i++)
		made = CraftTryRecipe(playerid, i, CRAFT_LEFT, CRAFT_RIGHT) || CraftTryRecipe(playerid, i, CRAFT_RIGHT, CRAFT_LEFT);


	if(made)
		CraftFinishItem(playerid);
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Для создания предмета не хватает компонентов");
}


stock CraftOnMakeClick(playerid)
{
	if(g_old_list_over[playerid] >= INV_LIST_SHOP)
		return;


	if(g_id_list[playerid] >= INV_LIST_SHOP)
		return;


	if(g_left_inventory[playerid][li_item][4] != 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Перенесите предмет в инвентарь для создания нового");
	else
		CraftMake(playerid);
}
