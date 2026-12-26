#if defined _player_player_keys_included
	#endinput
#endif
#define _player_player_keys_included

#include <YSI_Coding\y_hooks>

// OnPlayerKeyStateChange: what the keys do. The functions that return bool tell if the key was used.

const MODEL_HARVESTER = 532;
const MODEL_FARM_TRUCK = 414;

static enum E_FARM_DEPOT
{
	fmd_business,
	Float:fmd_x,
	Float:fmd_y,
	Float:fmd_z
}

static const FARM_DEPOTS[][E_FARM_DEPOT] =
{
	{79, -382.9776, -1426.3550, 26.3192},
	{50, 1059.5957, -345.8973, 73.9922},
	{75, 1938.4130, 165.4814, 37.2813},
	{74, -101.2177, 16.6306, 3.1172},
	{73, -10.3812, 55.0354, 3.1172},
	{72, -1061.6107, -1195.5032, 129.8281}
};

// Flying of the camera: fire leaves it, jump is fast, walk is slow.
static stock bool:KeysOnFly(playerid, KEY:newkeys, KEY:released)
{
	if(released & KEY_FIRE)
	{
		GetPlayerObjectPos(playerid, g_noclip_data[playerid][nc_flyobject], g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
		SetPlayerPosEx(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
		CancelFlyMode(playerid);
		g_noclip_data[playerid][nc_old_left_right] = 0;
		g_noclip_data[playerid][nc_old_up_down] = 0;
		g_noclip_data[playerid][nc_lastmove] = 0;
		g_noclip_data[playerid][nc_accelmul] = 0.0;
		g_is_cam_moving[playerid] = true;
		SetCameraBehindPlayer(playerid);
	}

	else if(newkeys & KEY_JUMP)
		g_move_speed[playerid] = 300;

	else if(released & KEY_JUMP)
		g_move_speed[playerid] = 100;

	else if(newkeys & KEY_WALK)
		g_move_speed[playerid] = 2;

	else if(released & KEY_WALK)
		g_move_speed[playerid] = 100;

	else
		return false;

	return true;
}


// Y and N are the answers of the unofficial jobs, the job waits for one of them.
static stock bool:KeysAnswerJob(playerid, right, wrong)
{
	if(g_player_job_key[playerid] == right)
		JobOnRightKey(playerid);

	else if(g_player_job_key[playerid] == wrong)
		JobOnWrongKey(playerid);

	else
		return false;

	return true;
}


static stock KeysOnLock(playerid)
{
	new area = g_player_area_id[playerid];

	if(area != -1)
	{
		switch(g_area_type[area])
		{
			case AREA_TYPE_HOUSE_ENTRANCE, AREA_TYPE_GARAGE_ENTRANCE, AREA_TYPE_GARAGE_EXIT, AREA_TYPE_HOUSE_EXIT:
				callcmd::hlock(playerid);
		}
	}


	callcmd::lock(playerid);
}


// H: doors, terminals, gates and beds of a farm. Out of them - what is in the hands is used on the vehicle.
static stock KeysOnUse(playerid, area)
{
	new const id = g_area_id[area];

	switch(g_area_type[area])
	{
		case AREA_TYPE_HOUSE_ENTRANCE:
			HouseEnter(playerid, id);

		case AREA_TYPE_HOUSE_EXIT:
			HouseExit(playerid, id);

		case AREA_TYPE_BUSINESS_ENTRANCE:
			BusinessEnter(playerid, id);

		case AREA_TYPE_BUSINESS_EXIT:
			BusinessExit(playerid, id);

		case AREA_TYPE_GARAGE_ENTRANCE:
			GarageEnterVehicle(playerid, id);

		case AREA_TYPE_GARAGE_TO_HOUSE:
			HouseExitGarage(playerid, id);

		case AREA_TYPE_GARAGE_EXIT:
			GarageExitVehicle(playerid, id);

		case AREA_TYPE_WASHROOM:
			WashCancel(playerid, id);

		case AREA_TYPE_CASH_MACHINE:
		{
			ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
			Dialog_Open(playerid, Dialog:PayTerminal, DIALOG_STYLE_LIST, "Терминал приёма платежей", ATM_DIALOG, "Далее", "Выход");
		}

		case AREA_TYPE_BANK:
		{
			ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
			Dialog_Open(playerid, Dialog:BankMenu, DIALOG_STYLE_LIST, "Банковские услуги", BANK_DIALOG, "Выбрать", "Отмена");
		}

		case AREA_TYPE_GATE_BUTTON:
			GateOnButton(playerid, id);

		case AREA_TYPE_FARM_FIELD:
		{
			if(g_left_inventory[playerid][li_amount][1] > 0 && PlantSeed(playerid, g_left_inventory[playerid][li_item][1]))
				HandsUseOne(playerid);
			else
				UseHandsOnTarget(playerid);
		}

		default:
			UseHandsOnTarget(playerid);
	}
}


static stock KeysOnLeave(playerid)
{
	if(g_player_info[playerid][pi_registered] == 0 && g_change_skin_reg[playerid] == 1)
		ShowMenuForPlayer(g_homeless_menu, playerid);

	else if(g_casino_table_id[playerid] > 0)
	{
		if(g_status_game[playerid] >= 1)
			Dialog_Open(playerid, Dialog:CasinoLeave, DIALOG_STYLE_MSGBOX, "Выход", "Хотите покинуть столик?", "Выбрать", "Отмена");
	}

	else if(g_player_info[playerid][pi_admin_level] != 0 && GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && !g_player_temp[playerid][pt_flying])
		ShowMenuForPlayer(g_recon_menu, playerid);
}


// The vehicles of a business load and unload at their own farm and at the docks of San Fierro.
static stock bool:DepotUse(playerid, vehicleid)
{
	new
		class = g_vehicle_info[vehicleid][vi_faction],
		business = g_player_info[playerid][pi_business];

	if(!(5 <= class <= 10))
		return false;


	if(business == -1)
	{
		business = g_player_info[playerid][pi_job];

		if(business == 0)
			return false;
	}


	if(g_business_info[business][bi_class] != class)
		return false;


	for(new i = 0; i < sizeof FARM_DEPOTS; i++)
	{
		if(!IsPlayerInRangeOfPoint(playerid, 10.0, FARM_DEPOTS[i][fmd_x], FARM_DEPOTS[i][fmd_y], FARM_DEPOTS[i][fmd_z]))
			continue;


		if(business == FARM_DEPOTS[i][fmd_business])
		{
			switch(g_vehicle_info[vehicleid][vi_model])
			{
				case MODEL_HARVESTER:
					DbUnloadHarvesterItems(playerid, business, vehicleid);

				case MODEL_FARM_TRUCK:
					DbLoadItems(playerid, business, vehicleid);
			}
		}


		return true;
	}


	if(!IsPlayerInRangeOfPoint(playerid, 20.0, -1669.2607, -46.7725, 4.9562))
		return false;


	CargoShowUnloadAll(playerid, vehicleid, 701);


	return true;
}


// The horn opens gates and garages and works at the depots.
static stock bool:KeysOnHorn(playerid)
{
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return false;


	new area = g_player_area_id[playerid];

	if(area != -1)
	{
		switch(g_area_type[area])
		{
			case AREA_TYPE_GATE_BUTTON_SCHOOL:
				if(GateOpen(g_area_id[area]))
					return true;

			case AREA_TYPE_GARAGE_ENTRANCE:
			{
				GarageEnterVehicle(playerid, g_area_id[area]);

				return true;
			}

			case AREA_TYPE_GARAGE_EXIT:
			{
				GarageExitVehicle(playerid, g_area_id[area]);

				return true;
			}
		}
	}


	return DepotUse(playerid, GetPlayerVehicleID(playerid));
}


// The key 2 and the numeric keypad: the work and the vehicle.
static stock KeysOnNumpad(playerid, KEY:released)
{
	if(released & KEY_SUBMISSION)
		callcmd::job(playerid);

	else if(released & KEY_ANALOG_DOWN)
		callcmd::en(playerid);

	else if(released & KEY_ANALOG_UP)
		callcmd::light(playerid);

	else if(released & KEY_ANALOG_RIGHT)
		callcmd::limiter(playerid);

	else
		KeysOnLock(playerid);
}


// A key works once, when it is released. The keys that are still down do not stop it.
static stock bool:KeysOnChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	new KEY:released = oldkeys & ~newkeys;

	if(g_player_temp[playerid][pt_flying])
		return KeysOnFly(playerid, newkeys, released);


	if((oldkeys & KEY_SPRINT) && (oldkeys & KEY_JUMP) && (released & (KEY_SPRINT | KEY_JUMP)))
	{
		AntiBunnyHop(playerid);

		return true;
	}


	if((released & KEY_SPRINT) && g_casino_table_id[playerid] > 0)
	{
		CasinoOnPlayKey(playerid);

		return true;
	}


	if(released & KEY_YES)
	{
		if(!KeysAnswerJob(playerid, 2, 1))
			ToggleInventory(playerid);

		return true;
	}


	if(released & KEY_CTRL_BACK) // H
	{
		if(g_player_area_id[playerid] != -1)
			KeysOnUse(playerid, g_player_area_id[playerid]);
		else
			UseHandsOnTarget(playerid);

		return true;
	}


	if(released & KEY_NO)
	{
		KeysAnswerJob(playerid, 1, 2);

		return true;
	}


	if(released & (KEY_SUBMISSION | KEY_ANALOG_DOWN | KEY_ANALOG_UP | KEY_ANALOG_RIGHT | KEY_ANALOG_LEFT))
	{
		KeysOnNumpad(playerid, released);

		return false;
	}


	if(released & KEY_SECONDARY_ATTACK)
	{
		KeysOnLeave(playerid);

		return true;
	}


	if(released & KEY_CROUCH)
		return KeysOnHorn(playerid);


	if(newkeys & KEY_HANDBRAKE)
	{
		if(GetPlayerState(playerid) == PLAYER_STATE_ONFOOT && TargetFindPlayer(playerid) == INVALID_PLAYER_ID)
			TargetFindVehicle(playerid);

		return true;
	}


	return (released & KEY_SPRINT) != KEY:0;
}


stock ActionStop(playerid, &timer)
{
	if(timer == -1)
		return;


	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	TimerStop(timer);
}


// Any key or damage stops the action that takes time.
stock InterruptActions(playerid)
{
	ActionStop(playerid, g_steal_timer[playerid]);
	ActionStop(playerid, g_steal_harvest_timer[playerid]);

	if(g_car_repair_timer[playerid] != -1 && random(2))
		ToolBreak(playerid, ITEM_TOOLS, "сломал(а) инструменты");


	ActionStop(playerid, g_car_repair_timer[playerid]);
	ActionStop(playerid, g_evidence_study_timer[playerid]);
	ActionStop(playerid, g_evidence_clean_timer[playerid]);
	ActionStop(playerid, g_car_respray_timer[playerid]);

	if(g_car_refill_timer[playerid] != -1)
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);


	ActionStop(playerid, g_car_refill_timer[playerid]);

	if(g_door_open_timer[playerid] != -1)
		DoorOpenStop(playerid);
}


hook OnPlayerKeyStateChange(playerid, KEY:newkeys, KEY:oldkeys)
{
	InterruptActions(playerid);

	if(!KeysOnChange(playerid, newkeys, oldkeys) && g_is_animating[playerid] != 0)
		AnimationStop(playerid);

	return 1;
}
