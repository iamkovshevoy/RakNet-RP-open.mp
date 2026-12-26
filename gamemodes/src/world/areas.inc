#if defined _world_areas_included
	#endinput
#endif
#define _world_areas_included

const AREA_TYPE_CARGO = 4; // зоны заводов места погрузок и разгрузок

#include <YSI_Coding\y_hooks>

// What a player sees and gets when entering an area and what ends when he leaves it. The kind of an area is in g_area_type,
// the item, house, business or table it belongs to is in g_area_id.

static const HINT_KEY_YES[] = "~w~press key ~y~~k~~CONVERSATION_YES~";
static const HINT_KEY_H[] = "~w~press key ~y~~k~~GROUP_CONTROL_BWD~";

// The area where the player stands, -1 - none. A thing on the ground or a plant does not hide the shop or the house around it.
stock AreaFindPlace(playerid)
{
	new const area = g_player_area_id[playerid];

	if(area == -1)
		return -1;


	if(g_area_type[area] != AREA_TYPE_ITEM && g_area_type[area] != AREA_TYPE_PLANT)
		return area;


	new
		areas[32],
		count = min(GetPlayerDynamicAreas(playerid, areas), sizeof areas);

	for(new i = 0; i < count; i++)
	{
		if(areas[i] >= MAX_AREAS)
			continue;


		switch(g_area_type[areas[i]])
		{
			case 0, AREA_TYPE_ITEM, AREA_TYPE_PLANT:
				continue;
		}


		return areas[i];
	}

	return -1;
}


static stock AreaOnItem(playerid, id)
{
	if(g_ground_item_type[id] != 0)
		return;


	new item = g_ground_item_item_id[id];

	if(ITEM_INFO[item][ii_type_used] == 11)
	{
		new text[70];

		format(text, sizeof text, "CALL: %i - ~w~press key ~y~~k~~GROUP_CONTROL_BWD~", g_ground_item_number_id[id]);
		ShowMessageTd(playerid, text, 2, item);
	}
	else
		ShowMessageTd(playerid, HINT_KEY_YES, 2, item);
}


static stock AreaOnFactionDepot(playerid)
{
	if(g_left_inventory[playerid][li_item][1] > 0)
	{
		Dialog_Open(
			playerid,
			Dialog:FactionStoreItem,
			DIALOG_STYLE_MSGBOX,
			"Склад",
			"Вы действительно хотите положить предмет в руках на склад фракции?",
			"Да",
			"Нет"
		);
	}
	else
		SendClientMessage(playerid, COLOR_WARNING, "[!] Возьмите предмет в руки, чтобы положить его на склад фракции");
}


static stock AreaOnMineInfo(playerid)
{
	Dialog_Message(playerid, "Шахта",
	"Тут вы можете устроиться на работу шахтёром\n\
	Для этого спуститесь вглубь карьера и найдите примерочную,\n\
	там вам выдадут спецодежду и необходимый инструмент, а также\n\
	расскажут, что делать дальше\n\n\n\
	Шахта специализируется на добыче железной руды, из которой\n\
	потом на заводе получают металл. Он широко применяется на\n\
	других предприятиях, поэтому регулярная добыча руды очень важна\n\
	для экономики штата", "Выбрать");
}


static stock AreaOnLumberJob(playerid)
{
	if(g_player_unofficial_job[playerid][FOOT_JOB_SAWMILL])
		Dialog_Open(playerid, Dialog:LumberEnd, DIALOG_STYLE_MSGBOX, "Работа лесоруба", "Вы согласны уволиться с работы лесоруба?", "Да", "Нет");
	else
		Dialog_Open(playerid, Dialog:LumberStart, DIALOG_STYLE_MSGBOX, "Работа лесоруба", "Вы согласны устроиться на работу лесоруба?", "Да", "Нет");
}


static stock AreaOnMineJob(playerid)
{
	if(g_player_unofficial_job[playerid][FOOT_JOB_MINE])
		Dialog_Open(playerid, Dialog:MineEnd, DIALOG_STYLE_MSGBOX, "Работа шахтёра", "Вы действительно желаете закончить рабочий день?", "Да", "Нет");
	else
		Dialog_Open(playerid, Dialog:MineStart, DIALOG_STYLE_MSGBOX, "Работа шахтёра", "Вы желаете начать добычу руды?", "Да", "Нет");
}


static stock AreaOnFactoryJob(playerid)
{
	if(g_player_unofficial_job[playerid][FOOT_JOB_FACTORY])
	{
		Dialog_Open(
			playerid,
			Dialog:FactoryEnd,
			DIALOG_STYLE_MSGBOX,
			"Работник производственного цеха",
			"Вы действительно желаете закончить рабочий день?",
			"Да",
			"Нет"
		);
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:FactoryStart,
			DIALOG_STYLE_MSGBOX,
			"Работник производственного цеха",
			"Вы действительно желаете начать рабочий день?",
			"Да",
			"Нет"
		);
	}
}


static stock AreaOnArmsFactoryJob(playerid)
{
	if(g_player_unofficial_job[playerid][FOOT_JOB_ARMS])
	{
		Dialog_Open(
			playerid,
			Dialog:ArmsFactoryEnd,
			DIALOG_STYLE_MSGBOX,
			"Работник военного завода",
			"Вы действительно желаете закончить рабочий день?",
			"Да",
			"Нет"
		);
	}

	else if(g_player_info[playerid][pi_member] != 10 || g_player_info[playerid][pi_rank] < 10)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Только для военных Зоны 51 с 10 ранга");

	else
	{
		Dialog_Open(
			playerid,
			Dialog:ArmsFactoryStart,
			DIALOG_STYLE_MSGBOX,
			"Работник военного завода",
			"Вы действительно желаете начать рабочий день?",
			"Да",
			"Нет"
		);
	}
}


static stock AreaOnAmmoBarge(playerid)
{
	if(g_player_info[playerid][pi_member] != 9)
		return;


	if(g_player_info[playerid][pi_rank] < 10)
		return;


	JobClearOnFoot(playerid);
	g_player_unofficial_job[playerid][FOOT_JOB_BARGE] = true;
	JobNextPoint(playerid, FOOT_JOB_BARGE, 1.0);
}


// Places that exist once, they are told apart by the id of the area
static stock AreaOnMarker(playerid, areaid)
{
	if(areaid == g_mine_info_area)
		AreaOnMineInfo(playerid);

	else if(areaid == g_job_area_lumber)
		AreaOnLumberJob(playerid);

	else if(areaid == g_mine_clothes_area)
		AreaOnMineJob(playerid);

	else if(areaid == g_factory_area)
		AreaOnFactoryJob(playerid);

	else if(areaid == g_arms_factory_area)
		AreaOnArmsFactoryJob(playerid);

	else if(areaid == g_ammo_barge_area)
		AreaOnAmmoBarge(playerid);

	else if(areaid == g_traffic_rules_area && g_tut_state[playerid] == -1)
	{
		g_tut_state[playerid] = 0;
		LessonShowNext(playerid);
	}

	else if(areaid == g_job_area_ls && g_tut_state[playerid] == -1)
	{
		g_tut_state[playerid] = -5;
		Dialog_Open(playerid, Dialog:JobApply, DIALOG_STYLE_MSGBOX, "Устройство на работу", "Посмотреть список доступных работ?", "Да", "Нет");
	}
}


static stock AreaOnHangar(playerid)
{
	if(g_player_info[playerid][pi_hangar] == 0)
	{
		Dialog_Open(
			playerid,
			Dialog:HangarBuy,
			DIALOG_STYLE_MSGBOX,
			"Аэропорт",
			"Хотите купить ангар?\nАнгар открывает вам доступ к воздушному транспорту.\nЦена: 100 000$",
			"Да",
			"Нет"
		);
	}
	else
	{
		Dialog_Open(
			playerid,
			Dialog:HangarBuy,
			DIALOG_STYLE_MSGBOX,
			"Аэропорт",
			"Хотите увеличить вместимость ангара?\nВы сможете хранить больше воздушного транспорта.\nЦена улучшения: 100 000$",
			"Да",
			"Нет"
		);
	}
}


static stock AreaOnCasinoTable(playerid, tableid)
{
	g_casino_table_id[playerid] = tableid;
	g_status_game[playerid] = 0;

	new text[67];

	format(
		text,
		sizeof text,
		"~w~press key ~y~~k~~PED_SPRINT~ ~w~I ~y~bet %i$ - %i$",
		g_casino_play[tableid][ct_min_price],
		g_casino_play[tableid][ct_max_price]
	);
	ShowMessageTd(playerid, text, 0);
}


static stock AreaOnHouse(playerid, houseid)
{
	new sign[17] = "~y~OPEN";

	if(g_house_info[houseid][hi_owned] <= -1)
		sign = "~y~FOR SALE";

	else if(g_house_info[houseid][hi_lock] != 0)
		sign = "~r~LOCKED";


	new text[70];

	format(text, sizeof text, "HOUSE %i %s~w~ - press key ~y~~k~~GROUP_CONTROL_BWD~", houseid, sign);
	ShowMessageTd(playerid, text, 0);
}


static stock AreaOnBusiness(playerid, businessid)
{
	new text[60];

	format(text, sizeof text, "BUSINESS %i - ~w~press key ~y~~k~~GROUP_CONTROL_BWD~", businessid);
	ShowMessageTd(playerid, text, 0);
}


static stock AreaOnParking(playerid, id)
{
	new text[78];

	format(text, sizeof text, "PARK ZONE %i~w~ - press key ~y~~k~~CONVERSATION_YES~ and press PARK", id);
	ShowMessageTd(playerid, text, 0);
}


static stock AreaOnBusinessUnload(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if(vehicleid != 0
	&& g_player_info[playerid][pi_job] == 4
	&& g_vehicle_info[vehicleid][vi_faction] == 38
	&& GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		ShowMessageTd(playerid, HINT_KEY_YES, 0);
}


static stock AreaOnFarm(playerid, businessid)
{
	new text[50];

	format(text, sizeof text, "~w~Welcome to Farm ~y~%s", g_business_info[businessid][bi_message]);
	ShowMessageTd(playerid, text, 0);
}


// A combine takes a grown plant when driving over it
static stock bool:PlantTakeByCombine(playerid, vehicleid, areaid, id)
{
	new item = g_ground_item_item_id[id];

	if(g_unix <= g_ground_item_expire_time[id])
		return false;


	if(ITEM_INFO[item][ii_type_used] != 5)
		return false;


	if(!HasVehicleSpace(vehicleid))
		return false;


	VehicleCloseBootWindows(vehicleid); // an open window does not see the new harvest

	if(!VehicleLoadItem(vehicleid, ITEM_INFO[item][ii_gun_id], 1))
		return false;


	new previous_area = g_player_area_id[playerid];

	GroundItemRemove(areaid, id);
	g_player_area_id[playerid] = previous_area; // the player is still on the field


	return true;
}


// Returns false if the plant is gone
static stock bool:AreaOnPlant(playerid, areaid, id)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if(g_vehicle_info[vehicleid][vi_model] == 532)
	{
		if(PlantTakeByCombine(playerid, vehicleid, areaid, id))
			return false;
	}

	else if(g_unix < g_ground_item_expire_time[id])
	{
		new text[60];

		format(text, sizeof text, "~y~The Growth ~w~I ~y~%i", g_ground_item_expire_time[id] - g_unix);
		ShowMessageTd(playerid, text, 0);
	}

	else
		ShowMessageTd(playerid, HINT_KEY_YES, 0);


	g_player_temp[playerid][pt_area_id] = areaid;


	return true;
}


static stock AreaOnEnter(playerid, areaid)
{
	new
		type = g_area_type[areaid],
		id = g_area_id[areaid];

	switch(type)
	{
		case AREA_TYPE_ITEM:
			AreaOnItem(playerid, id);

		case AREA_TYPE_FACTION_DEPOT:
			AreaOnFactionDepot(playerid);

		case AREA_TYPE_MARKER:
			AreaOnMarker(playerid, areaid);

		case AREA_TYPE_CASINO_TABLE:
			AreaOnCasinoTable(playerid, id);

		case AREA_TYPE_HOUSE_ENTRANCE, AREA_TYPE_GARAGE_ENTRANCE:
			AreaOnHouse(playerid, id);

		case AREA_TYPE_BUSINESS_ENTRANCE:
			AreaOnBusiness(playerid, id);

		case AREA_TYPE_BUSINESS_UNLOAD:
			AreaOnBusinessUnload(playerid);

		case AREA_TYPE_FARM_FIELD:
			AreaOnFarm(playerid, id);

		case AREA_TYPE_PLANT:
			if(!AreaOnPlant(playerid, areaid, id))
				return;

		case AREA_TYPE_AIRPORT_HANGAR:
			AreaOnHangar(playerid);

		case AREA_TYPE_HOUSE_GARAGE, AREA_TYPE_VEHICLE_LOAD:
			AreaOnParking(playerid, id);

		// fuel, factories and their depots
		case AREA_TYPE_CARGO, AREA_TYPE_GAS_STATION, AREA_TYPE_OIL_REFINERY..AREA_TYPE_DOCKS:
			ShowMessageTd(playerid, HINT_KEY_YES, 0);

		// ways out of a business, a garage and a house, the bank
		case AREA_TYPE_BUSINESS_EXIT, AREA_TYPE_GARAGE_EXIT, AREA_TYPE_HOUSE_EXIT, AREA_TYPE_BANK, AREA_TYPE_GARAGE_TO_HOUSE:
			ShowMessageTd(playerid, HINT_KEY_H, 0);

		// shower
		case AREA_TYPE_WASHROOM:
		{
			ShowMessageTd(playerid, HINT_KEY_H, 0);
			WashOnEnterArea(playerid);
		}

		// cash machines and gate buttons are used on foot, the gate of the driving school from a vehicle
		case AREA_TYPE_CASH_MACHINE, AREA_TYPE_GATE_BUTTON:
			if(!IsPlayerInAnyVehicle(playerid))
				ShowMessageTd(playerid, HINT_KEY_H, 0);

		case AREA_TYPE_GATE_BUTTON_SCHOOL:
			if(IsPlayerInAnyVehicle(playerid))
				ShowMessageTd(playerid, HINT_KEY_H, 0);

		// airports
		case AREA_TYPE_AIRPORT_LS_SMALL, AREA_TYPE_AIRPORT_LS_BIG, AREA_TYPE_AIRPORT_SF_SMALL..AREA_TYPE_AIRPORT_LV_HELI:
			ShowMessageTd(playerid, "AIRPORT~w~ - press key ~y~~k~~CONVERSATION_YES~ and press PARK", 0);

		// shops
		default:
			if(type >= AREA_TYPE_SHOP_GUNS)
				ShowMessageTd(playerid, "~w~press key ~y~~k~~CONVERSATION_YES~~w~ and ~y~BUY", 0);
	}


	g_player_area_id[playerid] = areaid;
}


static stock AreaOnLeaveCasinoTable(playerid)
{
	if(g_casino_table_id[playerid] != 0 && g_status_game[playerid] > 0 && CasinoFreeSeat(playerid))
	{
		TogglePlayerControllableEx(playerid, 1);
		SetCameraBehindPlayer(playerid);
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	}


	g_casino_table_id[playerid] = g_status_game[playerid] = g_casino_sector_key[playerid] = 0;
}


static stock AreaOnLeaveFarm(playerid, businessid)
{
	new text[50];

	format(text, sizeof text, "~w~Goodbye to Farm ~y~%s", g_business_info[businessid][bi_message]);
	ShowMessageTd(playerid, text, 0, 0, 0);
}


hook OnPlayerEnterDynamicArea(playerid, areaid)
{
	if(areaid < MAX_AREAS && g_area_type[areaid] != 0)
		AreaOnEnter(playerid, areaid);

	return 1;
}


hook OnPlayerLeaveDynamicArea(playerid, areaid)
{
	if(areaid == g_ammo_barge_area && g_player_unofficial_job[playerid][FOOT_JOB_BARGE])
	{
		JobClearOnFoot(playerid);
		DisablePlayerCheckpoint(playerid);
	}


	if(areaid >= MAX_AREAS)
		return 1;


	if(g_player_temp[playerid][pt_area_id] == areaid)
		g_player_temp[playerid][pt_area_id] = 0;


	new player_areas[1] = -1; // he may still be in another one

	GetPlayerDynamicAreas(playerid, player_areas);
	g_player_area_id[playerid] = player_areas[0];

	switch(g_area_type[areaid])
	{
		case AREA_TYPE_CASINO_TABLE:
			AreaOnLeaveCasinoTable(playerid);

		case AREA_TYPE_FARM_FIELD:
			AreaOnLeaveFarm(playerid, g_area_id[areaid]);
	}


	return 1;
}
