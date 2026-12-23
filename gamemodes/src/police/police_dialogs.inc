#if defined _police_police_dialogs_included
	#endinput
#endif
#define _police_police_dialogs_included

DialogResponse:EvidenceReport(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_FloodDropPick[playerid] == g_Unix) return 1;
		g_FloodDropPick[playerid] = g_Unix;

		Service_Call(playerid, SERVICE_POLICE);
		return 1;
	}
	else return 1;
}

DialogResponse:EvidenceClean(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_FloodDropPick[playerid] == g_Unix) return 1;
		g_FloodDropPick[playerid] = g_Unix;

		start_clearwanted(playerid,40);
		return 1;
	}
	else return 1;
}

DialogResponse:EvidenceStudy(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_FloodDropPick[playerid] == g_Unix) return 1;
		g_FloodDropPick[playerid] = g_Unix;

		start_searchcoop(playerid,40);
		return 1;
	}
	else return 1;
}

static stock Police_AskPerson(playerid)
{
	return Dialog_Open(playerid, Dialog:PoliceFindPerson, DIALOG_STYLE_INPUT, "Информация о человеке", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}

static stock Police_AskWanted(playerid)
{
	return Dialog_Open(playerid, Dialog:PoliceFindWanted, DIALOG_STYLE_INPUT, "Поиск преступников", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}

DialogResponse:PoliceFindPerson(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const targetid = Dialog_ReadPlayerName(playerid, inputtext);
	if(targetid == INVALID_PLAYER_ID) return Police_AskPerson(playerid);

	new text[240], job[19];
	Stats_GetJob(targetid, job);
	format(text, sizeof(text), "<< Данные по паспорту %s >>\n\nИмя: %s\nТелефон: %i\nПрожил в штате: %i\nОрганизация: %s\nРабота: %s",
		g_PlayerInfo[targetid][pName], g_PlayerInfo[targetid][pName], g_PlayerInfo[targetid][pPhoneNumber], g_PlayerInfo[targetid][pLevel], FACTION_NAMES[g_PlayerInfo[targetid][pMember]], job);
	return Dialog_Message(playerid, "Паспорт", text, "Отмена");
}

DialogResponse:PoliceFindWanted(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const targetid = Dialog_ReadPlayerName(playerid, inputtext);
	if(targetid == INVALID_PLAYER_ID) return Police_AskWanted(playerid);
	if(g_PhoneOff[targetid] == 0)
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[!] Спутник не может определить место поиска");
		return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "[!] Телефон подозреваемого не отвечает");
	}
	GPS_ON(playerid, 1, g_OldPos[targetid][0], g_OldPos[targetid][1], g_OldPos[targetid][2], 0.0, 0.0, 0.0, 8.0);
	g_WantedMission[playerid] = targetid;
	return 1;
}

const WANTED_LIST_MAX = 20;

static stock Police_ShowWantedList(playerid)
{
	new shown, text[850] = "Имя|Уровень розыска\n";
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || g_PlayerInfo[i][pWantedPoints] == 0) continue;
		if(++shown > WANTED_LIST_MAX) break;
		format(text, sizeof(text), "%s\n{0080C0}%s - %i", text, g_PlayerInfo[i][pName], g_PlayerInfo[i][pWantedPoints]);
	}
	Dialog_Message(playerid, "База преступников", text, "Отмена");
}

DialogResponse:PoliceComputer(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0: Police_AskPerson(playerid);
		case 1: Police_ShowWantedList(playerid);
		case 2: Police_AskWanted(playerid);
	}
	return 1;
}

DialogResponse:FbiMenu(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	switch(listitem)
	{
		case 0: Dialog_Open(playerid, Dialog:TransferFaction, DIALOG_STYLE_LIST, "Перевести игрока", "[FBI] в ФБР\n[ARMY] Зона 51\n[ARMY] Авианосец\n[LSPD] Полицейский департамент\n[SFPD] Полицейский департамент\n[LVPD] Полицейский департамент", "Выбрать", "Отмена");
		case 1: Member_AskRank(playerid, 1);
		case 2: Member_AskRank(playerid, -1);
		case 3: Dialog_Open(playerid, Dialog:MemberFire, DIALOG_STYLE_INPUT,"Уволить игрока","Введите [ID] игрока", "Выбрать", "Отмена");
	}
	return 1;
}

DialogResponse:TakeMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:	return Dialog_Open(playerid, Dialog:TakeDriverLicense, DIALOG_STYLE_INPUT, "Отобрать водительские права","Введите [ID] игрока", "Отобрать", "Отмена");
			case 1:
			{
				if(g_PlayerInfo[playerid][pRank] < 4) return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 4 ранга");
				else return Dialog_Open(playerid, Dialog:TakeWeaponLicense, DIALOG_STYLE_INPUT, "Отобрать лицензию на оружие","Введите [ID] игрока", "Отобрать", "Отмена");
			}
			case 2:	return Dialog_Open(playerid, Dialog:TakeWeapons, DIALOG_STYLE_INPUT, "Отобрать оружие","Введите [ID] игрока", "Отобрать", "Отмена");
			case 3:	return Dialog_Open(playerid, Dialog:TakeDrugs, DIALOG_STYLE_INPUT, "Отобрать наркотики","Введите [ID] игрока", "Отобрать", "Отмена");
		}
	}
	return 1;
}

// Whom the thing is taken from, INVALID_PLAYER_ID - nobody
static stock Take_FindTarget(playerid, const input[])
{
	new const targetid = Dialog_ReadPlayerId(input);
	if(targetid == INVALID_PLAYER_ID) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");
	else if(targetid == playerid) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");
	else if(!g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return INVALID_PLAYER_ID;
	else if(!ProxDetectorS(8.0, playerid, targetid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");
	else return targetid;
	return INVALID_PLAYER_ID;
}

static stock Take_Report(playerid, targetid, const what[])
{
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "%s забрал у вас %s", g_PlayerInfo[playerid][pName], what);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы забрали %s у %s", what, g_PlayerInfo[targetid][pName]);
}

// All the drugs or all the weapons from the pockets and from the hands
static stock Take_Items(targetid, bool:drugs)
{
	new bool:found, item;
	for(new cell; cell < INV_CELLS; cell++)
	{
		item = g_InventorySlotObject[targetid][INV_LIST_PLAYER][SLOT_INVENTORY][cell];
		if(drugs ? !Item_IsDrug(item) : !Item_IsWeapon(item)) continue;
		Inventory_SetCell(targetid, INV_LIST_PLAYER, cell, 0, 0);
		UpdateInventorySlot(targetid, 0, cell + INV_TD_FIRST_SLOT, INV_LIST_PLAYER);
		found = true;
	}
	if(found) HidePlayerInventory(targetid, .cancel_select = false);

	item = g_LeftInventory[targetid][SLOT_LEFT_INVENTORY][1];
	if(drugs ? Item_IsDrug(item) : Item_IsWeapon(item)) ResetPlayerGun(targetid);
}

DialogResponse:TakeDriverLicense(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Take_FindTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(g_PlayerInfo[targetid][pCarLic] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет водительских прав");

	g_PlayerInfo[targetid][pCarLic] = 0;
	mysql_player_update_int(targetid, "CarLic", 0);
	Take_Report(playerid, targetid, "водительские права");
	return 1;
}

DialogResponse:TakeWeaponLicense(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Take_FindTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(g_PlayerInfo[targetid][pWeaponWipe] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет лицензии на оружие");

	g_PlayerInfo[targetid][pWeaponWipe] = 0;
	mysql_player_update_int(targetid, "WeaponWipe", 0);
	Take_Report(playerid, targetid, "лицензию на оружие");
	return 1;
}

DialogResponse:TakeDrugs(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Take_FindTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	if(targetid == INVALID_PLAYER_ID) return 1;
	Take_Items(targetid, true);
	Take_Report(playerid, targetid, "наркотики");
	return 1;
}

DialogResponse:TakeWeapons(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Take_FindTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	if(targetid == INVALID_PLAYER_ID) return 1;
	Take_Items(targetid, false);
	Take_Report(playerid, targetid, "оружие");
	return 1;
}
