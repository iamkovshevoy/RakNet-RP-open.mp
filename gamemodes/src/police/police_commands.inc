#if defined _police_police_commands_included
	#endinput
#endif
#define _police_police_commands_included

// Commands of the police and the FBI; /gag is also for the mafia.

const WANTED_REASON_MAX = 40;

CMD:su(playerid, params[])
{
	new
		targetid,
		reason[LEN_REPORT];

	if(!IsLawFaction(playerid))
		return 1;


	if(g_player_info[playerid][pi_rank] < 3)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 3 ранга");


	if(sscanf(params, "us["#LEN_REPORT"]", targetid, reason))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /su [id] [преступление]");


	if(strlen(reason) >= WANTED_REASON_MAX)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(targetid == playerid)
		return 1;


	if(g_player_info[targetid][pi_online] == 0) // the account is not loaded yet and would take the place of the new level
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок ещё не вошёл в игру");


	if(g_player_info[targetid][pi_jailed_time] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек в тюрьме");


	if(g_player_info[targetid][pi_wanted_points] >= 6)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока уже 6 уровней розыска");


	if(IsLawFaction(targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете давать розыск законникам");


	SendClientMessage(playerid, 0xFF8484C8, "Вы завели дело на игрока %s по подозрению: %s", g_player_info[targetid][pi_name], reason);
	SendClientMessage(targetid, 0xFF8484C8, "Полицейский %s разыскивает вас по подозрению: %s", g_player_info[playerid][pi_name], reason);
	PlayCrimeReportForPlayer(playerid, 0, 16);
	SetPlayerWantedLevelEx(targetid, g_player_info[targetid][pi_wanted_points] + 1, playerid, reason);


	return 1;
}


CMD:clear(playerid, params[])
{
	new targetid;

	if(!IsLawFaction(playerid))
		return 1;


	if(!PoliceIsServiceVehicle(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с бортовым компьютером");


	if(g_player_info[playerid][pi_rank] < 3)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда пока вам недоступна");


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /clear [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(targetid == playerid)
		return 1;


	if(g_player_info[targetid][pi_wanted_points] <= 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрока нет в списке розыска");


	new text[63];

	format(text, sizeof text, "%s стёр данные %s", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendFactionMessage(g_player_info[playerid][pi_member], COLOR_ORANGE, text);
	SendClientMessage(targetid, COLOR_ORANGE, "%s стёр ваши данные из базы преступников", g_player_info[playerid][pi_name]);
	SetPlayerChatBubble(playerid, "стёр данные %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[targetid][pi_name]);
	SetPlayerWantedLevelEx(targetid, 0, -1, "-1");


	return 1;
}


static enum E_ARREST_PLACE
{
	Float:arp_parking_x,
	Float:arp_parking_y,
	Float:arp_parking_z,
	Float:arp_bars_x,
	Float:arp_bars_y,
	Float:arp_bars_z,
	Float:arp_cell_x,
	Float:arp_cell_y,
	Float:arp_cell_z,
	arp_world,
	arp_interior
}

const Float:ARREST_RADIUS = 6.0;
const ARREST_FINE = 1000; // for a level of the wanted, the policeman gets it
const ARREST_MINUTES = 5; // for a level of the wanted

// The parking and the bars of the departments of LS, SF and LV. The number from 1 is pi_jail_place.
static const ARREST_PLACES[][E_ARREST_PLACE] =
{
	{1567.7535, -1692.8132, 5.8906, 266.7465, 77.5724, 1001.0391, 264.1425, 77.4712, 1001.0391, 0, 6},
	{-1591.0649, 716.2958, -5.2422, 266.7465, 77.5724, 1001.0391, 264.1425, 77.4712, 1001.0391, 10, 6},
	{2293.2942, 2451.2017, 10.8203, 193.7528, 175.2419, 1003.0234, 193.7528, 175.2419, 1003.0234, 122, 3}
};

static stock ArrestFindPlace(playerid)
{
	new const bool:san_fierro = g_player_info[playerid][pi_virtual_world] == 10; // LS and SF have the same department inside

	for(new i = 0; i < sizeof ARREST_PLACES; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, ARREST_RADIUS, ARREST_PLACES[i][arp_parking_x], ARREST_PLACES[i][arp_parking_y], ARREST_PLACES[i][arp_parking_z]))
			return i;


		if((ARREST_PLACES[i][arp_world] == 10) == san_fierro
			&& IsPlayerInRangeOfPoint(playerid, ARREST_RADIUS, ARREST_PLACES[i][arp_bars_x], ARREST_PLACES[i][arp_bars_y], ARREST_PLACES[i][arp_bars_z]))
			return i;
	}

	return -1;
}


static stock ArrestImprison(playerid, targetid, place)
{
	new const
		wanted = g_player_info[targetid][pi_wanted_points],
		fine = ARREST_FINE * wanted;

	SetPlayerVirtualWorldEx(targetid, ARREST_PLACES[place][arp_world]);
	SetPlayerPosEx(targetid, ARREST_PLACES[place][arp_cell_x], ARREST_PLACES[place][arp_cell_y], ARREST_PLACES[place][arp_cell_z]);
	SetPlayerInteriorEx(targetid, ARREST_PLACES[place][arp_interior]);
	SetPlayerFacingAngle(targetid, 263.0160);
	SetCameraBehindPlayer(targetid);

	if(g_player_info[targetid][pi_bank] > fine)
	{
		MoneyGiveBank(targetid, -fine);
		MoneyGiveBank(playerid, fine);
	}


	CuffsTakeOff(targetid);
	g_player_info[targetid][pi_jail_place] = place + 1;
	g_player_info[targetid][pi_jailed_time] = wanted * ARREST_MINUTES * 60;
	SetPlayerWantedLevelEx(targetid, 0, -1, "-1");
	ResetPlayerGun(targetid);
}


CMD:arrest(playerid, params[])
{
	if(!IsLawFaction(playerid))
		return 1;


	new targetid;

	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /arrest [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return 1;


	if(!IsPlayerNearPlayer(4.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	new const place = ArrestFindPlace(playerid);

	if(place == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле входа в департамент на стоянке");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле решёток в департаменте");

		return 1;
	}


	if(g_player_info[targetid][pi_wanted_points] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Ты привёл не того, этот человек чист");


	ArrestImprison(playerid, targetid, place);

	new const minutes = g_player_info[targetid][pi_jailed_time] / 60;

	SendClientMessage(playerid, COLOR_SUCCESS, "Вы арестовали %s, время пребывания в тюрьме: %i минут", g_player_info[targetid][pi_name], minutes);
	SendClientMessage(targetid, COLOR_SUCCESS, "Вас арестовал(а) %s, время пребывания в тюрьме: %i минут", g_player_info[playerid][pi_name], minutes);


	return 1;
}


// Puts a player to a seat of the vehicle of the policeman
CMD:cput(playerid, params[])
{
	new
		targetid,
		seat;

	if(!IsLawFaction(playerid))
		return 1;


	if(sscanf(params, "ui", targetid, seat))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /cput [id] [место (1-3)]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(targetid == playerid)
		return 1;


	if(!(1 <= seat <= 3))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /cput [id] [место (1-3)]");


	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");


	if(GetPlayerState(targetid) != PLAYER_STATE_ONFOOT)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не может сесть в ваш транспорт");


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[targetid][pi_cuffed] != 1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала наденьте на игрока наручники");


	new const vehicleid = GetPlayerVehicleID(playerid);

	if(!PoliceIsServiceVehicle(vehicleid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в служебном транспорте");


	if(seat > GetVehicleSeats(GetVehicleModel(vehicleid)))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В транспорте нет такого места");


	foreach(new i: Player)
	{
		if(GetPlayerVehicleID(i) == vehicleid && GetPlayerVehicleSeat(i) == seat)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Это место занято");
	}


	g_id_veh[targetid] = vehicleid;
	g_use_enter[targetid] = true;
	SetPlayerSpecialActionEx(targetid, SPECIAL_ACTION_NONE);
	PutPlayerInVehicle(targetid, vehicleid, seat);
	SetPlayerChatBubble(playerid, "запихнул игрока %s в транспорт", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[targetid][pi_name]);


	return 1;
}


// Drugs, their herbs and seeds
stock bool:ItemIsDrug(item)
{
	return ITEM_WHITE <= item <= ITEM_RED || 31 <= item <= 34;
}


stock bool:ItemIsWeapon(item)
{
	return ITEM_INFO[item][ii_hands_gun] > 0;
}


static stock SearchFound(bool:found)
{
	new text[14] = "Не обнаружено";

	if(found)
		text = "Найдено";

	return text;
}


CMD:search(playerid, params[])
{
	new targetid;

	if(!IsLawFaction(playerid))
		return 1;


	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /search [ID]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	new item = g_left_inventory[targetid][li_item][1]; // in the hands
	new
		bool:drugs = ItemIsDrug(item),
		bool:weapons = ItemIsWeapon(item);

	for(new cell = 0; cell < INV_CELLS; cell++)
	{
		item = g_inventory_slot_object[targetid][0][isl_item][cell];

		if(ItemIsDrug(item))
			drugs = true;


		if(ItemIsWeapon(item))
			weapons = true;
	}


	for(new cell = CRAFT_LEFT; cell <= CRAFT_RESULT; cell++)
	{
		item = g_left_inventory[targetid][li_item][cell];

		if(ItemIsDrug(item))
			drugs = true;


		if(ItemIsWeapon(item))
			weapons = true;
	}


	new text[240];

	format(text, sizeof text, "Найдено у %s:\n\n\
		- Лицензия на вождение транспорта: %s\n\
		- Лицензия на ношение оружия: %s\n\
		- Оружие/Патроны: %s\n\
		- Наркотики/Семена/Трава: %s\n",
		g_player_info[targetid][pi_name], SearchFound(g_player_info[targetid][pi_car_lic] == 1), SearchFound(g_player_info[targetid][pi_weapon_wipe] == 1), SearchFound(weapons), SearchFound(drugs));
	Dialog_Message(playerid, "Результат обыска", text, "Отмена");

	SetPlayerChatBubble(playerid, "обыскал %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_player_info[targetid][pi_name]);
	format(text, sizeof text, "%s обыскал %s", g_player_info[playerid][pi_name], g_player_info[targetid][pi_name]);
	SendNearbyMessage(10.0, playerid, text, COLOR_PURPLE);


	return 1;
}


CMD:take(playerid)
{
	if(!IsLawFaction(playerid))
		return 1;


	if(g_player_info[playerid][pi_rank] < 4)
		return SendClientMessage(playerid, COLOR_DANGER, "Эта команда доступна с 4 ранга и выше");


	Dialog_Open(
		playerid,
		Dialog:TakeMenu,
		DIALOG_STYLE_LIST,
		"Отобрать",
		"- Лицензию на вождение транспорта\n- Лицензию на ношение оружия\n- Оружие/Патроны\n- Наркотики/Семена/Траву",
		"Выбрать",
		"Отмена"
	);


	return 1;
}


static stock bool:GagIsAllowed(playerid)
{
	switch(g_player_info[playerid][pi_member])
	{
		case 11, 17..20:
		{
		}

		default:
			return false;
	}


	if(g_player_info[playerid][pi_rank] < 4)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда пока вам недоступна");

	else if(g_player_info[playerid][pi_cuffed] == 1 || g_player_info[playerid][pi_rope] == 1 || g_death_timer[playerid] != -1)
		return false;

	else if(g_tazer[playerid] > 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы оглушены");

	else
		return true;


	return false;
}


// The FBI and the mafia put the gag in and out, administrators only take it out, from any distance
CMD:gag(playerid, params[])
{
	new const bool:admin = (g_player_info[playerid][pi_admin_level] != 0);

	if(admin ? !AdminHasLevel(playerid, 2) : !GagIsAllowed(playerid))
		return 1;


	new targetid;

	if(sscanf(params, "u", targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /gag [id]");


	if(targetid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключён к серверу");


	if(g_player_info[targetid][pi_online] == 0)
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return 1;


	if(!admin && !IsPlayerNearPlayer(8.0, playerid, targetid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	g_player_info[targetid][pi_faction_duty] = (!admin && g_player_info[targetid][pi_faction_duty] == 0) ? 1 : 0;
	AccountUpdateInt(targetid, "FDuty", g_player_info[targetid][pi_faction_duty]);

	new text[85];

	format(
		text,
		sizeof text,
		"%s %s %s",
		g_player_info[playerid][pi_name],
		g_player_info[targetid][pi_faction_duty] ? "вставил кляп" : "вытащил кляп у",
		g_player_info[targetid][pi_name]
	);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
	SendNearbyMessage(10.0, playerid, text, COLOR_PURPLE);


	return 1;
}


CMD:demote(playerid)
{
	if(g_player_info[playerid][pi_member] == 11 && g_player_info[playerid][pi_rank] >= 10)
	{
		return Dialog_Open(
			playerid,
			Dialog:FbiMenu,
			DIALOG_STYLE_LIST,
			"Меню ФБР",
			"[PD|ARMY] Перевести игрока\n[PD|ARMY] Повысить игрока\n[PD|ARMY] Понизить игрока\n[PD|ARMY] Уволить игрока",
			"Выбрать",
			"Отмена"
		);
	}

	return 1;
}


static stock bool:PoliceHasComputer(vehicleid)
{
	new const model = g_vehicle_info[vehicleid][vi_model];

	return model != 433 && model != 548 && PoliceIsServiceVehicle(vehicleid);
}


CMD:cpp(playerid)
{
	if(!PoliceHasComputer(GetPlayerVehicleID(playerid)))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с бортовым компьютером");


	Dialog_Open(
		playerid,
		Dialog:PoliceComputer,
		DIALOG_STYLE_LIST,
		"Бортовой компьютер",
		"- Информация о человеке\n- База преступников\n- Поиск преступников",
		"Выбрать",
		"Отмена"
	);
	SetPlayerChatBubble(playerid, "использует бортовой компьютер", COLOR_PURPLE, RADIUS_TAG, 10000);

	new message[62];

	format(message, sizeof message, "%s использует бортовой компьютер", g_player_info[playerid][pi_name]);
	SendNearbyMessage(10.0, playerid, message, COLOR_PURPLE);


	return 1;
}
