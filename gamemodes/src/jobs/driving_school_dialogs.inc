#if defined _jobs_driving_school_dialogs_included
	#endinput
#endif
#define _jobs_driving_school_dialogs_included

DialogResponse:Tutorial(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Lesson_ShowNext(playerid);
		return 1;
	}
	if(g_TutState[playerid] > LESSON_SPEEDOMETER) Lesson_ToggleSpeedometer(playerid, false);
	Lesson_Finish(playerid);
	return 1;
}

//new listitems[] = "Цены на колонках\nЦена за покупку бензина";
DialogResponse:PracticeStart(playerid, response, listitem, inputtext[])
{
	if(!response)return 1;
	GPS_OFF(playerid);
	SetPlayerRaceCheckpoint(playerid,CP_TYPE_GROUND_FINISH,-2070.5840,-92.6262,34.9329,0.0,0.0,0.0,5.0);
	g_PracticeCheckPoint[playerid] = 1;
	return 1;
}

DialogResponse:PracticeCancel(playerid, response, listitem, inputtext[])
{
	if(response) Practice_Cancel(playerid);
	return 1;
}

DialogResponse:LicenseBuy(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	else
	{
		if(g_PlayerInfo[playerid][pRCash] > 10000)
		{
			if(g_PlayerInfo[playerid][pWeaponWipe] == 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас уже есть лицензия");
			GivePlayerMoney_J(playerid,-10000);
			g_PlayerInfo[playerid][pWeaponWipe] = 1;
			
			new bufferText[85];
			format(bufferText,sizeof(bufferText),"UPDATE members SET WeaponWipe=%i WHERE member_id=%i",
			g_PlayerInfo[playerid][pWeaponWipe],
			g_PlayerInfo[playerid][pID]);
			mysql_tquery(g_SQL, bufferText, "", "");
			SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[!] Поздравляем теперь вам доступны оружейные магазины!");
		}
		else return SendClientMessage(playerid, COLOR_WARNING, "[!] На счету не достаточно денег");
	}
	return 1;
}

// The questions of the theory. The answers are divided by \n, tqRight is the number of the right one from 0.
enum TheoryQuestionEnum
{
	tqText[48],
	tqAnswers[64],
	tqRight
};

static const THEORY_QUESTIONS[][TheoryQuestionEnum] =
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

static g_TheoryQuestion[MAX_PLAYERS];

static stock Theory_Ask(playerid, question)
{
	new caption[56];
	format(caption, sizeof(caption), "%i) %s", question + 1, THEORY_QUESTIONS[question][tqText]);
	g_TheoryQuestion[playerid] = question;
	return Dialog_Open(playerid, Dialog:TheoryQuestion, DIALOG_STYLE_LIST, caption, THEORY_QUESTIONS[question][tqAnswers], "Выбрать", "");
}

static stock Theory_ShowResult(playerid, errors)
{
	new text[150];
	if(errors <= THEORY_MAX_ERRORS)
	{
		g_Practice[playerid] = 1;
		format(text, sizeof(text), "Вы сдали теорию\n\nошибок: %i\n\nПродолжите тест на улице\nСадитесь в красный транспорт во дворе Автошколы", errors);
		Dialog_Message(playerid, "Теория сдана", text, "Выбрать");
		SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы успешно сдали теорию, садитесь в красное авто на парковке {0AA8A0}( H - гудок поднять шлагбаум )");
		return;
	}
	g_Practice[playerid] = 0;
	format(text, sizeof(text), "Вы провалили тест\n\nошибок: %i, можно не больше %i\n\nВернитесь в автошколу и попробуйте ещё раз", errors, THEORY_MAX_ERRORS);
	Dialog_Message(playerid, "Тест провален", text, "Выбрать");
}

// From the room of the exam to the entrance of the school
static stock Theory_Leave(playerid)
{
	TogglePlayerControllable_R(playerid, 1);
	SetPlayerVirtualWorld_R(playerid, 0);
	SetPlayerPos_R(playerid, -2026.9436, -99.6266, 35.1641);
	SetPlayerFacingAngle(playerid, 355.8038);
	SetPlayerInterior_R(playerid, 0);
	SetCameraBehindPlayer(playerid);
	DisablePlayerCheckpoint(playerid);
	ApplyAnimation_R(playerid, "CARRY", "crry_prtial", 4.0, 0, 0, 0, 0, 0, 1);
	ClearAnimations(playerid, SYNC_ALL);
}

DialogResponse:TheoryStart(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	TogglePlayerControllable_R(playerid, 0);
	SetPlayerVirtualWorld_R(playerid, 2 + random(300));
	SetPlayerPos_R(playerid, -1359.8801, 1608.9596, 2440.1528);
	SetPlayerFacingAngle(playerid, 107.3257);
	SetPlayerInterior_R(playerid, 5);
	SetPlayerCameraPos(playerid, -1354.4875, 1611.2168, 2440.9528);
	SetPlayerCameraLookAt(playerid, -1359.8781, 1608.9543, 2440.1528);
	GivePlayerMoney_J(playerid, -50);
	DisablePlayerCheckpoint(playerid);
	g_TheoryErrors[playerid] = 0;
	return Theory_Ask(playerid, 0);
}

DialogResponse:TheoryQuestion(playerid, response, listitem, inputtext[])
{
	new const question = g_TheoryQuestion[playerid];
	if(listitem != THEORY_QUESTIONS[question][tqRight]) g_TheoryErrors[playerid]++;
	if(question + 1 < sizeof(THEORY_QUESTIONS)) return Theory_Ask(playerid, question + 1);

	Theory_ShowResult(playerid, g_TheoryErrors[playerid]);
	g_TheoryErrors[playerid] = 0;
	Theory_Leave(playerid);
	return 1;
}
