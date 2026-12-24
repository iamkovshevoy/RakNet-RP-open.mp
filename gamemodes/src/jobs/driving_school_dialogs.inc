#if defined _jobs_driving_school_dialogs_included
	#endinput
#endif
#define _jobs_driving_school_dialogs_included

const LEN_QUESTION = 48;
const LEN_QUESTION_ANSWERS = 64;

DialogResponse:Tutorial(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		LessonShowNext(playerid);

		return 1;
	}


	if(g_tut_state[playerid] > LESSON_SPEEDOMETER)
		LessonToggleSpeedometer(playerid, false);


	LessonFinish(playerid);


	return 1;
}


// new listitems[] = "Цены на колонках\nЦена за покупку бензина";
DialogResponse:PracticeStart(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	GpsStop(playerid);
	SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, -2070.5840, -92.6262, 34.9329, 0.0, 0.0, 0.0, 5.0);
	g_practice_check_point[playerid] = 1;


	return 1;
}


DialogResponse:PracticeCancel(playerid, response, listitem, inputtext[])
{
	if(response)
		PracticeAbort(playerid);

	return 1;
}


DialogResponse:LicenseBuy(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;
	else
	{
		if(g_player_info[playerid][pi_cash] > 10000)
		{
			if(g_player_info[playerid][pi_weapon_wipe] == 1)
				return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть лицензия");


			MoneyGiveCash(playerid, -10000);
			g_player_info[playerid][pi_weapon_wipe] = 1;

			new buffer_text[99];

			format(buffer_text, sizeof buffer_text, "UPDATE `"TBL_MEMBERS"` SET `WeaponWipe` = '%i' WHERE `member_id` = '%i'",
				g_player_info[playerid][pi_weapon_wipe],
				g_player_info[playerid][pi_id]);
			mysql_tquery(g_sql, buffer_text, "", "");
			SendClientMessage(playerid, COLOR_SUCCESS, "[!] Поздравляем теперь вам доступны оружейные магазины!");
		}
		else
			return SendClientMessage(playerid, COLOR_WARNING, "[!] На счету не достаточно денег");
	}

	return 1;
}


// The questions of the theory. The answers are divided by \n, tq_right is the number of the right one from 0.
static enum E_THEORY_QUESTION
{
	tq_text[LEN_QUESTION],
	tq_answers[LEN_QUESTION_ANSWERS],
	tq_right
}

static const THEORY_QUESTIONS[][E_THEORY_QUESTION] =
{
	{"Максимальная скорость в городе?", "60 Км/ч\n80 Км/ч\n70 Км/ч", 0},
	{"Максимальная скорость вне города?", "90 Км/ч\n100 Км/ч\n110 Км/ч", 0},
	{"Максимальная скорость на магистралях?", "100 Км/ч\n110 Км/ч\n150 Км/ч", 1},
	{"Как завести двигатель?", "Клавиша NUM 2\nКлавиша NUM 6\nКлавиша NUM 8", 0},
	{"Как включить фары?", "Клавиша NUM 6\nКлавиша NUM 4\nКлавиша NUM 8", 2},
	{"Как включить контроль скорости?", "Клавиша NUM 8\nКлавиша NUM 6\nКлавиша NUM 2", 1},
	{"Как закрыть двери транспорта?", "Клавиша NUM 8\nКлавиша NUM 4\nКлавиша NUM 2", 1}
};

const THEORY_MAX_ERRORS = 1;

static g_theory_question[MAX_PLAYERS];

static stock TheoryAsk(playerid, question)
{
	new caption[56];

	format(caption, sizeof caption, "%i) %s", question + 1, THEORY_QUESTIONS[question][tq_text]);
	g_theory_question[playerid] = question;

	return Dialog_Open(playerid, Dialog:TheoryQuestion, DIALOG_STYLE_LIST, caption, THEORY_QUESTIONS[question][tq_answers], "Выбрать", "");
}


static stock TheoryShowResult(playerid, errors)
{
	new text[150];

	if(errors <= THEORY_MAX_ERRORS)
	{
		g_practice[playerid] = 1;
		format(text, sizeof text, "Вы сдали теорию\n\nошибок: %i\n\nПродолжите тест на улице\nСадитесь в красный транспорт во дворе Автошколы", errors);
		Dialog_Message(playerid, "Теория сдана", text, "Выбрать");
		SendClientMessage(playerid, COLOR_SUCCESS, "Вы успешно сдали теорию, садитесь в красное авто на парковке {0AA8A0}( H - гудок поднять шлагбаум )");

		return;
	}


	g_practice[playerid] = 0;
	format(text, sizeof text, "Вы провалили тест\n\nошибок: %i, можно не больше %i\n\nВернитесь в автошколу и попробуйте ещё раз", errors, THEORY_MAX_ERRORS);
	Dialog_Message(playerid, "Тест провален", text, "Выбрать");
}


// From the room of the exam to the entrance of the school
static stock TheoryLeave(playerid)
{
	TogglePlayerControllableEx(playerid, 1);
	SetPlayerVirtualWorldEx(playerid, 0);
	SetPlayerPosEx(playerid, -2026.9436, -99.6266, 35.1641);
	SetPlayerFacingAngle(playerid, 355.8038);
	SetPlayerInteriorEx(playerid, 0);
	SetCameraBehindPlayer(playerid);
	DisablePlayerCheckpoint(playerid);
	ApplyAnimationEx(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
	ClearAnimations(playerid, SYNC_ALL);
}


DialogResponse:TheoryStart(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	TogglePlayerControllableEx(playerid, 0);
	SetPlayerVirtualWorldEx(playerid, 2 + random(300));
	SetPlayerPosEx(playerid, -1359.8801, 1608.9596, 2440.1528);
	SetPlayerFacingAngle(playerid, 107.3257);
	SetPlayerInteriorEx(playerid, 5);
	SetPlayerCameraPos(playerid, -1354.4875, 1611.2168, 2440.9528);
	SetPlayerCameraLookAt(playerid, -1359.8781, 1608.9543, 2440.1528);
	MoneyGiveCash(playerid, -50);
	DisablePlayerCheckpoint(playerid);
	g_theory_errors[playerid] = 0;


	return TheoryAsk(playerid, 0);
}


DialogResponse:TheoryQuestion(playerid, response, listitem, inputtext[])
{
	new const question = g_theory_question[playerid];

	if(listitem != THEORY_QUESTIONS[question][tq_right])
		g_theory_errors[playerid]++;


	if(question + 1 < sizeof THEORY_QUESTIONS)
		return TheoryAsk(playerid, question + 1);


	TheoryShowResult(playerid, g_theory_errors[playerid]);
	g_theory_errors[playerid] = 0;
	TheoryLeave(playerid);


	return 1;
}
