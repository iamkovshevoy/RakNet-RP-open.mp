#if defined _db_accounts_included
	#endinput
#endif
#define _db_accounts_included

const LEN_COLUMN_NAME = 21;

forward OnAccountCreated(playerid, SessionToken:session);
forward OnAccountLoaded(player_account_id, playerid, SessionToken:session);
forward OnOwnerLoaded(player_account_id, playerid, owner_table, SessionToken:session);

static bool:g_account_marked[MAX_PLAYERS]; // `Online` of the account is 1

// Loads the account and the player's house, business and petrol station.
stock AccountLoad(playerid)
{
	new
		query[88],
		account = g_player_info[playerid][pi_id];

	// The sites change the money only while `Online` is 0. The queries go one by one,
	// so after this one the values that are read below stay the last.
	AccountUpdateInt(playerid, "Online", 1);
	g_account_marked[playerid] = true;

	format(query, sizeof query, "SELECT * FROM `"TBL_MEMBERS"` WHERE `member_id` = '%i' LIMIT 1", account);
	mysql_tquery(g_sql, query, "OnAccountLoaded", "iii", account, playerid, _:SessionGet(playerid));

	format(query, sizeof query, "SELECT `ID` FROM `"TBL_HOUSE"` WHERE `Owned` = '%i' LIMIT 1", account);
	mysql_tquery(g_sql, query, "OnOwnerLoaded", "iiii", account, playerid, 1, _:SessionGet(playerid));

	format(query, sizeof query, "SELECT `ID` FROM `"TBL_BIZZES"` WHERE `Owned` = '%i' LIMIT 1", account);
	mysql_tquery(g_sql, query, "OnOwnerLoaded", "iiii", account, playerid, 2, _:SessionGet(playerid));

	format(query, sizeof query, "SELECT `id` FROM `"TBL_BIZZES_ZAPRAVKI"` WHERE `Owned` = '%i' LIMIT 1", account);
	mysql_tquery(g_sql, query, "OnOwnerLoaded", "iiii", account, playerid, 3, _:SessionGet(playerid));
}


// members_pass_hash gets a random value: the password itself is only in members_pass_bcrypt.
stock AccountCreate(playerid)
{
	DatabaseDisableStrictMode();

	new
		update_query[586],
		lower_name[LEN_PLAYER_NAME],
		seo_name[LEN_PLAYER_NAME];

	strcat(lower_name, g_player_info[playerid][pi_name]);
	StringToLower(lower_name);

	strcat(seo_name, lower_name);
	StringReplaceChar(seo_name, '_', '-');

	mysql_format(g_sql, update_query, sizeof update_query, "INSERT INTO `"TBL_MEMBERS"` (`name`, `ip_address`, `members_pass_hash`, `members_pass_bcrypt`, \
		`members_pass_salt`, `members_display_name`, `members_seo_name`, `members_l_display_name`, \
		`members_l_username`, `joined`, `member_group_id`) \
		VALUES ('%e', '%e', CONCAT('x', LEFT(MD5(UUID()), 31)), '%e', '%e', '%e', '%e', '%e', '%e', '%i', '3')",
		g_player_info[playerid][pi_name],
		g_player_info[playerid][pi_ip],
		g_player_info[playerid][pi_pass_bcrypt],
		g_player_info[playerid][pi_pass_salt],
		g_player_info[playerid][pi_name],
		seo_name,
		lower_name,
		lower_name,
		g_unix);
	mysql_tquery(g_sql, update_query, "OnAccountCreated", "ii", playerid, _:SessionGet(playerid));
}


static enum E_ACCOUNT_FIELD
{
	E_PLAYER_INFO:af_field,
	af_column[LEN_COLUMN_NAME],
	bool:af_saved // written when the player leaves, the others at the moment they change
}

// The whole numbers of the account and their columns in the table members
static const ACCOUNT_FIELDS[][E_ACCOUNT_FIELD] =
{
	{pi_id, "member_id", false},
	{pi_admin_level, "Admin", false},
	{pi_race, "Rassa", false},
	{pi_italian, "Italy", true},
	{pi_spanish, "Ispan", true},
	{pi_japanese, "Japan", true},
	{pi_russian, "Russia", true},
	{pi_german, "Nemec", true},
	{pi_car_lic, "CarLic", false},
	{pi_panel_code, "Dostup", false},
	{pi_quest_stage, "Ogran", false}, // Jimmy
	{pi_level, "Level", true},
	{pi_exp, "Exp", true},
	{pi_gun_skill, "S_SDPistol", true},
	{pi_gun_skill + E_PLAYER_INFO:1, "S_DesertEagle", true},
	{pi_gun_skill + E_PLAYER_INFO:2, "S_ShotGun", true},
	{pi_gun_skill + E_PLAYER_INFO:3, "S_MP5", true},
	{pi_gun_skill + E_PLAYER_INFO:4, "S_AK47", true},
	{pi_gun_skill + E_PLAYER_INFO:5, "S_M4", true},
	{pi_registered, "Reg", false},
	{pi_skin, "Char", true},
	{pi_weapon_wipe, "WeaponWipe", false},
	{pi_leader, "Leader", true},
	{pi_member, "Member", true},
	{pi_rank, "Rank", true},
	{pi_job, "Job", true},
	{pi_job_cash, "JobCash", true},
	{pi_sex, "Sex", false},
	{pi_cash, "Cash", false},
	{pi_faction_duty, "FDuty", false}, // the gag
	{pi_bank, "Bank", true},
	{pi_hygiene, "Gigitna", true},
	{pi_eat, "DonateMLast", true}, // the hunger
	{pi_drink, "Drink", true},
	{pi_mute_time, "MuteTime", true},
	{pi_donate_money, "DonateMREAL", false},
	{pi_donate_rank, "DonateRank", false},
	{pi_mobile, "Mobile", true},
	{pi_phone_number, "Pnumber", true},
	{pi_warns, "Warns", true},
	{pi_jailed_time, "JailedTime", true},
	{pi_wanted_points, "WantedPoints", true},
	{pi_jail_place, "MestoJail", true},
	{pi_cuffed, "Cuffed", false},
	{pi_sell_message, "SellMesage0", false},
	{pi_sell_message + E_PLAYER_INFO:1, "SellMesage1", false},
	{pi_sell_message + E_PLAYER_INFO:2, "SellMesage2", false},
	{pi_interior, "pint", true},
	{pi_virtual_world, "pvir", true},
	{pi_warns_numeric, "WarnsNumeric", true},
	{pi_total_date, "date", true},
	{pi_hangar, "BanTime", false}, // the hangar
	{pi_refer_id, "ReferID", false},
	{pi_waiting_gift, "WaitingGift", false},
	{pi_last_login_on_server, "last_login_on_server", true},
	{pi_login_level, "login_lvl", true},
	{pi_skin_wear, "Char_Valve", true}
};

// For a player who left after the sign-in, but before the first spawn: there is nothing to save yet
stock AccountRelease(playerid)
{
	if(!g_account_marked[playerid])
		return;


	g_account_marked[playerid] = false;
	AccountUpdateInt(playerid, "Online", 0);
}


stock AccountSave(playerid)
{
	g_account_marked[playerid] = false;

	static query[1800];

	query = "UPDATE `"TBL_MEMBERS"` SET `Online` = '0'";

	for(new i = 0; i < sizeof ACCOUNT_FIELDS; i++)
	{
		if(!ACCOUNT_FIELDS[i][af_saved])
			continue;


		format(query, sizeof query, "%s, `%s` = '%i'", query, ACCOUNT_FIELDS[i][af_column], g_player_info[playerid][ACCOUNT_FIELDS[i][af_field]]);
	}


	format(query, sizeof query, "%s, `Health` = '%.1f', `Bronga` = '%.1f', `Pistol` = '%i', `PistolAmmo` = '%i', `posX` = '%f', `posY` = '%f', `posZ` = '%f', `death` = '%i' \
		WHERE `member_id` = '%i'", query,
		g_player_info[playerid][pi_health],
		g_player_info[playerid][pi_armour],
		g_left_inventory[playerid][li_item][1], // what is in the hands
		g_left_inventory[playerid][li_amount][1],
		g_old_pos[playerid][0],
		g_old_pos[playerid][1],
		g_old_pos[playerid][2],
		g_death[playerid],
		g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "", "");

	InventorySavePlayer(playerid);
}


stock AccountUpdateInt(playerid, const column_text[], new_value)
{
	new buffer_text[141];

	format(
		buffer_text,
		sizeof buffer_text,
		"UPDATE `"TBL_MEMBERS"` SET `%s` = '%i' WHERE `member_id` = '%i'",
		column_text,
		new_value,
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, buffer_text, "", "");

	return 1;
}


public OnAccountCreated(playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	g_player_info[playerid][pi_id] = cache_insert_id();


	return 1;
}


static stock AccountReadFields(playerid)
{
	for(new i = 0; i < sizeof ACCOUNT_FIELDS; i++)
		g_player_info[playerid][ACCOUNT_FIELDS[i][af_field]] = CacheGetInt(0, ACCOUNT_FIELDS[i][af_column]);


	cache_get_value_name(0, "name", g_player_info[playerid][pi_name], LEN_PLAYER_NAME);
	cache_get_value_name(0, "email", g_player_info[playerid][pi_email], 64);
	cache_get_value_name(0, "Refer", g_player_info[playerid][pi_refer], LEN_PLAYER_NAME);
	g_player_info[playerid][pi_health] = CacheGetFloat(0, "Health");
	g_player_info[playerid][pi_armour] = CacheGetFloat(0, "Bronga");

	g_left_inventory[playerid][li_item][1] = CacheGetInt(0, "Pistol"); // what is in the hands
	g_left_inventory[playerid][li_amount][1] = CacheGetInt(0, "PistolAmmo");

	g_old_pos[playerid][0] = CacheGetFloat(0, "posX");
	g_old_pos[playerid][1] = CacheGetFloat(0, "posY");
	g_old_pos[playerid][2] = CacheGetFloat(0, "posZ");
	g_death[playerid] = CacheGetInt(0, "death");

	g_player_info[playerid][pi_clock] = 1;
	g_player_info[playerid][pi_login_date] = g_unix;
}


static stock AccountReadInventory(playerid)
{
	new column[4];

	for(new i = 0; i < INV_CELLS; i++)
	{
		format(column, sizeof column, "P%i", i);
		g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][i] = CacheGetInt(0, column);
		format(column, sizeof column, "V%i", i);
		g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_amount][i] = CacheGetInt(0, column);
	}
}


static stock AccountWriteLog(playerid)
{
	new query[200];

	mysql_format(g_sql, query, sizeof query, "INSERT INTO `"TBL_SMEMBER_LOG"` (`name`, `userid`, `browser`, `ip`, `time`) \
		VALUES ('%e', '%i', '%e', '%e', '%i')",
		g_player_info[playerid][pi_name], g_player_info[playerid][pi_id], g_player_info[playerid][pi_client_v], g_player_info[playerid][pi_ip], g_player_info[playerid][pi_login_date]);
	mysql_tquery(g_sql, query, "", "");
}


// What was taken away for the debts and the protection of the account
static stock AccountShowNotices(playerid)
{
	if(g_player_info[playerid][pi_sell_message][0] > 0)
	{
		SendClientMessage(playerid, COLOR_DANGER, "- Забрать часть стоимости дома можно в городском банке");
		SendClientMessage(playerid, COLOR_DANGER, "- Дом был изъят за неуплату по счетам");
	}


	if(g_player_info[playerid][pi_sell_message][1] > 0)
	{
		SendClientMessage(playerid, COLOR_DANGER, "- Забрать часть стоимости бизнеса можно в городском банке");
		SendClientMessage(playerid, COLOR_DANGER, "- Бизнес был изъят за неуплату по счетам");
	}


	if(g_player_info[playerid][pi_sell_message][2] > 0)
	{
		SendClientMessage(playerid, COLOR_DANGER, "- Забрать часть стоимости автозаправки можно в городском банке");
		SendClientMessage(playerid, COLOR_DANGER, "- Автозаправка изъята за неуплату по счетам");
	}


	if(strlen(g_player_info[playerid][pi_code]) < 5)
	{
		SendClientMessage(playerid, COLOR_DANGER, "- Не установлены настройки безопасности");
		SendClientMessage(playerid, COLOR_DANGER, "- Включите максимальную защиту аккаунта в настройках | /mm - меню персонажа");
	}
}


static stock AccountShowZones(playerid)
{
	GangZoneShowForPlayer(playerid, g_army_zones[0], COLOR_ARMY_LV);
	GangZoneShowForPlayer(playerid, g_army_zones[1], COLOR_ARMY_SF);
	GangZoneShowForPlayer(playerid, g_army_zones[2], COLOR_ARMY_SF);

	for(new i = 0; i < sizeof g_zone_info; i++)
		GangZoneShowForPlayer(playerid, g_zone_ids[i], TEAM_ZONE_COLORS[g_zone_info[i][gz_team]]);


	for(new i = 0; i < MAX_GANGS; i++) // the zone of a war has the colour of the attackers, as after /capture
	{
		new zoneid = g_gang_stats[i][0];

		if(zoneid != -1 && g_zone_info[zoneid][gz_team] == TEAM_GROVE + i)
			GangZoneFlashForPlayer(playerid, g_zone_ids[zoneid], TEAM_ZONE_COLORS[g_gang_stats[i][2]]);
	}
}


const DAILY_GIFTS = 8;

// Once a day: 4 small gifts, 3 better ones and the main one. The count begins again after a missed day.
static stock AccountGiveDailyGift(playerid)
{
	new
		level = g_player_info[playerid][pi_login_level],
		gift,
		away = g_unix - g_player_info[playerid][pi_last_login_on_server];

	if(away <= 0)
		return;


	if(away > 172800)
		level = 0;

	else if(level < 0)
		return;

	else
	{
		switch(level)
		{
			case 0..3:
				gift = 541;

			case 4..6:
				gift = 542;

			default:
				gift = 543;
		}


		if(!GiveInventory(playerid, 1, gift))
		{
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Инвентарь переполнен, нет места для подарка");
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Освободите место в инвентаре и перезайдите в игру");

			return;
		}


		level = (level + 1) % DAILY_GIFTS;
	}


	g_player_info[playerid][pi_last_login_on_server] = g_unix + 86400;
	g_player_info[playerid][pi_login_level] = level;
	InventorySavePlayer(playerid); // together with the date, or the gift is given again after a crash
	AccountUpdateInt(playerid, "last_login_on_server", g_player_info[playerid][pi_last_login_on_server]);
	AccountUpdateInt(playerid, "login_lvl", level);
	// after the main gift the count is 0 again
	SendClientMessage(playerid, COLOR_NOTICE, "- [%i/%i] - Заходи каждый день и получай новые подарки!", (gift != 0 && level == 0) ? DAILY_GIFTS : level, DAILY_GIFTS);

	if(gift != 0)
		ShowMessageTd(playerid, "+", 1, gift, 1);
}


public OnAccountLoaded(player_account_id, playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() == 0)
		return 1;


	AccountReadFields(playerid);
	AccountReadInventory(playerid);
	AuthFinish(playerid);
	AccountWriteLog(playerid);

	if(g_player_info[playerid][pi_admin_level] >= 1)
		AdminAskPassword(playerid);


	AccountShowNotices(playerid);

	if(g_player_info[playerid][pi_wanted_points] > 0)
		SetPlayerWantedLevel(playerid, g_player_info[playerid][pi_wanted_points]);


	GivePlayerMoney(playerid, g_player_info[playerid][pi_cash]);
	AccountShowZones(playerid);
	SpawnPlayer(playerid);

	if(g_player_info[playerid][pi_level] < 3 && g_player_info[playerid][pi_refer_id] == 0)
	{
		SendClientMessage(playerid, COLOR_NOTICE, "- Пригласи друга и получайте призы!");
		SendClientMessage(playerid, COLOR_NOTICE, "- Вы пригласили друга или вас пригласили? Вам нужно ввести ник вашего друга в настройках персонажа");
	}


	AccountGiveDailyGift(playerid);

	if(g_player_info[playerid][pi_last_login_on_server] <= g_unix) // there was no room for the gift
		return 1;


	new gift_date[LEN_DATE];

	FormatDate(g_player_info[playerid][pi_last_login_on_server], gift_date);
	SendClientMessage(playerid, COLOR_NOTICE, "- Следующий подарок вы получите при входе в игру после - %s", gift_date);


	return 1;
}


// Asks if the account of an owner still exists, the callback gets the number of the property
stock OwnerFind(owner, const callback[], property)
{
	new query[82];

	format(query, sizeof query, "SELECT `member_id` FROM `"TBL_MEMBERS"` WHERE `member_id` = '%i'", owner);
	mysql_tquery(g_sql, query, callback, "i", property);
}


// What the owner gets for the property taken away, at the next login. index: 0 - house, 1 - business, 2 - petrol station
stock OwnerSavePayout(owner, index, payout)
{
	new query[130];

	// the sum of an earlier property could be not taken yet
	format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `SellMesage%i` = `SellMesage%i` + '%i' WHERE `member_id` = '%i'", index, index, payout, owner);
	mysql_tquery(g_sql, query, "", "");
}


// owner_table: 1 - house, 2 - business, 3 - petrol station
public OnOwnerLoaded(player_account_id, playerid, owner_table, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	new rows = cache_num_rows();

	switch(owner_table)
	{
		case 1:
			g_player_info[playerid][pi_house] = rows > 0 ? CacheGetInt(0, "ID") : -1;

		case 2:
			g_player_info[playerid][pi_business] = rows > 0 ? CacheGetInt(0, "ID") : -1;

		case 3:
			g_player_info[playerid][pi_gas_station] = rows > 0 ? CacheGetInt(0, "id") : -1;
	}


	return 1;
}
