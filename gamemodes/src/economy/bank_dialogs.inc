#if defined _economy_bank_dialogs_included
	#endinput
#endif
#define _economy_bank_dialogs_included

// Rows of the terminal and of the bank, the first six are the same
enum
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
};
const ATM_INFO = 6;
const ATM_ADVERT = 7;

// ------------------------------ windows ------------------------------

// Back to the place where the player came from: the terminal or the bank
static stock Bank_OpenMenu(playerid)
{
	if(g_AtmId[playerid] == 1) return Dialog_Open(playerid, Dialog:PayTerminal, DIALOG_STYLE_LIST, "Терминал приёма платежей", ATM_DIALOG, "Далее", "Выход");
	return Dialog_Open(playerid, Dialog:BankMenu, DIALOG_STYLE_LIST, "Банковские услуги", BANK_DIALOG, "Выбрать", "Отмена");
}

static stock Bank_OpenTake(playerid)
{
	new text[64];
	format(text, sizeof(text), "Баланс счёта: %i$\nВведите нужную вам сумму", g_PlayerInfo[playerid][pBank]);
	return Dialog_Open(playerid, Dialog:BankTake, DIALOG_STYLE_INPUT, "Снятие со счёта", text, "Выбрать", "Отмена");
}

static stock Bank_OpenPut(playerid)
{
	new text[64];
	format(text, sizeof(text), "Баланс счёта: %i$\nВведите нужную вам сумму", g_PlayerInfo[playerid][pBank]);
	return Dialog_Open(playerid, Dialog:BankPut, DIALOG_STYLE_INPUT, "Положить на счёт", text, "Выбрать", "Отмена");
}

static stock Bank_OpenConverter(playerid)
{
	new text[122];
	format(text, sizeof(text), "Перевести рубли на доллары?\n\nБаланс: %i Руб\n\nКурс:\n1 Руб - %i$\n", g_PlayerInfo[playerid][pDonateMoney], g_DonateRate);
	return Dialog_Open(playerid, Dialog:DonateConvert, DIALOG_STYLE_INPUT, "Конвертер", text, "Выбрать", "Отмена");
}

static stock Bank_OpenPhone(playerid)
{
	new text[98];
	format(text, sizeof(text), "На счету телефона: %i$\nВведите сумму, которую вы хотите положить на телефон", g_PlayerInfo[playerid][pMobile]);
	return Dialog_Open(playerid, Dialog:PayPhone, DIALOG_STYLE_INPUT, "RakNet Telecom", text, "Выбрать", "Отмена");
}

static stock Bank_OpenInfo(playerid)
{
	new text[110];
	format(text, sizeof(text), "- Имя: %s\n- Счёт в банке: %i$\n- Рубли: %i Руб", g_PlayerInfo[playerid][pName], g_PlayerInfo[playerid][pBank], g_PlayerInfo[playerid][pDonateMoney]);
	return Dialog_Open(playerid, Dialog:BankInfo, DIALOG_STYLE_LIST, "Информация", text, "Отмена", "Выйти");
}

// ------------------------------ operations ------------------------------

static stock Bank_ShowReceipt(playerid, const text[], amount)
{
	SendClientMessage(playerid, COLOR_WARNING, "----======= [ БАНК SA ] =======----");
	SendClientMessage(playerid, COLOR_WHITE, "%s: %i$", text, amount);
	SendClientMessage(playerid, COLOR_WHITE, "Новый баланс: %i$", g_PlayerInfo[playerid][pBank]);
	SendClientMessage(playerid, COLOR_WARNING, "----=========================----");
}

// The money that came from the auction while the player was away
static stock Bank_TakeAuction(playerid)
{
	if(g_Unix < g_FloodTickMYSQL[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы недавно использовали эту функцию, попробуйте позже");
	g_FloodTickMYSQL[playerid] = g_Unix + 10;

	new query[128];
	format(query, sizeof(query), "SELECT sum(c_cash) as cnt FROM `cash_back` WHERE `c_member_id` = '%d'", g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "CashBack", "iii", g_PlayerInfo[playerid][pID], playerid, _:Session_Get(playerid));
	return 1;
}

// The money left from the property that was taken away: 0 - house, 1 - business, 2 - fuel station
static stock Bank_TakeSeized(playerid, index, const text[])
{
	if(g_PlayerInfo[playerid][pSellMessage][index] <= 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Счёт пуст");
	GivePlayerMoney_J(playerid, g_PlayerInfo[playerid][pSellMessage][index]);
	g_PlayerInfo[playerid][pSellMessage][index] = 0;

	new query[72];
	format(query, sizeof(query), "UPDATE members SET SellMesage%i=0 WHERE member_id=%i", index, g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "%s", text);
}

static stock Bank_OnCommonRow(playerid, row)
{
	switch(row)
	{
		case BANK_TAKE: Bank_OpenTake(playerid);
		case BANK_PUT: Bank_OpenPut(playerid);
		case BANK_AUCTION: Bank_TakeAuction(playerid);
		case BANK_CONVERTER:
		{
			if(g_PlayerInfo[playerid][pDonateMoney] > 0) return Bank_OpenConverter(playerid);
			SendClientMessage(playerid, COLOR_WARNING, "[!] На вашем счету нет денег для перевода");
			Bank_OpenMenu(playerid);
		}
		case BANK_DONATE_CITY: Dialog_Open(playerid, Dialog:BankDonateCity, DIALOG_STYLE_LIST, "Банковские услуги", "город Лос Сантос\nгород Сан Фиерро\nгород Лас Вентурас", "Выбрать", "Отмена");
		case BANK_PHONE: Bank_OpenPhone(playerid);
	}
	return 1;
}

// ------------------------------ dialogs ------------------------------

DialogResponse:DonateConvert(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	new amount = strval(inputtext);
	if(amount > g_PlayerInfo[playerid][pDonateMoney] || amount <= 0)
	{
		Bank_OpenConverter(playerid);
		return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Неверная сумма, повторите попытку");
	}
	g_PlayerInfo[playerid][pDonateMoney] -= amount;
	GivePlayerMoneyBANK_J(playerid, amount * g_DonateRate);
	mysql_player_update_int(playerid, "DonateMREAL", g_PlayerInfo[playerid][pDonateMoney]);
	Bank_ShowReceipt(playerid, "Вы положили на счёт", amount * g_DonateRate);
	return 1;
}

DialogResponse:PayTerminal(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	g_AtmId[playerid] = 1;
	switch(listitem)
	{
		case ATM_INFO: Bank_OpenInfo(playerid);
		case ATM_ADVERT: Dialog_Open(playerid, Dialog:AdText, DIALOG_STYLE_INPUT, "Подача объявления: SA NEWS", "      Введите ваше объявление      ", "Выбрать", "Отмена");
		default: Bank_OnCommonRow(playerid, listitem);
	}
	return 1;
}

DialogResponse:BankMenu(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	g_AtmId[playerid] = 0;
	switch(listitem)
	{
		case BANK_HOUSE_TAX: House_OpenTax(playerid);
		case BANK_BUSINESS_TAX: Business_OpenTax(playerid);
		case BANK_FUEL_TAX: FuelStation_OpenTax(playerid);
		case BANK_SEIZED_HOUSE: Bank_TakeSeized(playerid, 0, "Вы сняли деньги за изъятый дом");
		case BANK_SEIZED_BUSINESS: Bank_TakeSeized(playerid, 1, "Вы сняли деньги за изъятый бизнес");
		case BANK_SEIZED_FUEL: Bank_TakeSeized(playerid, 2, "Вы сняли деньги за изъятую автозаправку");
		case BANK_INFO: Bank_OpenInfo(playerid);
		default: Bank_OnCommonRow(playerid, listitem);
	}
	return 1;
}

DialogResponse:PayPhone(playerid, response, listitem, inputtext[])
{
	if(!response) return Bank_OpenMenu(playerid);
	if(!strlen(inputtext)) return Bank_OpenPhone(playerid);

	new amount = strval(inputtext);
	if(g_PlayerInfo[playerid][pRCash] < amount) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "У вас нет столько денег");
	if(!(1 <= amount <= 5000))
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Минимальная сумма - 1, максимальная - 5000");
		return Bank_OpenPhone(playerid);
	}
	if(g_PlayerInfo[playerid][pMobile] > 5000) return SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Баланс более 5000$ платёж не возможен");

	GivePlayerMoney_J(playerid, -amount);
	GivePlayerMoneyPHONE_J(playerid, amount);
	SendClientMessage(playerid, COLOR_WHITE, "- Сумма к оплате %i$", amount);
	SendClientMessage(playerid, COLOR_WHITE, "- Запрос принят, ожидайте поступления денежных средств");
	SendClientMessage(playerid, COLOR_NEON_STAGE_2, "SMS: Баланс пополнен на сумму %i$. Отправитель: RakNet Telecom", amount);
	mysql_player_update_int(playerid, "Mobile", g_PlayerInfo[playerid][pMobile]);
	SetPlayerChatBubble(playerid, "кладёт на счёт телефона", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}

DialogResponse:BankDonateCity(playerid, response, listitem, inputtext[])
{
	if(!response) return Bank_OpenMenu(playerid);
	SetPVarInt(playerid, "BankListItem", listitem);
	return Dialog_Open(playerid, Dialog:BankDonate, DIALOG_STYLE_INPUT, "Пожертвование", "Вы уверены, что хотите пожертвовать городу ваши деньги?\nВведите сумму для пожертвования", "Выбрать", "Отмена");
}

DialogResponse:BankDonate(playerid, response, listitem, inputtext[])
{
	if(!response) return Bank_OpenMenu(playerid);
	new amount = strval(inputtext);
	if(!(0 <= amount <= 9999999))
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Неверная сумма");
		return Bank_OpenMenu(playerid);
	}
	if(g_PlayerInfo[playerid][pRCash] < amount)
	{
		SendClientMessage(playerid, COLOR_NEON_STAGE_3, "У вас нет столько денег");
		return Bank_OpenMenu(playerid);
	}
	GivePlayerMoney_J(playerid, -amount);

	new city = GetPVarInt(playerid, "BankListItem");
	g_FactionInfo[city + 1][fTreasury] += amount / 2; // the city halls are the factions 1-3
	g_CityIncome[city] += amount / 2;
	SetPlayerChatBubble(playerid, "пожертвовал городу деньги", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}

DialogResponse:BankPut(playerid, response, listitem, inputtext[])
{
	if(!response) return Bank_OpenMenu(playerid);
	if(!strlen(inputtext)) return Bank_OpenPut(playerid);

	new amount = strval(inputtext);
	if(g_PlayerInfo[playerid][pRCash] < amount) return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");
	if(!(1 <= amount <= 1000000)) return SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 1 000 000$");

	GivePlayerMoney_J(playerid, -amount);
	GivePlayerMoneyBANK_J(playerid, amount);
	Bank_ShowReceipt(playerid, "Вы положили на счёт", amount);
	SetPlayerChatBubble(playerid, "положил деньги в банк", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}

DialogResponse:BankInfo(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	return Bank_OpenMenu(playerid);
}

DialogResponse:BankTake(playerid, response, listitem, inputtext[])
{
	if(!response) return Bank_OpenMenu(playerid);
	if(!strlen(inputtext)) return Bank_OpenTake(playerid);

	new amount = strval(inputtext);
	if(g_PlayerInfo[playerid][pBank] < amount) return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");
	if(!(1 <= amount <= 1000000)) return SendClientMessage(playerid, COLOR_WARNING, "Нельзя снять более 1 000 000");

	GivePlayerMoney_J(playerid, amount);
	GivePlayerMoneyBANK_J(playerid, -amount);
	Bank_ShowReceipt(playerid, "Снято со счёта", amount);
	SetPlayerChatBubble(playerid, "снял деньги с банка", COLOR_PURPLE, RADIUS_TAG, 10000);
	return 1;
}
