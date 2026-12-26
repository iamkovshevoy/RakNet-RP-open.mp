#if defined _economy_money_included
	#endinput
#endif
#define _economy_money_included

// Changes of the money of a player: in cash, in the bank and on the phone.

const MONEY_ITEM_PHONE = 505;
const MONEY_ITEM_CASH = 593;
const MONEY_ITEM_BANK = 595;
const MONEY_REPORT_SUM = 1000000; // administrators see a bigger income
const JIMMY_SUM = 50; // with this sum Jimmy calls again

static stock MoneyShow(playerid, item, money)
{
	ShowMessageTd(playerid, money > 0 ? "+" : "-", 1, item, money);
}


stock MoneyGivePhone(playerid, money)
{
	MoneyShow(playerid, MONEY_ITEM_PHONE, money);
	g_player_info[playerid][pi_mobile] += money;
	AccountUpdateInt(playerid, "Mobile", g_player_info[playerid][pi_mobile]);

	return 1;
}


stock MoneyGiveBank(playerid, money)
{
	MoneyShow(playerid, MONEY_ITEM_BANK, money);
	g_player_info[playerid][pi_bank] += money;
	AccountUpdateInt(playerid, "Bank", g_player_info[playerid][pi_bank]); // at once, as the cash: a crash must not double the money

	return 1;
}


// The first money is earned: Jimmy sends to the driving school, or to the army when there is a licence already
static stock MoneyCheckQuest(playerid)
{
	if(g_player_info[playerid][pi_quest_stage] != 3)
		return;


	if(g_player_info[playerid][pi_cash] < JIMMY_SUM)
		return;


	switch(g_player_info[playerid][pi_car_lic])
	{
		case 0:
		{
			Dialog_Message(playerid, "Старый друг",
				"Джимми:\n\n\
				Привет\n\
				У меня возникли проблемы в Либерти-Сити\n\n\
				Давай я по-быстрому тебе объясню, что делать дальше\n\
				Как я понимаю, у тебя уже есть деньги?\n\
				Теперь отправляйся в автошколу, чтобы, как все, ездить на авто\n\
				Автошкола находится в Сан-Фиерро\n\n\
				Удачи, мне нужно бежать, я перезвоню",
				"Хорошо");
			JimmySaveStage(playerid, 4);
		}

		case 1:
		{
			JimmyOfferArmy(playerid, true);
			JimmySaveStage(playerid, 5);
		}
	}
}


stock MoneyGiveCash(playerid, money)
{
	if(g_player_info[playerid][pi_online] == 0)
		return 1;


	MoneyShow(playerid, MONEY_ITEM_CASH, money);
	PlayerPlaySound(playerid, 1150, 0.0, 0.0, 0.0);
	g_player_info[playerid][pi_cash] = max(g_player_info[playerid][pi_cash] + money, 0);
	MoneyCheckQuest(playerid);

	if(money > MONEY_REPORT_SUM)
	{
		new message[75];

		format(message, sizeof message, "%s [%i] | получил %i$", g_player_info[playerid][pi_name], playerid, money);
		AdminMessage(message, COLOR_DANGER);
	}


	ResetPlayerMoney(playerid);
	GivePlayerMoney(playerid, g_player_info[playerid][pi_cash]);
	AccountUpdateInt(playerid, "Cash", g_player_info[playerid][pi_cash]);


	return 1;
}
