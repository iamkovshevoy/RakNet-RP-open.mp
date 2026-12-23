#if defined _business_business_dialogs_included
	#endinput
#endif
#define _business_business_dialogs_included

const BUSINESS_START_CASH = 100;
const BUSINESS_GUIDE = 565; // the second part is the next item

// The guide and what to do with a new business
static stock Business_Welcome(playerid, bool:station)
{
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Поздравляем с приобретением Бизнеса");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Доступна новая команда: %s", station ? "/am" : "/bm");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Не забудьте пополнить счёт бизнеса в банке");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Если на счету нечем будет платить, бизнес будет изъят");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Деньги за ввоз %s берутся со счёта бизнеса", station ? "топлива" : "продуктов");
	Inventory_GiveGuide(playerid, BUSINESS_GUIDE);
}

static stock Business_Transfer(b, ownerid, playerid)
{
	g_PlayerInfo[ownerid][pBiz] = -1;
	g_PlayerInfo[playerid][pBiz] = b;
	g_BusinessInfo[b][bOwned] = g_PlayerInfo[playerid][pID];
	UpdateBusinessText(b);

	new query[60];
	format(query, sizeof(query), "UPDATE bizzes SET Owned=%i WHERE ID=%i", g_BusinessInfo[b][bOwned], g_BusinessInfo[b][bID]);
	mysql_tquery(g_SQL, query, "", "");
}

static stock FuelStation_Transfer(b, ownerid, playerid)
{
	g_PlayerInfo[ownerid][pBiz2] = -1;
	g_PlayerInfo[playerid][pBiz2] = b;
	g_GasStationInfo[b][b2Owned] = g_PlayerInfo[playerid][pID];
	UpdateGasStation(b);
	SaveGasStations(b);
}

static stock GasStation_OpenMenu(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelMenu, DIALOG_STYLE_LIST, "Меню Автозаправки", "Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес", "Выбрать", "Отмена");
}

static stock GasStation_AskLiterPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelLiterPrice, DIALOG_STYLE_INPUT, "Цена Бензина", "Введите сумму денег за 1 литр бензина\nСумма не должна быть дешевле 1$ и не более 15$", "Выбрать", "Отмена");
}

static stock GasStation_AskSupplyPrice(playerid, station)
{
	new title[34];
	format(title, sizeof(title), "Цена ввоза бензина: %i$", g_GasStationInfo[station][b2PurchasePrice]);
	return Dialog_Open(playerid, Dialog:FuelSupplyPrice, DIALOG_STYLE_INPUT, title, "Введите сумму денег,за которую\nвам будут поставлять безин на заправку\n\nЦена указывается за 1 литр\nПроизведите примерный расчёт", "Выбрать", "Отмена");
}

static stock GasStation_AskName(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelRename, DIALOG_STYLE_INPUT, "Введите название", "Придумайте новое название для бизнеса\nДлинна строки от 5 до 20 символов", "Выбрать", "Отмена");
}

static stock GasStation_AskMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelTakeMoney, DIALOG_STYLE_INPUT, "Введите сумму", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}

// What the owner can change depends on the class: a farm has workers, only a club has a paid entrance
static stock Business_OpenPrices(playerid, b)
{
	if(Business_IsFarm(b)) return Dialog_Open(playerid, Dialog:BizPrices, DIALOG_STYLE_LIST, "Меню Бизнеса", "Наценка на семена\nЦена за ввоз семян\nЦена за 1 ящик/мешок урожая\nПереименовать бизнес\nНанять рабочего\nУволить рабочего", "Выбрать", "Отмена");
	if(g_BusinessInfo[b][bClass] == 4) return Dialog_Open(playerid, Dialog:BizPrices, DIALOG_STYLE_LIST, "Меню Бизнеса", "Цены на продукты\nЦена за покупку продуктов\nЦена за вход в заведение\nПереименовать бизнес", "Выбрать", "Отмена");
	return Dialog_Open(playerid, Dialog:BizPrices, DIALOG_STYLE_LIST, "Меню Бизнеса", "Цены на продукты\nЦена за покупку продуктов\nПереименовать бизнес", "Выбрать", "Отмена");
}

static stock Business_AskMarkup(playerid)
{
	return Dialog_Open(playerid, Dialog:BizMarkup, DIALOG_STYLE_INPUT, "Наценка", "Введите наценку от 1 до 10$", "Выбрать", "Отмена");
}

static stock Business_AskSupplyPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:BizSupplyPrice, DIALOG_STYLE_INPUT, "Цена за ввоз", "Введите сумму от 1 до 6$", "Выбрать", "Отмена");
}

static stock Business_AskEntryPrice(playerid, b)
{
	if(Business_IsFarm(b)) return Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "Зарплата рабочим", "Введите сумму от 2 до 10$", "Выбрать", "Отмена");
	return Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "Цена за вход в заведение", "Введите сумму от 0 до 100$", "Выбрать", "Отмена");
}

static stock Business_AskName(playerid)
{
	return Dialog_Open(playerid, Dialog:BizRename, DIALOG_STYLE_INPUT, "Введите название", "Придумайте новое название для бизнеса\nДлинна строки от 5 до 20 символов", "Выбрать", "Отмена");
}

static stock Business_AskMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:BizTakeMoney, DIALOG_STYLE_INPUT, "Введите сумму", "Больше 1$ и меньше 10 000$", "Выбрать", "Отмена");
}

static stock Business_AskNewWorker(playerid)
{
	return Dialog_Open(playerid, Dialog:BizHire, DIALOG_STYLE_INPUT, "Найм", "Введите ник", "Выбрать", "Отмена");
}

static stock Business_AskFiredWorker(playerid)
{
	return Dialog_Open(playerid, Dialog:BizFire, DIALOG_STYLE_INPUT, "Увольнение", "Введите ник", "Выбрать", "Отмена");
}

static stock bool:Amount_Read(const input[], lowest, highest, &amount)
{
	return !sscanf(input, "i", amount) && lowest <= amount <= highest;
}

// The money for the account of a business. Returns 0 if it is refused, -1 if it has to be asked again.
static stock Deposit_Read(playerid, const input[], balance)
{
	new money;
	if(sscanf(input, "i", money)) return -1;
	if(g_PlayerInfo[playerid][pRCash] < money)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно денег для покупки");
		return 0;
	}
	if(!(1 <= money <= 100000)) return -1;
	if(balance + money > 100000)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 100 000$");
		return 0;
	}
	return money;
}

static stock Deposit_Take(playerid, money)
{
	GivePlayerMoney_J(playerid, -money);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы положили на счёт бизнеса %i$", money);
	SetPlayerChatBubble(playerid, "кладёт на счёт бизнеса", COLOR_PURPLE, RADIUS_TAG, 10000);
}

static stock Withdrawal_Give(playerid, money)
{
	GivePlayerMoney_J(playerid, money);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы сняли со счёта бизнеса %i$", money);
	SetPlayerChatBubble(playerid, "снял наличку", COLOR_PURPLE, RADIUS_TAG, 10000);
}

// The answer to /sellbiz
DialogResponse:BizBuy(playerid, response, listitem, inputtext[])
{
	new const ownerid = Dialog_GetPartner(playerid), offer = g_NumberBiz[playerid], price = g_SellPrice[playerid];
	g_NumberBiz[playerid] = OFFER_NONE;
	g_SellPrice[playerid] = 0;
	if(!response)
	{
		if(ownerid != INVALID_PLAYER_ID) SendClientMessage(ownerid, COLOR_NEON_STAGE_1, "%s отказался от покупки бизнеса", g_PlayerInfo[playerid][pName]);
		return 1;
	}
	if(offer == OFFER_NONE) return 1;
	if(Business_IsOwner(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть бизнес");
	if(Faction_IsState(g_PlayerInfo[playerid][pMember])) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы состоите на гос службе");
	if(ownerid == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");

	new const bool:station = offer == OFFER_STATION, b = g_PlayerInfo[ownerid][station ? pBiz2 : pBiz];
	if(b == -1 || (station ? g_GasStationInfo[b][b2Owned] : g_BusinessInfo[b][bOwned]) != g_PlayerInfo[ownerid][pID])
	{
		SendClientMessage(ownerid, COLOR_WARNING, "[!] Это не ваш Бизнес");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес уже не принадлежит ему");
		return 1;
	}
	HidePlayerInventory(ownerid);
	HidePlayerInventory(playerid);
	g_PlayerInfo[playerid][pJob] = 0;
	if(station) FuelStation_Transfer(b, ownerid, playerid);
	else Business_Transfer(b, ownerid, playerid);

	GivePlayerMoney_J(playerid, -price);
	GivePlayerMoney_J(ownerid, price);
	SendClientMessage(ownerid, COLOR_NEON_STAGE_1, "- Бизнес продан за %i$", price);
	Business_Welcome(playerid, station);
	return 1;
}

DialogResponse:BizSell(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");

	new const payout = g_BusinessInfo[b][bCash] + g_BusinessInfo[b][bBuyPrice] / 2;
	g_PlayerInfo[playerid][pBiz] = -1;
	Business_Release(b);
	g_BusinessInfo[b][bPickup] = CreateDynamicObject(19470, g_BusinessInfo[b][bEntranceX], g_BusinessInfo[b][bEntranceY], g_BusinessInfo[b][bEntranceZ] - 1, 0, 0.0, 0.0, 0, 0, -1, 50.0, 0.0);

	new text[160];
	format(text, sizeof(text), "%s\nЦена: %i$", g_BusinessInfo[b][bMessage], g_BusinessInfo[b][bBuyPrice]);
	UpdateDynamic3DTextLabelText(g_BusinessInfo[b][b3Dtext], COLOR_WHITE, text);

	Business_ToEntrance(playerid, b);
	GivePlayerMoney_J(playerid, payout);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Команда не доступна: /bm");
	return 1;
}

DialogResponse:FuelMenu(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;
	switch(listitem)
	{
		case 0: ShowBizStats(playerid, station);
		case 1: Dialog_Open(playerid, Dialog:FuelPrices, DIALOG_STYLE_LIST, "Меню Автозаправки", "Цена на бензин\nЦена за покупку бензина\nПереименовать бизнес", "Выбрать", "Отмена");
		case 2: Dialog_Open(playerid, Dialog:FuelUpgrade, DIALOG_STYLE_MSGBOX, "Меню Автозаправки", "Хотите улучшить колонки АЗС?", "Да", "Отмена");
		case 3: GasStation_AskMoney(playerid);
		case 4:
		{
			new text[256];
			format(text, sizeof(text), "Вы уверены, что хотите продать\n\nАвтозаправку %s\n\nСтоимостю на рынке %i\nГосударству за %i?\nОстаток счёта АЗС так же будет возвращён",
				g_GasStationInfo[station][b2Message], g_GasStationInfo[station][b2Price], g_GasStationInfo[station][b2Price] / 2);
			Dialog_Open(playerid, Dialog:FuelSell, DIALOG_STYLE_MSGBOX, "Продажа Имущества", text, "Принять", "Отмена");
		}
	}
	return 1;
}

DialogResponse:FuelPrices(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);
	switch(listitem)
	{
		case 0: GasStation_AskLiterPrice(playerid);
		case 1: GasStation_AskSupplyPrice(playerid, station);
		case 2: GasStation_AskName(playerid);
	}
	return 1;
}

// A new name of a business or a station may be given once in ten seconds
static stock bool:Name_Accept(playerid, const name[])
{
	if(validbizname(name))
	{
		g_FloodTickBIZS[playerid] = g_Unix + 10;
		SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Название бизнес организации изменёна");
		return true;
	}
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Не корректно введено название организации | Пример: MyBizness");
	return false;
}

DialogResponse:FuelRename(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;
	if(g_Unix < g_FloodTickBIZS[playerid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы недавно меняли название бизнеса, попробуйте позже");
	if(!Name_Accept(playerid, inputtext)) return GasStation_AskName(playerid);

	strmid(g_GasStationInfo[station][b2Message], inputtext, 0, strlen(inputtext), 24);
	GasStation_UpdateLabel(station);
	new query[140];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE bizzes_zapravki SET Message='%e' WHERE id=%i", g_GasStationInfo[station][b2Message], g_GasStationInfo[station][b2id]);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

DialogResponse:BizMenu(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(!response || b == -1) return 1;
	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_BusinessInfo[b][bExitX], g_BusinessInfo[b][bExitY], g_BusinessInfo[b][bExitZ])) return 1;
	switch(listitem)
	{
		case 0: ShowBizStatsProd(playerid, b);
		case 1: Business_OpenPrices(playerid, b);
		case 2:
		{
			if(Business_IsFarm(b)) Dialog_Open(playerid, Dialog:BizUpgrade, DIALOG_STYLE_LIST, "Меню Бизнеса", "Улучшить склад семян\nУлучшить склад с товаром для экспорта", "Выбрать", "Отмена");
			else Dialog_Open(playerid, Dialog:BizUpgrade, DIALOG_STYLE_LIST, "Меню Бизнеса", "Улучшить Склад", "Выбрать", "Отмена");
		}
		case 3: Business_AskMoney(playerid);
		case 4: Dialog_Open(playerid, Dialog:BizSell, DIALOG_STYLE_MSGBOX, "Продажа Бизнеса", "Вы действительно хотите продать свой бизнес?\nВам вернётся половина стоимости бизнеса\nОстаток счёта бизнеса так же будет возвращён", "Выбрать", "Отмена");
	}
	return 1;
}

DialogResponse:BizPrices(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const bool:farm = Business_IsFarm(b);
	if(!farm && g_BusinessInfo[b][bClass] != 4 && listitem >= 2) return listitem == 2 ? Business_AskName(playerid) : 1; // there is no line about the entrance
	switch(listitem)
	{
		case 0: Business_AskMarkup(playerid);
		case 1: Business_AskSupplyPrice(playerid);
		case 2: Business_AskEntryPrice(playerid, b);
		case 3: Business_AskName(playerid);
		case 4: if(farm) Business_AskNewWorker(playerid);
		case 5: if(farm) Business_AskFiredWorker(playerid);
	}
	return 1;
}

DialogResponse:BizRename(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;
	if(g_Unix < g_FloodTickBIZS[playerid]) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы недавно меняли название бизнеса, попробуйте позже");
	if(!Name_Accept(playerid, inputtext)) return Business_AskName(playerid);

	strmid(g_BusinessInfo[b][bMessage], inputtext, 0, strlen(inputtext), 24);
	UpdateBusinessText(b);
	new query[140];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE bizzes SET Message='%e' WHERE ID=%i", g_BusinessInfo[b][bMessage], g_BusinessInfo[b][bID]);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

DialogResponse:BizHire(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const workerid = Dialog_ReadPlayerName(playerid, inputtext);
	if(workerid == INVALID_PLAYER_ID) return Business_AskNewWorker(playerid);
	if(!ProxDetectorS(20.0, playerid, workerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[workerid][pJob] != 0) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Игрок уже работает");
	if(Business_IsOwner(workerid)) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Игрок бизнесмен");

	g_PlayerInfo[workerid][pJob] = b;
	SendClientMessage(workerid, COLOR_NEON_STAGE_3, "Вас приняли на работу в организацию");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Игрок успешно принят");
}

DialogResponse:BizFire(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const workerid = Dialog_ReadPlayerName(playerid, inputtext);
	if(workerid == INVALID_PLAYER_ID) return Business_AskFiredWorker(playerid);
	if(g_PlayerInfo[workerid][pJob] != b) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Игрок не работает у вас");

	g_PlayerInfo[workerid][pJob] = 0;
	SendClientMessage(workerid, COLOR_NEON_STAGE_3, "Вас уволили с работы фермера");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Игрок успешно уволен");
}

DialogResponse:BizMarkup(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return Business_OpenPrices(playerid, b);

	new money;
	if(!Amount_Read(inputtext, 1, 10, money)) return Business_AskMarkup(playerid);
	g_BusinessInfo[b][bPriceProd] = money;
	Business_SaveValue(b, "PriceProd", money);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Наценка: %i$", money);
}

DialogResponse:BizSupplyPrice(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return Business_OpenPrices(playerid, b);

	new money;
	if(!Amount_Read(inputtext, 1, 6, money)) return Business_AskSupplyPrice(playerid);
	g_BusinessInfo[b][bEnterProdPrice] = money;
	Business_SaveValue(b, "EnterProdPrice", money);
	UpdateBusinessText(b);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Цена за ввоз 1 коробки товара: %i$", money);
}

// The entrance to a club, on a farm it is what the workers get for a box of the harvest
DialogResponse:BizEntryPrice(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return Business_OpenPrices(playerid, b);

	new money;
	if(!Amount_Read(inputtext, Business_IsFarm(b) ? 2 : 0, Business_IsFarm(b) ? 10 : 100, money)) return Business_AskEntryPrice(playerid, b);
	g_BusinessInfo[b][bEntranceCost] = money;
	Business_SaveValue(b, "EntranceCost", money);
	UpdateBusinessText(b);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Цена установлено: %i$", money);
}

DialogResponse:FuelTakeMoney(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new money;
	if(!Amount_Read(inputtext, 1, 10000, money)) return GasStation_AskMoney(playerid);
	if(g_GasStationInfo[station][b2Cash] < money) return SendClientMessage(playerid, COLOR_WARNING, "[!] В бизнесе нет столько денег");
	g_GasStationInfo[station][b2Cash] -= money;
	GasStation_SaveCash(station);
	Withdrawal_Give(playerid, money);
	return 1;
}

DialogResponse:BizTakeMoney(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new money;
	if(!Amount_Read(inputtext, 1, 10000, money)) return Business_AskMoney(playerid);
	if(g_BusinessInfo[b][bCash] < money) return SendClientMessage(playerid, COLOR_WARNING, "[!] В бизнесе нет столько денег");
	g_BusinessInfo[b][bCash] -= money;
	Business_SaveValue(b, "Cash", g_BusinessInfo[b][bCash]);
	Withdrawal_Give(playerid, money);
	return 1;
}

DialogResponse:FuelUpgrade(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);
	if(g_GasStationInfo[station][b2Class] == 4) return Dialog_Open(playerid, Dialog:FuelPumps, DIALOG_STYLE_LIST, "Замена колонок", "Колонка №1\nКолонка №2\nКолонка №3\nКолонка №4", "Выбрать", "Отмена");
	return Dialog_Open(playerid, Dialog:FuelPumps, DIALOG_STYLE_LIST, "Замена колонок", "Колонка №1\nКолонка №2\nКолонка №3\nКолонка №4\nКолонка №5\nКолонка №6", "Выбрать", "Отмена");
}

DialogResponse:BizUpgrade(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const bool:farm = Business_IsFarm(b);
	if(farm && listitem == 1)
	{
		if(g_BusinessInfo[b][bMaxProducts2] >= 10000) return SendClientMessage(playerid, COLOR_WARNING, "[!] Склад улучшен до максимума");
		return Dialog_Open(playerid, Dialog:BizUpgradeFruit, DIALOG_STYLE_MSGBOX, "Улучшение", "Построить новый склад?\n+1000 к максимальной вместимости плодов\nЦена: 100.000$", "Выбрать", "Отмена");
	}
	if(g_BusinessInfo[b][bMaxProducts] >= 1000) return SendClientMessage(playerid, COLOR_WARNING, "[!] Склад улучшен до максимума");
	if(farm) return Dialog_Open(playerid, Dialog:BizUpgradeGrain, DIALOG_STYLE_MSGBOX, "Улучшение", "Построить новый склад?\n+100 к максимальной вместимости зерна\nЦена: 10.000$", "Выбрать", "Отмена");
	return Dialog_Open(playerid, Dialog:BizUpgradeGrain, DIALOG_STYLE_MSGBOX, "Улучшение", "Построить новый склад?\n+100 к максимальной вместимости товара\nЦена: 10.000$", "Выбрать", "Отмена");
}

DialogResponse:BizUpgradeGrain(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;
	if(g_PlayerInfo[playerid][pRCash] < 10000) return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");

	GivePlayerMoney_J(playerid, -10000);
	g_BusinessInfo[b][bMaxProducts] += 100;
	Business_SaveValue(b, "MaxProducts", g_BusinessInfo[b][bMaxProducts]);
	UpdateBusinessText(b);
	return 1;
}

DialogResponse:BizUpgradeFruit(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;
	if(g_PlayerInfo[playerid][pRCash] < 100000) return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");

	GivePlayerMoney_J(playerid, -100000);
	g_BusinessInfo[b][bMaxProducts2] += 1000;
	Business_SaveValue(b, "MaxProducts2", g_BusinessInfo[b][bMaxProducts2]);
	UpdateBusinessText(b);
	return 1;
}

static stock Pump_OpenClasses(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelPumpType, DIALOG_STYLE_INPUT, "Выбор колонки", "Введите номер класса колонки\n1 - Мини ( Стоимость : 5 000$ )\n2 - Стандарт ( Стоимость : 10 000$ )\n3 - Люкс ( Стоимость : 15 000$ )", "Выбрать", "Отмена");
}

DialogResponse:FuelPumps(playerid, response, listitem, inputtext[])
{
	new station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);
	if(!(0 <= listitem < (g_GasStationInfo[station][b2Class] == 4 ? 4 : 6))) return 1;

	g_PumpNumber[playerid] = listitem + 1;
	return Pump_OpenClasses(playerid);
}

// Puts a pump of the class instead of the chosen one. Returns 0 if the player has to choose again.
static stock Pump_Buy(playerid, station, class)
{
	new pump = g_PumpNumber[playerid] - 1, price = PUMP_CLASSES[class][pcPrice];
	if(g_GasStationInfo[station][b2Pump][pump] == PUMP_CLASSES[class][pcModel])
	{
		SendClientMessage(playerid, COLOR_WARNING, "У вас уже стоит этот класс колонки, выберите другую");
		return 0;
	}
	if(g_PlayerInfo[playerid][pRCash] < price)
	{
		SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");
		return 0;
	}

	g_GasStationInfo[station][b2Pump][pump] = PUMP_CLASSES[class][pcModel];
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы купили новую колонку №%i класса %s за %i$", pump + 1, PUMP_CLASSES[class][pcName], price);
	GivePlayerMoney_J(playerid, -price);
	SaveGasStations(station);
	UpdateGasStation(station);
	return 1;
}

DialogResponse:FuelPumpType(playerid, response, listitem, inputtext[])
{
	new station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);
	if(!strlen(inputtext)) return Pump_OpenClasses(playerid);

	new class = strval(inputtext);
	if(!(1 <= class <= sizeof(PUMP_CLASSES)))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Введите номер класса колонки правильно");
		return Pump_OpenClasses(playerid);
	}
	return Pump_Buy(playerid, station, class - 1) ? 1 : Pump_OpenClasses(playerid);
}

DialogResponse:FuelSupplyPrice(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);

	new money;
	if(sscanf(inputtext, "i", money)) return GasStation_AskSupplyPrice(playerid, station);
	if(!(2 <= money <= 6))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Неверное значение, введите сумму от 2 до 6$");
		return GasStation_AskSupplyPrice(playerid, station);
	}
	g_GasStationInfo[station][b2PurchasePrice] = money;
	GasStation_UpdateLabel(station);

	new query[76];
	format(query, sizeof(query), "UPDATE bizzes_zapravki SET Cenapokupki=%i WHERE id=%i", money, g_GasStationInfo[station][b2id]);
	mysql_tquery(g_SQL, query, "", "");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Цена за ввоз бензина, на АЗС: %i$", money);
}

stock Business_OpenTax(playerid)
{
	new const OWNERS[][] = {"бургершота", "пиццерии", "закусочной", "магазина", "клуба - бара", "сада - фермы"}; // by bClass, the last one is for all the farms
	new business = g_PlayerInfo[playerid][pBiz], text[260];
	if(business == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не имеете недвижимость");
	new class = min(g_BusinessInfo[business][bClass], sizeof(OWNERS) - 1);
	format(text, sizeof(text), "На счету %s: %i$\nНалог: %i$\nНалог взимается каждый день,\nесли счёт %s пуст, то бизнес конфискуется\nВведите сумму, которую вы хотите положить на счёт бизнеса",
		OWNERS[class], g_BusinessInfo[business][bCash], g_BusinessInfo[business][bTakings], OWNERS[class]);
	return Dialog_Open(playerid, Dialog:BizTax, DIALOG_STYLE_INPUT, "Уплата Налогов", text, "Выбрать", "Отмена");
}

DialogResponse:BizTax(playerid, response, listitem, inputtext[])
{
	new const b = g_PlayerInfo[playerid][pBiz];
	if(b == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const money = Deposit_Read(playerid, inputtext, g_BusinessInfo[b][bCash]);
	if(money == -1) return Business_OpenTax(playerid);
	if(money == 0) return 1;
	Deposit_Take(playerid, money);
	g_BusinessInfo[b][bCash] += money;
	Business_SaveValue(b, "Cash", g_BusinessInfo[b][bCash]);
	return 1;
}

stock FuelStation_OpenTax(playerid)
{
	new station = g_PlayerInfo[playerid][pBiz2], text[232];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не имеете недвижимость");
	format(text, sizeof(text), "На счету АЗС: %i$\nНалог: %i$\nНалог взимается каждый день,\nесли счёт АЗС пуст, то бизнес конфискуется\nВведите сумму, которую вы хотите положить на счёт бизнеса", g_GasStationInfo[station][b2Cash], g_GasStationInfo[station][b2Takings]);
	return Dialog_Open(playerid, Dialog:FuelTax, DIALOG_STYLE_INPUT, "Уплата Налогов", text, "Выбрать", "Отмена");
}

DialogResponse:FuelTax(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return 1;

	new const money = Deposit_Read(playerid, inputtext, g_GasStationInfo[station][b2Cash]);
	if(money == -1) return FuelStation_OpenTax(playerid);
	if(money == 0) return 1;
	Deposit_Take(playerid, money);
	g_GasStationInfo[station][b2Cash] += money;
	GasStation_SaveCash(station);
	return 1;
}

static stock Business_BuyFromState(playerid, b)
{
	// somebody could buy it while the dialog was open
	if(g_BusinessInfo[b][bOwned] != -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не продается");
	if(g_PlayerInfo[playerid][pRCash] < g_BusinessInfo[b][bBuyPrice]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");

	g_PlayerInfo[playerid][pJob] = 0;
	g_PlayerInfo[playerid][pBiz] = b;
	g_BusinessInfo[b][bOwned] = g_PlayerInfo[playerid][pID];
	g_BusinessInfo[b][bCash] = BUSINESS_START_CASH;
	GivePlayerMoney_J(playerid, -g_BusinessInfo[b][bBuyPrice]);
	UpdateBusinessText(b);

	new query[80];
	format(query, sizeof(query), "UPDATE bizzes SET Owned=%i,Cash=%i WHERE ID=%i", g_BusinessInfo[b][bOwned], g_BusinessInfo[b][bCash], g_BusinessInfo[b][bID]);
	mysql_tquery(g_SQL, query, "", "");

	DestroyDynamicObject(g_BusinessInfo[b][bPickup]);
	g_BusinessInfo[b][bPickup] = 0; // the streamer gives this id to another object later
	Business_Welcome(playerid, false);
	return 1;
}

static stock FuelStation_BuyFromState(playerid, b)
{
	if(g_GasStationInfo[b][b2Owned] > -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не продается");
	if(g_PlayerInfo[playerid][pRCash] < g_GasStationInfo[b][b2Price]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");

	g_PlayerInfo[playerid][pJob] = 0;
	g_PlayerInfo[playerid][pBiz2] = b;
	g_GasStationInfo[b][b2Owned] = g_PlayerInfo[playerid][pID];
	g_GasStationInfo[b][b2Cash] = BUSINESS_START_CASH;
	g_GasStationInfo[b][b2PurchasePrice] = 2;
	for(new i; i < 6; i++) g_GasStationInfo[b][b2Pump][i] = 1244;
	GivePlayerMoney_J(playerid, -g_GasStationInfo[b][b2Price]);
	UpdateGasStation(b);
	SaveGasStations(b);
	Business_Welcome(playerid, true);
	return 1;
}

DialogResponse:BizForSale(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(g_PlayerInfo[playerid][pMember] > 0) return SendClientMessage(playerid, COLOR_WARNING, "Покупать бизнес могут только гражданские");
	if(Business_IsOwner(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "Вы уже владеете бизнесом");

	new const area = g_PlayerAreaID[playerid];
	if(area == -1) return 1;
	switch(g_AreaType[area])
	{
		case D_GUN_AREA_TYPE_8: return Business_BuyFromState(playerid, g_AreaId[area]);
		case D_GUN_AREA_TYPE_6: return FuelStation_BuyFromState(playerid, g_AreaId[area]);
	}
	return 1;
}

DialogResponse:BizEnter(playerid, response, listitem, inputtext[])
{
	new const area = g_PlayerAreaID[playerid];
	if(!response || area == -1 || g_AreaType[area] != D_GUN_AREA_TYPE_8) return 1;

	new const b = g_AreaId[area], price = g_BusinessInfo[b][bEntranceCost];
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");
	Business_GoInside(playerid, b);
	GivePlayerMoney_J(playerid, -price);
	g_BusinessInfo[b][bCash] += price;
	Business_SaveValue(b, "Cash", g_BusinessInfo[b][bCash]);
	return 1;
}

DialogResponse:FuelLiterPrice(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);
	if(!strlen(inputtext)) return GasStation_AskLiterPrice(playerid);

	new const price = strval(inputtext);
	if(!(1 <= price <= 15))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Минимальная сумма - 1, максимальная - 15");
		return GasStation_AskLiterPrice(playerid);
	}
	g_GasStationInfo[station][b2FuelPrice] = price;
	SaveGasStations(station);
	GasStation_UpdateLabel(station);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Цена за 1 литр состовляет %i$", price);
}

DialogResponse:FuelSell(playerid, response, listitem, inputtext[])
{
	new const station = g_PlayerInfo[playerid][pBiz2];
	if(station == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");
	if(!response) return GasStation_OpenMenu(playerid);

	new const payout = g_GasStationInfo[station][b2Cash] + g_GasStationInfo[station][b2Price] / 2;
	g_PlayerInfo[playerid][pBiz2] = -1;
	GasStation_Release(station);
	g_GasStationInfo[station][b2FuelAmount] = 0;
	UpdateGasStation(station);
	SaveGasStations(station);

	GivePlayerMoney_J(playerid, payout);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы успешно продали Бизнес за %i", payout);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Не доступные команды: /am");
}
