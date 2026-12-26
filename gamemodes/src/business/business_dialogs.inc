#if defined _business_business_dialogs_included
	#endinput
#endif
#define _business_business_dialogs_included

const BUSINESS_START_CASH = 100;
const BUSINESS_GUIDE = 565; // the second part is the next item

// The guide and what to do with a new business
static stock BusinessWelcome(playerid, bool:station)
{
	SendClientMessage(playerid, COLOR_SUCCESS, "Поздравляем с приобретением бизнеса");
	SendClientMessage(playerid, COLOR_SUCCESS, "Доступна новая команда: %s", station ? "/am" : "/bm");
	SendClientMessage(playerid, COLOR_SUCCESS, "Не забудьте пополнить счёт бизнеса в банке");
	SendClientMessage(playerid, COLOR_SUCCESS, "Если на счету нечем будет платить, бизнес будет изъят");
	SendClientMessage(playerid, COLOR_SUCCESS, "Деньги за ввоз %s берутся со счёта бизнеса", station ? "топлива" : "продуктов");
	InventoryGiveGuide(playerid, BUSINESS_GUIDE);
}


static stock BusinessTransfer(b, ownerid, playerid)
{
	g_player_info[ownerid][pi_business] = -1;
	g_player_info[playerid][pi_business] = b;
	g_business_info[b][bi_owned] = g_player_info[playerid][pi_id];
	UpdateBusinessText(b);

	new query[74];

	format(query, sizeof query, "UPDATE `"TBL_BIZZES"` SET `Owned` = '%i' WHERE `ID` = '%i'", g_business_info[b][bi_owned], g_business_info[b][bi_id]);
	mysql_tquery(g_sql, query, "", "");
}


static stock FuelStationTransfer(b, ownerid, playerid)
{
	g_player_info[ownerid][pi_gas_station] = -1;
	g_player_info[playerid][pi_gas_station] = b;
	g_gas_station_info[b][gs_owned] = g_player_info[playerid][pi_id];
	UpdateGasStation(b);
	SaveGasStations(b);
}


static stock GasStationOpenMenu(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelMenu,
		DIALOG_STYLE_LIST,
		"Меню автозаправки",
		"Статистика бизнеса\nУправление бизнесом\nУлучшения\nСнять наличку\nПродать бизнес",
		"Выбрать",
		"Отмена"
	);
}


static stock GasStationAskLiterPrice(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelLiterPrice,
		DIALOG_STYLE_INPUT,
		"Цена бензина",
		"Введите сумму денег за 1 литр бензина\nЦена должна быть от 1$ до 15$",
		"Выбрать",
		"Отмена"
	);
}


static stock GasStationAskSupplyPrice(playerid, station)
{
	new title[34];

	format(title, sizeof title, "Цена ввоза бензина: %i$", g_gas_station_info[station][gs_purchase_price]);

	return Dialog_Open(
		playerid,
		Dialog:FuelSupplyPrice,
		DIALOG_STYLE_INPUT,
		title,
		"Введите сумму денег, за которую\nвам будут поставлять бензин на заправку\n\nЦена указывается за 1 литр\nПроизведите примерный расчёт",
		"Выбрать",
		"Отмена"
	);
}


static stock GasStationAskName(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelRename,
		DIALOG_STYLE_INPUT,
		"Введите название",
		"Придумайте новое название для бизнеса\nДлина названия от 5 до 20 символов",
		"Выбрать",
		"Отмена"
	);
}


static stock GasStationAskMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:FuelTakeMoney, DIALOG_STYLE_INPUT, "Введите сумму", "От 1$ до 10 000$", "Выбрать", "Отмена");
}


// What the owner can change depends on the class: a farm has workers, only a club has a paid entrance
static stock BusinessOpenPrices(playerid, b)
{
	if(BusinessIsFarm(b))
	{
		return Dialog_Open(
			playerid,
			Dialog:BizPrices,
			DIALOG_STYLE_LIST,
			"Меню бизнеса",
			"Наценка на семена\nЦена за ввоз семян\nЦена за 1 ящик/мешок урожая\nПереименовать бизнес\nНанять рабочего\nУволить рабочего",
			"Выбрать",
			"Отмена"
		);
	}


	if(g_business_info[b][bi_class] == 4)
	{
		return Dialog_Open(
			playerid,
			Dialog:BizPrices,
			DIALOG_STYLE_LIST,
			"Меню бизнеса",
			"Цены на продукты\nЦена за покупку продуктов\nЦена за вход в заведение\nПереименовать бизнес",
			"Выбрать",
			"Отмена"
		);
	}


	return Dialog_Open(
		playerid,
		Dialog:BizPrices,
		DIALOG_STYLE_LIST,
		"Меню бизнеса",
		"Цены на продукты\nЦена за покупку продуктов\nПереименовать бизнес",
		"Выбрать",
		"Отмена"
	);
}


static stock BusinessAskMarkup(playerid)
{
	return Dialog_Open(playerid, Dialog:BizMarkup, DIALOG_STYLE_INPUT, "Наценка", "Введите наценку от 1 до 10$", "Выбрать", "Отмена");
}


static stock BusinessAskSupplyPrice(playerid)
{
	return Dialog_Open(playerid, Dialog:BizSupplyPrice, DIALOG_STYLE_INPUT, "Цена за ввоз", "Введите сумму от 1 до 6$", "Выбрать", "Отмена");
}


static stock BusinessAskEntryPrice(playerid, b)
{
	if(BusinessIsFarm(b))
		return Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "Зарплата рабочим", "Введите сумму от 2 до 10$", "Выбрать", "Отмена");

	return Dialog_Open(playerid, Dialog:BizEntryPrice, DIALOG_STYLE_INPUT, "Цена за вход в заведение", "Введите сумму от 0 до 100$", "Выбрать", "Отмена");
}


static stock BusinessAskName(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:BizRename,
		DIALOG_STYLE_INPUT,
		"Введите название",
		"Придумайте новое название для бизнеса\nДлина названия от 5 до 20 символов",
		"Выбрать",
		"Отмена"
	);
}


static stock BusinessAskMoney(playerid)
{
	return Dialog_Open(playerid, Dialog:BizTakeMoney, DIALOG_STYLE_INPUT, "Введите сумму", "От 1$ до 10 000$", "Выбрать", "Отмена");
}


static stock BusinessAskNewWorker(playerid)
{
	return Dialog_Open(playerid, Dialog:BizHire, DIALOG_STYLE_INPUT, "Найм", "Введите ник", "Выбрать", "Отмена");
}


static stock BusinessAskFiredWorker(playerid)
{
	return Dialog_Open(playerid, Dialog:BizFire, DIALOG_STYLE_INPUT, "Увольнение", "Введите ник", "Выбрать", "Отмена");
}


static stock bool:AmountRead(const input[], lowest, highest, &amount)
{
	return !sscanf(input, "i", amount) && lowest <= amount <= highest;
}


// The money for the account of a business. Returns 0 if it is refused, -1 if it has to be asked again.
static stock DepositRead(playerid, const input[], balance)
{
	new money;

	if(sscanf(input, "i", money))
		return -1;


	if(g_player_info[playerid][pi_cash] < money)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно наличных");

		return 0;
	}


	if(!(1 <= money <= 100000))
		return -1;


	if(balance + money > 100000)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 100 000$");

		return 0;
	}


	return money;
}


static stock DepositTake(playerid, money)
{
	MoneyGiveCash(playerid, -money);
	SendClientMessage(playerid, COLOR_INFO, "Вы положили на счёт бизнеса %i$", money);
	SetPlayerChatBubble(playerid, "кладёт на счёт бизнеса", COLOR_PURPLE, RADIUS_TAG, 10000);
}


static stock WithdrawalGive(playerid, money)
{
	MoneyGiveCash(playerid, money);
	SendClientMessage(playerid, COLOR_INFO, "Вы сняли со счёта бизнеса %i$", money);
	SetPlayerChatBubble(playerid, "снял наличку", COLOR_PURPLE, RADIUS_TAG, 10000);
}


// The answer to /sellbiz
DialogResponse:BizBuy(playerid, response, listitem, inputtext[])
{
	new const
		ownerid = DialogGetPartner(playerid),
		offer = g_number_biz[playerid],
		price = g_sell_price[playerid];

	g_number_biz[playerid] = OFFER_NONE;
	g_sell_price[playerid] = 0;

	if(!response)
	{
		if(ownerid != INVALID_PLAYER_ID)
			SendClientMessage(ownerid, COLOR_SUCCESS, "%s отказался от покупки бизнеса", g_player_info[playerid][pi_name]);

		return 1;
	}


	if(offer == OFFER_NONE)
		return 1;


	if(BusinessIsOwner(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть бизнес");


	if(FactionIsState(g_player_info[playerid][pi_member]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы состоите на госслужбе");


	if(ownerid == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");


	new const
		bool:station = offer == OFFER_STATION,
		b = g_player_info[ownerid][station ? pi_gas_station : pi_business];

	if(b == -1 || (station ? g_gas_station_info[b][gs_owned] : g_business_info[b][bi_owned]) != g_player_info[ownerid][pi_id])
	{
		SendClientMessage(ownerid, COLOR_WARNING, "[!] Это не ваш бизнес");
		SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес уже не принадлежит ему");

		return 1;
	}


	HidePlayerInventory(ownerid);
	HidePlayerInventory(playerid);
	g_player_info[playerid][pi_job] = 0;

	if(station)
		FuelStationTransfer(b, ownerid, playerid);
	else
		BusinessTransfer(b, ownerid, playerid);


	MoneyGiveCash(playerid, -price);
	MoneyGiveCash(ownerid, price);
	SendClientMessage(ownerid, COLOR_SUCCESS, "- Бизнес продан за %i$", price);
	BusinessWelcome(playerid, station);


	return 1;
}


DialogResponse:BizSell(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	new const payout = g_business_info[b][bi_cash] + g_business_info[b][bi_buy_price] / 2;

	g_player_info[playerid][pi_business] = -1;
	BusinessRelease(b);
	g_business_info[b][bi_pickup] = CreateDynamicObject(
		19470,
		g_business_info[b][bi_entrance_x],
		g_business_info[b][bi_entrance_y],
		g_business_info[b][bi_entrance_z] - 1,
		0,
		0.0,
		0.0,
		0,
		0,
		-1,
		50.0,
		0.0
	);

	new text[160];

	format(text, sizeof text, "%s\nЦена: %i$", g_business_info[b][bi_message], g_business_info[b][bi_buy_price]);
	UpdateDynamic3DTextLabelText(g_business_info[b][bi_label], COLOR_WHITE, text);

	BusinessToEntrance(playerid, b);
	MoneyGiveCash(playerid, payout);
	SendClientMessage(playerid, COLOR_DANGER, "Команда недоступна: /bm");


	return 1;
}


DialogResponse:FuelMenu(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	switch(listitem)
	{
		case 0:
			ShowBizStats(playerid, station);

		case 1:
		{
			Dialog_Open(
				playerid,
				Dialog:FuelPrices,
				DIALOG_STYLE_LIST,
				"Меню автозаправки",
				"Цена на бензин\nЦена закупки бензина\nПереименовать бизнес",
				"Выбрать",
				"Отмена"
			);
		}

		case 2:
			Dialog_Open(playerid, Dialog:FuelUpgrade, DIALOG_STYLE_MSGBOX, "Меню автозаправки", "Хотите улучшить колонки АЗС?", "Да", "Отмена");

		case 3:
			GasStationAskMoney(playerid);

		case 4:
		{
			new text[256];

			format(text, sizeof text, "Вы уверены, что хотите продать\n\nАвтозаправку %s\n\nРыночная стоимость: %i$\nПродать государству за %i$?\nОстаток счёта АЗС также будет возвращён",
				g_gas_station_info[station][gs_message], g_gas_station_info[station][gs_price], g_gas_station_info[station][gs_price] / 2);
			Dialog_Open(playerid, Dialog:FuelSell, DIALOG_STYLE_MSGBOX, "Продажа имущества", text, "Принять", "Отмена");
		}
	}


	return 1;
}


DialogResponse:FuelPrices(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	switch(listitem)
	{
		case 0:
			GasStationAskLiterPrice(playerid);

		case 1:
			GasStationAskSupplyPrice(playerid, station);

		case 2:
			GasStationAskName(playerid);
	}


	return 1;
}


// A new name of a business or a station may be given once in ten seconds
static stock bool:NameAccept(playerid, const name[])
{
	if(IsValidBusinessName(name))
	{
		g_flood_tick_business[playerid] = g_unix + 10;
		SendClientMessage(playerid, COLOR_SUCCESS, "Название бизнеса изменено");

		return true;
	}


	SendClientMessage(playerid, COLOR_DANGER, "[!] Неверно введено название организации | Пример: MyBizness");


	return false;
}


DialogResponse:FuelRename(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	if(g_unix < g_flood_tick_business[playerid])
		return SendClientMessage(playerid, COLOR_DANGER, "Вы недавно меняли название бизнеса, попробуйте позже");


	if(!NameAccept(playerid, inputtext))
		return GasStationAskName(playerid);


	strmid(g_gas_station_info[station][gs_message], inputtext, 0, strlen(inputtext), 24);
	GasStationUpdateLabel(station);

	new query[152];

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES_ZAPRAVKI"` SET `Message` = '%e' WHERE `id` = '%i'",
		g_gas_station_info[station][gs_message],
		g_gas_station_info[station][gs_id]
	);
	mysql_tquery(g_sql, query, "", "");


	return 1;
}


DialogResponse:BizMenu(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(!response)
		return 1;


	if(b == -1)
		return 1;


	if(!IsPlayerInRangeOfPoint(playerid, 10.0, g_business_info[b][bi_exit_x], g_business_info[b][bi_exit_y], g_business_info[b][bi_exit_z]))
		return 1;


	switch(listitem)
	{
		case 0:
			ShowBizStatsProd(playerid, b);

		case 1:
			BusinessOpenPrices(playerid, b);

		case 2:
		{
			if(BusinessIsFarm(b))
			{
				Dialog_Open(
					playerid,
					Dialog:BizUpgrade,
					DIALOG_STYLE_LIST,
					"Меню бизнеса",
					"Улучшить склад семян\nУлучшить склад с товаром для экспорта",
					"Выбрать",
					"Отмена"
				);
			}
			else
				Dialog_Open(playerid, Dialog:BizUpgrade, DIALOG_STYLE_LIST, "Меню бизнеса", "Улучшить склад", "Выбрать", "Отмена");
		}

		case 3:
			BusinessAskMoney(playerid);

		case 4:
		{
			Dialog_Open(
				playerid,
				Dialog:BizSell,
				DIALOG_STYLE_MSGBOX,
				"Продажа бизнеса",
				"Вы действительно хотите продать свой бизнес?\nВам вернётся половина стоимости бизнеса\nОстаток счёта бизнеса также будет возвращён",
				"Выбрать",
				"Отмена"
			);
		}
	}


	return 1;
}


DialogResponse:BizPrices(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const bool:farm = BusinessIsFarm(b);

	if(!farm && g_business_info[b][bi_class] != 4 && listitem >= 2) // there is no line about the entrance
		return listitem == 2 ? BusinessAskName(playerid) : 1;


	switch(listitem)
	{
		case 0:
			BusinessAskMarkup(playerid);

		case 1:
			BusinessAskSupplyPrice(playerid);

		case 2:
			BusinessAskEntryPrice(playerid, b);

		case 3:
			BusinessAskName(playerid);

		case 4:
			if(farm)
				BusinessAskNewWorker(playerid);

		case 5:
			if(farm)
				BusinessAskFiredWorker(playerid);
	}


	return 1;
}


DialogResponse:BizRename(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	if(g_unix < g_flood_tick_business[playerid])
		return SendClientMessage(playerid, COLOR_DANGER, "Вы недавно меняли название бизнеса, попробуйте позже");


	if(!NameAccept(playerid, inputtext))
		return BusinessAskName(playerid);


	strmid(g_business_info[b][bi_message], inputtext, 0, strlen(inputtext), 24);
	UpdateBusinessText(b);

	new query[152];

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES"` SET `Message` = '%e' WHERE `ID` = '%i'",
		g_business_info[b][bi_message],
		g_business_info[b][bi_id]
	);
	mysql_tquery(g_sql, query, "", "");


	return 1;
}


DialogResponse:BizHire(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const workerid = DialogReadPlayerName(playerid, inputtext);

	if(workerid == INVALID_PLAYER_ID)
		return BusinessAskNewWorker(playerid);


	if(!IsPlayerNearPlayer(20.0, playerid, workerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");


	if(g_player_info[workerid][pi_job] != 0)
		return SendClientMessage(playerid, COLOR_DANGER, "[!] Игрок уже работает");


	if(BusinessIsOwner(workerid))
		return SendClientMessage(playerid, COLOR_DANGER, "[!] Игрок бизнесмен");


	g_player_info[workerid][pi_job] = b;
	SendClientMessage(workerid, COLOR_DANGER, "Вас приняли на работу в организацию");


	return SendClientMessage(playerid, COLOR_DANGER, "Игрок успешно принят");
}


DialogResponse:BizFire(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const workerid = DialogReadPlayerName(playerid, inputtext);

	if(workerid == INVALID_PLAYER_ID)
		return BusinessAskFiredWorker(playerid);


	if(g_player_info[workerid][pi_job] != b)
		return SendClientMessage(playerid, COLOR_DANGER, "[!] Игрок не работает у вас");


	g_player_info[workerid][pi_job] = 0;
	SendClientMessage(workerid, COLOR_DANGER, "Вас уволили с работы фермера");


	return SendClientMessage(playerid, COLOR_DANGER, "Игрок успешно уволен");
}


DialogResponse:BizMarkup(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return BusinessOpenPrices(playerid, b);


	new money;

	if(!AmountRead(inputtext, 1, 10, money))
		return BusinessAskMarkup(playerid);


	g_business_info[b][bi_price_prod] = money;
	BusinessSaveValue(b, "PriceProd", money);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Наценка: %i$", money);
}


DialogResponse:BizSupplyPrice(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return BusinessOpenPrices(playerid, b);


	new money;

	if(!AmountRead(inputtext, 1, 6, money))
		return BusinessAskSupplyPrice(playerid);


	g_business_info[b][bi_enter_prod_price] = money;
	BusinessSaveValue(b, "EnterProdPrice", money);
	UpdateBusinessText(b);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Цена за ввоз 1 коробки товара: %i$", money);
}


// The entrance to a club, on a farm it is what the workers get for a box of the harvest
DialogResponse:BizEntryPrice(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return BusinessOpenPrices(playerid, b);


	new money;

	if(!AmountRead(inputtext, BusinessIsFarm(b) ? 2 : 0, BusinessIsFarm(b) ? 10 : 100, money))
		return BusinessAskEntryPrice(playerid, b);


	g_business_info[b][bi_entrance_cost] = money;
	BusinessSaveValue(b, "EntranceCost", money);
	UpdateBusinessText(b);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Цена установлена: %i$", money);
}


DialogResponse:FuelTakeMoney(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new money;

	if(!AmountRead(inputtext, 1, 10000, money))
		return GasStationAskMoney(playerid);


	if(g_gas_station_info[station][gs_cash] < money)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В бизнесе нет столько денег");


	g_gas_station_info[station][gs_cash] -= money;
	GasStationSaveCash(station);
	WithdrawalGive(playerid, money);


	return 1;
}


DialogResponse:BizTakeMoney(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new money;

	if(!AmountRead(inputtext, 1, 10000, money))
		return BusinessAskMoney(playerid);


	if(g_business_info[b][bi_cash] < money)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] В бизнесе нет столько денег");


	g_business_info[b][bi_cash] -= money;
	BusinessSaveValue(b, "Cash", g_business_info[b][bi_cash]);
	WithdrawalGive(playerid, money);


	return 1;
}


DialogResponse:FuelUpgrade(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	if(g_gas_station_info[station][gs_class] == 4)
	{
		return Dialog_Open(
			playerid,
			Dialog:FuelPumps,
			DIALOG_STYLE_LIST,
			"Замена колонок",
			"Колонка №1\nКолонка №2\nКолонка №3\nКолонка №4",
			"Выбрать",
			"Отмена"
		);
	}


	return Dialog_Open(
		playerid,
		Dialog:FuelPumps,
		DIALOG_STYLE_LIST,
		"Замена колонок",
		"Колонка №1\nКолонка №2\nКолонка №3\nКолонка №4\nКолонка №5\nКолонка №6",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:BizUpgrade(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const bool:farm = BusinessIsFarm(b);

	if(farm && listitem == 1)
	{
		if(g_business_info[b][bi_max_products2] >= 10000)
			return SendClientMessage(playerid, COLOR_WARNING, "[!] Склад улучшен до максимума");

		return Dialog_Open(
			playerid,
			Dialog:BizUpgradeFruit,
			DIALOG_STYLE_MSGBOX,
			"Улучшение",
			"Построить новый склад?\n+1000 к максимальной вместимости плодов\nЦена: 100 000$",
			"Выбрать",
			"Отмена"
		);
	}


	if(g_business_info[b][bi_max_products] >= 1000)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Склад улучшен до максимума");


	if(farm)
	{
		return Dialog_Open(
			playerid,
			Dialog:BizUpgradeGrain,
			DIALOG_STYLE_MSGBOX,
			"Улучшение",
			"Построить новый склад?\n+100 к максимальной вместимости зерна\nЦена: 10 000$",
			"Выбрать",
			"Отмена"
		);
	}


	return Dialog_Open(
		playerid,
		Dialog:BizUpgradeGrain,
		DIALOG_STYLE_MSGBOX,
		"Улучшение",
		"Построить новый склад?\n+100 к максимальной вместимости товара\nЦена: 10 000$",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:BizUpgradeGrain(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	if(g_player_info[playerid][pi_cash] < 10000)
		return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


	MoneyGiveCash(playerid, -10000);
	g_business_info[b][bi_max_products] += 100;
	BusinessSaveValue(b, "MaxProducts", g_business_info[b][bi_max_products]);
	UpdateBusinessText(b);


	return 1;
}


DialogResponse:BizUpgradeFruit(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	if(g_player_info[playerid][pi_cash] < 100000)
		return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


	MoneyGiveCash(playerid, -100000);
	g_business_info[b][bi_max_products2] += 1000;
	BusinessSaveValue(b, "MaxProducts2", g_business_info[b][bi_max_products2]);
	UpdateBusinessText(b);


	return 1;
}


static stock PumpOpenClasses(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:FuelPumpType,
		DIALOG_STYLE_INPUT,
		"Выбор колонки",
		"Введите номер класса колонки\n1 - Мини (стоимость: 5 000$)\n2 - Стандарт (стоимость: 10 000$)\n3 - Люкс (стоимость: 15 000$)",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:FuelPumps(playerid, response, listitem, inputtext[])
{
	new station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	if(!(0 <= listitem < (g_gas_station_info[station][gs_class] == 4 ? 4 : 6)))
		return 1;


	g_pump_number[playerid] = listitem + 1;


	return PumpOpenClasses(playerid);
}


// Puts a pump of the class instead of the chosen one. Returns 0 if the player has to choose again.
static stock PumpBuy(playerid, station, class)
{
	new
		pump = g_pump_number[playerid] - 1,
		price = PUMP_CLASSES[class][pc_price];

	if(g_gas_station_info[station][gs_pump][pump] == PUMP_CLASSES[class][pc_model])
	{
		SendClientMessage(playerid, COLOR_WARNING, "У вас уже стоит этот класс колонки, выберите другую");

		return 0;
	}


	if(g_player_info[playerid][pi_cash] < price)
	{
		SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");

		return 0;
	}


	g_gas_station_info[station][gs_pump][pump] = PUMP_CLASSES[class][pc_model];
	SendClientMessage(playerid, COLOR_INFO, "Вы купили новую колонку №%i класса %s за %i$", pump + 1, PUMP_CLASSES[class][pc_name], price);
	MoneyGiveCash(playerid, -price);
	SaveGasStations(station);
	UpdateGasStation(station);


	return 1;
}


DialogResponse:FuelPumpType(playerid, response, listitem, inputtext[])
{
	new station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	if(inputtext[0] == EOS)
		return PumpOpenClasses(playerid);


	new class = strval(inputtext);

	if(!(1 <= class <= sizeof PUMP_CLASSES))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Неверный номер класса колонки");

		return PumpOpenClasses(playerid);
	}


	return PumpBuy(playerid, station, class - 1) ? 1 : PumpOpenClasses(playerid);
}


DialogResponse:FuelSupplyPrice(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	new money;

	if(sscanf(inputtext, "i", money))
		return GasStationAskSupplyPrice(playerid, station);


	if(!(2 <= money <= 6))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Неверное значение, введите сумму от 2 до 6$");

		return GasStationAskSupplyPrice(playerid, station);
	}


	g_gas_station_info[station][gs_purchase_price] = money;
	GasStationUpdateLabel(station);

	new query[90];

	format(query, sizeof query, "UPDATE `"TBL_BIZZES_ZAPRAVKI"` SET `Cenapokupki` = '%i' WHERE `id` = '%i'", money, g_gas_station_info[station][gs_id]);
	mysql_tquery(g_sql, query, "", "");


	return SendClientMessage(playerid, COLOR_SUCCESS, "Цена за ввоз бензина на АЗС: %i$", money);
}


stock BusinessOpenTax(playerid)
{
	new const OWNERS[][] = {"бургершота", "пиццерии", "закусочной", "магазина", "клуба - бара", "сада - фермы"}; // by bi_class, the last one is for all the farms
	new
		business = g_player_info[playerid][pi_business],
		text[260];

	if(business == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет бизнеса");


	new class = min(g_business_info[business][bi_class], sizeof OWNERS - 1);

	format(text, sizeof text, "На счету %s: %i$\nНалог: %i$\nНалог взимается каждый день.\nЕсли счёт %s пуст, то бизнес конфискуется\nВведите сумму, которую вы хотите положить на счёт бизнеса",
		OWNERS[class], g_business_info[business][bi_cash], g_business_info[business][bi_takings], OWNERS[class]);


	return Dialog_Open(playerid, Dialog:BizTax, DIALOG_STYLE_INPUT, "Уплата налогов", text, "Выбрать", "Отмена");
}


DialogResponse:BizTax(playerid, response, listitem, inputtext[])
{
	new const b = g_player_info[playerid][pi_business];

	if(b == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const money = DepositRead(playerid, inputtext, g_business_info[b][bi_cash]);

	if(money == -1)
		return BusinessOpenTax(playerid);


	if(money == 0)
		return 1;


	DepositTake(playerid, money);
	g_business_info[b][bi_cash] += money;
	BusinessSaveValue(b, "Cash", g_business_info[b][bi_cash]);


	return 1;
}


stock FuelStationOpenTax(playerid)
{
	new
		station = g_player_info[playerid][pi_gas_station],
		text[232];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет бизнеса");


	format(
		text,
		sizeof text,
		"На счету АЗС: %i$\nНалог: %i$\nНалог взимается каждый день.\nЕсли счёт АЗС пуст, то бизнес конфискуется\nВведите сумму, которую вы хотите положить на счёт бизнеса",
		g_gas_station_info[station][gs_cash],
		g_gas_station_info[station][gs_takings]
	);


	return Dialog_Open(playerid, Dialog:FuelTax, DIALOG_STYLE_INPUT, "Уплата налогов", text, "Выбрать", "Отмена");
}


DialogResponse:FuelTax(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return 1;


	new const money = DepositRead(playerid, inputtext, g_gas_station_info[station][gs_cash]);

	if(money == -1)
		return FuelStationOpenTax(playerid);


	if(money == 0)
		return 1;


	DepositTake(playerid, money);
	g_gas_station_info[station][gs_cash] += money;
	GasStationSaveCash(station);


	return 1;
}


static stock BusinessBuyFromState(playerid, b)
{
	// somebody could buy it while the dialog was open
	if(g_business_info[b][bi_owned] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не продаётся");


	if(g_player_info[playerid][pi_cash] < g_business_info[b][bi_buy_price])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");


	g_player_info[playerid][pi_job] = 0;
	g_player_info[playerid][pi_business] = b;
	g_business_info[b][bi_owned] = g_player_info[playerid][pi_id];
	g_business_info[b][bi_cash] = BUSINESS_START_CASH;
	MoneyGiveCash(playerid, -g_business_info[b][bi_buy_price]);
	UpdateBusinessText(b);

	new query[101];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_BIZZES"` SET `Owned` = '%i', `Cash` = '%i' WHERE `ID` = '%i'",
		g_business_info[b][bi_owned],
		g_business_info[b][bi_cash],
		g_business_info[b][bi_id]
	);
	mysql_tquery(g_sql, query, "", "");

	DestroyDynamicObject(g_business_info[b][bi_pickup]);
	g_business_info[b][bi_pickup] = 0; // the streamer gives this id to another object later
	BusinessWelcome(playerid, false);


	return 1;
}


static stock FuelStationBuyFromState(playerid, b)
{
	if(g_gas_station_info[b][gs_owned] > -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Бизнес не продаётся");


	if(g_player_info[playerid][pi_cash] < g_gas_station_info[b][gs_price])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");


	g_player_info[playerid][pi_job] = 0;
	g_player_info[playerid][pi_gas_station] = b;
	g_gas_station_info[b][gs_owned] = g_player_info[playerid][pi_id];
	g_gas_station_info[b][gs_cash] = BUSINESS_START_CASH;
	g_gas_station_info[b][gs_purchase_price] = 2;

	for(new i = 0; i < MAX_PUMPS; i++)
		g_gas_station_info[b][gs_pump][i] = 1244;


	MoneyGiveCash(playerid, -g_gas_station_info[b][gs_price]);
	UpdateGasStation(b);
	SaveGasStations(b);
	BusinessWelcome(playerid, true);


	return 1;
}


DialogResponse:BizForSale(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(g_player_info[playerid][pi_member] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "Покупать бизнес могут только гражданские");


	if(BusinessIsOwner(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "Вы уже владеете бизнесом");


	new const area = g_player_area_id[playerid];

	if(area == -1)
		return 1;


	switch(g_area_type[area])
	{
		case AREA_TYPE_BUSINESS_ENTRANCE:
			return BusinessBuyFromState(playerid, g_area_id[area]);

		case AREA_TYPE_GAS_STATION:
			return FuelStationBuyFromState(playerid, g_area_id[area]);
	}


	return 1;
}


DialogResponse:BizEnter(playerid, response, listitem, inputtext[])
{
	new const area = g_player_area_id[playerid];

	if(!response)
		return 1;


	if(area == -1)
		return 1;


	if(g_area_type[area] != AREA_TYPE_BUSINESS_ENTRANCE)
		return 1;


	new const
		b = g_area_id[area],
		price = g_business_info[b][bi_entrance_cost];

	if(price != g_player_temp[playerid][pt_enter_price])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Цена входа изменилась, попробуйте ещё раз");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


	BusinessGoInside(playerid, b);
	MoneyGiveCash(playerid, -price);
	g_business_info[b][bi_cash] += price;
	BusinessSaveValue(b, "Cash", g_business_info[b][bi_cash]);


	return 1;
}


DialogResponse:FuelLiterPrice(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	if(inputtext[0] == EOS)
		return GasStationAskLiterPrice(playerid);


	new const price = strval(inputtext);

	if(!(1 <= price <= 15))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Минимальная сумма - 1, максимальная - 15");

		return GasStationAskLiterPrice(playerid);
	}


	g_gas_station_info[station][gs_fuel_price] = price;
	SaveGasStations(station);
	GasStationUpdateLabel(station);


	return SendClientMessage(playerid, COLOR_INFO, "Цена за 1 литр составляет %i$", price);
}


DialogResponse:FuelSell(playerid, response, listitem, inputtext[])
{
	new const station = g_player_info[playerid][pi_gas_station];

	if(station == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш бизнес");


	if(!response)
		return GasStationOpenMenu(playerid);


	new const payout = g_gas_station_info[station][gs_cash] + g_gas_station_info[station][gs_price] / 2;

	g_player_info[playerid][pi_gas_station] = -1;
	GasStationRelease(station);
	g_gas_station_info[station][gs_fuel_amount] = 0;
	UpdateGasStation(station);
	SaveGasStations(station);

	MoneyGiveCash(playerid, payout);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы успешно продали бизнес за %i$", payout);


	return SendClientMessage(playerid, COLOR_SUCCESS, "Больше недоступны команды: /am");
}
