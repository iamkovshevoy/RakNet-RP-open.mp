#if defined _player_player_reset_included
	#endinput
#endif
#define _player_player_reset_included

// A free slot: nothing of the player who has left goes to the next one with the same id.

static const E_PLAYER_INFO:RESET_FIELDS[] =
{
	pi_id, pi_admin_level, pi_panel_code, pi_registered, pi_quest_stage,
	pi_level, pi_exp, pi_sex, pi_race, pi_skin, pi_skin_wear, pi_hygiene, pi_eat, pi_drink,
	pi_italian, pi_spanish, pi_japanese, pi_russian, pi_german,
	pi_leader, pi_member, pi_rank, pi_faction_duty, pi_job, pi_job_cash, pi_car_lic, pi_weapon_wipe,
	pi_cash, pi_bank, pi_donate_money, pi_donate_rank, pi_mobile, pi_phone_number, pi_waiting_gift,
	pi_mute_time, pi_warns, pi_warns_numeric, pi_wanted_points, pi_jailed_time, pi_jail_place, pi_cuffed, pi_rope,
	pi_drug_use, pi_un_drug_use, pi_health_use, pi_withdrawal,
	pi_news_chat, pi_faction_chat, pi_admin_chat, pi_ooc_chat, pi_online
};

static stock ResetTimers(playerid)
{
	TimerStop(g_drink_timer[playerid]);
	TimerStop(g_washroom_timer[playerid]);
	TimerStop(g_player_timer[playerid]);
	TimerStop(g_kick_timer[playerid]);
	TimerStop(g_eject_timer[playerid]);
	TimerStop(g_active_time[playerid]);
	TimerStop(g_message_timer[playerid]);
	TimerStop(g_steal_timer[playerid]);
	TimerStop(g_steal_harvest_timer[playerid]);
	TimerStop(g_car_repair_timer[playerid]);
	TimerStop(g_car_respray_timer[playerid]);
	TimerStop(g_death_timer[playerid]);
	TimerStop(g_reanimation_timer[playerid]);
	TimerStop(g_evidence_study_timer[playerid]);
	TimerStop(g_door_open_timer[playerid]);
	TimerStop(g_evidence_clean_timer[playerid]);
	TimerStop(g_hide_obj_hands[playerid]);
	TimerStop(g_chat_anim[playerid]);
	TimerStop(g_giver_timers[playerid]);

	if(g_car_refill_timer[playerid] != -1)
	{
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0); // the sound of the pump
		TimerStop(g_car_refill_timer[playerid]);
	}
}


static stock ResetAccount(playerid)
{
	for(new i = 0; i < sizeof RESET_FIELDS; i++)
		g_player_info[playerid][RESET_FIELDS[i]] = 0;


	for(new i = 0; i < MAX_GUN_SKILLS; i++)
		g_player_info[playerid][pi_gun_skill][i] = 0;


	for(new i = 0; i < MAX_GUN_SKILLS; i++)
		g_player_info[playerid][pi_gun_shoot][i] = 0;


	for(new i = 0; i < MAX_SELL_MESSAGES; i++)
		g_player_info[playerid][pi_sell_message][i] = 0;


	g_player_info[playerid][pi_house] = g_player_info[playerid][pi_business] = g_player_info[playerid][pi_gas_station] = -1;
	g_player_info[playerid][pi_afk] = -2;
	g_player_info[playerid][pi_clock] = 1;

	g_player_info[playerid][pi_pass_hash][0] = g_player_info[playerid][pi_pass_salt][0] = g_player_info[playerid][pi_pass_bcrypt][0] = EOS;
	g_player_info[playerid][pi_code][0] = g_player_info[playerid][pi_auth_code][0] = g_player_info[playerid][pi_server_code][0] = EOS;
	g_account_level[playerid] = 0;
	g_has_access[playerid] = false;
}


static stock ResetInventory(playerid)
{
	for(new i = 0; i < INV_CELLS; i++)
		g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][i] = g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount][i] = 0;


	for(new i = 0; i < MAX_LEFT_CELLS; i++)
		g_left_inventory[playerid][li_item][i] = g_left_inventory[playerid][li_amount][i] = 0;


	for(new i = 0; i < MAX_PLAYER_ATTACHED_OBJECTS; i++)
	{
		if(IsPlayerAttachedObjectSlotUsed(playerid, i))
			RemovePlayerAttachedObjectEx(playerid, i);
	}


	g_id_slot[playerid] = g_id_slot_left[playerid] = g_id_list[playerid] = g_old_list[playerid] = g_old_list_over[playerid] = -1;
	g_id_house[playerid] = g_id_faction[playerid] = g_id_biz[playerid] = g_id_vehicle_inventory[playerid] = -1;
	g_left_slot_id[playerid] = g_inventory_open[playerid] = g_shop_open[playerid] = g_faction_warehouse_id[playerid] = 0;
	g_rubber_ammo[playerid] = g_tazer[playerid] = 0;
}


// Offers between players, dialogs and lists
static stock ResetDeals(playerid)
{
	g_player_free[playerid] = g_money_free[playerid] = g_player_sell[playerid] = g_money_sell[playerid] = g_zone_sell_id[playerid] = -1;
	g_veh_sell_id[playerid] = g_veh_sell_price[playerid] = g_sell_price[playerid] = g_house_sell_id[playerid] = g_house_sell_price[playerid] = 0;
	g_dialog_slot[playerid] = g_number_biz[playerid] = g_number_list[playerid] = g_number_of_sms[playerid] = 0;
	g_pump_number[playerid] = g_atm_id[playerid] = g_ad_id[playerid] = g_dealership_page[playerid] = 0;
	g_leader_target[playerid] = g_called_studio[playerid] = 0;
	g_load_list[playerid] = g_load_value[playerid] = g_load_index[playerid] = 0;
	g_army_pass[playerid][0] = g_army_pass[playerid][1] = 0;
	g_mobile[playerid] = INVALID_PLAYER_ID;
	g_phone_off[playerid] = 1;
}


static stock ResetJobs(playerid)
{
	JobClearOnFoot(playerid);
	g_job_duty[playerid] = g_player_job_key[playerid] = g_player_job_count[playerid] = g_payday_value[playerid] = 0;
	g_bus_stop[playerid] = g_bus_route_number[playerid] = g_bus_stop_time[playerid] = g_last_bus[playerid] = 0;
	g_transport_duty[playerid] = g_taxi_cash[playerid] = 0;
	g_practice[playerid] = g_practice_check_point[playerid] = g_theory_errors[playerid] = 0;
	g_bus_point[playerid] = g_transport_driver[playerid] = g_wanted_mission[playerid] = -1;
	g_at_bus_stop[playerid] = false;
}


static stock ResetVehicle(playerid)
{
	g_target_vehicle[playerid] = g_player_rent_car[playerid] = g_id_veh[playerid] = -1;
	g_car_id[playerid] = g_rent_vehicle[playerid] = g_eject_check[playerid] = g_player_enter_check[playerid] = 0;
	g_drive_distance[playerid] = 0.0;
	g_use_enter[playerid] = g_speed_limiter[playerid] = false;
}


static stock ResetWorld(playerid)
{
	g_target_player[playerid] = g_player_area_id[playerid] = g_player_exit_count[playerid] = g_tut_state[playerid] = -1;
	g_spectate[playerid] = g_spectate_id[playerid] = -1;
	g_request_class[playerid] = g_change_skin_reg_start[playerid] = g_change_skin_reg[playerid] = g_change_skin[playerid] = 0;
	g_death_reason[playerid] = g_death_count[playerid] = g_is_animating[playerid] = g_gateway[playerid] = 0;
	g_player_tick_count[playerid] = g_skip_ticks[playerid] = g_bunny_hop_time[playerid] = 0;
	g_old_pos[playerid][0] = g_old_pos[playerid][1] = g_old_pos[playerid][2] = 0.0;
	g_legal_distance[playerid] = ON_FREEZE_DISTANCE;
	g_airbreak_wait[playerid] = g_unix + 5;
	SetPlayerColor(playerid, COLOR_WHITE);
}


// Pauses between actions, the warnings of the green zone and the calls to the services
static stock ResetPauses(playerid)
{
	g_flood_tick_pass[playerid] = g_flood_tick_mysql[playerid] = g_flood_tick_business[playerid] = g_flood_report[playerid] = 0;
	g_flood_tick2[playerid] = g_flood_tick3[playerid] = g_flood_drop_pick[playerid] = g_flood_enter_exit[playerid] = 0;
	CallsReset(playerid);
	g_green_zone_warns[playerid] = 0;
}


stock PlayerReset(playerid)
{
	ResetTimers(playerid);
	ResetAccount(playerid);
	ResetInventory(playerid);
	ResetDeals(playerid);
	ResetJobs(playerid);
	ResetVehicle(playerid);
	ResetWorld(playerid);
	ResetPauses(playerid);
	AuthReset(playerid);
}
