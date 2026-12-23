#if defined _player_player_keys_included
	#endinput
#endif
#define _player_player_keys_included

#include <YSI_Coding\y_hooks>

// OnPlayerKeyStateChange: what the keys do. The functions that return bool tell if the key was used.

#define MODEL_HARVESTER				532
#define MODEL_FARM_TRUCK			414

enum FarmDepotEnum
{
	fdBusiness,
	Float:fdX,
	Float:fdY,
	Float:fdZ
}

static const FARM_DEPOTS[][FarmDepotEnum] =
{
	{79, -382.9776, -1426.3550, 26.3192},
	{50, 1059.5957, -345.8973, 73.9922},
	{75, 1938.4130, 165.4814, 37.2813},
	{74, -101.2177, 16.6306, 3.1172},
	{73, -10.3812, 55.0354, 3.1172},
	{72, -1061.6107, -1195.5032, 129.8281}
};

// Flying of the camera: fire leaves it, jump is fast, walk is slow.
static stock bool:Keys_OnFly(playerid, KEY:newkeys, KEY:released)
{
	if(released & KEY_FIRE)
	{
		GetPlayerObjectPos(playerid, g_Noclipdata[playerid][flyobject], g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
		SetPlayerPos_R(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
		CancelFlyMode(playerid);
		g_Noclipdata[playerid][oldLeftRight] = 0;
		g_Noclipdata[playerid][oldUpDown] = 0;
		g_Noclipdata[playerid][lastmove] = 0;
		g_Noclipdata[playerid][accelmul] = 0.0;
		g_IsCreating[playerid] = false;
		g_IsCamMoving[playerid] = true;
		SetCameraBehindPlayer(playerid);
	}
	else if(newkeys & KEY_JUMP) g_MoveSpeed[playerid] = 300;
	else if(released & KEY_JUMP) g_MoveSpeed[playerid] = 100;
	else if(newkeys & KEY_WALK) g_MoveSpeed[playerid] = 2;
	else if(released & KEY_WALK) g_MoveSpeed[playerid] = 100;
	else return false;
	return true;
}

// Y and N are the answers of the unofficial jobs, the job waits for one of them.
static stock bool:Keys_AnswerJob(playerid, right, wrong)
{
	if(g_PlayerJobKey[playerid] == right) Job_OnRightKey(playerid);
	else if(g_PlayerJobKey[playerid] == wrong) Job_OnWrongKey(playerid);
	else return false;
	return true;
}

static stock Keys_OnLock(playerid)
{
	new area = g_PlayerAreaID[playerid];
	if(area != -1)
	{
		switch(g_AreaType[area])
		{
			case D_GUN_AREA_TYPE_7, D_GUN_AREA_TYPE_25, D_GUN_AREA_TYPE_26, D_GUN_AREA_TYPE_27: callcmd::hlock(playerid);
		}
	}
	callcmd::lock(playerid);
}

// H: doors, terminals, gates and beds of a farm. Out of them - what is in the hands is used on the vehicle.
static stock Keys_OnUse(playerid, area)
{
	new const id = g_AreaId[area];
	switch(g_AreaType[area])
	{
		case D_GUN_AREA_TYPE_7: enter_house(playerid, id);
		case D_GUN_AREA_TYPE_27: exit_house(playerid, id);
		case D_GUN_AREA_TYPE_8: enter_business(playerid, id);
		case D_GUN_AREA_TYPE_9: exit_business(playerid, id);
		case D_GUN_AREA_TYPE_25: car_enter_garage(playerid, id);
		case D_GUN_AREA_TYPE_30: exit_house_garage(playerid, id);
		case D_GUN_AREA_TYPE_26: car_exit_garage(playerid, id);
		case D_GUN_AREA_TYPE_29: cancel_wash(playerid, id);
		case D_GUN_AREA_TYPE_22:
		{
			ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
			Dialog_Open(playerid, Dialog:PayTerminal, DIALOG_STYLE_LIST, "Терминал приёма платежей", ATM_DIALOG, "Далее", "Выход");
		}
		case D_GUN_AREA_TYPE_28:
		{
			ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
			Dialog_Open(playerid, Dialog:BankMenu, DIALOG_STYLE_LIST, "Банковские услуги", BANK_DIALOG, "Выбрать", "Отмена");
		}
		case D_GUN_AREA_TYPE_23: Gate_OnButton(playerid, id);
		case D_GUN_AREA_TYPE_13:
		{
			if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 0 && Plant_Seed(playerid, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1])) Hands_UseOne(playerid);
		}
		default: Use_ItemOnVehicle(g_Targetcar[playerid], playerid);
	}
}

static stock Keys_OnLeave(playerid)
{
	if(g_PlayerInfo[playerid][pReg] == 0 && g_ChangeSkinReg[playerid] == 1) ShowMenuForPlayer(g_HomelessMenu, playerid);
	else if(g_CasinoTableId[playerid] > 0)
	{
		if(g_StatusGame[playerid] >= 1) Dialog_Open(playerid, Dialog:CasinoLeave, DIALOG_STYLE_MSGBOX, "Выход", "Хотите покинуть столик?", "Выбрать", "Отмена");
	}
	else if(g_PlayerInfo[playerid][pAdminLevel] != 0 && GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && !GetPVarInt(playerid, "FlyMode")) ShowMenuForPlayer(g_Reconmenu, playerid);
}

// The vehicles of a business load and unload at their own farm and at the docks of San Fierro.
static stock bool:Depot_Use(playerid, vehicleid)
{
	new class = g_VehicleInfo[vehicleid][Faction], business = g_PlayerInfo[playerid][pBiz];
	if(!(5 <= class <= 10)) return false;
	if(business == -1)
	{
		business = g_PlayerInfo[playerid][pJob];
		if(business == 0) return false;
	}
	if(g_BusinessInfo[business][bClass] != class) return false;

	for(new i; i < sizeof(FARM_DEPOTS); i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, FARM_DEPOTS[i][fdX], FARM_DEPOTS[i][fdY], FARM_DEPOTS[i][fdZ])) continue;
		if(business == FARM_DEPOTS[i][fdBusiness])
		{
			switch(g_VehicleInfo[vehicleid][Model])
			{
				case MODEL_HARVESTER: DB_UnloadItems_Harvester(playerid, business, vehicleid);
				case MODEL_FARM_TRUCK: DB_LoadItems(playerid, business, vehicleid);
			}
		}
		return true;
	}
	if(!IsPlayerInRangeOfPoint(playerid, 20.0, -1669.2607, -46.7725, 4.9562)) return false;
	ShowPlayerUnloadMenu_GET(playerid, vehicleid, 701);
	return true;
}

// The horn opens gates and garages and works at the depots.
static stock bool:Keys_OnHorn(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return false;

	new area = g_PlayerAreaID[playerid];
	if(area != -1)
	{
		switch(g_AreaType[area])
		{
			case D_GUN_AREA_TYPE_24: if(Gate_Open(g_AreaId[area])) return true;
			case D_GUN_AREA_TYPE_25:
			{
				car_enter_garage(playerid, g_AreaId[area]);
				return true;
			}
			case D_GUN_AREA_TYPE_26:
			{
				car_exit_garage(playerid, g_AreaId[area]);
				return true;
			}
		}
	}
	return Depot_Use(playerid, GetPlayerVehicleID(playerid));
}

// The key 2 and the numeric keypad: the work and the vehicle.
static stock Keys_OnNumpad(playerid, KEY:released)
{
	if(released & KEY_SUBMISSION) callcmd::job(playerid);
	else if(released & KEY_ANALOG_DOWN) callcmd::en(playerid);
	else if(released & KEY_ANALOG_UP) callcmd::light(playerid);
	else if(released & KEY_ANALOG_RIGHT) callcmd::limiter(playerid);
	else Keys_OnLock(playerid);
}

// A key works once, when it is released. The keys that are still down do not stop it.
stock bool:Keys_OnChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	new KEY:released = oldkeys & ~newkeys;
	if(GetPVarType(playerid, "FlyMode") == PLAYER_VARTYPE_INT) return Keys_OnFly(playerid, newkeys, released);

	if((oldkeys & KEY_SPRINT) && (oldkeys & KEY_JUMP) && (released & (KEY_SPRINT | KEY_JUMP)))
	{
		AntiBunnyHop(playerid);
		return true;
	}
	if((released & KEY_SPRINT) && g_CasinoTableId[playerid] > 0)
	{
		Casino_OnPlayKey(playerid);
		return true;
	}
	if(released & KEY_YES)
	{
		if(!Keys_AnswerJob(playerid, 2, 1)) ToggleInventory(playerid);
		return true;
	}
	if(released & KEY_CTRL_BACK) // H
	{
		if(g_PlayerAreaID[playerid] != -1)
		{
			Keys_OnUse(playerid, g_PlayerAreaID[playerid]);
			g_FloodUseD[playerid] = g_Unix;
		}
		return true;
	}
	if(released & KEY_NO)
	{
		Keys_AnswerJob(playerid, 1, 2);
		return true;
	}
	if(released & (KEY_SUBMISSION | KEY_ANALOG_DOWN | KEY_ANALOG_UP | KEY_ANALOG_RIGHT | KEY_ANALOG_LEFT))
	{
		Keys_OnNumpad(playerid, released);
		return false;
	}
	if(released & KEY_SECONDARY_ATTACK)
	{
		Keys_OnLeave(playerid);
		return true;
	}
	if(released & KEY_CROUCH) return Keys_OnHorn(playerid);
	if(newkeys & KEY_HANDBRAKE)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && target_player(playerid) == INVALID_PLAYER_ID) target_car(playerid);
		return true;
	}
	return (released & KEY_SPRINT) != KEY:0;
}

stock Action_Stop(playerid, &timer)
{
	if(timer == -1) return;
	ApplyAnimation_R(playerid, "CRIB","CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(timer);
}

// Any key or damage stops the action that takes time.
stock InterruptActions(playerid)
{
	Action_Stop(playerid, g_StolenTimer[playerid]);
	Action_Stop(playerid, g_StolenTimerFarm[playerid]);
	if(g_CarRepairTimer[playerid] != -1 && random(2)) brokeninstrument(playerid, ITEM_TOOLS, "сломал(а) инструменты");
	Action_Stop(playerid, g_CarRepairTimer[playerid]);
	Action_Stop(playerid, g_SearchcoopTimer[playerid]);
	Action_Stop(playerid, g_CarResprayTimer[playerid]);
	if(g_CarRefillTimer[playerid] != -1) PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	Action_Stop(playerid, g_CarRefillTimer[playerid]);
	if(g_DoropenTimer[playerid] != -1) stop_doropen(playerid);
}

hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	InterruptActions(playerid);
	if(!Keys_OnChange(playerid, newkeys, oldkeys) && g_IsAnimating[playerid]) Animation_Stop(playerid);
	return 1;
}
