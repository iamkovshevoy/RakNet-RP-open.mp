#if defined _police_police_commands_included
	#endinput
#endif
#define _police_police_commands_included

// Commands of the police and the FBI; /gag is also for the mafia.

const WANTED_REASON_MAX = 40;

CMD:su(playerid, params[])
{
	new targetid, reason[128];
	if(!IsLawFaction(playerid)) return 1;
	if(g_PlayerInfo[playerid][pRank] < 3) return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 3 ранга");
	if(sscanf(params, "us[128]", targetid, reason)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /su [id] [преступление]");
	if(strlen(reason) >= WANTED_REASON_MAX) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	if(g_PlayerInfo[targetid][pJailedTime] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот Человек в тюрьме");
	if(g_PlayerInfo[targetid][pWantedPoints] >= 6) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока уже 6 уровней розыска");
	if(IsLawFaction(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете давать розыск законникам");

	SendClientMessage(playerid, 0xFF8484C8, "Вы завели дело на игрока %s по подозрению: %s", g_PlayerInfo[targetid][pName], reason);
	SendClientMessage(targetid, 0xFF8484C8, "Полицейский %s розыскивает вас, по подозрению: %s", g_PlayerInfo[playerid][pName], reason);
	PlayCrimeReportForPlayer(playerid, 0, 16);
	SetPlayerWantedLevel_R(targetid, g_PlayerInfo[targetid][pWantedPoints] + 1, playerid, reason);
	return 1;
}

CMD:clear(playerid, params[])
{
	new targetid;
	if(!IsLawFaction(playerid)) return 1;
	if(!Police_IsServiceVehicle(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с бортовым компьютером");
	if(g_PlayerInfo[playerid][pRank] < 3) return SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда пока вам не доступна");
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /clear [id]");
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	if(g_PlayerInfo[targetid][pWantedPoints] <= 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрока нет в списке розыска");

	new text[63];
	format(text, sizeof(text), "%s стёр данные %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	FMessage(g_PlayerInfo[playerid][pMember], COLOR_ORANGE, text);
	SendClientMessage(targetid, COLOR_ORANGE, "%s стёр ваши данные с базы преступников", g_PlayerInfo[playerid][pName]);
	SetPlayerChatBubble(playerid, "стёр данные %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[targetid][pName]);
	SetPlayerWantedLevel_R(targetid, 0, -1, "-1");
	return 1;
}

enum ArrestPlaceEnum
{
	Float:apParkingX,
	Float:apParkingY,
	Float:apParkingZ,
	Float:apBarsX,
	Float:apBarsY,
	Float:apBarsZ,
	Float:apCellX,
	Float:apCellY,
	Float:apCellZ,
	apWorld,
	apInterior
};

const Float:ARREST_RADIUS = 6.0;
const ARREST_FINE = 1000; // for a level of the wanted, the policeman gets it
const ARREST_MINUTES = 5; // for a level of the wanted

// The parking and the bars of the departments of LS, SF and LV. The number from 1 is pJailPlace.
static const ARREST_PLACES[][ArrestPlaceEnum] =
{
	{1567.7535, -1692.8132, 5.8906, 266.7465, 77.5724, 1001.0391, 264.1425, 77.4712, 1001.0391, 0, 6},
	{-1591.0649, 716.2958, -5.2422, 266.7465, 77.5724, 1001.0391, 264.1425, 77.4712, 1001.0391, 10, 6},
	{2293.2942, 2451.2017, 10.8203, 193.7528, 175.2419, 1003.0234, 193.7528, 175.2419, 1003.0234, 122, 3}
};

static stock Arrest_FindPlace(playerid)
{
	new const bool:sanFierro = g_PlayerInfo[playerid][pVirtualWorld] == 10; // LS and SF have the same department inside
	for(new i; i < sizeof(ARREST_PLACES); i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, ARREST_RADIUS, ARREST_PLACES[i][apParkingX], ARREST_PLACES[i][apParkingY], ARREST_PLACES[i][apParkingZ])) return i;
		if((ARREST_PLACES[i][apWorld] == 10) == sanFierro
			&& IsPlayerInRangeOfPoint(playerid, ARREST_RADIUS, ARREST_PLACES[i][apBarsX], ARREST_PLACES[i][apBarsY], ARREST_PLACES[i][apBarsZ])) return i;
	}
	return -1;
}

static stock Arrest_Imprison(playerid, targetid, place)
{
	new const wanted = g_PlayerInfo[targetid][pWantedPoints], fine = ARREST_FINE * wanted;
	SetPlayerVirtualWorld_R(targetid, ARREST_PLACES[place][apWorld]);
	SetPlayerPos_R(targetid, ARREST_PLACES[place][apCellX], ARREST_PLACES[place][apCellY], ARREST_PLACES[place][apCellZ]);
	SetPlayerInterior_R(targetid, ARREST_PLACES[place][apInterior]);
	SetPlayerFacingAngle(targetid, 263.0160);
	SetCameraBehindPlayer(targetid);
	if(g_PlayerInfo[targetid][pBank] > fine)
	{
		GivePlayerMoneyBANK_J(targetid, -fine);
		GivePlayerMoneyBANK_J(playerid, fine);
	}
	Cuffs_TakeOff(targetid);
	g_PlayerInfo[targetid][pJailPlace] = place + 1;
	g_PlayerInfo[targetid][pJailedTime] = wanted * ARREST_MINUTES * 60;
	SetPlayerWantedLevel_R(targetid, 0, -1, "-1");
	ResetPlayerGun(targetid);
}

CMD:arrest(playerid,params[])
{
	if(!IsLawFaction(playerid)) return 1;

	new targetid;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /arrest [id]");
	if(targetid == INVALID_PLAYER_ID || !g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return 1;
	if(!ProxDetectorS(4.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");

	new const place = Arrest_FindPlace(playerid);
	if(place == -1)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле входа в департаменте, на стоянке");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться возле решёток в департаменте");
		return 1;
	}
	if(g_PlayerInfo[targetid][pWantedPoints] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Ты привёл не того, этот человек чист");

	Arrest_Imprison(playerid, targetid, place);
	new const minutes = g_PlayerInfo[targetid][pJailedTime] / 60;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы арестовали %s, время пребывания в тюрьме: %i минут", g_PlayerInfo[targetid][pName], minutes);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Вас арестовал(а) %s, время пребывания в тюрьме: %i минут", g_PlayerInfo[playerid][pName], minutes);
	return 1;
}

// Puts a player to a seat of the vehicle of the policeman
CMD:cput(playerid, params[])
{
	new targetid, seat;
	if(!IsLawFaction(playerid)) return 1;
	if(sscanf(params, "ui", targetid, seat)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /cput [id] [место (1-3)]");
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	if(!(1 <= seat <= 3)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /cput [id] [место (1-3)]");
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть в транспорте");
	if(GetPlayerState(targetid) != PLAYER_STATE_ONFOOT) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не может сесть в ваш транспорт");
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");

	new const vehicleid = GetPlayerVehicleID(playerid);
	g_IdVeh[targetid] = vehicleid;
	g_UseEnter[targetid] = true;
	SetPlayerSpecialAction_R(targetid, SPECIAL_ACTION_NONE);
	PutPlayerInVehicle(targetid, vehicleid, seat);
	SetPlayerChatBubble(playerid, "Запихнул игрока %s в транспорт", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[targetid][pName]);
	return 1;
}

// Drugs, their herbs and seeds
stock bool:Item_IsDrug(item)
{
	return D_WHITE <= item <= D_RED || 31 <= item <= 34;
}

stock bool:Item_IsWeapon(item)
{
	return ITEM_INFO[item][hands_gun] > 0;
}

static stock Search_Found(bool:found)
{
	new text[14] = "Не обнаружено";
	if(found) text = "Найдено";
	return text;
}

CMD:search(playerid, params[])
{
	new targetid;
	if(!IsLawFaction(playerid)) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /search [ID]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");

	new item = g_LeftInventory[targetid][SLOT_LEFT_INVENTORY][1]; // in the hands
	new bool:drugs = Item_IsDrug(item), bool:weapons = Item_IsWeapon(item);
	for(new cell; cell < INV_CELLS; cell++)
	{
		item = g_InventorySlotObject[targetid][0][SLOT_INVENTORY][cell];
		if(Item_IsDrug(item)) drugs = true;
		if(Item_IsWeapon(item)) weapons = true;
	}

	new text[240];
	format(text, sizeof(text), "Найдено у %s:\n\n\
		- Лицензия на вождение транспорта: %s\n\
		- Лицензия на ношение оружия: %s\n\
		- Оружия/Патроны: %s\n\
		- Наркотики/Семена/Трава: %s\n",
		g_PlayerInfo[targetid][pName], Search_Found(g_PlayerInfo[targetid][pCarLic] == 1), Search_Found(g_PlayerInfo[targetid][pWeaponWipe] == 1), Search_Found(weapons), Search_Found(drugs));
	Dialog_Message(playerid, "Результат обыска", text, "Отмена");

	SetPlayerChatBubble(playerid, "обыскал %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[targetid][pName]);
	format(text, sizeof(text), "%s обыскал %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pName]);
	ProxDetector(10.0, playerid, text, COLOR_PURPLE);
	return 1;
}

CMD:take(playerid)
{
	if(!IsLawFaction(playerid)) return 1;
	if(g_PlayerInfo[playerid][pRank] < 4) return SendClientMessage(playerid,COLOR_NEON_STAGE_3,"Эта команда доступна с 4 ранга и выше");
	Dialog_Open(playerid, Dialog:TakeMenu, DIALOG_STYLE_LIST, "Отобрать","- Лицензию на вождение транспорта\n- Лицензию на ношение оружия\n- Оружие/Патроны\n- Наркотики/Семена/Траву", "Выбрать", "Отмена");
	return 1;
}

static stock bool:Gag_IsAllowed(playerid)
{
	switch(g_PlayerInfo[playerid][pMember])
	{
		case 11, 17..20: {}
		default: return false;
	}
	if(g_PlayerInfo[playerid][pRank] < 4) SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда пока вам не доступна");
	else if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1 || g_DeathTimer[playerid] != -1) return false;
	else if(g_Tazer[playerid] > 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы оглушены");
	else return true;
	return false;
}

// The FBI and the mafia put the gag in and out, administrators only take it out, from any distance
CMD:gag(playerid, params[])
{
	new const bool:admin = (g_PlayerInfo[playerid][pAdminLevel] != 0);
	if(admin ? !Admin_HasLevel(playerid, 2) : !Gag_IsAllowed(playerid)) return 1;

	new targetid;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /gag [id]");
	if(targetid == INVALID_PLAYER_ID || !g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return 1;
	if(!admin && !ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");

	g_PlayerInfo[targetid][pFDuty] = (!admin && g_PlayerInfo[targetid][pFDuty] == 0) ? 1 : 0;
	mysql_player_update_int(targetid, "FDuty", g_PlayerInfo[targetid][pFDuty]);

	new text[85];
	format(text, sizeof(text), "%s %s %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[targetid][pFDuty] ? "вставил кляп" : "вытащил кляп у", g_PlayerInfo[targetid][pName]);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
	ProxDetector(10.0, playerid, text, COLOR_PURPLE);
	return 1;
}

CMD:demote(playerid)
{
	if(g_PlayerInfo[playerid][pMember] == 11 && g_PlayerInfo[playerid][pRank] >= 10) return Dialog_Open(playerid,Dialog:FbiMenu,DIALOG_STYLE_LIST,"Меню фбр","[PD|ARMY] Перевести игрока\n[PD|ARMY] Повысить игрока\n[PD|ARMY] Понизить игрока\n[PD|ARMY] Уволить игрока", "Выбрать", "Отмена");
	return 1;
}

static stock bool:Police_HasComputer(vehicleid)
{
	new const model = g_VehicleInfo[vehicleid][Model];
	return model != 433 && model != 548 && Police_IsServiceVehicle(vehicleid);
}

CMD:cpp(playerid)
{
	if(!Police_HasComputer(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с бортовым компьютером");
	Dialog_Open(playerid,Dialog:PoliceComputer,DIALOG_STYLE_LIST,"Бортовой компьютер","- Информация о человеке\n- База преступников\n- Поиск преступников", "Выбрать", "Отмена");
	SetPlayerChatBubble(playerid, "использует бортовой компьютер", COLOR_PURPLE, RADIUS_TAG, 10000);
	new message[62];
	format(message, sizeof(message), "%s использует бортовой компьютер", g_PlayerInfo[playerid][pName]);
	ProxDetector(10.0, playerid, message, COLOR_PURPLE);
	return 1;
}
