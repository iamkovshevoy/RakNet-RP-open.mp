#if defined _world_checkpoints_included
	#endinput
#endif
#define _world_checkpoints_included

#include <YSI_Coding\y_hooks>

// Red markers: the places of work on foot, the desks inside of buildings, the points of a route.

// Asks to press a random key, the presses are counted in player_keys.inc
static stock Checkpoint_AskKey(playerid)
{
	if(Job_IsStockEmpty(playerid)) return;
	if(g_PlayerEnterCheck[playerid] == 1) return; // already asked

	g_PlayerEnterCheck[playerid] = 1;
	g_PlayerJobCount[playerid] = 0;
	g_PlayerJobKey[playerid] = random(2) + 1;
	switch(g_PlayerJobKey[playerid])
	{
		case 1: GameTextForPlayer(playerid, "~w~Press ~r~~k~~CONVERSATION_NO~", 5000, 3);
		case 2: GameTextForPlayer(playerid, "~w~Press ~y~~k~~CONVERSATION_YES~", 5000, 3);
	}
}

static stock Checkpoint_OfferTheory(playerid)
{
	if(g_PlayerInfo[playerid][pCarLic] == 1) SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть права категории B");
	else if(g_Practice[playerid] == 1) SendClientMessage(playerid, COLOR_WHITE, "Выходите во двор и садитесь в красный транспорт на парковке");
	else if(g_PlayerInfo[playerid][pRCash] < 50) SendClientMessage(playerid, COLOR_WHITE, "Для сдачи экзамена нужно 50$");
	else Dialog_Open(playerid, Dialog:TheoryStart, DIALOG_STYLE_MSGBOX, "Теория", "Цена сдачи, на права 50$\n\nТеория состоит из 7 вопросов\nПравильный вариант ответа только один\nВы можете допустить ошибку один раз", "Выбрать", "Отмена");
}

static stock Checkpoint_FinishQuest(playerid)
{
	Dialog_Message(playerid, "Старый друг",
	"Джимми:\n\n\
	Привет\n\
	Мне сообщили что ты уже добрался\n\
	Только не вламывайся в охраняемую территорию, иначе схватишь пулю\n\n\
	Найди кого нибудь и сообщи что ты пришёл от меня думаю они поймут",
	"Хорошо");
	Jimmy_SaveStage(playerid, 8);
}

static stock Checkpoint_ReachMarker(playerid)
{
	if(g_WantedMission[playerid] != -1)
	{
		GPS_OFF(playerid);
		g_WantedMission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Он где то рядом, найдите его");
		return;
	}
	PlayAudioStreamForPlayer(playerid, "http://raknet.ru/sound/gps.wav", 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы достигли места назначения");
	GPS_OFF(playerid);
	if(g_PlayerInfo[playerid][pQuestStage] == 7) Checkpoint_FinishQuest(playerid);
}

hook OnPlayerEnterCheckpoint(playerid)
{
	if(Job_IsOnFoot(playerid) && !IsPlayerInAnyVehicle(playerid)) Checkpoint_AskKey(playerid);
	else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1490.2899, 1305.8259, 1093.2964))
	{
		Dialog_Open(playerid, Dialog:JobApply, DIALOG_STYLE_MSGBOX, "Устройство на работу", "Посмотреть список доступных работ?", "Да", "Нет");
	}
	else if(IsPlayerInRangeOfPoint(playerid, 1.5, 238.9918, 79.9560, 1005.0391) || IsPlayerInRangeOfPoint(playerid, 1.5, 235.4622, 165.7468, 1003.0300))
	{
		Dialog_Open(playerid, Dialog:LicenseBuy, DIALOG_STYLE_MSGBOX, "Покупка лицензии", "Хотите купить лицензию\nНа ношение оружия?\nЦена: 10000$", "ОК", "Отмена");
	}
	else if(IsPlayerInRangeOfPoint(playerid, 1.0, -2026.8046, -114.3426, 1035.1719)) Checkpoint_OfferTheory(playerid);
	return 1;
}

hook OnPlayerLeaveCheckpoint(playerid)
{
	if(Job_IsOnFoot(playerid)) g_PlayerEnterCheck[playerid] = g_PlayerJobCount[playerid] = g_PlayerJobKey[playerid] = 0;
	return 1;
}

hook OnPlayerEnterRaceCheckpoint(playerid)
{
	if(GPS_IsOn(playerid)) Checkpoint_ReachMarker(playerid);
	else if(g_TransportDuty[playerid] == 2) Bus_OnRaceCheckpoint(playerid);
	else if(g_PracticeCheckPoint[playerid] > 0) School_OnRaceCheckpoint(playerid);
	return 1;
}
