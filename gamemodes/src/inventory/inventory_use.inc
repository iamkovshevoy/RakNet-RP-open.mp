#if defined _inventory_inventory_use_included
	#endinput
#endif
#define _inventory_inventory_use_included

// Using the selected item on yourself, a vehicle or another player.

const LEN_DRUG_NAME = 12;
const LEN_FOOD_TEXT = 40;

const ITEM_PIZZA_BOX = 36; // - пица в коробке

const ITEM_SPRAY_CAN = 37;
const ITEM_CANISTER = 201;
const ITEM_TOOLS = 504;
const ITEM_LOCKPICK = 738;

// The skin shops that a gift with clothes takes from, the other gifts take from UNBOXING.
const GIFT_CLOTHES_FIRST = 541;
const GIFT_CLOTHES_LAST = 543;
const GIFT_LAST = 545;
const GIFT_PUMPKIN = 613;
const ITEM_SIM_CARD = 570;
const ITEM_MEDIC_BAG = 20;
const ITEM_HANDCUFFS = 611;
const ITEM_ROPE = 612;
const ITEM_ROPE_KNIFE = 706;
const ITEM_HANDCUFFS_KEY = 707;
const SEALED_GUN_FIRST = 599;
const SEALED_AMMO_FIRST = 605;
const SEALED_AMMO_LAST = 610;

static enum E_DRUG
{
	dr_item,
	dr_power, // the health, the time and the addiction grow with it
	dr_name[LEN_DRUG_NAME]
}

static const DRUGS[][E_DRUG] =
{
	{ITEM_WHITE, 1, "кокаин"},
	{ITEM_ORANGE, 2, "эфедрин"},
	{ITEM_BLUE, 3, "метадон"},
	{ITEM_YELLOW, 4, "эфедрон"},
	{ITEM_GREEN, 5, "первитин"},
	{ITEM_RED, 6, "героин"}
};

static enum E_FOOD
{
	fd_item,
	fd_drink, // added to pi_drink
	fd_eat, // added to pi_eat, only food changes it and water
	fd_drunk, // seconds
	fd_text[LEN_FOOD_TEXT]
}

static const FOOD[][E_FOOD] =
{
	{ITEM_PIZZA_BOX, -5, 30, 0, "съел(a) пиццу"},
	{177, -5, 30, 0, "съел(a) Гамбургер"},
	{178, -10, 50, 0, "съел(a) Чикенбургер"},
	{179, -10, 60, 0, "съел(a) МакЧикен"},
	{180, -10, 70, 0, "съел(a) двойной Чизбургер"},
	{181, -20, 80, 0, "съел(a) Биг Тейсти"},
	{182, -20, 90, 0, "съел(a) Биг Мак"},
	{183, -5, 30, 0, "съел(a) пиццу 'Палермо'"},
	{184, -10, 50, 0, "съел(a) пиццу 'Сицилия'"},
	{185, -10, 60, 0, "съел(a) пиццу 'Джемини'"},
	{186, -10, 70, 0, "съел(a) пиццу 'Сан-Даниэле'"},
	{187, -20, 80, 0, "съел(a) пиццу 'Милана'"},
	{188, -20, 90, 0, "съел(a) пиццу 'Монте Амиата'"},
	{189, -5, 30, 0, "съел(a) салат 'Витаминный'"},
	{190, -10, 50, 0, "съел(a) салат 'Крабик'"},
	{191, -10, 60, 0, "съел(a) филе горбуши с грибами"},
	{192, -10, 70, 0, "съел(a) макароны с сыром"},
	{193, -20, 80, 0, "съел(a) куру в сметанном соусе"},
	{194, -20, 90, 0, "съел(a) суп грибной со сметаной"},
	{195, 30, -5, 0, "выпил(a) воды"},
	{196, 20, 0, 60, "выпил(a) пиво"},
	{197, 5, 0, 720, "выпил(a) водку"},
	{198, 5, 0, 300, "выпил(a) Мартини"},
	{199, 5, 0, 720, "выпил(a) Виски"},
	{200, 5, 0, 600, "выпил(a) Текила"}
};

static stock bool:UseDrug(playerid, drug)
{
	if(g_player_info[playerid][pi_drug_use] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя употреблять наркотик слишком часто");

		return false;
	}


	new power = DRUGS[drug][dr_power];

	g_player_info[playerid][pi_drug_use] = power * 2; // minutes
	g_player_info[playerid][pi_job_cash] += power;
	g_player_info[playerid][pi_withdrawal] = 0;
	NeedAddDrink(playerid, -5);
	SetPlayerHealthEx(playerid, g_player_info[playerid][pi_health] + power * 10);
	SetPlayerWeather(playerid, 10);
	DrinkStart(playerid, power * 120);
	NeedShowWithdrawal(playerid);
	NeedShowDrink(playerid);

	ApplyAnimationEx(playerid, "SMOKING", "M_smk_drag", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "употребил(a) %s", COLOR_PURPLE, RADIUS_TAG, 10000, DRUGS[drug][dr_name]);


	return true;
}


static stock bool:UseFirstAid(playerid, bool:hands)
{
	if(g_player_info[playerid][pi_health_use] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя использовать аптечку слишком часто");

		return false;
	}


	g_player_info[playerid][pi_health_use] = 12; // minutes
	SetPlayerHealthEx(playerid, g_player_info[playerid][pi_health] + (hands ? 100 : 60));
	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "использовал(a) аптечку", COLOR_PURPLE, RADIUS_TAG, 10000);
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);


	return true;
}


// Metadoxil takes the addiction away.
static stock bool:UseAntidrug(playerid)
{
	if(g_player_info[playerid][pi_un_drug_use] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя употреблять Метадоксил слишком часто");

		return false;
	}


	g_player_info[playerid][pi_un_drug_use] = 15; // minutes
	g_player_info[playerid][pi_drug_use] = 1;
	g_player_info[playerid][pi_withdrawal] = 0;
	g_player_info[playerid][pi_job_cash] = max(g_player_info[playerid][pi_job_cash] - 100, 0);
	NeedAddDrink(playerid, -5);
	SetPlayerWeather(playerid, 10);
	NeedShowWithdrawal(playerid);
	NeedShowDrink(playerid);
	SetPlayerChatBubble(playerid, "использовал(a) метадоксил", COLOR_PURPLE, RADIUS_TAG, 10000);
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);


	return true;
}


static stock UseFood(playerid, food)
{
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, FOOD[food][fd_text]);

	if(FOOD[food][fd_drink] > 0)
		ApplyAnimationEx(playerid, "VENDING", "VEND_Drink_P", 4.0, 0, 0, 0, 0, 0, 1);
	else
		ApplyAnimationEx(playerid, "VENDING", "vend_eat1_P", 4.0, 0, 0, 0, 0, 0, 1);


	NeedAddDrink(playerid, FOOD[food][fd_drink]);
	NeedShowDrink(playerid);

	if(FOOD[food][fd_eat] != 0)
	{
		NeedAddEat(playerid, FOOD[food][fd_eat]);
		NeedShowEat(playerid);
	}


	if(FOOD[food][fd_drunk] > 0)
		DrinkStart(playerid, FOOD[food][fd_drunk]);
}


static stock UseSimCard(playerid)
{
	g_player_info[playerid][pi_phone_number] = 1000000000 + random(410065407);
	AccountUpdateInt(playerid, "Pnumber", g_player_info[playerid][pi_phone_number]);
	SendClientMessage(playerid, COLOR_INFO, "[Телефон] Вы сменили номер телефона на [%i]", g_player_info[playerid][pi_phone_number]);
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
}


static stock GiftGetClothes(playerid, shop)
{
	if(g_player_info[playerid][pi_sex] == 1)
		return GetSkinItem(g_skin_shop_list_m[shop][random(g_skin_shop_count_m[shop])]);

	return GetSkinItem(g_skin_shop_list_f[shop][random(g_skin_shop_count_f[shop])]);
}


static stock GiftGive(playerid, item, value, shown)
{
	if(GiveInventory(playerid, value, item))
		ShowMessageTd(playerid, "+", 1, item, shown);
}


static stock bool:UseGift(playerid, gift)
{
	new
		bool:pumpkin = (gift == GIFT_PUMPKIN),
		cell;

	while(cell < INV_CELLS && g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][cell] != 0)
		cell++;


	if(cell == INV_CELLS)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return false;
	}


	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, pumpkin ? "заглянул(a) в тыкву" : "открыл(a) подарок");
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);

	if(GIFT_CLOTHES_FIRST <= gift <= GIFT_CLOTHES_LAST)
	{
		GiftGive(playerid, GiftGetClothes(playerid, 1 + gift - GIFT_CLOTHES_FIRST), 200, 1);

		return true;
	}


	new
		item = UNBOXING[1 + random(sizeof UNBOXING - 1)][0],
		value;

	switch(item)
	{
		case 1000:
		{
			value = 3000 + random(15000);
			MoneyGiveCash(playerid, value);
			SendClientMessage(playerid, COLOR_SUCCESS, "%s оказались деньги: %i$", pumpkin ? "[Тыква] Внутри тыквы" : "[Подарок] Внутри подарка", value);
		}

		case 1001:
		{
			value = 6 + random(30);
			g_player_info[playerid][pi_donate_money] += value;
			AccountUpdateInt(playerid, "DonateMREAL", g_player_info[playerid][pi_donate_money]);
			SendClientMessage(playerid, COLOR_SUCCESS, "%s оказались рубли: %iруб", pumpkin ? "[Тыква] Внутри тыквы" : "[Подарок] Внутри подарка", value);
		}

		default:
		{
			new const skin = GetItemSkin(item);

			if(skin != -1)
			{
				// what this player cannot wear is changed for clothes of the same shop
				if(SKIN_DATA[skin][sk_sex] != g_player_info[playerid][pi_sex] || SKIN_DATA[skin][sk_faction] != 0)
					item = GiftGetClothes(playerid, SKIN_DATA[skin][sk_class]);


				GiftGive(playerid, item, 100, 1);

				return true;
			}


			if(ITEM_WHITE <= item <= ITEM_RED)
				value = 20 + random(10);

			else if(item == ITEM_HEALTH || item == ITEM_ADRENALINE)
				value = 5 + random(10);

			else
				value = 1;


			GiftGive(playerid, item, value, value);
		}
	}


	return true;
}


static stock HandsClear(playerid)
{
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_old_list[playerid]);
	ResetPlayerGun(playerid);
}


// One item in the hands less.
stock HandsUseOne(playerid)
{
	g_player_temp[playerid][pt_items_changed] = true;

	if(--g_left_inventory[playerid][li_amount][1] <= 0)
		HandsClear(playerid);


	g_carry_anim[playerid] = 0;
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
}


// The chosen slot has one item less, or none of them.
static stock SlotUseChosen(playerid, bool:all = false)
{
	new
		list = g_old_list[playerid],
		id = g_id_slot[playerid],
		cell = id - INV_TD_FIRST_SLOT;
	new value = all ? 0 : g_inventory_slot_object[playerid][list][isl_amount][cell] - 1;

	if(value > 0)
		InventorySetCell(playerid, list, cell, g_inventory_slot_object[playerid][list][isl_item][cell], value);
	else
		InventorySetCell(playerid, list, cell, 0, 0);


	if(list == g_id_list[playerid])
	{
		if(value > 0)
			InventoryShowColour(playerid, id, BOX_BACKGROUND_COLOR);
		else
			InventoryFreeSlot(playerid, id);
	}


	g_id_slot[playerid] = -1;
}


// A sealed box holds a gun or its ammunition. From the hands it is taken into the hands.
static stock UseSealedBox(playerid, box, bool:hands)
{
	if(!IsDeputy(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не смогли открыть запечатанный ящик");

		return;
	}


	new
		item = box - 12,
		value = 1;

	if(box >= SEALED_AMMO_FIRST)
	{
		item = box - 24;
		value = 10 + random(90);
	}


	if(!hands)
	{
		if(GiveInventory(playerid, value, item))
			SlotUseChosen(playerid);
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return;
	}


	if(g_player_info[playerid][pi_cuffed] != 0)
		return;


	if(g_player_info[playerid][pi_rope] != 0)
		return;


	ResetPlayerGun(playerid);

	if(GiveHandsEx(playerid, value, item))
		ShowMessageTd(playerid, "+", 1, item, value);
}


// The clothes of a faction are only for its people, the cities and the hospitals share them.
static stock bool:ClothesIsAllowed(playerid, skin)
{
	new faction = g_player_info[playerid][pi_member];

	switch(faction)
	{
		case 1..3:
			faction = 1;

		case 4..6:
			faction = 4;

		case 7, 8:
			faction = 7;

		case 9, 10:
			faction = 9;
	}

	return SKIN_DATA[skin][sk_faction] == 0 || SKIN_DATA[skin][sk_faction] == faction;
}


static stock UseClothes(playerid, item, wear, bool:hands)
{
	if(IsPlayerInAnyVehicle(playerid))
		return;


	new skin = GetItemSkin(item);

	if(SKIN_DATA[g_player_info[playerid][pi_skin]][sk_wear] == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нужно быть без одежды");

		return;
	}


	if(NeedIsDirty(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком грязны, сначала примите ванну в своём или открытом доме: /hm");

		return;
	}


	if(ITEM_INFO[item][ii_sex] != g_player_info[playerid][pi_sex])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете надеть эту одежду");

		return;
	}


	if(!ClothesIsAllowed(playerid, skin))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вам нужно состоять во фракции, чтобы носить эту одежду");

		return;
	}


	g_player_info[playerid][pi_skin] = skin;
	g_player_info[playerid][pi_skin_wear] = wear;
	SetPlayerSkin(playerid, skin);

	if(g_id_list[playerid] == INV_LIST_PLAYER)
		InventorySetBigSlot(playerid, skin);


	if(hands)
	{
		HandsClear(playerid);
		g_carry_anim[playerid] = 0;
		SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	}
	else
	{
		SlotUseChosen(playerid, .all = true);
		HandsPlayTake(playerid, g_left_inventory[playerid][li_item][1]);
	}
}


// Returns true when the item is used up.
static stock bool:UseItem(playerid, item, bool:hands)
{
	for(new i = 0; i < sizeof FOOD; i++)
	{
		if(FOOD[i][fd_item] != item)
			continue;


		UseFood(playerid, i);


		return true;
	}


	for(new i = 0; i < sizeof DRUGS; i++)
	{
		if(DRUGS[i][dr_item] == item)
			return UseDrug(playerid, i);
	}


	switch(item)
	{
		case ITEM_HEALTH:
			return UseFirstAid(playerid, hands);

		case ITEM_ADRENALINE:
			return UseAntidrug(playerid);

		case GIFT_CLOTHES_FIRST..GIFT_LAST, GIFT_PUMPKIN:
			return UseGift(playerid, item);

		case ITEM_SIM_CARD:
		{
			UseSimCard(playerid);

			return true;
		}
	}


	if(PlantIsSeed(item))
		return bool:PlantSeed(playerid, item);


	SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет нельзя использовать");


	return false;
}


// The chosen item is in the hands or in one of the 48 slots.
stock UseItemOnMyself(playerid)
{
	new
		bool:hands = (g_id_slot_left[playerid] == INV_TD_HANDS),
		item,
		value;

	if(hands)
	{
		item = g_left_inventory[playerid][li_item][1];
		value = g_left_inventory[playerid][li_amount][1];

		if(item <= 0)
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать предмет вам нужно выбрать его");

			return;
		}
	}
	else
	{
		if(g_id_slot[playerid] == -1)
		{
			SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать предмет вам нужно выбрать его");

			return;
		}


		item = g_inventory_slot_object[playerid][g_old_list[playerid]][isl_item][g_id_slot[playerid] - INV_TD_FIRST_SLOT];
		value = g_inventory_slot_object[playerid][g_old_list[playerid]][isl_amount][g_id_slot[playerid] - INV_TD_FIRST_SLOT];
	}


	if(GetItemSkin(item) != -1)
		UseClothes(playerid, item, value, hands);

	else if(SEALED_GUN_FIRST <= item <= SEALED_AMMO_LAST)
		UseSealedBox(playerid, item, hands);

	else if(UseItem(playerid, item, hands))
	{
		if(hands)
			HandsUseOne(playerid);
		else
			SlotUseChosen(playerid);
	}
}


// The item selected in a cell goes to the hands first
static stock bool:UseTakeSelected(playerid)
{
	if(g_id_slot[playerid] == -1)
		return true;


	new
		list = g_old_list[playerid],
		cell = g_id_slot[playerid] - INV_TD_FIRST_SLOT;
	new amount = InventoryGetAmount(playerid, list, cell);

	if(amount <= 0 && g_inventory_slot_object[playerid][list][isl_amount][cell] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет уже забрали");

		return false;
	}


	if(g_left_inventory[playerid][li_item][1] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала освободите руки");

		return false;
	}


	if(!GiveHands(playerid, amount, g_inventory_slot_object[playerid][list][isl_item][cell]))
		return false;


	InventorySetCell(playerid, list, cell, 0, 0);
	UpdateInventorySlot(playerid, 0, g_id_slot[playerid], list);
	g_id_slot[playerid] = -1;
	g_id_slot_left[playerid] = INV_TD_HANDS;
	g_old_list[playerid] = g_id_list[playerid];
	InventoryShowColour(playerid, INV_TD_HANDS, PRESS_SLOT);


	return true;
}


// See HandsUseOnVehicle
stock bool:ItemIsForVehicles(item)
{
	switch(item)
	{
		case ITEM_SPRAY_CAN, ITEM_TOOLS, ITEM_CANISTER, ITEM_LOCKPICK:
			return true;
	}

	return false;
}


static stock bool:VehicleCanBeServed(playerid, vehicleid)
{
	if(GetVehicleDistanceFromPoint(vehicleid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) > 5)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы слишком далеко");

		return false;
	}


	if(g_tazer[playerid] > 0)
		return false;


	if(g_player_info[playerid][pi_cuffed] == 1)
		return false;


	if(g_player_info[playerid][pi_rope] == 1)
		return false;


	return true;
}


static stock HandsUseOnVehicle(playerid, vehicleid)
{
	switch(g_left_inventory[playerid][li_item][1])
	{
		case ITEM_SPRAY_CAN:
			Dialog_Open(playerid, Dialog:VehPaint, DIALOG_STYLE_LIST, "Покраска", "- Слой I\n- Слой II", "Выбрать", "Отмена");

		case ITEM_TOOLS:
			Dialog_Open(playerid, Dialog:VehRepair, DIALOG_STYLE_MSGBOX, "Ремонт", "Хотите отремонтировать это авто?", "Ремонт", "Отмена");

		case ITEM_CANISTER:
			Dialog_Open(playerid, Dialog:VehRefuel, DIALOG_STYLE_MSGBOX, "Заправка", "Хотите заправить это авто?", "Да", "Отмена");

		case ITEM_LOCKPICK:
			if(g_vehicle_info[vehicleid][vi_locked] == 1)
				Dialog_Open(playerid, Dialog:VehBreakIn, DIALOG_STYLE_MSGBOX, "Взлом", "Хотите взломать это авто?", "Да", "Отмена");
			else
				SendClientMessage(playerid, COLOR_WARNING, "[!] Этот транспорт не закрыт");
	}
}


// The button USE: the chosen item
stock UseItemOnVehicle(vehicleid, playerid)
{
	if(!VehicleCanBeServed(playerid, vehicleid))
		return;


	if(!UseTakeSelected(playerid))
		return;


	if(g_id_slot_left[playerid] == INV_TD_HANDS)
		HandsUseOnVehicle(playerid, vehicleid);
}


// The key H: what is in the hands, nothing has to be chosen in the window
stock UseHandsOnTarget(playerid)
{
	new const vehicleid = g_target_vehicle[playerid];

	if(vehicleid == -1)
		return;


	if(!ItemIsForVehicles(g_left_inventory[playerid][li_item][1]))
		return;


	if(IsPlayerInAnyVehicle(playerid))
		return;


	if(g_death_timer[playerid] != -1)
		return;


	if(VehicleCanBeServed(playerid, vehicleid))
		HandsUseOnVehicle(playerid, vehicleid);
}


// ------------------------------ on another player ------------------------------

static stock bool:BindIsPossible(playerid, targetid)
{
	if(g_player_info[targetid][pi_rope] == 1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Он связан");

	else if(g_player_info[targetid][pi_cuffed] == 1)
		SendClientMessage(playerid, COLOR_WARNING, "[!] На нём надеты наручники");

	else if(IsPlayerInAnyVehicle(targetid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не должен находиться в транспорте");

	else
		return true;

	return false;
}


// Common for the handcuffs and the rope, both leave the hands of the player
static stock BindApply(playerid, targetid)
{
	if(g_is_animating[playerid] == 1)
		AnimationStop(playerid);


	InterruptActions(targetid); // a thief does not get the thing
	Dialog_Hide(targetid); // the question about a theft can not be answered with tied hands

	if(g_inventory_open[targetid] == 1) // with tied hands the things can not be hidden
		HidePlayerInventory(targetid);

	else if(g_shop_open[targetid] == 1)
		HidePlayerBuy(targetid);


	SetPlayerSpecialActionEx(targetid, SPECIAL_ACTION_CUFFED);
	g_tazer[targetid] = 0;
	TogglePlayerControllableEx(targetid, 1);
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_old_list[playerid]);
	ResetPlayerGun(playerid);
}


static stock BindRemove(playerid, targetid, const text[])
{
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerSpecialActionEx(targetid, SPECIAL_ACTION_NONE);
	RemovePlayerAttachedObjectEx(targetid, 8);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
}


static stock UseHandcuffs(playerid, targetid)
{
	if(!IsLawFaction(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет могут использовать только полиция и ФБР");

		return;
	}


	if(!BindIsPossible(playerid, targetid))
		return;


	BindApply(playerid, targetid);
	SetPlayerAttachedObjectEx(targetid, 8, 19418, 6, 0.037000, 0.039999, -0.019999, -0.400003, -15.500006, 92.200042, 1.131999, 1.000000, 1.659999);
	g_player_info[targetid][pi_cuffed] = 1;
	AccountUpdateInt(targetid, "Cuffed", 1);
}


static stock UseRope(playerid, targetid)
{
	if(!BindIsPossible(playerid, targetid))
		return;


	BindApply(playerid, targetid);
	SetPlayerAttachedObjectEx(targetid, 8, 19088, 6, 0.023000, -0.026000, -0.073000, -119.300086, -94.599998, 32.899997, 0.319999, 0.561999, 0.014000);
	g_player_info[targetid][pi_rope] = 1;
}


static stock UseHandcuffsKey(playerid, targetid)
{
	if(!IsLawFaction(playerid))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Этот предмет могут использовать только полиция и ФБР");

		return;
	}


	if(g_player_info[targetid][pi_cuffed] != 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] На игроке нет наручников");

		return;
	}


	if(!GiveHandsEx(playerid, 1, ITEM_HANDCUFFS))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return;
	}


	BindRemove(playerid, targetid, "снял(a) наручники");
	g_player_info[targetid][pi_cuffed] = 0;
	AccountUpdateInt(targetid, "Cuffed", 0);
}


static stock UseKnife(playerid, targetid)
{
	if(g_player_info[targetid][pi_rope] != 1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не связан");

		return;
	}


	if(!GiveHandsEx(playerid, 1, ITEM_ROPE))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Инвентарь переполнен");

		return;
	}


	BindRemove(playerid, targetid, "развязал(a) верёвку");
	g_player_info[targetid][pi_rope] = 0;
}


static stock UseMedicBag(playerid, targetid)
{
	if(g_player_info[playerid][pi_member] != 7 && g_player_info[playerid][pi_member] != 8)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использовать этот предмет может только медперсонал");

		return;
	}


	if(g_death_timer[targetid] != -1)
	{
		ReanimationStart(playerid, targetid, 50);

		return;
	}


	if(g_player_info[targetid][pi_health_use] > 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок недавно использовал аптечку");

		return;
	}


	new Float:health;

	GetPlayerHealth(targetid, health);
	SetPlayerHealthEx(targetid, health + 100.0);
	g_player_info[targetid][pi_health_use] = 12; // minutes

	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	SetPlayerChatBubble(playerid, "использовал(a) аптечку", COLOR_PURPLE, RADIUS_TAG, 10000);
	SendClientMessage(playerid, COLOR_WARNING, "Вы вылечили игрока %s до %0.0f хп", g_player_info[targetid][pi_name], g_player_info[targetid][pi_health]);
	SendClientMessage(targetid, COLOR_WARNING, "Вас вылечил игрок %s до %0.0f хп", g_player_info[playerid][pi_name], g_player_info[targetid][pi_health]);

	if(g_left_inventory[playerid][li_amount][1] > 1)
		g_left_inventory[playerid][li_amount][1]--;
	else
		ResetPlayerGun(playerid);
}


stock UseItemOnPlayer(playerid, targetid)
{
	if(GetPlayerDistanceFromPoint(targetid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) >= 5.0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок слишком далеко");


	if(g_tazer[playerid] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы оглушены");


	if(g_player_info[playerid][pi_cuffed] == 1)
		return 1;


	if(g_player_info[playerid][pi_rope] == 1)
		return 1;


	if(g_death_timer[playerid] != -1)
		return 1;


	if(!UseTakeSelected(playerid))
		return 1;


	if(g_id_slot_left[playerid] != INV_TD_HANDS)
		return 1;


	switch(g_left_inventory[playerid][li_item][1])
	{
		case ITEM_HANDCUFFS:
			UseHandcuffs(playerid, targetid);

		case ITEM_ROPE:
			UseRope(playerid, targetid);

		case ITEM_HANDCUFFS_KEY:
			UseHandcuffsKey(playerid, targetid);

		case ITEM_ROPE_KNIFE:
			UseKnife(playerid, targetid);

		case ITEM_MEDIC_BAG:
			UseMedicBag(playerid, targetid);
	}


	return 1;
}
