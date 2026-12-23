#if defined _jobs_jobs_dialogs_included
	#endinput
#endif
#define _jobs_jobs_dialogs_included

DialogResponse:BusFare(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new fare = strval(inputtext);
	if(!(5 <= fare <= 15)) return Dialog_Open(playerid, Dialog:BusFare, DIALOG_STYLE_INPUT, "Плата за проезд", "Введите плату за проезд\nот 5$ до 15$", "Готово", "Отмена");
	g_TransportFare[playerid] = fare;

	new route = Bus_GetFirstRoute(GetPlayerVehicleID(playerid)), routes[64];
	if(!route) return 1;
	if(Bus_IsCityRoute(route)) format(routes, sizeof(routes), "Маршрут № %i Внутригородской", route + 31);
	else format(routes, sizeof(routes), "Маршрут № %i Междугородний\nМаршрут № %i Междугородний", route + 31, route + 32);
	return Dialog_Open(playerid, Dialog:BusRoute, DIALOG_STYLE_LIST, "Выберите маршрут:", routes, "Выбрать", "Выход");
}

DialogResponse:BusRoute(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;

	new vehicleid = GetPlayerVehicleID(playerid), route = Bus_GetFirstRoute(vehicleid);
	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || !route) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулем автобуса");
	if(0 <= listitem < (Bus_IsCityRoute(route) ? 1 : 2)) Bus_StartRoute(playerid, vehicleid, route + listitem);
	return 1;
}

// A new job on foot instead of the present one
static stock Job_StartOnFoot(playerid, job, Float:size)
{
	RemovePlayerAttachedObject_R(playerid, 7);
	DisablePlayerCheckpoint(playerid);
	Job_ClearOnFoot(playerid);
	g_PlayerUnofficialJob[playerid][job] = true;
	Job_NextPoint(playerid, job, size);
}

static stock Job_QuitOnFoot(playerid)
{
	RemovePlayerAttachedObject_R(playerid, 7);
	DisablePlayerCheckpoint(playerid);
	Job_ClearOnFoot(playerid);
}

static stock Job_TellHowToSell(playerid, const place[])
{
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, place);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Места продаж так же есть в /gps - по работе - [$]");
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Чтобы продать что то из инвентаря, выделите объекты и нажмите кнопку SELL");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы должны находиться возле места продажи");
}

static stock Factory_Start(playerid, job, const greeting[])
{
	Job_StartOnFoot(playerid, job, 1.0);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, greeting);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Идите к столу, чтобы начать работу");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы взяли детали, подойдите к столу в центре цеха, чтобы начать упаковку");
	Jimmy_OnFirstJob(playerid);
	return 1;
}

DialogResponse:FactoryEnd(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_QuitOnFoot(playerid);
	return Job_TellHowToSell(playerid, "Продукты можно продать возле завода, на склад");
}

DialogResponse:FactoryStart(playerid, response, listitem, inputtext[])
{
	return response ? Factory_Start(playerid, FOOT_JOB_FACTORY, "Вы начали работу в Производственном Цеху") : 1;
}

DialogResponse:ArmsFactoryEnd(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_QuitOnFoot(playerid);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Коробки с оружием можно отнести на фракционный склад");
	return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Открыть коробки могут только старшие ранги(15+)");
}

DialogResponse:ArmsFactoryStart(playerid, response, listitem, inputtext[])
{
	return response ? Factory_Start(playerid, FOOT_JOB_ARMS, "Вы начали работу на Военном заводе") : 1;
}

DialogResponse:FarmSteal(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_FloodDropPick[playerid] == g_Unix) return 1;
		g_FloodDropPick[playerid] = g_Unix;

		stolen_object_farm(playerid,15);
	}
	else return 1;
	return 1;
}

static const JOB_HELP_NAMES[][] =
{
	"Водитель автобуса",
	"Таксист",
	"Механик",
	"Дальнобойщик",
	"Прочие работы"
};

static const JOB_HELP_TEXTS[sizeof(JOB_HELP_NAMES)][] =
{
	"Работа: Водитель автобуса\n\
	Доступна с 4 уровня, нужны водительские права\n\
	Для устройства посетите бюро вакансий любого города\n\
	/gps - Трудоустройство - Бюро вакансий\n\
	\n\
	После устройства отправляйтесь в автопарк\n\
	/gps - По работе - Водитель автобуса\n\
	В автопарке выберите понравившийся вам автобус\n\
	\n\
	Чтобы завести двигатель нажмите NUM 2, включить фары - NUM 8\n\
	Для начала работы нажмите 2\n\
	Введите плату за проезд от 5$ до 15$\n\
	И выберите маршрут, по которому хотите ехать",
	"Работа: Таксист\n\
	Доступна со 2 уровня, нужны водительские права\n\
	Для устройства посетите бюро вакансий любого города\n\
	/gps - Трудоустройство - Бюро вакансий\n\
	\n\
	После устройства отправляйтесь в автопарк\n\
	/gps - По работе - Таксист\n\
	В автопарке арендуйте понравившееся вам такси\n\
	\n\
	Чтобы завести двигатель нажмите NUM 2, включить фары - NUM 8\n\
	Для начала работы нажмите 2\n\
	Ждите звонков от жителей и выезжайте на вызовы\n\
	Чтобы принять вызов введите /takecall [ID]",
	"Работа: Механик\n\
	Доступна с 3 уровня, нужны водительские права\n\
	Для устройства посетите бюро вакансий любого города\n\
	/gps - Трудоустройство - Бюро вакансий\n\
	\n\
	После устройства отправляйтесь на стоянку механиков\n\
	/gps - По работе - Механик\n\
	На стоянке арендуйте понравившийся вам эвакуатор\n\
	\n\
	Перед работой купите на АЗС детали для ремонта или канистры\n\
	Чтобы принимать звонки нажмите 2 в эвакуаторе\n\
	Чтобы принять вызов введите /takecall [ID]",
	"Работа: Дальнобойщик\n\
	Доступна с 6 уровня, нужны водительские права\n\
	Для устройства посетите бюро вакансий любого города\n\
	/gps - Трудоустройство - Бюро вакансий\n\
	\n\
	После устройства отправляйтесь на базу дальнобойщиков\n\
	Базы находятся в городах Лос-Сантос и Сан-Фиерро\n\
	/gps - По работе - Дальнобойщик\n\
	Там нужно арендовать фуру: чем дороже аренда, тем фура быстрее\n\
	\n\
	Чтобы завести двигатель нажмите NUM 2, включить фары - NUM 8\n\
	Чтобы начать дежурство нажмите 2, вам станет доступна рация /dr\n\
	\n\
	Склады есть в том же разделе /gps\n\
	Места загрузки: Лесопилка, Шахта, Продуктовый завод, Нефтезавод, Завод по переработке руды\n\
	Места разгрузки: Склад древесины, Завод по переработке руды, Завод КАСС, Продуктовые бизнесы, АЗС",
	"Прочие работы\n\
	В Штате вы можете стать бизнесменом, простым рабочим,\n\
	Преступником или же служить обществу и защищать Штат от терроризма\n\
	\n\
	Для начала карьеры с 1 уровня доступны работы:\n\
	1) Лесоруб\n\
	2) Шахтер\n\
	3) Упаковщик продуктов\n\
	4) Рабочий на ферме\n\
	5) Фермер\n\
	\n\
	Найти их поможет /gps - Трудоустройство\n\
	В /gps вы найдете самые важные места Штата SA\n\
	\n\
	Мы желаем вам удачи в росте вашей карьеры"
};

// The list of jobs from /menu
stock JobHelp_Open(playerid)
{
	new body[120];
	for(new i; i < sizeof(JOB_HELP_NAMES); i++) format(body, sizeof(body), "%s%i. » %s\n", body, i + 1, JOB_HELP_NAMES[i]);
	return Dialog_Open(playerid, Dialog:JobHelp, DIALOG_STYLE_LIST, "Помощь по работам", body, "Выбрать", "Отмена");
}

DialogResponse:JobHelp(playerid, response, listitem, inputtext[])
{
	if(!response || !(0 <= listitem < sizeof(JOB_HELP_NAMES))) return 1;
	return Dialog_Open(playerid, Dialog:JobHelpText, DIALOG_STYLE_MSGBOX, JOB_HELP_NAMES[listitem], JOB_HELP_TEXTS[listitem], "Назад", "Закрыть");
}

DialogResponse:JobHelpText(playerid, response, listitem, inputtext[])
{
	return response ? JobHelp_Open(playerid) : 1;
}

DialogResponse:BusStart(playerid, response, listitem, inputtext[])
{
	if(!response || g_TransportDuty[playerid] != 2) return 1;

	Bus_Pay(playerid, g_LastBUS[playerid]);
	Bus_EndRoute(playerid);
	return 1;
}

enum VacancyEnum
{
	vcName[24], // as in /gps
	vcWorker[24], // who the player is hired as
	vcLevel,
	vcJob,
	vcGuides[2], // the last one is shown to the player
	vcTip[80]
};

static const VACANCIES[][VacancyEnum] =
{
	{"Таксист", "таксиста", 2, 2, {564, 0}, "Доступные команды: /takecall"},
	{"Механик", "механика", 3, 3, {562, 563}, "Чтобы начать работу, купите в любом АЗС детали для ремонта или канистру"},
	{"Водитель автобуса", "водителя автобуса", 4, 1, {559, 0}, ""},
	{"Дальнобойщик", "дальнобойщика", 6, 4, {560, 561}, "Доступные команды: /rm"}
};

const JOB_TRUCKER = 4;

static stock Job_Hire(playerid, vacancy)
{
	if(g_PlayerInfo[playerid][pLevel] < VACANCIES[vacancy][vcLevel]) return SendClientMessage(playerid, COLOR_WARNING, "Вам требуется %i уровень", VACANCIES[vacancy][vcLevel]);
	if(Faction_IsState(g_PlayerInfo[playerid][pMember])) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы состоите на гос службе");
	if(VACANCIES[vacancy][vcJob] == JOB_TRUCKER && (g_PlayerInfo[playerid][pBiz] != -1 || g_PlayerInfo[playerid][pBiz2] != -1))
	{
		return SendClientMessage(playerid, COLOR_WARNING, "Вы бизнесмен вы не можете работать дальнобойщиком");
	}

	SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу %s", VACANCIES[vacancy][vcWorker]);
	SendClientMessage(playerid, COLOR_WHITE, "Чтобы найти место работы наберите /gps - По работе - %s", VACANCIES[vacancy][vcName]);
	if(VACANCIES[vacancy][vcTip][0]) SendClientMessage(playerid, COLOR_NEON_STAGE_1, "%s", VACANCIES[vacancy][vcTip]);
	g_PlayerInfo[playerid][pJob] = VACANCIES[vacancy][vcJob];

	new count;
	while(count < 2 && VACANCIES[vacancy][vcGuides][count] != 0) GiveInventory(playerid, 1, VACANCIES[vacancy][vcGuides][count++]);
	ShowMessageTD(playerid, "+", 1, VACANCIES[vacancy][vcGuides][count - 1], count);
	return 1;
}

static stock Job_Quit(playerid)
{
	if(g_PlayerInfo[playerid][pJob] == 0) return SendClientMessage(playerid, COLOR_WARNING, "Вы безработный");

	if(g_TransportDuty[playerid] == 2) Bus_EndRoute(playerid);
	g_TransportDuty[playerid] = g_JobDuty[playerid] = 0;
	g_PlayerInfo[playerid][pJob] = 0;
	SendClientMessage(playerid, COLOR_WHITE, "Вы уволились с работы");
	SendClientMessage(playerid, COLOR_WHITE, "Вы будете получать пособие по безработице каждый час");
	return 1;
}

DialogResponse:JobApply(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		g_TutState[playerid] = -1;
		return 1;
	}
	new body[160];
	for(new i; i < sizeof(VACANCIES); i++) format(body, sizeof(body), "%s- %s - %i лвл\n", body, VACANCIES[i][vcName], VACANCIES[i][vcLevel]);
	strcat(body, "- Уволиться с работы");
	return Dialog_Open(playerid, Dialog:JobList, DIALOG_STYLE_LIST, "Доступные вакансии", body, "Выбрать", "Выход");
}

DialogResponse:JobList(playerid, response, listitem, inputtext[])
{
	g_TutState[playerid] = -1;
	if(!response) return 1;
	if(0 <= listitem < sizeof(VACANCIES)) Job_Hire(playerid, listitem);
	else if(listitem == sizeof(VACANCIES)) Job_Quit(playerid);
	return 1;
}

DialogResponse:MineStart(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_StartOnFoot(playerid, FOOT_JOB_MINE, 1.5);
	SetPlayerAttachedObject_R(playerid, 7, 18634, 14, 0.333391, 0.000000, 0.042249, 358.219909, 268.014739, 170.032974, 2.003867, 1.764811, 1.579773); // the pick
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы начали работу Шахтёра");
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Место добычи руды помечено красным маркером на карте");
	ClearAnimations(playerid, SYNC_ALL);
	Jimmy_OnFirstJob(playerid);
	return 1;
}

DialogResponse:MineEnd(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_QuitOnFoot(playerid);
	return Job_TellHowToSell(playerid, "Руду можно продать возле спуска на шахту");
}

DialogResponse:LumberStart(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_StartOnFoot(playerid, FOOT_JOB_SAWMILL, 1.5);
	SetPlayerAttachedObject_R(playerid, 7, 341, 6, -0.000000, 0.010000, 0.004000, 17.699996, -10.299964, -1.899997, 0.970999, 0.692999, 0.832999); // the chainsaw
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы устроились на работу Лесоруба");
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Место добычи древесины помечено красным маркером на карте");
	Jimmy_OnFirstJob(playerid);
	return 1;
}

DialogResponse:LumberEnd(playerid, response, listitem, inputtext[])
{
	if(!response) return 1;
	Job_QuitOnFoot(playerid);
	return Job_TellHowToSell(playerid, "Древесину можно продать спустившийся с горы, на склад");
}
