#if defined _house_house_dialogs_included
	#endinput
#endif
#define _house_house_dialogs_included

const HOUSE_GUIDE = 549; // the second part is the next item

DialogResponse:HangarBuy(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;
	else
	{
		if(g_player_info[playerid][pi_hangar] < 48)
		{
			if(g_player_info[playerid][pi_cash] < 100000)
				return SendClientMessage(playerid, COLOR_WARNING, "У вас нет столько денег");


			g_player_info[playerid][pi_hangar] += 1;
			SendClientMessage(playerid, COLOR_INFO, "[Аэропорт] Вместимость ангара увеличена");

			new member_query[85];

			format(
				member_query,
				sizeof member_query,
				"UPDATE `"TBL_MEMBERS"` SET `BanTime` = '%i' WHERE `member_id` = '%i'",
				g_player_info[playerid][pi_hangar],
				g_player_info[playerid][pi_id]
			);
			mysql_tquery(g_sql, member_query, "", "");

			MoneyGiveCash(playerid, -100000);


			return 1;
		}
	}

	return SendClientMessage(playerid, COLOR_INFO, "[Аэропорт] Вместимость увеличена до максимума");
}


static stock HouseBuyFromState(playerid, h)
{
	// somebody could buy it while the dialog was open
	if(g_house_info[h][hi_owned] > -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Дом не продаётся");


	if(g_player_info[playerid][pi_cash] < g_house_info[h][hi_value])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");


	g_player_info[playerid][pi_house] = h;
	g_house_info[h][hi_owned] = g_player_info[playerid][pi_id];
	g_house_info[h][hi_cash] = g_house_info[h][hi_takings]; // the first tax is paid, the owner has a day to put more
	MoneyGiveCash(playerid, -g_house_info[h][hi_value]);
	UpdateHouse(h);

	new query[125];

	format(
		query,
		sizeof query,
		"UPDATE `"TBL_HOUSE"` SET `Owned` = '%i', `Lock` = '%i', `hCash` = '%i' WHERE `ID` = '%i'",
		g_house_info[h][hi_owned],
		g_house_info[h][hi_lock],
		g_house_info[h][hi_cash],
		g_house_info[h][hi_id]
	);
	mysql_tquery(g_sql, query, "", "");

	SetPlayerVirtualWorldEx(playerid, h);
	SetPlayerPosEx(playerid, g_house_info[h][hi_exitx], g_house_info[h][hi_exity], g_house_info[h][hi_exitz]);
	SetPlayerInteriorEx(playerid, g_house_info[h][hi_interior]);
	SendClientMessage(playerid, COLOR_SUCCESS, "Поздравляем с приобретением дома");
	SendClientMessage(playerid, COLOR_WARNING, "[!] Налог на дом: %i$ в день, первый день оплачен", g_house_info[h][hi_takings]);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Пополняйте счёт дома в банке: если денег не хватит на налог, дом конфискуют");
	SendClientMessage(playerid, COLOR_SUCCESS, "Доступна новая команда: /hm");
	InventoryGiveGuide(playerid, HOUSE_GUIDE);


	return 1;
}


DialogResponse:HouseForSale(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(g_player_info[playerid][pi_house] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть дом, сначала продайте его");


	new const area = g_player_area_id[playerid];

	return area != -1 && g_area_type[area] == AREA_TYPE_HOUSE_ENTRANCE ? HouseBuyFromState(playerid, g_area_id[area]) : 1;
}


// The house goes from one player to another for this price
static stock HouseTransfer(houseid, seller, buyer, price)
{
	HidePlayerInventory(seller);
	HidePlayerInventory(buyer);

	g_house_info[houseid][hi_owned] = g_player_info[buyer][pi_id];
	g_player_info[seller][pi_house] = -1;
	g_player_info[buyer][pi_house] = houseid;
	SaveHouseAll(houseid);
	VehiclePutAway(seller);
	MoneyGiveCash(buyer, -price);
	MoneyGiveCash(seller, price);

	SendClientMessage(seller, COLOR_SUCCESS, "- Дом продан за %i$", price);
	SendClientMessage(buyer, COLOR_SUCCESS, "Поздравляем с приобретением дома");
	SendClientMessage(buyer, COLOR_SUCCESS, "Доступна новая команда: /hm");
	InventoryGiveGuide(buyer, HOUSE_GUIDE);
}


DialogResponse:HouseBuy(playerid, response, listitem, inputtext[])
{
	new const
		seller = DialogGetPartner(playerid),
		houseid = g_house_sell_id[playerid],
		price = g_house_sell_price[playerid];

	if(!response)
	{
		if(seller != INVALID_PLAYER_ID)
			SendClientMessage(seller, COLOR_SUCCESS, "%s отказался от покупки дома", g_player_info[playerid][pi_name]);

		return 1;
	}


	if(seller == INVALID_PLAYER_ID)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");


	if(g_player_info[playerid][pi_cash] < price)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");


	if(g_player_info[playerid][pi_house] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть дом");


	// The seller may have sold it and even bought another one while the dialog was open
	if(houseid != g_player_info[seller][pi_house] || g_house_info[houseid][hi_owned] != g_player_info[seller][pi_id])
	{
		SendClientMessage(seller, COLOR_WARNING, "[!] Это не ваш дом");

		return SendClientMessage(playerid, COLOR_WARNING, "[!] Дом уже не принадлежит ему");
	}


	HouseTransfer(houseid, seller, playerid, price);


	return 1;
}


DialogResponse:HouseSell(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;

	else if(g_player_info[playerid][pi_house] != -1)
	{
		new h = g_player_info[playerid][pi_house];

		g_player_info[playerid][pi_house] = g_house_info[h][hi_owned] = -1;

		new account = g_house_info[h][hi_cash]; // the money for the tax goes back to the owner

		g_house_info[h][hi_cash] = 0;
		MoneyGiveCash(playerid, g_house_info[h][hi_value] / 2 + account);

		VehiclePutAway(playerid);
		SaveHouseAll(h);

		new account_query[66];

		format(account_query, sizeof account_query, "UPDATE `"TBL_HOUSE"` SET `hCash` = '0' WHERE `ID` = '%i'", g_house_info[h][hi_id]);
		mysql_tquery(g_sql, account_query, "", "");

		UpdateHouse(h);

		new earn_text[30];

		format(earn_text, sizeof earn_text, "- Дом продан за %i$", g_house_info[h][hi_value] / 2);
		SendClientMessage(playerid, COLOR_SUCCESS, "%s", earn_text);

		if(account > 0)
			SendClientMessage(playerid, COLOR_SUCCESS, "- Со счёта дома возвращено %i$", account);


		SendClientMessage(playerid, COLOR_DANGER, "Дом был продан, вы не можете больше находиться тут, покиньте дом");


		return 1;
	}

	else
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш дом");
}


static stock HouseGoToGarage(playerid, house)
{
	SetPlayerVirtualWorldEx(playerid, house);
	SetPlayerPosEx(playerid, g_house_info[house][hi_garage_enter][0], g_house_info[house][hi_garage_enter][1], g_house_info[house][hi_garage_enter][2]);
	SetPlayerInteriorEx(playerid, g_house_info[house][hi_interior]);
}


static stock HouseAskSell(playerid)
{
	if(g_player_info[playerid][pi_house] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");

	if(HouseHasItems(g_player_info[playerid][pi_house]))
		SendClientMessage(playerid, COLOR_WARNING, "[!] На складе дома есть вещи: заберите их до продажи, они останутся в доме");


	return Dialog_Open(
		playerid,
		Dialog:HouseSell,
		DIALOG_STYLE_MSGBOX,
		"Продажа дома",
		"Вы действительно хотите продать свой дом?\nВы не сможете ездить на личном транспорте\nдо приобретения нового дома\nВам вернётся половина стоимости дома и деньги с его счёта",
		"Выбрать",
		"Отмена"
	);
}


// The four menus of /hm: of the owner and of a guest, with a garage and without it
DialogResponse:HouseOwnerGarage(playerid, response, listitem, inputtext[])
{
	new const house = HouseFindMenu(playerid);

	if(!response)
		return 1;


	if(house == -1)
		return 1;


	switch(listitem)
	{
		case 0:
			callcmd::hlock(playerid);

		case 1:
			HouseGoToGarage(playerid, house);

		case 2:
			WashStart(playerid);

		case 3:
			HouseAskSell(playerid);
	}


	return 1;
}


DialogResponse:HouseOwner(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(HouseFindMenu(playerid) == -1)
		return 1;


	switch(listitem)
	{
		case 0:
			callcmd::hlock(playerid);

		case 1:
			WashStart(playerid);

		case 2:
			HouseAskSell(playerid);
	}


	return 1;
}


DialogResponse:HouseGuestGarage(playerid, response, listitem, inputtext[])
{
	new const house = HouseFindMenu(playerid);

	if(!response)
		return 1;


	if(house == -1)
		return 1;


	switch(listitem)
	{
		case 0:
			HouseGoToGarage(playerid, house);

		case 1:
			WashStart(playerid);
	}


	return 1;
}


DialogResponse:HouseGuest(playerid, response, listitem, inputtext[])
{
	if(response && listitem == 0 && HouseFindMenu(playerid) != -1)
		WashStart(playerid);

	return 1;
}


stock HouseOpenTax(playerid)
{
	new
		house = g_player_info[playerid][pi_house],
		text[239];

	if(house == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");


	format(
		text,
		sizeof text,
		"На счету дома: %i$\nНалог на дом: %i$\nНалог взимается каждый день.\nЕсли домашний счёт пуст, то дом конфискуется\nВведите сумму, которую вы хотите положить на счёт дома",
		g_house_info[house][hi_cash],
		g_house_info[house][hi_takings]
	);


	return Dialog_Open(playerid, Dialog:HouseTax, DIALOG_STYLE_INPUT, "Уплата налогов", text, "Выбрать", "Отмена");
}


DialogResponse:HouseTax(playerid, response, listitem, inputtext[])
{
	if(g_player_info[playerid][pi_house] == -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш дом");


	if(!response)
		return 1;


	new
		money,
		string2[239];

	if(sscanf(inputtext, "i", money))
		return HouseOpenTax(playerid);

	else if(g_player_info[playerid][pi_cash] < money)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас недостаточно наличных");

	else if(money < 1 || money > 100000)
		return HouseOpenTax(playerid);

	else if(g_house_info[g_player_info[playerid][pi_house]][hi_cash] + money > 100000)
		return SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 100 000$");


	MoneyGiveCash(playerid, -money);
	g_house_info[g_player_info[playerid][pi_house]][hi_cash] += money;
	format(string2, sizeof string2, "Вы положили на счёт дома %i$", money);
	SendClientMessage(playerid, COLOR_INFO, "%s", string2);

	new buffer_text[124];

	format(
		buffer_text,
		sizeof buffer_text,
		"UPDATE `"TBL_HOUSE"` SET `hCash` = '%i' WHERE `ID` = '%i'",
		g_house_info[g_player_info[playerid][pi_house]][hi_cash],
		g_house_info[g_player_info[playerid][pi_house]][hi_id]
	);
	mysql_tquery(g_sql, buffer_text, "", "");
	SetPlayerChatBubble(playerid, "кладёт на счёт дома", COLOR_PURPLE, RADIUS_TAG, 10000);


	return 1;
}
