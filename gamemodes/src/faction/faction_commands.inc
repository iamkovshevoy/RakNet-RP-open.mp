#if defined _faction_faction_commands_included
	#endinput
#endif
#define _faction_faction_commands_included

// Commands: member and radio first, then leader, lawyer, army pass and studio, administrator last.

const LEN_DEPARTMENT_TAG = 9;
const LEN_GOV_TITLE = 24;

CMD:members(playerid)
{
	new const faction = g_player_info[playerid][pi_leader] != 0 ? g_player_info[playerid][pi_leader] : g_player_info[playerid][pi_member];

	if(faction == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы нигде не состоите");


	SendClientMessage(playerid, COLOR_SUCCESS, "Члены организации онлайн:");

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_info[i][pi_leader] == faction)
			SendClientMessage(playerid, 0x1C8DFFC8, "[%i] %s ранг: Лидер", i, g_player_info[i][pi_name]);

		else if(g_player_info[i][pi_member] == faction)
			SendClientMessage(playerid, 0x1C8DFFC8, "[%i] %s ранг: %i", i, g_player_info[i][pi_name], g_player_info[i][pi_rank]);
	}


	return 1;
}


CMD:dir(playerid) return callcmd::leaders(playerid);

CMD:leaders(playerid)
{
	SendClientMessage(playerid, COLOR_SUCCESS, "Лидеры онлайн:");

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] != 0 && g_player_info[i][pi_leader] >= 1)
			SendClientMessage(playerid, 0x1C8DFFC8, "(%s) %s", FACTION_NAMES[g_player_info[i][pi_member]], g_player_info[i][pi_name]);
	}

	return 1;
}


const TREASURY_MAX_SUM = 10000; // at once

// The money of the player goes to the treasury of their faction
stock TreasuryPut(playerid, money)
{
	new const faction = g_player_info[playerid][pi_member];

	MoneyGiveCash(playerid, -money);
	g_faction_info[faction][fi_treasury] += money;
	FactionSaveTreasury(faction);
	SendClientMessage(playerid, COLOR_INFO, "Вы положили на счёт фракции %i$", money);
	SetPlayerChatBubble(playerid, "положил деньги на счёт фракции", COLOR_PURPLE, RADIUS_TAG, 10000);
}


CMD:fbankput(playerid, params[])
{
	new money;

	if(g_player_info[playerid][pi_member] == 0)
		return 1;


	if(sscanf(params, "i", money))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Положить деньги в банк фракции: /fbankput [1 - 10 000$]");


	if(!FactionIsAtBase(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть на базе фракции");


	if(!(1 <= money <= TREASURY_MAX_SUM))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Положить деньги в банк фракции: /fbankput [1 - 10 000$]");


	if(g_player_info[playerid][pi_cash] < money)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");


	TreasuryPut(playerid, money);


	return 1;
}


CMD:r(playerid, params[])
{
	new const faction = g_player_info[playerid][pi_member];
	new
		text[RADIO_MAX],
		message[LEN_LONG_MESSAGE]; // a long one takes two lines in the chat

	if(faction == 0)
		return 1;


	if(SpeechIsBlocked(playerid))
		return 1;


	if(!RadioRead(playerid, params, "/r [текст]", text))
		return 1;


	g_flood_tick2[playerid] = g_unix + 1;
	format(message, sizeof message, "[r] [%s] %s: %s", FACTION_RANKS[faction][g_player_info[playerid][pi_rank]], g_player_info[playerid][pi_name], text);
	SendFactionMessage(faction, COLOR_ORANGE, message);
	SetPlayerChatBubble(playerid, "[Рация] %s", COLOR_PURPLE, RADIUS_TAG, 10000, text);


	return 1;
}


// The factions with the radio of the department: the sign in the chat and the lowest rank that may speak
static enum E_DEPARTMENT
{
	dp_tag[LEN_DEPARTMENT_TAG],
	dp_min_rank
}

static const DEPARTMENTS[][E_DEPARTMENT] =
{
	{"", 0},
	{"CH LS", 8},
	{"CH SF", 8},
	{"CH LV", 8},
	{"LSPD", 7},
	{"SFPD", 7},
	{"LVPD", 7},
	{"Medic LS", 5},
	{"Medic SF", 5},
	{"A69", 10},
	{"A51", 10},
	{"FBI", 8}
};

CMD:d(playerid, params[])
{
	new const
		member = g_player_info[playerid][pi_member],
		rank = g_player_info[playerid][pi_rank];
	new text[RADIO_MAX];

	if(member == 0)
		return 1;


	if(SpeechIsBlocked(playerid))
		return 1;


	if(!RadioRead(playerid, params, "/d [текст]", text))
		return 1;


	if(member < 0 || member >= sizeof DEPARTMENTS)
		return 1;


	if(rank < DEPARTMENTS[member][dp_min_rank] || rank > FACTION_RANK_QUANTITY[member])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не уполномочены писать в департамент");


	new message[LEN_LONG_MESSAGE]; // a long one takes two lines in the chat

	format(message, sizeof message, "[D][%s][%s] %s: %s", DEPARTMENTS[member][dp_tag], FACTION_RANKS[member][rank], g_player_info[playerid][pi_name], text);
	SendTeamMessage(0x00A865C8, message);
	format(message, sizeof message, "%s сообщает в департамент", g_player_info[playerid][pi_name]);
	SendNearbyMessage(5.0, playerid, message, COLOR_PURPLE);
	g_flood_tick2[playerid] = g_unix + 5;


	return 1;
}


// Vehicles of the police, the armies and the FBI: they have a loudspeaker and a computer
stock bool:PoliceIsServiceVehicle(vehicleid)
{
	switch(g_vehicle_info[vehicleid][vi_faction])
	{
		case 81..83, 88..90:
			return true;
	}

	return false;
}


CMD:m(playerid, params[])
{
	new
		text[RADIO_MAX],
		message[128],
		name[12];

	if(g_player_info[playerid][pi_member] == 0)
		return 1;


	if(SpeechIsBlocked(playerid))
		return 1;


	if(!IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с громкоговорителем");


	if(!RadioRead(playerid, params, "/m [текст]", text))
		return 1;


	if(!PoliceIsServiceVehicle(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с громкоговорителем");


	switch(g_player_info[playerid][pi_member])
	{
		case 4:
			name = "Полиция ЛС";

		case 5:
			name = "Полиция СФ";

		case 6:
			name = "Полиция ЛВ";

		case 9:
			name = "База 69";

		case 10:
			name = "Зона 51";

		case 11:
			name = "FBI";

		default:
			return 1;
	}


	format(message, sizeof message, "{{ %s %s: %s }}", name, g_player_info[playerid][pi_name], text);
	SendNearbyMessage(80.0, playerid, message, COLOR_NOTICE);
	g_flood_tick2[playerid] = g_unix + 5;


	return 1;
}


CMD:lm(playerid)
{
	return IsDeputy(playerid) ? LeaderOpenMenu(playerid) : 1;
}


stock FactionInvitePlayer(playerid, targetid)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid)
		return 1;


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_jailed_time] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в тюрьме");


	if(g_player_info[targetid][pi_warns] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");


	if(g_player_info[targetid][pi_member] >= 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Данный игрок уже где-то состоит");


	if(BusinessIsOwner(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");


	new const faction = g_player_info[playerid][pi_member];
	new text[112];

	format(text, sizeof text, "%s приглашает вас присоединиться к %s\n- Вы согласны?", g_player_info[playerid][pi_name], FACTION_NAMES[faction]);

	if(!DialogOpenPartner(targetid, playerid, Dialog:FactionInvite, DIALOG_STYLE_MSGBOX, "Приглашение", text, "Да", "Нет"))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");


	g_leader_target[targetid] = faction;


	return SendClientMessage(playerid, COLOR_INFO, "Вы пригласили %s присоединиться к %s", g_player_info[targetid][pi_name], FACTION_NAMES[faction]);
}


CMD:invite(playerid, params[])
{
	new targetid;

	if(!IsDeputy(playerid))
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /invite [id]");


	return FactionInvitePlayer(playerid, targetid);
}


stock FactionFire(playerid, targetid)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid)
		return 1;


	new const faction = g_player_info[playerid][pi_member];

	if(g_player_info[targetid][pi_member] != faction)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в вашей фракции");


	if(g_player_info[targetid][pi_leader] == faction)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете уволить лидера");


	FactionLeave(targetid);
	HidePlayerInventory(targetid); // the warehouse of the faction could be open
	SendClientMessage(targetid, COLOR_SUCCESS, "Лидер %s выгнал вас, теперь вы обычный гражданин", g_player_info[playerid][pi_name]);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Вы уволили из фракции %s", g_player_info[targetid][pi_name]);
}


CMD:uninvite(playerid, params[])
{
	new targetid;

	if(!IsDeputy(playerid))
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /uninvite [id]");


	return FactionFire(playerid, targetid);
}


// The player is not on the server
CMD:ouninvite(playerid, params[])
{
	new
		name[LEN_PLAYER_NAME],
		query[104];

	if(!IsDeputy(playerid))
		return 1;


	if(!OfflineReadName(playerid, params, "/ouninvite [имя_игрока]", "/uninvite", name))
		return 1;


	mysql_format(g_sql, query, sizeof query, "SELECT * FROM `"TBL_MEMBERS"` WHERE `name` = '%e' LIMIT 1", name);
	mysql_tquery(g_sql, query, "OnOfflineMemberLoaded", "iisi", g_player_info[playerid][pi_id], playerid, name, _:SessionGet(playerid));


	return 1;
}


stock FactionGiveRank(playerid, targetid, rank)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid)
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_online] != 1)
		return 1;


	new const faction = g_player_info[playerid][pi_member];

	if(g_player_info[targetid][pi_member] != faction)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не состоит в вашей организации");


	if(g_player_info[targetid][pi_rank] > g_player_info[playerid][pi_rank])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете понижать лидера");


	if(!(1 <= rank < FACTION_RANK_QUANTITY[faction])) // the last one is of the leader
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Ошибка, ранг недоступен");


	HidePlayerInventory(targetid);
	g_player_info[targetid][pi_rank] = rank;
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы выдали %s ранг: %s", g_player_info[targetid][pi_name], FACTION_RANKS[faction][rank]);


	return SendClientMessage(targetid, COLOR_SUCCESS, "Вам выдали %s ранг: %s", g_player_info[playerid][pi_name], FACTION_RANKS[faction][rank]);
}


CMD:giverank(playerid, params[])
{
	new
		targetid,
		rank;

	if(!IsDeputy(playerid))
		return 1;


	if(sscanf(params, "ui", targetid, rank))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /giverank [playerid] [ранг]");


	return FactionGiveRank(playerid, targetid, rank);
}


// The rank of a leader by the faction
stock const LEADER_RANKS[sizeof FACTION_NAMES] = {0, 13, 13, 13, 14, 14, 14, 8, 8, 20, 20, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 6};

static enum E_GOV_TITLE
{
	gvt_deputy[LEN_GOV_TITLE], // one rank below the leader
	gvt_leader[LEN_GOV_TITLE]
}

// Who speaks in the state news, by the faction
static const GOV_TITLES[][E_GOV_TITLE] =
{
	{"", ""},
	{"Зам. Мэра ЛС", "Мэр ЛС"},
	{"Зам. Мэра СФ", "Мэр СФ"},
	{"Зам. Мэра ЛВ", "Мэр ЛВ"},
	{"Полковник LSPD", "Генерал LSPD"},
	{"Полковник SFPD", "Генерал SFPD"},
	{"Полковник LVPD", "Генерал LVPD"},
	{"Терапевт LS", "Глав. врач LS"},
	{"Терапевт SF", "Глав. врач SF"},
	{"Вице-Адмирал", "Адмирал"},
	{"Генерал", "Маршал"},
	{"Зам. директора FBI", "Директор FBI"}
};

stock GovFormatTitle(playerid, title[], size = sizeof title)
{
	new
		member = g_player_info[playerid][pi_member],
		rank = g_player_info[playerid][pi_rank];

	if(rank == LEADER_RANKS[member])
		format(title, size, "%s", GOV_TITLES[member][gvt_leader]);

	else if(rank == LEADER_RANKS[member] - 1)
		format(title, size, "%s", GOV_TITLES[member][gvt_deputy]);

	else
		format(title, size, "%s", FACTION_RANKS[member][rank]);
}


CMD:gov(playerid, params[])
{
	if(!(1 <= g_player_info[playerid][pi_member] < sizeof GOV_TITLES))
		return 1;


	if(!(1 <= g_player_info[playerid][pi_leader] < sizeof GOV_TITLES))
		return 1;


	if(SpeechIsBlocked(playerid))
		return 1;


	if(g_unix < g_flood_tick3[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В госновости можно писать раз в минуту");


	if(strlen(params) >= 80)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	new
		text[80],
		title[LEN_TITLE];

	if(sscanf(params, "s[80]", text))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gov [текст]");


	if(IsMessageAdvert(playerid, text))
		return 1;


	new date[LEN_DATE];

	FormatDate(g_unix, date);
	GovFormatTitle(playerid, title);
	SendClientMessageToAll(0x489191C8, "================== {C0C0C0}[ Государственные новости ]{489191} ==================");
	SendClientMessageToAll(0xD6D6D6C8, "%s %s сообщает: %s", title, g_player_info[playerid][pi_name], text);
	SendClientMessageToAll(0xD6D6D6C8, "%s", date);
	SendClientMessageToAll(0x489191C8, "=============================================================");
	g_flood_tick3[playerid] = g_unix + 60;


	return 1;
}


const LAWYER_RANK = 7;

// A lawyer of the mayor's office offers to leave the prison
CMD:free(playerid, params[])
{
	new
		targetid,
		price;

	if(!(1 <= g_player_info[playerid][pi_member] <= 3))
		return 1;


	if(g_player_info[playerid][pi_rank] != LAWYER_RANK)
		return 1;


	if(sscanf(params, "ui", targetid, price))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /free [id игрока] [цена]");


	if(!(1000 <= price <= 2000))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена должна быть от 1000$ до 2000$");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(targetid == playerid)
		return 1;


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_jailed_time] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в тюрьме");


	g_player_free[targetid] = playerid;
	g_player_free_session[targetid] = SessionGet(playerid);
	g_money_free[targetid] = price;
	SetPlayerChatBubble(playerid, "предлагает свободу %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[targetid][pi_name]);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы предложили услуги адвоката %s за %i$", g_player_info[targetid][pi_name], price);
	SendClientMessage(targetid, COLOR_SUCCESS, "Адвокат %s предлагает вам выйти на свободу за %i$", g_player_info[playerid][pi_name], price);


	return SendClientMessage(targetid, COLOR_SUCCESS, "Желаете выйти за %i$? Введите /accept для подтверждения", price);
}


static stock AcceptLawyer(playerid)
{
	new const
		lawyer = g_player_free[playerid],
		price = g_money_free[playerid];

	if(!SessionIsValid(lawyer, g_player_free_session[playerid]) || g_player_info[playerid][pi_jailed_time] <= 0)
	{
		g_player_free[playerid] = g_money_free[playerid] = -1;

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Предложение адвоката больше не действует");
	}


	if(!IsPlayerNearPlayer(8.0, playerid, lawyer))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Ваш адвокат не рядом с вами");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас не хватает денег");


	MoneyGiveCash(playerid, -price);
	MoneyGiveCash(lawyer, price);
	g_player_info[playerid][pi_jailed_time] = 1; // it ends with the next second
	g_player_free[playerid] = g_money_free[playerid] = -1;


	return 1;
}


static stock AcceptZone(playerid)
{
	new const
		seller = g_player_sell[playerid],
		price = g_money_sell[playerid],
		zoneid = g_zone_sell_id[playerid],
		gang = g_player_info[playerid][pi_member];

	// Продавец мог выйти, сменить банду или уже отдать эту территорию, а покупателя могли выгнать из банды.
	if(!(TEAM_GROVE <= gang <= TEAM_RIFA) || !SessionIsValid(seller, g_player_sell_session[playerid]) || g_zone_info[zoneid][gz_team] != g_player_info[seller][pi_member])
	{
		g_player_sell[playerid] = g_money_sell[playerid] = g_zone_sell_id[playerid] = -1;

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Предложение о продаже территории больше не действует");
	}


	if(GangIsWarOn(playerid))
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, seller))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть рядом с продавцом");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас не хватает денег");


	MoneyGiveCash(playerid, -price);
	MoneyGiveCash(seller, price);

	g_zone_info[zoneid][gz_team] = gang;
	GangZoneHideForAll(g_zone_ids[zoneid]);
	GangZoneShowForAll(g_zone_ids[zoneid], TEAM_ZONE_COLORS[gang]);
	SaveGangZone(zoneid);

	new
		text[79],
		seller_gang = g_player_info[seller][pi_member];

	format(text, sizeof text, "Ваша банда купила территорию у %s за %i$", FACTION_NAMES[seller_gang], price);
	SendFactionMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof text, "Ваша банда продала %s территорию за %i$", FACTION_NAMES[gang], price);
	SendFactionMessage(seller_gang, BOX_COLOR_GLOBAL_2, text);

	g_player_sell[playerid] = g_money_sell[playerid] = g_zone_sell_id[playerid] = -1;


	return 1;
}


CMD:accept(playerid)
{
	if(g_player_free[playerid] != -1)
		return AcceptLawyer(playerid);


	if(g_player_sell[playerid] != -1)
		return AcceptZone(playerid);


	return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет предложений");
}


// The pass to the base of the army: the carrier gives its own one, the Area 51 its own
CMD:skip(playerid, params[])
{
	new
		targetid,
		give;

	if(sscanf(params, "ui", targetid, give))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /skip [playerid] [ 1-выдать | 0-забрать ]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	new const faction = g_player_info[playerid][pi_member];

	if(faction != 9 && faction != 10)
		return 1;


	if(g_player_info[playerid][pi_rank] < 4)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 4 ранга");


	if(give != 0 && give != 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /skip [playerid] [ 1-выдать | 0-забрать ]");


	new const base = faction - 9;

	if(give == 0 && g_army_pass[targetid][base] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У него нет пропуска");


	g_army_pass[targetid][base] = give;

	new text[70];

	SendClientMessage(playerid, COLOR_SUCCESS, "- Вы %s %s", give ? "выдали пропуск" : "забрали пропуск у", g_player_info[targetid][pi_name]);
	format(text, sizeof text, "%s %s %s", g_player_info[playerid][pi_name], give ? "выдал пропуск" : "забрал пропуск у", g_player_info[targetid][pi_name]);
	SendNearbyMessage(30.0, playerid, text, COLOR_PURPLE);


	return 1;
}


// Takes a call to the studio to the air
CMD:yes(playerid, params[])
{
	new targetid;

	if(g_player_info[playerid][pi_member] != 23)
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /yes [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_called_studio[targetid] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не звонил в студию");


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return 1;


	g_called_studio[targetid] = 2;
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы подключили %s к прямому эфиру", g_player_info[targetid][pi_name]);


	return SendClientMessage(targetid, COLOR_NOTICE, "Вы попали в студию, говорите...");
}


CMD:off(playerid, params[])
{
	new targetid;

	if(g_player_info[playerid][pi_member] != 23)
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /off [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return 1;


	if(g_called_studio[targetid] != 2)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не звонил в студию");


	g_called_studio[targetid] = 0;
	g_mobile[targetid] = INVALID_PLAYER_ID;
	SetPlayerSpecialActionEx(targetid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObjectEx(targetid, 9);
	SendClientMessage(playerid, COLOR_SUCCESS, "Звонок %s завершён", g_player_info[targetid][pi_name]);


	return SendClientMessage(targetid, COLOR_NOTICE, "Звонок завершён");
}


// Tells both that the player is not in a faction any more
static stock LeaderReportRemoval(playerid, targetid)
{
	SendClientMessage(targetid, COLOR_DANGER, "Администратор %s снял вас с фракции, теперь вы обычный гражданин", g_player_info[playerid][pi_name]);
	SendClientMessage(playerid, COLOR_DANGER, "Вы уволили из фракции %s", g_player_info[targetid][pi_name]);
}


CMD:makeleader(playerid, params[])
{
	new
		targetid,
		faction;

	if(!AdminHasLevel(playerid, 5))
		return 1;


	if(sscanf(params, "ui", targetid, faction))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /makeleader [playerid] [FracID]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_player_info[targetid][pi_online] != 1)
		return 1;


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	if(g_player_info[targetid][pi_warns] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");


	if(!(0 <= faction < sizeof LEADER_RANKS))
		return 1;


	if(faction != 0 && BusinessIsOwner(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");


	g_player_info[targetid][pi_leader] = g_player_info[targetid][pi_member] = faction;
	g_player_info[targetid][pi_rank] = LEADER_RANKS[faction];
	SetPlayerColor(targetid, PLAYER_TEAM_COLORS[faction]);
	g_player_info[targetid][pi_job] = 0;

	if(g_player_info[targetid][pi_admin_level] == 0) // the group on the site
		AccountUpdateInt(targetid, "member_group_id", faction ? 10 : 3);


	if(faction == 0)
	{
		LeaderReportRemoval(playerid, targetid);
		HidePlayerInventory(targetid);

		return 1;
	}


	SendClientMessage(
		targetid,
		COLOR_SUCCESS,
		"Администратор %s назначил вас контролировать фракцию %s",
		g_player_info[playerid][pi_name],
		FACTION_NAMES[faction]
	);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы назначили %s контролировать фракцию %s", g_player_info[targetid][pi_name], FACTION_NAMES[faction]);
	SendClientMessage(targetid, COLOR_SUCCESS, "Доступны новые команды: /invite | /uninvite | /r");


	return 1;
}


CMD:uval(playerid, params[])
{
	new targetid;

	if(!AdminHasLevel(playerid, 4))
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /uval [playerid]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!AdminIsJunior(playerid, targetid))
		return 1;


	FactionLeave(targetid);

	if(g_player_info[targetid][pi_online] != 0 && g_player_info[targetid][pi_admin_level] == 0)
		AccountUpdateInt(targetid, "member_group_id", 3);


	HidePlayerInventory(targetid);
	LeaderReportRemoval(playerid, targetid);


	return 1;
}
