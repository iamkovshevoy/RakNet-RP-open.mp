#if defined _economy_bank_dialogs_included
	#endinput
#endif
#define _economy_bank_dialogs_included

// Rows of the terminal and of the bank, the first six are the same

// Долларов за один рубль доната
static g_donate_rate = 500;

static enum
{
	BANK_TAKE,
	BANK_PUT,
	BANK_AUCTION,
	BANK_CONVERTER,
	BANK_DONATE_CITY,
	BANK_PHONE,
	BANK_HOUSE_TAX,
	BANK_BUSINESS_TAX,
	BANK_FUEL_TAX,
	BANK_SEIZED_HOUSE,
	BANK_SEIZED_BUSINESS,
	BANK_SEIZED_FUEL,
	BANK_INFO
}
const ATM_INFO = 6;
const ATM_ADVERT = 7;

// ------------------------------ windows ------------------------------

// Back to the place where the player came from: the terminal or the bank
static stock BankOpenMenu(playerid)
{
	if(g_atm_id[playerid] == 1)
		return Dialog_Open(playerid, Dialog:PayTerminal, DIALOG_STYLE_LIST, "Терминал приёма платежей", ATM_DIALOG, "Далее", "Выход");

	return Dialog_Open(playerid, Dialog:BankMenu, DIALOG_STYLE_LIST, "Банковские услуги", BANK_DIALOG, "Выбрать", "Отмена");
}


static stock BankOpenTake(playerid)
{
	new text[64];

	format(text, sizeof text, "Баланс счёта: %i$\nВведите нужную вам сумму", g_player_info[playerid][pi_bank]);

	return Dialog_Open(playerid, Dialog:BankTake, DIALOG_STYLE_INPUT, "Снятие со счёта", text, "Выбрать", "Отмена");
}


static stock BankOpenPut(playerid)
{
	new text[64];

	format(text, sizeof text, "Баланс счёта: %i$\nВведите нужную вам сумму", g_player_info[playerid][pi_bank]);

	return Dialog_Open(playerid, Dialog:BankPut, DIALOG_STYLE_INPUT, "Положить на счёт", text, "Выбрать", "Отмена");
}


static stock BankOpenConverter(playerid)
{
	new text[122];

	format(text, sizeof text, "Перевести рубли на доллары?\n\nБаланс: %i Руб\n\nКурс:\n1 Руб - %i$\n", g_player_info[playerid][pi_donate_money], g_donate_rate);

	return Dialog_Open(playerid, Dialog:DonateConvert, DIALOG_STYLE_INPUT, "Конвертер", text, "Выбрать", "Отмена");
}


static stock BankOpenPhone(playerid)
{
	new text[98];

	format(text, sizeof text, "На счету телефона: %i$\nВведите сумму, которую вы хотите положить на телефон", g_player_info[playerid][pi_mobile]);

	return Dialog_Open(playerid, Dialog:PayPhone, DIALOG_STYLE_INPUT, "RakNet Telecom", text, "Выбрать", "Отмена");
}


static stock BankOpenInfo(playerid)
{
	new text[110];

	format(
		text,
		sizeof text,
		"- Имя: %s\n- Счёт в банке: %i$\n- Рубли: %i Руб",
		g_player_info[playerid][pi_name],
		g_player_info[playerid][pi_bank],
		g_player_info[playerid][pi_donate_money]
	);

	return Dialog_Open(playerid, Dialog:BankInfo, DIALOG_STYLE_LIST, "Информация", text, "Отмена", "Выйти");
}


// ------------------------------ operations ------------------------------

static stock BankShowReceipt(playerid, const text[], amount)
{
	SendClientMessage(playerid, COLOR_WARNING, "----======= [ БАНК SA ] =======----");
	SendClientMessage(playerid, COLOR_WHITE, "%s: %i$", text, amount);
	SendClientMessage(playerid, COLOR_WHITE, "Новый баланс: %i$", g_player_info[playerid][pi_bank]);
	SendClientMessage(playerid, COLOR_WARNING, "----=========================----");
}


// The money that came from the auction while the player was away
static stock BankTakeAuction(playerid)
{
	if(g_unix < g_flood_tick_mysql[playerid])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно использовали эту функцию, попробуйте позже");


	g_flood_tick_mysql[playerid] = g_unix + 10;

	new query[132];

	format(query, sizeof query, "SELECT SUM(`c_cash`) AS `cnt`, MAX(`c_id`) AS `last_id` FROM `"TBL_CASH_BACK"` WHERE `c_member_id` = '%i'", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "OnCashBackLoaded", "iii", g_player_info[playerid][pi_id], playerid, _:SessionGet(playerid));


	return 1;
}


// The money left from the property that was taken away: 0 - house, 1 - business, 2 - fuel station
static stock BankTakeSeized(playerid, index, const text[])
{
	if(g_player_info[playerid][pi_sell_message][index] <= 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Счёт пуст");


	MoneyGiveCash(playerid, g_player_info[playerid][pi_sell_message][index]);
	g_player_info[playerid][pi_sell_message][index] = 0;

	new query[86];

	format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `SellMesage%i` = '0' WHERE `member_id` = '%i'", index, g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "", "");


	return SendClientMessage(playerid, COLOR_INFO, "%s", text);
}


static stock BankOnCommonRow(playerid, row)
{
	switch(row)
	{
		case BANK_TAKE:
			BankOpenTake(playerid);

		case BANK_PUT:
			BankOpenPut(playerid);

		case BANK_AUCTION:
			BankTakeAuction(playerid);

		case BANK_CONVERTER:
		{
			if(g_player_info[playerid][pi_donate_money] > 0)
				return BankOpenConverter(playerid);


			SendClientMessage(playerid, COLOR_WARNING, "[!] На вашем счету нет денег для перевода");
			BankOpenMenu(playerid);
		}

		case BANK_DONATE_CITY:
		{
			Dialog_Open(
				playerid,
				Dialog:BankDonateCity,
				DIALOG_STYLE_LIST,
				"Банковские услуги",
				"город Лос Сантос\nгород Сан Фиерро\nгород Лас Вентурас",
				"Выбрать",
				"Отмена"
			);
		}

		case BANK_PHONE:
			BankOpenPhone(playerid);
	}

	return 1;
}


// ------------------------------ dialogs ------------------------------

DialogResponse:DonateConvert(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new amount = strval(inputtext);

	if(amount > g_player_info[playerid][pi_donate_money] || amount <= 0)
	{
		BankOpenConverter(playerid);

		return SendClientMessage(playerid, COLOR_DANGER, "Неверная сумма, повторите попытку");
	}


	g_player_info[playerid][pi_donate_money] -= amount;
	MoneyGiveBank(playerid, amount * g_donate_rate);
	AccountUpdateInt(playerid, "DonateMREAL", g_player_info[playerid][pi_donate_money]);
	BankShowReceipt(playerid, "Вы положили на счёт", amount * g_donate_rate);


	return 1;
}


DialogResponse:PayTerminal(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	g_atm_id[playerid] = 1;

	switch(listitem)
	{
		case ATM_INFO:
			BankOpenInfo(playerid);

		case ATM_ADVERT:
			Dialog_Open(playerid, Dialog:AdText, DIALOG_STYLE_INPUT, "Подача объявления: SA NEWS", "      Введите ваше объявление      ", "Выбрать", "Отмена");

		default:
			BankOnCommonRow(playerid, listitem);
	}


	return 1;
}


DialogResponse:BankMenu(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	g_atm_id[playerid] = 0;

	switch(listitem)
	{
		case BANK_HOUSE_TAX:
			HouseOpenTax(playerid);

		case BANK_BUSINESS_TAX:
			BusinessOpenTax(playerid);

		case BANK_FUEL_TAX:
			FuelStationOpenTax(playerid);

		case BANK_SEIZED_HOUSE:
			BankTakeSeized(playerid, 0, "Вы сняли деньги за изъятый дом");

		case BANK_SEIZED_BUSINESS:
			BankTakeSeized(playerid, 1, "Вы сняли деньги за изъятый бизнес");

		case BANK_SEIZED_FUEL:
			BankTakeSeized(playerid, 2, "Вы сняли деньги за изъятую автозаправку");

		case BANK_INFO:
			BankOpenInfo(playerid);

		default:
			BankOnCommonRow(playerid, listitem);
	}


	return 1;
}


DialogResponse:PayPhone(playerid, response, listitem, inputtext[])
{
	if(!response)
		return BankOpenMenu(playerid);


	if(inputtext[0] == EOS)
		return BankOpenPhone(playerid);


	new amount = strval(inputtext);

	if(g_player_info[playerid][pi_cash] < amount)
		return SendClientMessage(playerid, COLOR_DANGER, "У вас нет столько денег");


	if(!(1 <= amount <= 5000))
	{
		SendClientMessage(playerid, COLOR_DANGER, "Минимальная сумма - 1, максимальная - 5000");

		return BankOpenPhone(playerid);
	}


	if(g_player_info[playerid][pi_mobile] > 5000)
		return SendClientMessage(playerid, COLOR_DANGER, "Баланс более 5000$ платёж не возможен");


	MoneyGiveCash(playerid, -amount);
	MoneyGivePhone(playerid, amount);
	SendClientMessage(playerid, COLOR_WHITE, "- Сумма к оплате %i$", amount);
	SendClientMessage(playerid, COLOR_WHITE, "- Запрос принят, ожидайте поступления денежных средств");
	SendClientMessage(playerid, COLOR_NOTICE, "SMS: Баланс пополнен на сумму %i$. Отправитель: RakNet Telecom", amount);
	AccountUpdateInt(playerid, "Mobile", g_player_info[playerid][pi_mobile]);
	SetPlayerChatBubble(playerid, "кладёт на счёт телефона", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}


DialogResponse:BankDonateCity(playerid, response, listitem, inputtext[])
{
	if(!response)
		return BankOpenMenu(playerid);


	g_player_temp[playerid][pt_bank_city] = listitem;


	return Dialog_Open(
		playerid,
		Dialog:BankDonate,
		DIALOG_STYLE_INPUT,
		"Пожертвование",
		"Вы уверены, что хотите пожертвовать городу ваши деньги?\nВведите сумму для пожертвования",
		"Выбрать",
		"Отмена"
	);
}


DialogResponse:BankDonate(playerid, response, listitem, inputtext[])
{
	if(!response)
		return BankOpenMenu(playerid);


	new amount = strval(inputtext);

	if(!(0 <= amount <= 9999999))
	{
		SendClientMessage(playerid, COLOR_DANGER, "Неверная сумма");

		return BankOpenMenu(playerid);
	}


	if(g_player_info[playerid][pi_cash] < amount)
	{
		SendClientMessage(playerid, COLOR_DANGER, "У вас нет столько денег");

		return BankOpenMenu(playerid);
	}


	MoneyGiveCash(playerid, -amount);

	new city = g_player_temp[playerid][pt_bank_city];

	g_faction_info[city + 1][fi_treasury] += amount / 2; // the city halls are the factions 1-3
	g_city_income[city] += amount / 2;
	SetPlayerChatBubble(playerid, "пожертвовал городу деньги", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}


DialogResponse:BankPut(playerid, response, listitem, inputtext[])
{
	if(!response)
		return BankOpenMenu(playerid);


	if(inputtext[0] == EOS)
		return BankOpenPut(playerid);


	new amount = strval(inputtext);

	if(g_player_info[playerid][pi_cash] < amount)
		return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


	if(!(1 <= amount <= 1000000))
		return SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 1 000 000$");


	MoneyGiveCash(playerid, -amount);
	MoneyGiveBank(playerid, amount);
	BankShowReceipt(playerid, "Вы положили на счёт", amount);
	SetPlayerChatBubble(playerid, "положил деньги в банк", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}


DialogResponse:BankInfo(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;

	return BankOpenMenu(playerid);
}


DialogResponse:BankTake(playerid, response, listitem, inputtext[])
{
	if(!response)
		return BankOpenMenu(playerid);


	if(inputtext[0] == EOS)
		return BankOpenTake(playerid);


	new amount = strval(inputtext);

	if(g_player_info[playerid][pi_bank] < amount)
		return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


	if(!(1 <= amount <= 1000000))
		return SendClientMessage(playerid, COLOR_WARNING, "Нельзя снять более 1 000 000");


	MoneyGiveCash(playerid, amount);
	MoneyGiveBank(playerid, -amount);
	BankShowReceipt(playerid, "Снято со счёта", amount);
	SetPlayerChatBubble(playerid, "снял деньги с банка", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}
