#if defined _police_police_dialogs_included
	#endinput
#endif
#define _police_police_dialogs_included

DialogResponse:EvidenceReport(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_flood_drop_pick[playerid] == g_unix)
			return 1;


		g_flood_drop_pick[playerid] = g_unix;

		ServiceCall(playerid, SERVICE_POLICE);


		return 1;
	}
	else
		return 1;
}


DialogResponse:EvidenceClean(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_flood_drop_pick[playerid] == g_unix)
			return 1;


		g_flood_drop_pick[playerid] = g_unix;

		EvidenceCleanStart(playerid, 40);


		return 1;
	}
	else
		return 1;
}


DialogResponse:EvidenceStudy(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_flood_drop_pick[playerid] == g_unix)
			return 1;


		g_flood_drop_pick[playerid] = g_unix;

		EvidenceStudyStart(playerid, 40);


		return 1;
	}
	else
		return 1;
}


static stock PoliceAskPerson(playerid)
{
	return Dialog_Open(playerid, Dialog:PoliceFindPerson, DIALOG_STYLE_INPUT, "Информация о человеке", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}


static stock PoliceAskWanted(playerid)
{
	return Dialog_Open(playerid, Dialog:PoliceFindWanted, DIALOG_STYLE_INPUT, "Поиск преступников", "Введите [Имя_Фамилия] игрока", "Выбрать", "Отмена");
}


DialogResponse:PoliceFindPerson(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const targetid = DialogReadPlayerName(playerid, inputtext);

	if(targetid == INVALID_PLAYER_ID)
		return PoliceAskPerson(playerid);


	new
		text[240],
		job[LEN_JOB_NAME];

	StatsGetJob(targetid, job);
	format(text, sizeof text, "<< Данные по паспорту %s >>\n\nИмя: %s\nТелефон: %i\nПрожил в штате: %i\nОрганизация: %s\nРабота: %s",
		g_player_info[targetid][pi_name], g_player_info[targetid][pi_name], g_player_info[targetid][pi_phone_number], g_player_info[targetid][pi_level], FACTION_NAMES[g_player_info[targetid][pi_member]], job);


	return Dialog_Message(playerid, "Паспорт", text, "Отмена");
}


DialogResponse:PoliceFindWanted(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const targetid = DialogReadPlayerName(playerid, inputtext);

	if(targetid == INVALID_PLAYER_ID)
		return PoliceAskWanted(playerid);


	if(g_phone_off[targetid] == 0)
	{
		SendClientMessage(playerid, COLOR_INFO, "[!] Спутник не может определить место поиска");

		return SendClientMessage(playerid, COLOR_INFO, "[!] Телефон подозреваемого не отвечает");
	}


	GpsStart(playerid, 1, g_old_pos[targetid][0], g_old_pos[targetid][1], g_old_pos[targetid][2], 0.0, 0.0, 0.0, 8.0);
	g_wanted_mission[playerid] = targetid;


	return 1;
}


const WANTED_LIST_MAX = 20;

static stock PoliceShowWantedList(playerid)
{
	new
		shown,
		text[850] = "Имя|Уровень розыска\n";

	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_info[i][pi_wanted_points] == 0)
			continue;


		if(++shown > WANTED_LIST_MAX)
			break;


		format(text, sizeof text, "%s\n{0080C0}%s - %i", text, g_player_info[i][pi_name], g_player_info[i][pi_wanted_points]);
	}


	Dialog_Message(playerid, "База преступников", text, "Отмена");
}


DialogResponse:PoliceComputer(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			PoliceAskPerson(playerid);

		case 1:
			PoliceShowWantedList(playerid);

		case 2:
			PoliceAskWanted(playerid);
	}


	return 1;
}


DialogResponse:FbiMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
		{
			Dialog_Open(
				playerid,
				Dialog:TransferFaction,
				DIALOG_STYLE_LIST,
				"Перевести игрока",
				"[FBI] ФБР\n[ARMY] Зона 51\n[ARMY] Авианосец\n[LSPD] Полицейский департамент\n[SFPD] Полицейский департамент\n[LVPD] Полицейский департамент",
				"Выбрать",
				"Отмена"
			);
		}

		case 1:
			MemberAskRank(playerid, 1);

		case 2:
			MemberAskRank(playerid, -1);

		case 3:
			Dialog_Open(playerid, Dialog:MemberFire, DIALOG_STYLE_INPUT, "Уволить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
	}


	return 1;
}


DialogResponse:TakeMenu(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		switch(listitem)
		{
			case 0:
			{
				return Dialog_Open(
					playerid,
					Dialog:TakeDriverLicense,
					DIALOG_STYLE_INPUT,
					"Отобрать водительские права",
					"Введите [ID] игрока",
					"Отобрать",
					"Отмена"
				);
			}

			case 1:
			{
				if(g_player_info[playerid][pi_rank] < 4)
					return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 4 ранга");
				else
				{
					return Dialog_Open(
						playerid,
						Dialog:TakeWeaponLicense,
						DIALOG_STYLE_INPUT,
						"Отобрать лицензию на оружие",
						"Введите [ID] игрока",
						"Отобрать",
						"Отмена"
					);
				}
			}

			case 2:
				return Dialog_Open(playerid, Dialog:TakeWeapons, DIALOG_STYLE_INPUT, "Отобрать оружие", "Введите [ID] игрока", "Отобрать", "Отмена");

			case 3:
				return Dialog_Open(playerid, Dialog:TakeDrugs, DIALOG_STYLE_INPUT, "Отобрать наркотики", "Введите [ID] игрока", "Отобрать", "Отмена");
		}
	}

	return 1;
}


// Whom the thing is taken from, INVALID_PLAYER_ID - nobody
static stock TakeFindTarget(playerid, const input[])
{
	new const targetid = DialogReadPlayerId(input);

	if(targetid == INVALID_PLAYER_ID)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");

	else if(targetid == playerid)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ID");

	else if(g_player_info[targetid][pi_online] == 0 || g_player_info[targetid][pi_afk] > 2)
		return INVALID_PLAYER_ID;

	else if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");

	else
		return targetid;

	return INVALID_PLAYER_ID;
}


static stock TakeReport(playerid, targetid, const what[])
{
	SendClientMessage(targetid, COLOR_SUCCESS, "%s забрал у вас %s", g_player_info[playerid][pi_name], what);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы забрали %s у %s", what, g_player_info[targetid][pi_name]);
}


// All the drugs or all the weapons from the pockets, the craft slots and the hands. Returns false if there were none.
static stock bool:TakeItems(targetid, bool:drugs)
{
	new
		bool:found,
		item;

	for(new cell = 0; cell < INV_CELLS; cell++)
	{
		item = g_inventory_slot_object[targetid][INV_LIST_PLAYER][isl_item][cell];

		if(drugs ? !ItemIsDrug(item) : !ItemIsWeapon(item))
			continue;


		InventorySetCell(targetid, INV_LIST_PLAYER, cell, 0, 0);
		UpdateInventorySlot(targetid, 0, cell + INV_TD_FIRST_SLOT, INV_LIST_PLAYER);
		found = true;
	}


	for(new cell = CRAFT_LEFT; cell <= CRAFT_RESULT; cell++)
	{
		item = g_left_inventory[targetid][li_item][cell];

		if(drugs ? !ItemIsDrug(item) : !ItemIsWeapon(item))
			continue;


		g_left_inventory[targetid][li_item][cell] = g_left_inventory[targetid][li_amount][cell] = 0;
		found = true;
	}


	if(found)
		HidePlayerInventory(targetid, .cancel_select = false);


	item = g_left_inventory[targetid][li_item][1];

	if(drugs ? ItemIsDrug(item) : ItemIsWeapon(item))
	{
		ResetPlayerGun(targetid);
		found = true;
	}


	return found;
}


DialogResponse:TakeDriverLicense(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? TakeFindTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(g_player_info[targetid][pi_car_lic] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет водительских прав");


	g_player_info[targetid][pi_car_lic] = 0;
	AccountUpdateInt(targetid, "CarLic", 0);
	TakeReport(playerid, targetid, "водительские права");


	return 1;
}


DialogResponse:TakeWeaponLicense(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? TakeFindTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(g_player_info[targetid][pi_weapon_wipe] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет лицензии на оружие");


	g_player_info[targetid][pi_weapon_wipe] = 0;
	AccountUpdateInt(targetid, "WeaponWipe", 0);
	TakeReport(playerid, targetid, "лицензию на оружие");


	return 1;
}


DialogResponse:TakeDrugs(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? TakeFindTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(!TakeItems(targetid, true))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет наркотиков");


	TakeReport(playerid, targetid, "наркотики");


	return 1;
}


DialogResponse:TakeWeapons(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? TakeFindTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(!TakeItems(targetid, false))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока нет оружия");


	TakeReport(playerid, targetid, "оружие");


	return 1;
}
