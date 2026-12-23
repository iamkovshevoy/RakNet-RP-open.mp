#if defined _house_house_dialogs_included
	#endinput
#endif
#define _house_house_dialogs_included

const HOUSE_GUIDE = 549; // the second part is the next item

DialogResponse:HangarBuy(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	else
	{
		if(g_PlayerInfo[playerid][pHangar] < 48)
		{
			if(g_PlayerInfo[playerid][pRCash] < 100000) return SendClientMessage(playerid, COLOR_WARNING,"У вас нет столько денег");
			
			g_PlayerInfo[playerid][pHangar] += 1;
			SendClientMessage(playerid,COLOR_NEON_STAGE_4, "[Аэропорт] Вместимость ангара увеличено");
			
			new memberQuery[71];
			format(memberQuery, sizeof(memberQuery),"UPDATE members SET BanTime=%i WHERE member_id=%i",g_PlayerInfo[playerid][pHangar],g_PlayerInfo[playerid][pID]);
			mysql_tquery(g_SQL,memberQuery, "", "");
			
			GivePlayerMoney_J(playerid, -100000);
			return 1;
		}
	}
	return SendClientMessage(playerid,COLOR_NEON_STAGE_4, "[Аэропорт] Вместимость увеличена до максимума");
}

const HOUSE_START_CASH = 100;

static stock House_BuyFromState(playerid, h)
{
	// somebody could buy it while the dialog was open
	if(g_HouseInfo[h][hOwned] > -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Дом не продается");
	if(g_PlayerInfo[playerid][pRCash] < g_HouseInfo[h][hValue]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Недостаточно денег для покупки");

	g_PlayerInfo[playerid][pHouse1] = h;
	g_HouseInfo[h][hOwned] = g_PlayerInfo[playerid][pID];
	g_HouseInfo[h][hCash] = HOUSE_START_CASH;
	GivePlayerMoney_J(playerid, -g_HouseInfo[h][hValue]);
	UpdateHouse(h);

	new query[91];
	format(query, sizeof(query), "UPDATE house SET Owned=%i,`Lock`=%i,hCash=%i WHERE ID=%i", g_HouseInfo[h][hOwned], g_HouseInfo[h][hLock], g_HouseInfo[h][hCash], g_HouseInfo[h][hID]);
	mysql_tquery(g_SQL, query, "", "");

	SetPlayerVirtualWorld_R(playerid, h);
	SetPlayerPos_R(playerid, g_HouseInfo[h][hExitx], g_HouseInfo[h][hExity], g_HouseInfo[h][hExitz]);
	SetPlayerInterior_R(playerid, g_HouseInfo[h][hInt]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Поздравляем с приобретением дома");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Доступна новая команда: /hm");
	Inventory_GiveGuide(playerid, HOUSE_GUIDE);
	return 1;
}

DialogResponse:HouseForSale(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	if(g_PlayerInfo[playerid][pHouse1] != -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть дом, сначала продайте его");

	new const area = g_PlayerAreaID[playerid];
	return area != -1 && g_AreaType[area] == D_GUN_AREA_TYPE_7 ? House_BuyFromState(playerid, g_AreaId[area]) : 1;
}

// The house goes from one player to another for this price
static stock House_Transfer(houseid, seller, buyer, price)
{
	HidePlayerInventory(seller);
	HidePlayerInventory(buyer);

	g_HouseInfo[houseid][hOwned] = g_PlayerInfo[buyer][pID];
	g_PlayerInfo[seller][pHouse1] = -1;
	g_PlayerInfo[buyer][pHouse1] = houseid;
	SaveHouseAll(houseid);
	Vehicle_PutAway(seller);
	GivePlayerMoney_J(buyer, -price);
	GivePlayerMoney_J(seller, price);

	SendClientMessage(seller, COLOR_NEON_STAGE_1, "- Дом продан за %i$", price);
	SendClientMessage(buyer, COLOR_NEON_STAGE_1, "Поздравляем с приобретением дома");
	SendClientMessage(buyer, COLOR_NEON_STAGE_1, "Доступна новая команда: /hm");
	Inventory_GiveGuide(buyer, HOUSE_GUIDE);
}

DialogResponse:HouseBuy(playerid, response, listitem, inputtext[])
{
	new const seller = Dialog_GetPartner(playerid), houseid = g_HouseSellId[playerid], price = g_HouseSellPrice[playerid];
	if(!response)
	{
		if(seller != INVALID_PLAYER_ID) SendClientMessage(seller, COLOR_NEON_STAGE_1, "%s отказался от покупки дома", g_PlayerInfo[playerid][pName]);
		return 1;
	}
	if(seller == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок уже вышел с сервера");
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег с собой");
	if(g_PlayerInfo[playerid][pHouse1] != -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть дом");

	// The seller may have sold it and even bought another one while the dialog was open
	if(houseid != g_PlayerInfo[seller][pHouse1] || g_HouseInfo[houseid][hOwned] != g_PlayerInfo[seller][pID])
	{
		SendClientMessage(seller, COLOR_WARNING, "[!] Это не ваш дом");
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Дом уже не принадлежит ему");
	}
	House_Transfer(houseid, seller, playerid, price);
	return 1;
}

DialogResponse:HouseSell(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	else if(g_PlayerInfo[playerid][pHouse1] != -1)
	{
		new h = g_PlayerInfo[playerid][pHouse1];
		g_PlayerInfo[playerid][pHouse1] = g_HouseInfo[h][hOwned] = -1;

		new account = g_HouseInfo[h][hCash]; // the money for the tax goes back to the owner
		g_HouseInfo[h][hCash] = 0;
		GivePlayerMoney_J(playerid, g_HouseInfo[h][hValue]/2 + account);
		
		Vehicle_PutAway(playerid);
		SaveHouseAll(h);

		new accountQuery[52];
		format(accountQuery, sizeof(accountQuery), "UPDATE house SET hCash=0 WHERE ID=%i", g_HouseInfo[h][hID]);
		mysql_tquery(g_SQL, accountQuery, "", "");

		UpdateHouse(h);
		
		new earnText[30];
		format(earnText, sizeof(earnText),"- Дом продан за %i$", g_HouseInfo[h][hValue]/2);
		SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s", earnText);
		if(account > 0) SendClientMessage(playerid, COLOR_NEON_STAGE_1, "- Со счёта дома возвращено %i$", account);
		SendClientMessage(playerid, COLOR_NEON_STAGE_3,"Дом был продан, вы не можете больше находиться тут, покиньте дом");
		return 1;
	}
	else return SendClientMessage(playerid, COLOR_WARNING,"[!] Это не ваш дом");
}

static stock House_GoToGarage(playerid, house)
{
	SetPlayerVirtualWorld_R(playerid, house);
	SetPlayerPos_R(playerid, g_HouseInfo[house][hGarageEnter][0], g_HouseInfo[house][hGarageEnter][1], g_HouseInfo[house][hGarageEnter][2]);
	SetPlayerInterior_R(playerid, g_HouseInfo[house][hInt]);
}

static stock House_AskSell(playerid)
{
	if(g_PlayerInfo[playerid][pHouse1] == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет дома");
	return Dialog_Open(playerid, Dialog:HouseSell, DIALOG_STYLE_MSGBOX, "Продажа дома", "Вы действительно хотите продать свой дом?\nВы не сможете ездить на личном транспорте\nДо приобретения нового дома\nВам вернется половина стоимости дома и деньги с его счёта", "Выбрать", "Отмена");
}

// The four menus of /hm: of the owner and of a guest, with a garage and without it
DialogResponse:HouseOwnerGarage(playerid, response, listitem, inputtext[])
{
	new const house = House_FindMenu(playerid);
	if(!response || house == -1) return 1;
	switch(listitem)
	{
		case 0: callcmd::hlock(playerid);
		case 1: House_GoToGarage(playerid, house);
		case 2: start_wash(playerid);
		case 3: House_AskSell(playerid);
	}
	return 1;
}

DialogResponse:HouseOwner(playerid, response, listitem, inputtext[])
{
	if(!response || House_FindMenu(playerid) == -1) return 1;
	switch(listitem)
	{
		case 0: callcmd::hlock(playerid);
		case 1: start_wash(playerid);
		case 2: House_AskSell(playerid);
	}
	return 1;
}

DialogResponse:HouseGuestGarage(playerid, response, listitem, inputtext[])
{
	new const house = House_FindMenu(playerid);
	if(!response || house == -1) return 1;
	switch(listitem)
	{
		case 0: House_GoToGarage(playerid, house);
		case 1: start_wash(playerid);
	}
	return 1;
}

DialogResponse:HouseGuest(playerid, response, listitem, inputtext[])
{
	if(response && listitem == 0 && House_FindMenu(playerid) != -1) start_wash(playerid);
	return 1;
}

stock House_OpenTax(playerid)
{
	new house = g_PlayerInfo[playerid][pHouse1], text[239];
	if(house == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не имеете недвижимость");
	format(text, sizeof(text), "На счету дома: %i$\nНалог на дом: %i$\nНалог взимается каждый день,\nесли домашний счёт пуст, то дом конфискуется\nВведите сумму, которую вы хотите положить на счёт дома", g_HouseInfo[house][hCash], g_HouseInfo[house][hTakings]);
	return Dialog_Open(playerid, Dialog:HouseTax, DIALOG_STYLE_INPUT, "Уплата Налогов", text, "Выбрать", "Отмена");
}

DialogResponse:HouseTax(playerid, response, listitem, inputtext[])
{
	if(g_PlayerInfo[playerid][pHouse1] == -1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Это не ваш дом");
	if(!response) return 1;
	new money,string2[239];

	if(sscanf(inputtext,"i",money))
	{
		return House_OpenTax(playerid);
	}
	else if(g_PlayerInfo[playerid][pRCash] < money) return SendClientMessage(playerid,COLOR_WARNING,"[!] У вас недостаточно денег для покупки");
	else if(money < 1 || money > 100000)
	{
		return House_OpenTax(playerid);
	}
	else if(g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hCash]+money > 100000)  return SendClientMessage(playerid, COLOR_WARNING, "Нельзя положить больше 100 000$");

	GivePlayerMoney_J(playerid, -money);
	g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hCash] += money;
	format(string2, sizeof(string2),"Вы положили на счёт дома %i$",money);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "%s", string2);
	new bufferText[110];
	format(bufferText,sizeof(bufferText),"UPDATE house SET hCash=%i WHERE ID=%i",g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hCash],g_HouseInfo[g_PlayerInfo[playerid][pHouse1]][hID]);
	mysql_tquery(g_SQL, bufferText, "", "");
	SetPlayerChatBubble(playerid,"кладёт на счёт дома",COLOR_PURPLE,RADIUS_TAG,10000);
	return 1;
}
