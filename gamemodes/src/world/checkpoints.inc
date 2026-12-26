#if defined _world_checkpoints_included
	#endinput
#endif
#define _world_checkpoints_included

#include <YSI_Coding\y_hooks>

// Red markers: the places of work on foot, the desks inside of buildings, the points of a route.

// Asks to press a random key, the presses are counted in player_keys.inc
static stock CheckpointAskKey(playerid)
{
	if(JobIsStockEmpty(playerid))
		return;


	if(g_player_enter_check[playerid] == 1) // already asked
		return;


	g_player_enter_check[playerid] = 1;
	g_player_job_count[playerid] = 0;
	g_player_job_key[playerid] = random(2) + 1;

	switch(g_player_job_key[playerid])
	{
		case 1:
			GameTextForPlayer(playerid, "~w~Press ~r~~k~~CONVERSATION_NO~", 5000, 3);

		case 2:
			GameTextForPlayer(playerid, "~w~Press ~y~~k~~CONVERSATION_YES~", 5000, 3);
	}
}


static stock CheckpointOfferTheory(playerid)
{
	if(g_player_info[playerid][pi_car_lic] == 1)
		SendClientMessage(playerid, COLOR_WHITE, "У вас уже есть права категории B");

	else if(g_practice[playerid] == 1)
		SendClientMessage(playerid, COLOR_WHITE, "Выходите во двор и садитесь в красный транспорт на парковке");

	else if(g_player_info[playerid][pi_cash] < 50)
		SendClientMessage(playerid, COLOR_WHITE, "Для сдачи экзамена нужно 50$");

	else
	{
		Dialog_Open(
			playerid,
			Dialog:TheoryStart,
			DIALOG_STYLE_MSGBOX,
			"Теория",
			"Цена сдачи на права: 50$\n\nТеория состоит из 7 вопросов\nПравильный вариант ответа только один\nВы можете допустить ошибку один раз",
			"Выбрать",
			"Отмена"
		);
	}
}


static stock CheckpointFinishQuest(playerid)
{
	Dialog_Message(playerid, "Старый друг",
	"Джимми:\n\n\
	Привет\n\
	Мне сообщили, что ты уже добрался\n\
	Только не вламывайся на охраняемую территорию, иначе схватишь пулю\n\n\
	Найди кого-нибудь и сообщи, что ты пришёл от меня, думаю, они поймут",
	"Хорошо");
	JimmySaveStage(playerid, 8);
}


static stock CheckpointReachMarker(playerid)
{
	if(g_wanted_mission[playerid] != -1)
	{
		GpsStop(playerid);
		g_wanted_mission[playerid] = -1;
		SendClientMessage(playerid, COLOR_WARNING, "[!] Он где-то рядом, найдите его");

		return;
	}


	PlayAudioStreamForPlayer(playerid, "http://raknet.ru/sound/gps.wav", 0.0, 0.0, 0.0);
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы достигли места назначения");
	GpsStop(playerid);

	if(g_player_info[playerid][pi_quest_stage] == 7)
		CheckpointFinishQuest(playerid);
}


hook OnPlayerEnterCheckpoint(playerid)
{
	if(JobIsOnFoot(playerid) && !IsPlayerInAnyVehicle(playerid))
		CheckpointAskKey(playerid);

	else if(IsPlayerInRangeOfPoint(playerid, 1.5, 1490.2899, 1305.8259, 1093.2964))
		Dialog_Open(playerid, Dialog:JobApply, DIALOG_STYLE_MSGBOX, "Устройство на работу", "Посмотреть список доступных работ?", "Да", "Нет");

	else if(IsPlayerInRangeOfPoint(playerid, 1.5, 238.9918, 79.9560, 1005.0391) || IsPlayerInRangeOfPoint(playerid, 1.5, 235.4622, 165.7468, 1003.0300))
	{
		Dialog_Open(
			playerid,
			Dialog:LicenseBuy,
			DIALOG_STYLE_MSGBOX,
			"Покупка лицензии",
			"Хотите купить лицензию\nна ношение оружия?\nЦена: 10 000$",
			"ОК",
			"Отмена"
		);
	}

	else if(IsPlayerInRangeOfPoint(playerid, 1.0, -2026.8046, -114.3426, 1035.1719))
		CheckpointOfferTheory(playerid);

	return 1;
}


hook OnPlayerLeaveCheckpoint(playerid)
{
	if(JobIsOnFoot(playerid))
		g_player_enter_check[playerid] = g_player_job_count[playerid] = g_player_job_key[playerid] = 0;

	return 1;
}


hook OnPlayerEnterRaceCheckpoint(playerid)
{
	if(GpsIsOn(playerid))
		CheckpointReachMarker(playerid);

	else if(g_transport_duty[playerid] == 2)
		BusOnRaceCheckpoint(playerid);

	else if(g_practice_check_point[playerid] > 0)
		SchoolOnRaceCheckpoint(playerid);

	return 1;
}
