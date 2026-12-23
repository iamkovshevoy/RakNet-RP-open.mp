#if defined _faction_faction_dialogs_included
	#endinput
#endif
#define _faction_faction_dialogs_included

// What is in the hands goes to the warehouse of the faction
DialogResponse:FactionStoreItem(playerid, response, listitem, inputtext[])
{
	new const faction = g_FactionWarehouseId[playerid], item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1], value = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1];
	if(!response || faction <= 0 || item <= 0 || value <= 0) return 1;

	new const cell = Warehouse_FindFree(faction);
	if(cell == -1) return SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "Склад полон");

	g_CarryAnim[playerid] = 0;
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGun(playerid);
	ApplyAnimation_R(playerid, "INT_HOUSE", "wash_up", 4.1, 0, 0, 0, 0, 0, 1);
	ShowMessageTD(playerid, "-", 1, item, value);
	UpdateInventorySlot(playerid, 0, INV_TD_HANDS, g_OldList[playerid]);

	g_FactionInfo[faction][Inventory_Faction][cell] = item;
	g_FactionInfo[faction][Inventory_Faction_Value][cell] = value;
	foreach(new i: Player) // the one who has the warehouse open sees it too
	{
		if(g_Shower[i] != 1 || g_IdFaction[i] != faction) continue;
		g_InventorySlotObject[i][INV_LIST_FACTION][SLOT_INVENTORY][cell] = item;
		g_InventorySlotObject[i][INV_LIST_FACTION][SLOT_INVENTORY_VALUE][cell] = value;
		UpdateInventorySlot(i, item, INV_TD_FIRST_SLOT + cell, INV_LIST_FACTION);
	}
	return 1;
}

enum TransferEnum
{
	trFaction,
	trName[28]
}

// In the order of the list in the menu of the FBI
static const TRANSFERS[][TransferEnum] =
{
	{11, "в Агентство ФБР"},
	{10, "в Военную базу Зона 51"},
	{9, "в Военную базу Авианосец"},
	{4, "в Полицию ЛС"},
	{5, "в Полицию СФ"},
	{6, "в Полицию ЛВ"}
};

static stock Transfer_AskPlayer(playerid)
{
	return Dialog_Open(playerid, Dialog:MemberTransfer, DIALOG_STYLE_INPUT, "Перевести игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
}

DialogResponse:TransferFaction(playerid, response, listitem, inputtext[])
{
	if(!response || !(0 <= listitem < sizeof(TRANSFERS))) return 1;
	g_NumberList[playerid] = listitem;
	Transfer_AskPlayer(playerid);
	return 1;
}

static stock bool:Transfer_IsAllowed(playerid, targetid)
{
	if(targetid == playerid) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");
	else if(!g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок АФК");
	else if(!ProxDetectorS(8.0, playerid, targetid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");
	else if(Business_IsOwner(targetid)) SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");
	else if(g_PlayerInfo[targetid][pJailedTime] > 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в тюрьме");
	else if(g_PlayerInfo[targetid][pWarns] > 0) SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");
	else if(g_PlayerInfo[targetid][pLeader] != 0 && g_PlayerInfo[targetid][pLeader] == g_PlayerInfo[targetid][pMember]) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете перевести лидера");
	else
	{
		switch(g_PlayerInfo[targetid][pMember])
		{
			case 0..3, 7, 8, 12..23: SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");
			default: return true;
		}
	}
	return false;
}

DialogResponse:MemberTransfer(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new targetid = Dialog_ReadPlayerId(inputtext), transfer = g_NumberList[playerid];
	if(targetid == INVALID_PLAYER_ID) return Transfer_AskPlayer(playerid);
	if(!(0 <= transfer < sizeof(TRANSFERS)) || !Transfer_IsAllowed(playerid, targetid)) return 1;

	g_PlayerInfo[targetid][pRank] = 1;
	g_PlayerInfo[targetid][pJob] = g_PlayerInfo[targetid][pLeader] = 0;
	g_PlayerInfo[targetid][pMember] = TRANSFERS[transfer][trFaction];
	SetPlayerColor(targetid, PLAYER_TEAM_COLORS[TRANSFERS[transfer][trFaction]]);
	g_NumberList[playerid] = 0;

	SendClientMessage(targetid, COLOR_NEON_STAGE_4, "%s вас перевёл %s", g_PlayerInfo[playerid][pName], TRANSFERS[transfer][trName]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы перевели %s %s", g_PlayerInfo[targetid][pName], TRANSFERS[transfer][trName]);
	return 1;
}

// The highest rank the FBI gives in this faction, 0 - it has no power there
static stock Fbi_GetTopRank(faction)
{
	switch(faction)
	{
		case 4..6: return 12;
		case 9, 10: return 18;
	}
	return 0;
}

DialogResponse:MemberFire(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const id = Dialog_ReadPlayerId(inputtext);
	if(id == playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");
	if(id == INVALID_PLAYER_ID) return Dialog_Open(playerid, Dialog:MemberFire, DIALOG_STYLE_INPUT, "Уволить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
	if(!g_PlayerInfo[id][pOnline] || g_PlayerInfo[id][pAFK] > 2) return 1;
	if(!ProxDetectorS(8.0, playerid, id)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");

	new const faction = g_PlayerInfo[id][pMember];
	if(Fbi_GetTopRank(faction) == 0 || g_PlayerInfo[id][pRank] == LEADER_RANKS[faction])
	{
		if(Fbi_GetTopRank(faction) == 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете уволить лидера");
		return callcmd::demote(playerid);
	}
	Faction_Leave(id);
	g_PlayerInfo[id][pJob] = 0;
	SendClientMessage(id, COLOR_NEON_STAGE_1, "Глава ФБР %s снял с вас погоны, теперь вы обычный гражданин", g_PlayerInfo[playerid][pName]);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы сняли с %s погоны", g_PlayerInfo[id][pName]);
}

// step: 1 - promotion, -1 - demotion
stock Member_AskRank(playerid, step)
{
	if(step > 0) return Dialog_Open(playerid, Dialog:MemberPromote, DIALOG_STYLE_INPUT, "Повысить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
	return Dialog_Open(playerid, Dialog:MemberDemote, DIALOG_STYLE_INPUT, "Понизить игрока", "Введите [ID] игрока", "Выбрать", "Отмена");
}

static stock Member_ChangeRank(playerid, const inputtext[], step)
{
	new const id = Dialog_ReadPlayerId(inputtext);
	if(id == playerid) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");
	if(id == INVALID_PLAYER_ID) return Member_AskRank(playerid, step);
	if(!g_PlayerInfo[id][pOnline] || g_PlayerInfo[id][pAFK] > 2) return 1;
	if(!ProxDetectorS(8.0, playerid, id)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");

	new const faction = g_PlayerInfo[id][pMember], rank = g_PlayerInfo[id][pRank] + step, top = Fbi_GetTopRank(faction);
	if(top == 0 || rank < 1 || rank > top)
	{
		if(top == 0) SendClientMessage(playerid, COLOR_WARNING, "[!] Эта организация не в вашей юрисдикции");
		else if(rank < 1) SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя понизить ниже ранга %s (1)", FACTION_RANKS[faction][1]);
		else SendClientMessage(playerid, COLOR_WARNING, "[!] Вам доступны только ранги до %s (%i)", FACTION_RANKS[faction][top], top);
		return Member_AskRank(playerid, step);
	}
	g_PlayerInfo[id][pRank] = rank;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы %s %s до ранга: %s", step > 0 ? "повысили" : "понизили", g_PlayerInfo[id][pName], FACTION_RANKS[faction][rank]);
	SendClientMessage(id, COLOR_NEON_STAGE_1, "%s %s вас до ранга: %s", g_PlayerInfo[playerid][pName], step > 0 ? "повысил(а)" : "понизил(а)", FACTION_RANKS[faction][rank]);
	return 1;
}

DialogResponse:MemberDemote(playerid, response, listitem, inputtext[])
{
	return response ? Member_ChangeRank(playerid, inputtext, -1) : 1;
}

DialogResponse:MemberPromote(playerid, response, listitem, inputtext[])
{
	return response ? Member_ChangeRank(playerid, inputtext, 1) : 1;
}

static stock Leader_AskInvite(playerid)
{
	return Dialog_Open(playerid, Dialog:LeaderInvite, DIALOG_STYLE_INPUT, "Приглашение во фракцию", "Введите [ID] игрока", "Выбрать", "Отмена");
}

static stock Leader_AskFireOffline(playerid)
{
	return Dialog_Open(playerid, Dialog:LeaderFireOffline, DIALOG_STYLE_INPUT, "Увольнение [OFFLINE]", "Введите [Ник игрока] игрока\n\nДля того чтобы найти имя игрока\nиспользуйте панель фракции на сайте\nwww.raknet.ru", "Выбрать", "Отмена");
}

DialogResponse:LeaderMenu(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new item = listitem;
	if(item > 0 && City_GetOwn(playerid) == -1) item++; // only the mayors have the line of the city
	switch(item)
	{
		case 0: Dialog_Open(playerid, Dialog:FactionStore, DIALOG_STYLE_LIST, "Склад", "Положить деньги\nСнять деньги", "Выбрать", "Отмена");
		case 1: Dialog_Open(playerid, Dialog:CityMenu, DIALOG_STYLE_LIST, "Управление городом", "Статистика города\nНалоги на недвижимость\nНалоги на бизнес", "Выбрать", "Отмена");
		case 2: Leader_AskInvite(playerid);
		case 3: Dialog_Open(playerid, Dialog:LeaderPromote, DIALOG_STYLE_INPUT, "Повышение игрока [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");
		case 4: Dialog_Open(playerid, Dialog:LeaderDemote, DIALOG_STYLE_INPUT, "Понижение игрока [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");
		case 5: Dialog_Open(playerid, Dialog:LeaderFire, DIALOG_STYLE_INPUT, "Увольнение [ONLINE]", "Введите [ID] игрока", "Выбрать", "Отмена");
		case 6: Leader_AskFireOffline(playerid);
	}
	return 1;
}

enum CityTaxEnum
{
	ctName[16], // in the statistics
	ctListName[15],
	ctSubject[68] // in the dialog and the news
}

// By the number of the tax, as in g_CityHouseClassTax: first of houses, then of gas stations and businesses (see BUSINESS_TAXES)
static const CITY_TAXES[][CityTaxEnum] =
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
static stock City_GetOwn(playerid)
{
	new member = g_PlayerInfo[playerid][pMember];
	return (1 <= member <= sizeof(CITY_NAMES)) ? member - 1 : -1;
}

stock Leader_OpenMenu(playerid)
{
	new const city = City_GetOwn(playerid), treasury = g_FactionInfo[g_PlayerInfo[playerid][pMember]][fTreasury];
	new text[200];
	if(city != -1) format(text, sizeof(text), "- В казне: %i$\n- Управление городом | %s\n", treasury, CITY_NAMES[city]);
	else format(text, sizeof(text), "- На складе: %i$\n", treasury);
	strcat(text, "- [ONLINE] Принять\n- [ONLINE] Повысить\n- [ONLINE] Понизить\n- [ONLINE] Уволить\n- [OFFLINE] Уволить");
	return Dialog_Open(playerid, Dialog:LeaderMenu, DIALOG_STYLE_LIST, "Меню лидера", text, "Выбрать", "Отмена");
}

static stock City_ShowStatistics(playerid, city)
{
	new text[600], title[30];
	format(text, sizeof(text), "Пожертвования за 24 часа: %i\n\nКоличество недвижимости: %i\n\nПлата за электричество: \n", g_CityIncome[city], g_CityHouseCount[city]);
	for(new tax; tax < sizeof(CITY_TAXES); tax++)
	{
		if(tax == 5) strcat(text, "\n"); // the floor and the garage are apart from the classes
		if(tax == CITY_BUSINESS_TAX_FIRST) format(text, sizeof(text), "%s\nКоличество бизнес предприятий: %i\n\n", text, g_CityBusinessCount[city]);
		format(text, sizeof(text), "%s%s%s %i$\n", text, (tax == 5 || tax == 6) ? "" : "- ", CITY_TAXES[tax][ctName], g_CityHouseClassTax[city][tax]);
	}
	format(title, sizeof(title), "Статус города %s", CITY_NAMES[city]);
	Dialog_Message(playerid, title, text, "Отмена");
}

static stock City_FormatTaxList(list[], size, first, last)
{
	list[0] = EOS;
	for(new tax = first; tax < last; tax++) format(list, size, "%s- %s\n", list, CITY_TAXES[tax][ctListName]);
}

DialogResponse:CityMenu(playerid, response, listitem, inputtext[])
{
	new city = City_GetOwn(playerid), list[120];
	if(!response || city == -1) return 1;
	switch(listitem)
	{
		case 0: City_ShowStatistics(playerid, city);
		case 1:
		{
			City_FormatTaxList(list, sizeof(list), 0, CITY_BUSINESS_TAX_FIRST);
			Dialog_Open(playerid, Dialog:CityHouseTaxes, DIALOG_STYLE_LIST, "Налоги на недвижимость", list, "Выбрать", "Отмена");
		}
		case 2:
		{
			City_FormatTaxList(list, sizeof(list), CITY_BUSINESS_TAX_FIRST, sizeof(CITY_TAXES));
			Dialog_Open(playerid, Dialog:CityBizTaxes, DIALOG_STYLE_LIST, "Налоги на бизнес", list, "Выбрать", "Отмена");
		}
	}
	return 1;
}

static stock City_AskTax(playerid, tax)
{
	if(!(0 <= tax < sizeof(CITY_TAXES))) return 1;
	new text[110];
	SetPVarInt(playerid, "HouseClassItem", tax);
	format(text, sizeof(text), "%s\nБольше %i$ и меньше %i$", CITY_TAXES[tax][ctSubject], HOUSE_CLASS_TAX_MIN[tax], HOUSE_CLASS_TAX_MAX[tax]);
	Dialog_Open(playerid, Dialog:CityTaxValue, DIALOG_STYLE_INPUT, "Введите сумму", text, "Выбрать", "Отмена");
	return 1;
}

DialogResponse:CityHouseTaxes(playerid, response, listitem, inputtext[])
{
	return response ? City_AskTax(playerid, listitem) : 1;
}

DialogResponse:CityBizTaxes(playerid, response, listitem, inputtext[])
{
	return response ? City_AskTax(playerid, CITY_BUSINESS_TAX_FIRST + listitem) : 1;
}

DialogResponse:CityTaxValue(playerid, response, listitem, inputtext[])
{
	new city = City_GetOwn(playerid), tax = GetPVarInt(playerid, "HouseClassItem"), value;
	if(!response || city == -1) return 1;
	if(g_Unix < g_FloodTick3[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] В гос новости можно писать раз в 1 минуту");
	if(sscanf(inputtext, "i", value) || !(HOUSE_CLASS_TAX_MIN[tax] <= value <= HOUSE_CLASS_TAX_MAX[tax])) return City_AskTax(playerid, tax);

	g_CityHouseClassTax[city][tax] = value;
	g_FloodTick3[playerid] = g_Unix + 60;

	new title[50];
	Gov_FormatTitle(playerid, title);
	SendClientMessageToAll(0x489191C8, "================== {C0C0C0}[ Государственные новости ]{489191} ==================");
	SendClientMessageToAll(0xD6D6D6C8, "%s %s сообщает: %s - %i$", title, g_PlayerInfo[playerid][pName], CITY_TAXES[tax][ctSubject], value);
	SendClientMessageToAll(0xD6D6D6C8, "Указ вступит в силу: 05:15:00");
	SendClientMessageToAll(0x489191C8, "=============================================================");
	return 1;
}

static stock Treasury_AskPut(playerid)
{
	return Dialog_Open(playerid, Dialog:FactionStorePut, DIALOG_STYLE_INPUT, "Сколько хотите положить?", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}

static stock Treasury_AskTake(playerid)
{
	return Dialog_Open(playerid, Dialog:FactionStoreTake, DIALOG_STYLE_INPUT, "Сколько хотите взять?", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}

DialogResponse:FactionStore(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	switch(listitem)
	{
		case 0: Treasury_AskPut(playerid);
		case 1: Treasury_AskTake(playerid);
	}
	return 1;
}

DialogResponse:FactionStorePut(playerid, response, listitem, inputtext[])
{
	new money;
	if(!response || !IsDeputy(playerid)) return 1;
	if(sscanf(inputtext, "i", money) || !(1 <= money <= TREASURY_MAX_SUM)) return Treasury_AskPut(playerid);
	if(g_PlayerInfo[playerid][pRCash] < money)
	{
		Treasury_AskPut(playerid);
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");
	}
	Treasury_Put(playerid, money);
	GameTextForPlayer(playerid, "~r~-%i$", 5000, 1, money);
	return 1;
}

DialogResponse:FactionStoreTake(playerid, response, listitem, inputtext[])
{
	new const faction = g_PlayerInfo[playerid][pMember];
	new money;
	if(!response || !IsDeputy(playerid)) return 1; // could be dismissed while the dialog was open
	if(City_GetOwn(playerid) != -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Функция временно отключена");
	if(sscanf(inputtext, "i", money) || !(1 <= money <= TREASURY_MAX_SUM)) return Treasury_AskTake(playerid);
	if(g_FactionInfo[faction][fTreasury] < money)
	{
		Treasury_AskTake(playerid);
		return SendClientMessage(playerid, COLOR_WARNING, "[!] На складе нет столько денег");
	}
	GivePlayerMoney_J(playerid, money);
	g_FactionInfo[faction][fTreasury] -= money;
	Faction_SaveTreasury(faction);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы сняли со счёта фракции %i$ | На счету: %i$", money, g_FactionInfo[faction][fTreasury]);
	GameTextForPlayer(playerid, "~r~+%i$", 5000, 1, money);
	SetPlayerChatBubble(playerid, "взял наличку со счёта фракции", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}

// Whom the leader has entered, INVALID_PLAYER_ID if nothing can be done with them now
static stock Leader_ReadTarget(playerid, const inputtext[])
{
	new const targetid = Dialog_ReadPlayerId(inputtext);
	if(!IsDeputy(playerid)) return INVALID_PLAYER_ID; // could be dismissed while the dialog was open
	if(targetid == INVALID_PLAYER_ID) SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок с таким ID не найден");
	else if(targetid == playerid) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ввели свой ид");
	else if(g_PlayerInfo[targetid][pOnline] && g_PlayerInfo[targetid][pAFK] <= 2) return targetid;
	return INVALID_PLAYER_ID;
}

DialogResponse:LeaderInvite(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(Dialog_ReadPlayerId(inputtext) == INVALID_PLAYER_ID) return Leader_AskInvite(playerid);
	return Faction_Invite(playerid, Leader_ReadTarget(playerid, inputtext));
}

DialogResponse:LeaderPromote(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Leader_ReadTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	return targetid == INVALID_PLAYER_ID ? 1 : Faction_GiveRank(playerid, targetid, g_PlayerInfo[targetid][pRank] + 1);
}

DialogResponse:LeaderDemote(playerid, response, listitem, inputtext[])
{
	new const targetid = response ? Leader_ReadTarget(playerid, inputtext) : INVALID_PLAYER_ID;
	return targetid == INVALID_PLAYER_ID ? 1 : Faction_GiveRank(playerid, targetid, g_PlayerInfo[targetid][pRank] - 1);
}

DialogResponse:LeaderFire(playerid, response, listitem, inputtext[])
{
	return response ? Faction_Fire(playerid, Leader_ReadTarget(playerid, inputtext)) : 1;
}

DialogResponse:LeaderFireOffline(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(!validname(inputtext))
	{
		Leader_AskFireOffline(playerid);
		return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Не корректно введен ник игрока | Пример: James_Braga");
	}
	return callcmd::ouninvite(playerid, inputtext);
}

DialogResponse:FactionInvite(playerid, response, listitem, inputtext[])
{
	new const leader = Dialog_GetPartner(playerid), faction = g_PlayeridLeader[playerid];
	g_PlayeridLeader[playerid] = 0;
	if(leader != INVALID_PLAYER_ID) SendClientMessage(leader, COLOR_NEON_STAGE_4, "%s %s присоединится к вам", g_PlayerInfo[playerid][pName], response ? "согласился" : "отказался");
	if(!response) return 1;

	g_PlayerInfo[playerid][pRank] = 1;
	g_PlayerInfo[playerid][pJob] = 0;
	g_PlayerInfo[playerid][pMember] = faction;
	SetPlayerColor(playerid, PLAYER_TEAM_COLORS[faction]);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Поздравляем вас взяли во фракцию");
}
