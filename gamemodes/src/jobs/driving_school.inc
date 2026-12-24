#if defined _jobs_driving_school_included
	#endinput
#endif
#define _jobs_driving_school_included

// Driving school: the lesson and the practice route.

enum // steps of the lesson with something besides the text
{
	LESSON_SPEEDOMETER = 1,
	LESSON_RULES = 3,
	LESSON_END = 4
}

static const LESSONS[LESSON_END + 1][] =
{
	"Добро пожаловать в Автошколу!\n\
	\n\
	Сейчас мы расскажем про правила пдд\n\
	И как управалять транспортом!\n\
	Внимательно прочтите правила, вам легче будет сдать теорию\n\
	Сдача на права в АШ состоит из двух этапов:\n\
	\n\
	- Теория\n\
	- Практика\n\
	\n\
	В теории 7 вопросов\n",
	"Первым делом изучим начинку транспорта!\n\
	\n\
	Спидометр и что на ней указано\n\
	Корпус транспорта разделён по классам.\n\
	1) Легковое\n\
	\n\
	2) Мотоциклы\n\
	\n\
	3) Грузовое\n\
	\n\
	4) Воздушный Транспорт\n\
	\n\
	Вы находитесь в автошколе класса B остальные классы в других автошколах\n",
	"Управление.\n\
	\n\
	Завести/Заглушить двигатель, необходимо нажать NUM 2(/en)\n\
	Включить/Выключить огни, необходимо нажать NUM 8(/light)\n\
	Закрыть/Открыть, необходимо нажать NUM 4(/lock)\n\
	Включить/Выключить ограничитель скорости, необходимо нажать NUM 6.(/limiter)\n",
	"Правила дорожного движения.\n\
	\n\
	Максимальная скорость в городах штата San Andreas - 60 км/час\n\
	Максимальная скорость вне города - 90 км/час\n\
	Максимальная скорость на магистралях города - 110 км/час\n",
	"RakNet RP - играй вместе с нами!\n\
	Если возник вопрос обращайтесь к администрации, мы вам поможем решить любой вопрос!\n\
	Для этого наберите /menu и выберите раздел Связь с администрацией!\n\
	Желаем удачной игры на нашем сервере!\n"
};

stock LessonToggleSpeedometer(playerid, bool:show)
{
	if(show)
	{
		PlayerTextDrawSetPreviewModel(playerid, g_gui_speedometer[playerid][6], 560);
		PlayerTextDrawSetPreviewVehicleColours(playerid, g_gui_speedometer[playerid][6], 1, 1);
	}


	for(new i = 0; i < MAX_SPEEDOMETER_TD; i++)
	{
		if(show)
			PlayerTextDrawShow(playerid, g_gui_speedometer[playerid][i]);
		else
			PlayerTextDrawHide(playerid, g_gui_speedometer[playerid][i]);
	}
}


// Marks the desk where the theory is passed
stock LessonFinish(playerid)
{
	g_tut_state[playerid] = -1;

	if(g_player_info[playerid][pi_interior] == 3 && g_player_info[playerid][pi_virtual_world] == 1)
		SetPlayerCheckpoint(playerid, -2026.8046, -114.3426, 1035.1719, 1.0);
}


// Shows the step g_tut_state and goes to the next one
stock LessonShowNext(playerid)
{
	new const step = g_tut_state[playerid];

	if(step < 0 || step > LESSON_END)
	{
		LessonFinish(playerid);

		return;
	}


	if(step == LESSON_END)
	{
		Dialog_Open(playerid, Dialog:Tutorial, DIALOG_STYLE_MSGBOX, "RakNet RP", LESSONS[step], "Спасибо", "");
		LessonFinish(playerid);

		return;
	}


	Dialog_Open(playerid, Dialog:Tutorial, DIALOG_STYLE_MSGBOX, "Автошкола ПДД", LESSONS[step], "Далее", "Выйти");
	g_tut_state[playerid]++;

	if((step == LESSON_SPEEDOMETER || step == LESSON_RULES) && !GetPlayerVehicleID(playerid))
		LessonToggleSpeedometer(playerid, step == LESSON_SPEEDOMETER);
}


// The route of the practice. It starts from the point of the dialog PracticeStart.
static const Float:PRACTICE_ROUTE[][MAX_COORDS] =
{
	{-2054.7263, -98.6285, 34.8726},
	{-2047.3392, -82.3500, 34.8705},
	{-2055.8750, -67.7807, 34.8766},
	{-2181.3159, -67.7723, 34.8765},
	{-2238.5889, -67.2776, 34.8767},
	{-2250.9043, -61.0064, 34.8797},
	{-2249.9185, 35.0233, 34.8772},
	{-2263.7795, 52.2665, 34.8808},
	{-2337.6140, 52.2702, 34.8700},
	{-2361.9897, 44.5392, 34.8698},
	{-2374.2664, 17.4960, 34.8697},
	{-2374.1873, -58.4704, 34.8774},
	{-2380.7922, -68.3791, 34.8986},
	{-2434.6770, -68.0058, 34.6255},
	{-2484.7085, -67.8887, 26.8689},
	{-2503.2732, -79.6500, 25.2038},
	{-2503.5977, -195.6936, 25.1739},
	{-2492.8569, -212.7983, 25.1708},
	{-2436.1814, -208.9176, 34.8765},
	{-2419.1404, -177.7350, 34.8764},
	{-2418.4897, -85.1781, 34.8794},
	{-2409.8333, -73.0302, 34.8704},
	{-2359.8740, -72.9221, 34.8698},
	{-2275.0103, -72.4760, 34.8690},
	{-2260.6724, -77.6185, 34.8772},
	{-2261.1982, -175.7897, 34.8775},
	{-2248.1431, -192.6781, 34.8765},
	{-2213.4580, -192.3096, 34.9232},
	{-2209.2517, -294.1192, 35.0649},
	{-2006.4032, -290.5817, 35.0253},
	{-2007.6696, -70.3524, 34.8745},
	{-2047.1567, -80.4718, 34.8726},
	{-2066.1421, -97.8455, 34.8732},
	{-2078.0786, -92.3516, 35.1641}
};

static stock PracticeGiveLicense(playerid)
{
	SendClientMessage(playerid, COLOR_WHITE, "Вы успешно сдали практику");
	SendClientMessage(playerid, COLOR_WHITE, "Вот Ваши права категории 'B'");
	g_player_info[playerid][pi_car_lic] = 1;

	new query[72];

	format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `CarLic` = '1' WHERE `member_id` = '%i'", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "", "");
}


static stock PracticeFail(playerid)
{
	SendClientMessage(playerid, COLOR_WHITE, "Вы разбили транспорт и не сдали практику");
	SendClientMessage(playerid, COLOR_WHITE, "Также Вы заплатили 50$ за поломку");
	MoneyGiveCash(playerid, -50);
}


// Jimmy tells about the army after the licence
static stock PracticeAdvanceQuest(playerid)
{
	if(g_player_info[playerid][pi_quest_stage] != 4)
		return;


	JimmyOfferArmy(playerid, false);
	JimmySaveStage(playerid, 6);
}


// The pupil has not come back to the car, has destroyed it or does not want to go on
stock PracticeAbort(playerid)
{
	SendClientMessage(playerid, COLOR_WHITE, "Вы не сдали практику, вернитесь в автошколу и попробуйте ещё раз");
	TimerStop(g_player_timer[playerid]);
	g_player_exit_count[playerid] = -1;
	DisablePlayerRaceCheckpoint(playerid);
	g_practice[playerid] = g_practice_check_point[playerid] = g_death_reason[playerid] = 0;
}


static stock PracticeReturnVehicle(vehicleid)
{
	SetVehicleToRespawnEx(vehicleid);
	g_vehicle_info[vehicleid][vi_engine] = g_vehicle_info[vehicleid][vi_lights] = 0;
	SetVehicleParamsEx(vehicleid, 0, 0, 0, g_vehicle_info[vehicleid][vi_locked], 0, 0, 0);
	SetVehicleHealthEx(vehicleid, 1000);
}


static stock PracticeFinish(playerid, vehicleid)
{
	new Float:health;

	GetVehicleHealth(vehicleid, health);

	new bool:passed = (health > 950.0);

	if(passed)
		PracticeGiveLicense(playerid);
	else
		PracticeFail(playerid);


	g_practice[playerid] = g_practice_check_point[playerid] = 0;
	DisablePlayerRaceCheckpoint(playerid);
	PracticeReturnVehicle(vehicleid);

	if(passed)
		PracticeAdvanceQuest(playerid);
}


stock SchoolOnRaceCheckpoint(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || g_vehicle_info[vehicleid][vi_faction] != 31) // counts in a school car only
		return 1;


	new
		index = g_practice_check_point[playerid] - 1,
		last = sizeof PRACTICE_ROUTE - 1; // the point to show

	if(index < 0 || index > last + 1)
		return 1;


	if(index == last + 1)
	{
		PracticeFinish(playerid, vehicleid);

		return 1;
	}


	new
		Float:x = PRACTICE_ROUTE[index][0],
		Float:y = PRACTICE_ROUTE[index][1],
		Float:z = PRACTICE_ROUTE[index][2];

	if(index == last)
		SetPlayerRaceCheckpoint(playerid, CP_TYPE_GROUND_FINISH, x, y, z, 0.0, 0.0, 0.0, 5.0);
	else
	{
		SetPlayerRaceCheckpoint(
			playerid,
			CP_TYPE_GROUND_NORMAL,
			x,
			y,
			z,
			PRACTICE_ROUTE[index + 1][0],
			PRACTICE_ROUTE[index + 1][1],
			PRACTICE_ROUTE[index + 1][2],
			5.0
		);
	}


	g_practice_check_point[playerid]++;


	return 1;
}
