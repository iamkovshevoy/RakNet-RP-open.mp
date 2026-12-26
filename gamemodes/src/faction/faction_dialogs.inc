#if defined _faction_faction_dialogs_included
	#endinput
#endif
#define _faction_faction_dialogs_included

// What is in the hands goes to the warehouse of the faction

const LEN_TRANSFER_NAME = 28;
const LEN_TAX_NAME = 16;
const LEN_TAX_LIST_NAME = 15;
const LEN_TAX_SUBJECT = 68;
DialogResponse:FactionStoreItem(playerid, response, listitem, inputtext[])
{
	new const
		faction = g_faction_warehouse_id[playerid],
		item = g_left_inventory[playerid][li_item][1],
		value = g_left_inventory[playerid][li_amount][1];

	if(!response)
		return 1;


	if(faction <= 0)
		return 1;


	if(item <= 0)
		return 1;


	if(value <= 0)
		return 1;


	new const cell = WarehouseFindFree(faction);

	if(cell == -1)
		return SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "Склад полон");


	g_carry_anim[playerid] = 0;
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGun(playerid);
	ApplyAnimationEx(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	ShowMessageTd(playerid, "-", 1, item, value);
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_old_list[playerid]);

	g_faction_info[faction][fi_items][cell] = item;
	g_faction_info[faction][fi_amounts][cell] = value;

	foreach(new i: Player) // the one who has the warehouse open sees it too
	{
		if(g_inventory_open[i] != 1)
			continue;


		if(g_id_faction[i] != faction)
			continue;


		g_inventory_slot_object[i][INV_LIST_FACTION][isl_item][cell] = item;
		g_inventory_slot_object[i][INV_LIST_FACTION][isl_amount][cell] = value;
		UpdateInventorySlot(i, item, INV_TD_FIRST_SLOT + cell, INV_LIST_FACTION);
	}


	InventorySaveFaction(faction);
	InventorySaveCarried(playerid);


	return 1;
}


static enum E_TRANSFER
{
	tr_faction,
	tr_name[LEN_TRANSFER_NAME]
}

// In the order of the list in the menu of the FBI
static const TRANSFERS[][E_TRANSFER] =
{
	{11, "в Агентство ФБР"},
	{10, "в Военную базу Зона 51"},
	{9, "в Военную базу Авианосец"},
	{4, "в Полицию ЛС"},
	{5, "в Полицию СФ"},
	{6, "в Полицию ЛВ"}
};

static stock TransferAskPlayer(playerid)
{
	return Dialog_Open(playerid, Dialog:MemberTransfer, DIALOG_STYLE_INPUT, "Перевести игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
}


DialogResponse:TransferFaction(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!(0 <= listitem < sizeof TRANSFERS))
		return 1;


	g_number_list[playerid] = listitem;
	TransferAskPlayer(playerid);


	return 1;
}


static stock bool:TransferIsAllowed(playerid, targetid)
{
	if(targetid == playerid)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");

	else if(g_player_info[targetid][pi_online] == 0 || g_player_info[targetid][pi_afk] > 2)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок АФК");

	else if(!IsPlayerNearPlayer(8.0, playerid, targetid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");

	else if(BusinessIsOwner(targetid))
		SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");

	else if(g_player_info[targetid][pi_jailed_time] > 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в тюрьме");

	else if(g_player_info[targetid][pi_warns] > 0)
		SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");

	else if(g_player_info[targetid][pi_leader] != 0 && g_player_info[targetid][pi_leader] == g_player_info[targetid][pi_member])
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете перевести лидера");

	else
	{
		switch(g_player_info[targetid][pi_member])
		{
			case 0..3, 7, 8, 12..23:
				SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");

			default:
				return true;
		}
	}

	return false;
}


DialogResponse:MemberTransfer(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new
		targetid = DialogReadPlayerId(inputtext),
		transfer = g_number_list[playerid];

	if(targetid == INVALID_PLAYER_ID)
		return TransferAskPlayer(playerid);


	if(!(0 <= transfer < sizeof TRANSFERS))
		return 1;


	if(!TransferIsAllowed(playerid, targetid))
		return 1;


	g_player_info[targetid][pi_rank] = 1;
	g_player_info[targetid][pi_job] = g_player_info[targetid][pi_leader] = 0;
	g_player_info[targetid][pi_member] = TRANSFERS[transfer][tr_faction];
	SetPlayerColor(targetid, PLAYER_TEAM_COLORS[TRANSFERS[transfer][tr_faction]]);
	g_number_list[playerid] = 0;

	SendClientMessage(targetid, COLOR_INFO, "%s вас перевёл %s", g_player_info[playerid][pi_name], TRANSFERS[transfer][tr_name]);
	SendClientMessage(playerid, COLOR_INFO, "Вы перевели %s %s", g_player_info[targetid][pi_name], TRANSFERS[transfer][tr_name]);


	return 1;
}


// The highest rank the FBI gives in this faction, 0 - it has no power there
static stock FbiGetTopRank(faction)
{
	switch(faction)
	{
		case 4..6:
			return 12;

		case 9, 10:
			return 18;
	}

	return 0;
}


DialogResponse:MemberFire(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const id = DialogReadPlayerId(inputtext);

	if(id == playerid)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");


	if(id == INVALID_PLAYER_ID)
		return Dialog_Open(playerid, Dialog:MemberFire, DIALOG_STYLE_INPUT, "Уволить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");


	if(g_player_info[id][pi_online] == 0)
		return 1;


	if(g_player_info[id][pi_afk] > 2)
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, id))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");


	new const faction = g_player_info[id][pi_member];

	if(FbiGetTopRank(faction) == 0 || g_player_info[id][pi_rank] == LEADER_RANKS[faction])
	{
		if(FbiGetTopRank(faction) == 0)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете уволить лидера");

		return callcmd::demote(playerid);
	}


	FactionLeave(id);
	g_player_info[id][pi_job] = 0;
	SendClientMessage(id, COLOR_SUCCESS, "Глава ФБР %s снял с вас погоны, теперь вы обычный гражданин", g_player_info[playerid][pi_name]);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Вы сняли с %s погоны", g_player_info[id][pi_name]);
}


// step: 1 - promotion, -1 - demotion
stock MemberAskRank(playerid, step)
{
	if(step > 0)
		return Dialog_Open(playerid, Dialog:MemberPromote, DIALOG_STYLE_INPUT, "Повысить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");

	return Dialog_Open(playerid, Dialog:MemberDemote, DIALOG_STYLE_INPUT, "Понизить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
}


static stock MemberChangeRank(playerid, const inputtext[], step)
{
	new const id = DialogReadPlayerId(inputtext);

	if(id == playerid)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");


	if(id == INVALID_PLAYER_ID)
		return MemberAskRank(playerid, step);


	if(g_player_info[id][pi_online] == 0)
		return 1;


	if(g_player_info[id][pi_afk] > 2)
		return 1;


	if(!IsPlayerNearPlayer(8.0, playerid, id))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");


	new const
		faction = g_player_info[id][pi_member],
		rank = g_player_info[id][pi_rank] + step,
		top = FbiGetTopRank(faction);

	if(top == 0 || rank < 1 || rank > top)
	{
		if(top == 0)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");

		else if(rank < 1)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя понизить ниже ранга %s (1)", FACTION_RANKS[faction][1]);

		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Вам доступны только ранги до %s (%i)", FACTION_RANKS[faction][top], top);

		return MemberAskRank(playerid, step);
	}


	g_player_info[id][pi_rank] = rank;
	SendClientMessage(
		playerid,
		COLOR_SUCCESS,
		"Вы %s %s до ранга: %s",
		step > 0 ? "повысили" : "понизили",
		g_player_info[id][pi_name],
		FACTION_RANKS[faction][rank]
	);
	SendClientMessage(
		id,
		COLOR_SUCCESS,
		"%s %s вас до ранга: %s",
		g_player_info[playerid][pi_name],
		step > 0 ? "повысил(а)" : "понизил(а)",
		FACTION_RANKS[faction][rank]
	);


	return 1;
}


DialogResponse:MemberDemote(playerid, response, listitem, inputtext[])
{
	return response ? MemberChangeRank(playerid, inputtext, -1) : 1;
}


DialogResponse:MemberPromote(playerid, response, listitem, inputtext[])
{
	return response ? MemberChangeRank(playerid, inputtext, 1) : 1;
}


static stock LeaderAskInvite(playerid)
{
	return Dialog_Open(playerid, Dialog:LeaderInvite, DIALOG_STYLE_INPUT, "Приглашение во фракцию", "Введите [ID] игрока", "Выбрать", "Отмена");
}


static stock LeaderAskFireOffline(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:LeaderFireOffline,
		DIALOG_STYLE_INPUT,
		"Увольнение [OFFLINE]",
		"Введите [Ник игрока] игрока\n\nДля того чтобы найти имя игрока\nиспользуйте поиск игроков на сайте\nucp.raknet.ru",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:LeaderMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new item = listitem;

	if(item > 0 && CityGetOwn(playerid) == -1) // only the mayors have the line of the city
		item++;


	switch(item)
	{
		case 0:
			Dialog_Open(playerid, Dialog:FactionStore, DIALOG_STYLE_LIST, "Склад", "Положить деньги\nСнять деньги", "Выбрать", "Отмена");

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:CityMenu,
				DIALOG_STYLE_LIST,
				"Управление городом",
				"Статистика города\nНалоги на недвижимость\nНалоги на бизнес",
				"Выбрать",
				"Отмена"
			);
		}

		case 2:
			LeaderAskInvite(playerid);

		case 3:
			Dialog_Open(playerid, Dialog:LeaderPromote, DIALOG_STYLE_INPUT, "Повышение игрока [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");

		case 4:
			Dialog_Open(playerid, Dialog:LeaderDemote, DIALOG_STYLE_INPUT, "Понижение игрока [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");

		case 5:
			Dialog_Open(playerid, Dialog:LeaderFire, DIALOG_STYLE_INPUT, "Увольнение [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");

		case 6:
			LeaderAskFireOffline(playerid);
	}


	return 1;
}


static enum E_CITY_TAX
{
	ctx_name[LEN_TAX_NAME], // in the statistics
	ctx_list_name[LEN_TAX_LIST_NAME],
	ctx_subject[LEN_TAX_SUBJECT] // in the dialog and the news
}

// By the number of the tax, as in g_city_house_class_tax: first of houses, then of gas stations and businesses (see BUSINESS_TAXES)
static const CITY_TAXES[][E_CITY_TAX] =
{
	{"класс Эконом", "Эконом", "Цена электроэнергии на недвижимость класса 'Эконом'"},
	{"класс Эконом(+)", "Эконом(+)", "Цена электроэнергии на недвижимость класса 'Эконом(+)'"},
	{"класс Средний", "Средний", "Цена электроэнергии на недвижимость класса 'Средний'"},
	{"класс Люкс", "Люкс", "Цена электроэнергии на недвижимость класса 'Люкс'"},
	{"класс Де Люкс", "Де Люкс", "Цена электроэнергии на недвижимость класса 'Де Люкс'"},
	{"Плата за этаж", "Плата за этаж", "Налог на Этаж"},
	{"Плата за гараж", "Плата за гараж", "Налог на Гараж"},
	{"АЗС - 4x", "АЗС 4x", "Цена электроэнергии для бизнес предприятии класса 'АЗС 4x'"},
	{"АЗС - 6x", "АЗС 6x", "Цена электроэнергии для бизнес предприятии класса 'АЗС 6x'"},
	{"Бургершот", "Бургершоты", "Цена электроэнергии для бизнес предприятии класса 'Бургершот'"},
	{"Пиццерия", "Пиццерии", "Цена электроэнергии для бизнес предприятии класса 'Пиццерия'"},
	{"Закусочная", "Закусочные", "Цена электроэнергии для бизнес предприятии класса 'Закусочная'"},
	{"Магазин", "Магазины", "Цена электроэнергии для бизнес предприятии класса 'Магазин'"},
	{"Клуб - Бар", "Клубы - Бары", "Цена электроэнергии для бизнес предприятии класса 'Клуб'"},
	{"Сады - Ферма", "Ферма", "Цена электроэнергии для бизнес предприятии класса 'Сад - Ферма'"}
};

const CITY_BUSINESS_TAX_FIRST = 7;
static const CITY_NAMES[][] = {"Лос Сантос", "Сан Фиерро", "Лас Вентурас"};

// The city the player is in the administration of, -1 if there is none
static stock CityGetOwn(playerid)
{
	new member = g_player_info[playerid][pi_member];

	return (1 <= member <= sizeof CITY_NAMES) ? member - 1 : -1;
}


stock LeaderOpenMenu(playerid)
{
	new const
		city = CityGetOwn(playerid),
		treasury = g_faction_info[g_player_info[playerid][pi_member]][fi_treasury];
	new text[200];

	if(city != -1)
		format(text, sizeof text, "- В казне: %i$\n- Управление городом | %s\n", treasury, CITY_NAMES[city]);
	else
		format(text, sizeof text, "- На складе: %i$\n", treasury);


	strcat(text, "- [ONLINE] Принять\n- [ONLINE] Повысить\n- [ONLINE] Понизить\n- [ONLINE] Уволить\n- [OFFLINE] Уволить");


	return Dialog_Open(playerid, Dialog:LeaderMenu, DIALOG_STYLE_LIST, "Меню лидера", text, "Выбрать", "Отмена");
}


static stock CityShowStatistics(playerid, city)
{
	new
		text[600],
		title[30];

	format(
		text,
		sizeof text,
		"Пожертвования за 24 часа: %i\n\nКоличество недвижимости: %i\n\nПлата за электричество: \n",
		g_city_income[city],
		g_city_house_count[city]
	);

	for(new tax = 0; tax < sizeof CITY_TAXES; tax++)
	{
		if(tax == 5) // the floor and the garage are apart from the classes
			strcat(text, "\n");


		if(tax == CITY_BUSINESS_TAX_FIRST)
			format(text, sizeof text, "%s\nКоличество бизнес предприятий: %i\n\n", text, g_city_business_count[city]);


		format(text, sizeof text, "%s%s%s %i$\n", text, (tax == 5 || tax == 6) ? "" : "- ", CITY_TAXES[tax][ctx_name], g_city_house_class_tax[city][tax]);
	}


	format(title, sizeof title, "Статус города %s", CITY_NAMES[city]);
	Dialog_Message(playerid, title, text, "Отмена");
}


static stock CityFormatTaxList(list[], size, first, last)
{
	list[0] = EOS;

	for(new tax = first; tax < last; tax++)
		format(list, size, "%s- %s\n", list, CITY_TAXES[tax][ctx_list_name]);
}


DialogResponse:CityMenu(playerid, response, listitem, inputtext[])
{
	new
		city = CityGetOwn(playerid),
		list[120];

	if(!response)
		return 1;


	if(city == -1)
		return 1;


	switch(listitem)
	{
		case 0:
			CityShowStatistics(playerid, city);

		case 1:
		{
			CityFormatTaxList(list, sizeof list, 0, CITY_BUSINESS_TAX_FIRST);
			Dialog_Open(playerid, Dialog:CityHouseTaxes, DIALOG_STYLE_LIST, "Налоги на недвижимость", list, "Выбрать", "Отмена");
		}

		case 2:
		{
			CityFormatTaxList(list, sizeof list, CITY_BUSINESS_TAX_FIRST, sizeof CITY_TAXES);
			Dialog_Open(playerid, Dialog:CityBizTaxes, DIALOG_STYLE_LIST, "Налоги на бизнес", list, "Выбрать", "Отмена");
		}
	}


	return 1;
}


static stock CityAskTax(playerid, tax)
{
	if(!(0 <= tax < sizeof CITY_TAXES))
		return 1;


	new text[110];

	g_player_temp[playerid][pt_city_tax] = tax;
	format(text, sizeof text, "%s\nБольше %i$ и меньше %i$", CITY_TAXES[tax][ctx_subject], HOUSE_CLASS_TAX_MIN[tax], HOUSE_CLASS_TAX_MAX[tax]);
	Dialog_Open(playerid, Dialog:CityTaxValue, DIALOG_STYLE_INPUT, "Введите сумму", text, "Выбрать", "Отмена");


	return 1;
}


DialogResponse:CityHouseTaxes(playerid, response, listitem, inputtext[])
{
	return response ? CityAskTax(playerid, listitem) : 1;
}


DialogResponse:CityBizTaxes(playerid, response, listitem, inputtext[])
{
	return response ? CityAskTax(playerid, CITY_BUSINESS_TAX_FIRST + listitem) : 1;
}


DialogResponse:CityTaxValue(playerid, response, listitem, inputtext[])
{
	new
		city = CityGetOwn(playerid),
		tax = g_player_temp[playerid][pt_city_tax],
		value;

	if(!response)
		return 1;


	if(city == -1)
		return 1;


	if(g_unix < g_flood_tick3[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В гос новости можно писать раз в 1 минуту");


	if(sscanf(inputtext, "i", value) || !(HOUSE_CLASS_TAX_MIN[tax] <= value <= HOUSE_CLASS_TAX_MAX[tax]))
		return CityAskTax(playerid, tax);


	g_city_house_class_tax[city][tax] = value;
	g_flood_tick3[playerid] = g_unix + 60;

	new title[LEN_TITLE];

	GovFormatTitle(playerid, title);
	SendClientMessageToAll(0x489191C8, "================== {C0C0C0}[ Государственные новости ]{489191} ==================");
	SendClientMessageToAll(0xD6D6D6C8, "%s %s сообщает: %s - %i$", title, g_player_info[playerid][pi_name], CITY_TAXES[tax][ctx_subject], value);
	SendClientMessageToAll(0xD6D6D6C8, "Указ вступит в силу: 05:15:00");
	SendClientMessageToAll(0x489191C8, "=============================================================");


	return 1;
}


static stock TreasuryAskPut(playerid)
{
	return Dialog_Open(playerid, Dialog:FactionStorePut, DIALOG_STYLE_INPUT, "Сколько хотите положить?", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}


static stock TreasuryAskTake(playerid)
{
	return Dialog_Open(playerid, Dialog:FactionStoreTake, DIALOG_STYLE_INPUT, "Сколько хотите взять?", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}


DialogResponse:FactionStore(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			TreasuryAskPut(playerid);

		case 1:
			TreasuryAskTake(playerid);
	}


	return 1;
}


DialogResponse:FactionStorePut(playerid, response, listitem, inputtext[])
{
	new money;

	if(!response)
		return 1;


	if(!IsDeputy(playerid))
		return 1;


	if(sscanf(inputtext, "i", money) || !(1 <= money <= TREASURY_MAX_SUM))
		return TreasuryAskPut(playerid);


	if(g_player_info[playerid][pi_cash] < money)
	{
		TreasuryAskPut(playerid);

		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");
	}


	TreasuryPut(playerid, money);
	GameTextForPlayer(playerid, "~r~-%i$", 5000, 1, money);


	return 1;
}


DialogResponse:FactionStoreTake(playerid, response, listitem, inputtext[])
{
	new const faction = g_player_info[playerid][pi_member];
	new money;

	if(!response || !IsDeputy(playerid)) // could be dismissed while the dialog was open
		return 1;


	if(CityGetOwn(playerid) != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Функция временно отключена");


	if(sscanf(inputtext, "i", money) || !(1 <= money <= TREASURY_MAX_SUM))
		return TreasuryAskTake(playerid);


	if(g_faction_info[faction][fi_treasury] < money)
	{
		TreasuryAskTake(playerid);

		return SendClientMessage(playerid, COLOR_WARNING, "[!] На складе нет столько денег");
	}


	MoneyGiveCash(playerid, money);
	g_faction_info[faction][fi_treasury] -= money;
	FactionSaveTreasury(faction);
	SendClientMessage(playerid, COLOR_INFO, "Вы сняли со счёта фракции %i$ | На счету: %i$", money, g_faction_info[faction][fi_treasury]);
	GameTextForPlayer(playerid, "~r~+%i$", 5000, 1, money);
	SetPlayerChatBubble(playerid, "взял наличку со счёта фракции", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}


// Whom the leader has entered, INVALID_PLAYER_ID if nothing can be done with them now
static stock LeaderReadTarget(playerid, const inputtext[])
{
	new const targetid = DialogReadPlayerId(inputtext);

	if(!IsDeputy(playerid)) // could be dismissed while the dialog was open
		return INVALID_PLAYER_ID;


	if(targetid == INVALID_PLAYER_ID)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");

	else if(targetid == playerid)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");

	else if(g_player_info[targetid][pi_online] != 0 && g_player_info[targetid][pi_afk] <= 2)
		return targetid;


	return INVALID_PLAYER_ID;
}


DialogResponse:LeaderInvite(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(DialogReadPlayerId(inputtext) == INVALID_PLAYER_ID)
		return LeaderAskInvite(playerid);


	return FactionInvitePlayer(playerid, LeaderReadTarget(playerid, inputtext));
}


DialogResponse:LeaderPromote(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? LeaderReadTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	return targetid == INVALID_PLAYER_ID ? 1 : FactionGiveRank(playerid, targetid, g_player_info[targetid][pi_rank] + 1);
}


DialogResponse:LeaderDemote(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? LeaderReadTarget(playerid, inputtext) : INVALID_PLAYER_ID;

	return targetid == INVALID_PLAYER_ID ? 1 : FactionGiveRank(playerid, targetid, g_player_info[targetid][pi_rank] - 1);
}


DialogResponse:LeaderFire(playerid, response, listitem, inputtext[])
{
	return response ? FactionFire(playerid, LeaderReadTarget(playerid, inputtext)) : 1;
}


DialogResponse:LeaderFireOffline(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!IsValidName(inputtext))
	{
		LeaderAskFireOffline(playerid);

		return SendClientMessage(playerid, COLOR_DANGER, "[!] Не корректно введен ник игрока | Пример: James_Braga");
	}


	return callcmd::ouninvite(playerid, inputtext);
}


DialogResponse:FactionInvite(playerid, response, listitem, inputtext[])
{
	new const
		leader = DialogGetPartner(playerid),
		faction = g_leader_target[playerid];

	g_leader_target[playerid] = 0;

	if(leader != INVALID_PLAYER_ID)
		SendClientMessage(leader, COLOR_INFO, "%s %s присоединится к вам", g_player_info[playerid][pi_name], response ? "согласился" : "отказался");


	if(!response)
		return 1;


	g_player_info[playerid][pi_rank] = 1;
	g_player_info[playerid][pi_job] = 0;
	g_player_info[playerid][pi_member] = faction;
	SetPlayerColor(playerid, PLAYER_TEAM_COLORS[faction]);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Поздравляем вас взяли во фракцию");
}
