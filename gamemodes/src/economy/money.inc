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

static stock Money_Show(playerid, item, money)
{
	ShowMessageTD(playerid, money > 0 ? "+" : "-", 1, item, money);
}

stock GivePlayerMoneyPHONE_J(playerid, money)
{
	Money_Show(playerid, MONEY_ITEM_PHONE, money);
	g_PlayerInfo[playerid][pMobile] += money;
	return 1;
}

stock GivePlayerMoneyBANK_J(playerid, money)
{
	Money_Show(playerid, MONEY_ITEM_BANK, money);
	g_PlayerInfo[playerid][pBank] += money;
	return 1;
}

// The first money is earned: Jimmy sends to the driving school, or to the army when there is a licence already
static stock Money_CheckQuest(playerid)
{
	if(g_PlayerInfo[playerid][pQuestStage] != 3 || g_PlayerInfo[playerid][pRCash] < JIMMY_SUM) return;

	switch(g_PlayerInfo[playerid][pCarLic])
	{
		case 0:
		{
			Dialog_Message(playerid, "Старый друг",
				"Джимми:\n\n\
				Привет\n\
				У меня возникли проблемы в Либерти Сити\n\n\
				Давай я по быстрому тебе объясню что делать дальше\n\
				Как я понимаю у тебя уже есть деньги?\n\
				Теперь отправляйся в Автошколу чтобы как все ездить на авто\n\
				Автошкола находится в Сан Фиерро\n\n\
				Удачи, мне нужно бежать, я перезвоню",
				"Хорошо");
			Jimmy_SaveStage(playerid, 4);
		}
		case 1:
		{
			Jimmy_OfferArmy(playerid, true);
			Jimmy_SaveStage(playerid, 5);
		}
	}
}

stock GivePlayerMoney_J(playerid, money)
{
	if(!g_PlayerInfo[playerid][pOnline]) return 1;

	Money_Show(playerid, MONEY_ITEM_CASH, money);
	PlayerPlaySound(playerid, 1150, 0.0, 0.0, 0.0);
	g_PlayerInfo[playerid][pRCash] = max(g_PlayerInfo[playerid][pRCash] + money, 0);
	Money_CheckQuest(playerid);
	if(money > MONEY_REPORT_SUM)
	{
		new message[75];
		format(message, sizeof(message), "%s [%i] | получил %i$", g_PlayerInfo[playerid][pName], playerid, money);
		AdminMessage(message, COLOR_NEON_STAGE_3);
	}
	ResetPlayerMoney(playerid);
	GivePlayerMoney(playerid, g_PlayerInfo[playerid][pRCash]);
	mysql_player_update_int(playerid, "Cash", g_PlayerInfo[playerid][pRCash]);
	return 1;
}
