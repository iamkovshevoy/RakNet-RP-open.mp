#if defined _world_areas_included
	#endinput
#endif
#define _world_areas_included

#include <YSI_Coding\y_hooks>

// What a player sees and gets when entering an area and what ends when he leaves it. The kind of an area is in g_AreaType,
// the item, house, business or table it belongs to is in g_AreaId.

static const HINT_KEY_YES[] = "~w~press key ~y~~k~~CONVERSATION_YES~";
static const HINT_KEY_H[] = "~w~press key ~y~~k~~GROUP_CONTROL_BWD~";

static stock Area_OnItem(playerid, id)
{
	if(g_DGunType[id] != 0) return;

	new item = g_DGunItemId[id];
	if(ITEM_INFO[item][type_used] == 11)
	{
		new text[70];
		format(text, sizeof(text), "CALL: %i - ~w~press key ~y~~k~~GROUP_CONTROL_BWD~", g_DGunNumberId[id]);
		ShowMessageTD(playerid, text, 2, item);
	}
	else ShowMessageTD(playerid, HINT_KEY_YES, 2, item);
}

static stock Area_OnFactionDepot(playerid)
{
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] > 0) Dialog_Open(playerid, Dialog:FactionStoreItem, DIALOG_STYLE_MSGBOX, "Склад", "Вы действительно хотите положить предмет в руках на склад фракции?", "Да", "Нет");
	else SendClientMessage(playerid, COLOR_WARNING, "[!] Возьмите предмет в руки чтобы положить его на склад фракции");
}

static stock Area_OnMineInfo(playerid)
{
	Dialog_Message(playerid, "Шахта",
	"Тут Вы можете устроиться на работу шахтёром\n\
	Для этого спуститесь в глубь Каррера и найдите примерочную,\n\
	там Вам выдадут спецодежду и необходимый инструмент, а также\n\
	расскажут что делать дальше\n\n\n\
	Шахта специализируется на добыче железной руды, из которой\n\
	потом на заводе получают металл. Он широко применяется на\n\
	других предприятиях, поэтому регулярная добыча руды очень важна\n\
	для экономики штата", "Выбрать");
}

static stock Area_OnLumberJob(playerid)
{
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_SAWMILL]) Dialog_Open(playerid, Dialog:LumberEnd, DIALOG_STYLE_MSGBOX, "Работа лесоруба", "Вы согласны уволиться с работы лесоруба?", "Да", "Нет");
	else Dialog_Open(playerid, Dialog:LumberStart, DIALOG_STYLE_MSGBOX, "Работа лесоруба", "Вы согласны устроиться на работу лесоруба?", "Да", "Нет");
}

static stock Area_OnMineJob(playerid)
{
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_MINE]) Dialog_Open(playerid, Dialog:MineEnd, DIALOG_STYLE_MSGBOX, "Работа шахтера", "Вы действительно желаете закончить рабочий день?", "Да", "Нет");
	else Dialog_Open(playerid, Dialog:MineStart, DIALOG_STYLE_MSGBOX, "Работа шахтера", "Вы желаете начать добычу руды?", "Да", "Нет");
}

static stock Area_OnFactoryJob(playerid)
{
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_FACTORY]) Dialog_Open(playerid, Dialog:FactoryEnd, DIALOG_STYLE_MSGBOX, "Работник производственного цеха", "Вы действительно желаете закончить рабочий день?", "Да", "Нет");
	else Dialog_Open(playerid, Dialog:FactoryStart, DIALOG_STYLE_MSGBOX, "Работник производственного цеха", "Вы действительно желаете начать рабочий день?", "Да", "Нет");
}

static stock Area_OnArmsFactoryJob(playerid)
{
	if(g_PlayerUnofficialJob[playerid][FOOT_JOB_ARMS]) Dialog_Open(playerid, Dialog:ArmsFactoryEnd, DIALOG_STYLE_MSGBOX, "Работник военного завода", "Вы действительно желаете закончить рабочий день?", "Да", "Нет");
	else if(g_PlayerInfo[playerid][pMember] != 10 || g_PlayerInfo[playerid][pRank] < 10) SendClientMessage(playerid, COLOR_WARNING, "[!] Только для армии 51 (10+ ранг)");
	else Dialog_Open(playerid, Dialog:ArmsFactoryStart, DIALOG_STYLE_MSGBOX, "Работник военного завода", "Вы действительно желаете начать рабочий день?", "Да", "Нет");
}

static stock Area_OnAmmoBarge(playerid)
{
	if(g_PlayerInfo[playerid][pMember] != 9 || g_PlayerInfo[playerid][pRank] < 10) return;

	Job_ClearOnFoot(playerid);
	g_PlayerUnofficialJob[playerid][FOOT_JOB_BARGE] = true;
	Job_NextPoint(playerid, FOOT_JOB_BARGE, 1.0);
}

// Places that exist once, they are told apart by the id of the area
static stock Area_OnMarker(playerid, areaid)
{
	if(areaid == g_MineInfoArea) Area_OnMineInfo(playerid);
	else if(areaid == g_JobAreaLumber) Area_OnLumberJob(playerid);
	else if(areaid == g_MineClothesArea) Area_OnMineJob(playerid);
	else if(areaid == g_FactoryArea) Area_OnFactoryJob(playerid);
	else if(areaid == g_ArmsFactoryArea) Area_OnArmsFactoryJob(playerid);
	else if(areaid == g_AmmoBargeArea) Area_OnAmmoBarge(playerid);
	else if(areaid == g_TrafficRulesArea && g_TutState[playerid] == -1)
	{
		g_TutState[playerid] = 0;
		Lesson_ShowNext(playerid);
	}
	else if(areaid == g_JobAreaLs && g_TutState[playerid] == -1)
	{
		g_TutState[playerid] = -5;
		Dialog_Open(playerid, Dialog:JobApply, DIALOG_STYLE_MSGBOX, "Устройство на работу", "Посмотреть список доступных работ?", "Да", "Нет");
	}
}

static stock Area_OnHangar(playerid)
{
	if(g_PlayerInfo[playerid][pHangar] == 0) Dialog_Open(playerid, Dialog:HangarBuy, DIALOG_STYLE_MSGBOX, "Аэропорт", "Хотите купить ангар?\nАнгар открывает вам доступ к воздушному транспорту.\nцена: 100 000$", "Да", "Нет");
	else Dialog_Open(playerid, Dialog:HangarBuy, DIALOG_STYLE_MSGBOX, "Аэропорт", "Хотите увеличить вместимость ангара?\nВы сможете хранить больше воздушного транспорта.\nцена улучшения: 100 000$", "Да", "Нет");
}

static stock Area_OnCasinoTable(playerid, tableid)
{
	g_CasinoTableId[playerid] = tableid;
	g_StatusGame[playerid] = 0;

	new text[67];
	format(text, sizeof(text), "~w~press key ~y~~k~~PED_SPRINT~ ~w~I ~y~bet %i$ - %i$", g_CasinoPlay[tableid][min_price], g_CasinoPlay[tableid][max_price]);
	ShowMessageTD(playerid, text, 0);
}

static stock Area_OnHouse(playerid, houseid)
{
	new sign[17] = "~y~OPEN";
	if(g_HouseInfo[houseid][hOwned] <= -1) sign = "~y~FOR SALE";
	else if(g_HouseInfo[houseid][hLock]) sign = "~r~LOCKED";

	new text[70];
	format(text, sizeof(text), "HOUSE %i %s~w~ - press key ~y~~k~~GROUP_CONTROL_BWD~", houseid, sign);
	ShowMessageTD(playerid, text, 0);
}

static stock Area_OnBusiness(playerid, businessid)
{
	new text[60];
	format(text, sizeof(text), "BIZNES %i - ~w~press key ~y~~k~~GROUP_CONTROL_BWD~", businessid);
	ShowMessageTD(playerid, text, 0);
}

static stock Area_OnParking(playerid, id)
{
	new text[78];
	format(text, sizeof(text), "PARK ZONE %i~w~ - press key ~y~~k~~CONVERSATION_YES~ and press PARK", id);
	ShowMessageTD(playerid, text, 0);
}

static stock Area_OnBusinessUnload(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(vehicleid
	&& g_PlayerInfo[playerid][pJob] == 4
	&& g_VehicleInfo[vehicleid][Faction] == 38
	&& GetPlayerState(playerid) == PLAYER_STATE_DRIVER) ShowMessageTD(playerid, HINT_KEY_YES, 0);
}

static stock Area_OnFarm(playerid, businessid)
{
	new text[50];
	format(text, sizeof(text), "~w~Welcome to Farm ~y~%s", g_BusinessInfo[businessid][bMessage]);
	ShowMessageTD(playerid, text, 0);
}

// A combine takes a grown plant when driving over it
static stock bool:Plant_TakeByCombine(playerid, vehicleid, areaid, id)
{
	new item = g_DGunItemId[id];
	if(g_Unix <= g_DGunExpireTime[id] || ITEM_INFO[item][type_used] != 5) return false;
	if(!HasVehicleSpace(vehicleid) || !LOAD_Vehicle(vehicleid, ITEM_INFO[item][gun_id], 1)) return false;

	new previousArea = g_PlayerAreaID[playerid];
	DGun_Remove(areaid, id);
	g_PlayerAreaID[playerid] = previousArea; // the player is still on the field
	return true;
}

// Returns false if the plant is gone
static stock bool:Area_OnPlant(playerid, areaid, id)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(g_VehicleInfo[vehicleid][Model] == 532)
	{
		if(Plant_TakeByCombine(playerid, vehicleid, areaid, id)) return false;
	}
	else if(g_Unix < g_DGunExpireTime[id])
	{
		new text[60];
		format(text, sizeof(text), "~y~The Growth ~w~I ~y~%i", g_DGunExpireTime[id] - g_Unix);
		ShowMessageTD(playerid, text, 0);
	}
	else ShowMessageTD(playerid, HINT_KEY_YES, 0);

	SetPVarInt(playerid, "freezeid", areaid);
	return true;
}

static stock Area_OnEnter(playerid, areaid)
{
	new type = g_AreaType[areaid], id = g_AreaId[areaid];
	switch(type)
	{
		case D_GUN_AREA_TYPE_1: Area_OnItem(playerid, id);
		case D_GUN_AREA_TYPE_2: Area_OnFactionDepot(playerid);
		case D_GUN_AREA_TYPE_3: Area_OnMarker(playerid, areaid);
		case D_GUN_AREA_TYPE_5: Area_OnCasinoTable(playerid, id);
		case D_GUN_AREA_TYPE_7, D_GUN_AREA_TYPE_25: Area_OnHouse(playerid, id);
		case D_GUN_AREA_TYPE_8: Area_OnBusiness(playerid, id);
		case D_GUN_AREA_TYPE_10: Area_OnBusinessUnload(playerid);
		case D_GUN_AREA_TYPE_13: Area_OnFarm(playerid, id);
		case D_GUN_AREA_TYPE_14: if(!Area_OnPlant(playerid, areaid, id)) return;
		case D_GUN_AREA_TYPE_59: Area_OnHangar(playerid);
		case D_GUN_AREA_TYPE_34, D_GUN_AREA_TYPE_65: Area_OnParking(playerid, id);

		// fuel, factories and their depots
		case D_GUN_AREA_TYPE_4, D_GUN_AREA_TYPE_6, D_GUN_AREA_TYPE_35 .. D_GUN_AREA_TYPE_42: ShowMessageTD(playerid, HINT_KEY_YES, 0);

		// ways out of a business, a garage and a house, the bank
		case D_GUN_AREA_TYPE_9, D_GUN_AREA_TYPE_26, D_GUN_AREA_TYPE_27, D_GUN_AREA_TYPE_28, D_GUN_AREA_TYPE_30: ShowMessageTD(playerid, HINT_KEY_H, 0);

		// shower
		case D_GUN_AREA_TYPE_29:
		{
			ShowMessageTD(playerid, HINT_KEY_H, 0);
			start_wash_if_enter_area(playerid);
		}

		// cash machines and gate buttons are used on foot, the gate of the driving school from a vehicle
		case D_GUN_AREA_TYPE_22, D_GUN_AREA_TYPE_23: if(!IsPlayerInAnyVehicle(playerid)) ShowMessageTD(playerid, HINT_KEY_H, 0);
		case D_GUN_AREA_TYPE_24: if(IsPlayerInAnyVehicle(playerid)) ShowMessageTD(playerid, HINT_KEY_H, 0);

		// airports
		case D_GUN_AREA_TYPE_58, D_GUN_AREA_TYPE_60, D_GUN_AREA_TYPE_66 .. D_GUN_AREA_TYPE_72: ShowMessageTD(playerid, "AIRPORT~w~ - press key ~y~~k~~CONVERSATION_YES~ and press PARK", 0);

		// shops
		default: if(type >= D_GUN_AREA_TYPE_43) ShowMessageTD(playerid, "~w~press key ~y~~k~~CONVERSATION_YES~~w~ and ~y~BUY", 0);
	}
	g_PlayerAreaID[playerid] = areaid;
}

static stock Area_OnLeaveCasinoTable(playerid)
{
	if(g_CasinoTableId[playerid] && g_StatusGame[playerid] > 0 && Casino_FreeSeat(playerid))
	{
		TogglePlayerControllable_R(playerid, 1);
		SetCameraBehindPlayer(playerid);
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	}
	g_CasinoTableId[playerid] = g_StatusGame[playerid] = g_CasinoSectorKey[playerid] = 0;
}

static stock Area_OnLeaveFarm(playerid, businessid)
{
	new text[50];
	format(text, sizeof(text), "~w~Goodbye to Farm ~y~%s", g_BusinessInfo[businessid][bMessage]);
	ShowMessageTD(playerid, text, 0, 0, 0);
}

hook OnPlayerEnterDynamicArea(playerid, areaid)
{
	if(areaid < MAX_AREAS && g_AreaType[areaid] != 0) Area_OnEnter(playerid, areaid);
	return 1;
}

hook OnPlayerLeaveDynamicArea(playerid, areaid)
{
	g_FloodUseD[playerid] = g_Unix;
	if(areaid == g_AmmoBargeArea && g_PlayerUnofficialJob[playerid][FOOT_JOB_BARGE])
	{
		Job_ClearOnFoot(playerid);
		DisablePlayerCheckpoint(playerid);
	}
	if(areaid >= MAX_AREAS) return 1;

	if(GetPVarInt(playerid, "freezeid") == areaid) DeletePVar(playerid, "freezeid");
	new playerAreas[1] = -1; // he may still be in another one
	GetPlayerDynamicAreas(playerid, playerAreas);
	g_PlayerAreaID[playerid] = playerAreas[0];

	switch(g_AreaType[areaid])
	{
		case D_GUN_AREA_TYPE_5: Area_OnLeaveCasinoTable(playerid);
		case D_GUN_AREA_TYPE_13: Area_OnLeaveFarm(playerid, g_AreaId[areaid]);
	}
	return 1;
}
