#if defined _jobs_jobs_dialogs_included
	#endinput
#endif
#define _jobs_jobs_dialogs_included

const LEN_VACANCY_NAME = 24;
const LEN_VACANCY_TIP = 80;
const MAX_VACANCY_GUIDES = 2;

DialogResponse:BusFare(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new fare = strval(inputtext);

	if(!(5 <= fare <= 15))
		return Dialog_Open(playerid, Dialog:BusFare, DIALOG_STYLE_INPUT, "Плата за проезд", "Введите плату за проезд\nот 5$ до 15$", "Готово", "Отмена");


	g_transport_fare[playerid] = fare;

	new
		route = BusGetFirstRoute(GetPlayerVehicleID(playerid)),
		routes[64];

	if(route == 0)
		return 1;


	if(BusIsCityRoute(route))
		format(routes, sizeof routes, "Маршрут № %i внутригородской", route + 31);
	else
		format(routes, sizeof routes, "Маршрут № %i междугородний\nМаршрут № %i междугородний", route + 31, route + 32);


	return Dialog_Open(playerid, Dialog:BusRoute, DIALOG_STYLE_LIST, "Выберите маршрут:", routes, "Выбрать", "Выход");
}


DialogResponse:BusRoute(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new
		vehicleid = GetPlayerVehicleID(playerid),
		route = BusGetFirstRoute(vehicleid);

	if(GetPlayerState(playerid) != PLAYER_STATE_DRIVER || route == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться за рулём автобуса");


	if(0 <= listitem < (BusIsCityRoute(route) ? 1 : 2))
		BusStartRoute(playerid, vehicleid, route + listitem);


	return 1;
}


// A new job on foot instead of the present one
static stock JobStartOnFoot(playerid, job, Float:size)
{
	RemovePlayerAttachedObjectEx(playerid, 7);
	DisablePlayerCheckpoint(playerid);
	JobClearOnFoot(playerid);
	g_player_unofficial_job[playerid][job] = true;
	JobNextPoint(playerid, job, size);
}


static stock JobQuitOnFoot(playerid)
{
	RemovePlayerAttachedObjectEx(playerid, 7);
	DisablePlayerCheckpoint(playerid);
	JobClearOnFoot(playerid);
}


static stock JobTellHowToSell(playerid, const place[])
{
	SendClientMessage(playerid, COLOR_INFO, place);
	SendClientMessage(playerid, COLOR_INFO, "Места продаж также есть в /gps - по работе - [$]");
	SendClientMessage(playerid, COLOR_INFO, "Чтобы продать что-то из инвентаря, выделите предмет и нажмите кнопку SELL");

	return SendClientMessage(playerid, COLOR_INFO, "Вы должны находиться возле места продажи");
}


static stock FactoryBegin(playerid, job, const greeting[])
{
	JobStartOnFoot(playerid, job, 1.0);
	SendClientMessage(playerid, COLOR_INFO, greeting);
	SendClientMessage(playerid, COLOR_INFO, "Идите к столу, чтобы начать работу");
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы взяли детали, подойдите к столу в центре цеха, чтобы начать упаковку");
	JimmyOnFirstJob(playerid);

	return 1;
}


DialogResponse:FactoryEnd(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobQuitOnFoot(playerid);


	return JobTellHowToSell(playerid, "Продукты можно продать на склад возле завода");
}


DialogResponse:FactoryStart(playerid, response, listitem, inputtext[])
{
	return response ? FactoryBegin(playerid, FOOT_JOB_FACTORY, "Вы начали работу в производственном цеху") : 1;
}


DialogResponse:ArmsFactoryEnd(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobQuitOnFoot(playerid);
	SendClientMessage(playerid, COLOR_INFO, "Коробки с оружием можно отнести на фракционный склад");


	return SendClientMessage(playerid, COLOR_INFO, "Открыть коробки могут только лидер и заместители фракции");
}


DialogResponse:ArmsFactoryStart(playerid, response, listitem, inputtext[])
{
	return response ? FactoryBegin(playerid, FOOT_JOB_ARMS, "Вы начали работу на военном заводе") : 1;
}


DialogResponse:FarmSteal(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		if(g_flood_drop_pick[playerid] == g_unix)
			return 1;


		g_flood_drop_pick[playerid] = g_unix;

		StealHarvestStart(playerid, 15);
	}
	else
		return 1;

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

static const JOB_HELP_TEXTS[sizeof JOB_HELP_NAMES][] =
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
	Чтобы завести двигатель, нажмите NUM 2, включить фары - NUM 8\n\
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
	Чтобы принять вызов, введите /takecall [ID]",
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
	Чтобы принимать звонки, нажмите 2 в эвакуаторе\n\
	Чтобы принять вызов, введите /takecall [ID]",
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
	Чтобы завести двигатель, нажмите NUM 2, включить фары - NUM 8\n\
	Чтобы начать дежурство, нажмите 2, вам станет доступна рация /dr\n\
	\n\
	Склады есть в том же разделе /gps\n\
	Места загрузки: Лесопилка, Шахта, Продуктовый завод, Нефтезавод, Завод по переработке руды\n\
	Места разгрузки: Склад древесины, Завод по переработке руды, Завод КАСС, Продуктовые бизнесы, АЗС",
	"Прочие работы\n\
	В штате вы можете стать бизнесменом, простым рабочим,\n\
	преступником или же служить обществу и защищать штат от терроризма\n\
	\n\
	Для начала карьеры с 1 уровня доступны работы:\n\
	1) Лесоруб\n\
	2) Шахтёр\n\
	3) Упаковщик продуктов\n\
	4) Рабочий на ферме\n\
	5) Фермер\n\
	\n\
	Найти их поможет /gps - Трудоустройство\n\
	В /gps вы найдёте самые важные места штата SA\n\
	\n\
	Мы желаем вам удачи в развитии вашей карьеры"
};

// The list of jobs from /menu
stock JobHelpOpen(playerid)
{
	new body[120];

	for(new i = 0; i < sizeof JOB_HELP_NAMES; i++)
		format(body, sizeof body, "%s%i. » %s\n", body, i + 1, JOB_HELP_NAMES[i]);

	return Dialog_Open(playerid, Dialog:JobHelp, DIALOG_STYLE_LIST, "Помощь по работам", body, "Выбрать", "Отмена");
}


DialogResponse:JobHelp(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!(0 <= listitem < sizeof JOB_HELP_NAMES))
		return 1;


	return Dialog_Open(playerid, Dialog:JobHelpText, DIALOG_STYLE_MSGBOX, JOB_HELP_NAMES[listitem], JOB_HELP_TEXTS[listitem], "Назад", "Закрыть");
}


DialogResponse:JobHelpText(playerid, response, listitem, inputtext[])
{
	return response ? JobHelpOpen(playerid) : 1;
}


DialogResponse:BusStart(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(g_transport_duty[playerid] != 2)
		return 1;


	BusPay(playerid, g_last_bus[playerid]);
	BusEndRoute(playerid);


	return 1;
}


static enum E_VACANCY
{
	vc_name[LEN_VACANCY_NAME], // as in /gps
	vc_worker[LEN_VACANCY_NAME], // who the player is hired as
	vc_level,
	vc_job,
	vc_guides[MAX_VACANCY_GUIDES], // the parts of one guide, see InventoryGiveGuide
	vc_tip[LEN_VACANCY_TIP]
}

static const VACANCIES[][E_VACANCY] =
{
	{"Таксист", "таксиста", 2, 2, {564, 0}, "Доступные команды: /takecall"},
	{"Механик", "механика", 3, 3, {562, 563}, "Чтобы начать работу, купите на любой АЗС детали для ремонта или канистру"},
	{"Водитель автобуса", "водителя автобуса", 4, 1, {559, 0}, ""},
	{"Дальнобойщик", "дальнобойщика", 6, 4, {560, 561}, "Доступные команды: /rm"}
};

const JOB_TRUCKER = 4;

static stock JobEndDuty(playerid)
{
	if(g_transport_duty[playerid] == 2)
		BusEndRoute(playerid);


	g_transport_duty[playerid] = g_job_duty[playerid] = 0;
}


static stock JobHire(playerid, vacancy)
{
	if(g_player_info[playerid][pi_level] < VACANCIES[vacancy][vc_level])
		return SendClientMessage(playerid, COLOR_WARNING, "Вам требуется %i уровень", VACANCIES[vacancy][vc_level]);


	if(FactionIsState(g_player_info[playerid][pi_member]))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы состоите на госслужбе");


	if(VACANCIES[vacancy][vc_job] == JOB_TRUCKER && (g_player_info[playerid][pi_business] != -1 || g_player_info[playerid][pi_gas_station] != -1))
		return SendClientMessage(playerid, COLOR_WARNING, "Вы бизнесмен, вы не можете работать дальнобойщиком");


	SendClientMessage(playerid, COLOR_WHITE, "Вас успешно приняли на работу %s", VACANCIES[vacancy][vc_worker]);
	SendClientMessage(playerid, COLOR_WHITE, "Чтобы найти место работы, наберите /gps - По работе - %s", VACANCIES[vacancy][vc_name]);

	if(VACANCIES[vacancy][vc_tip][0])
		SendClientMessage(playerid, COLOR_SUCCESS, "%s", VACANCIES[vacancy][vc_tip]);


	JobEndDuty(playerid); // of the previous job
	g_player_info[playerid][pi_job] = VACANCIES[vacancy][vc_job];

	InventoryGiveGuide(playerid, VACANCIES[vacancy][vc_guides][0], VACANCIES[vacancy][vc_guides][1] != 0 ? 2 : 1);


	return 1;
}


static stock JobQuit(playerid)
{
	if(g_player_info[playerid][pi_job] == 0)
		return SendClientMessage(playerid, COLOR_WARNING, "Вы безработный");


	JobEndDuty(playerid);
	g_player_info[playerid][pi_job] = 0;
	SendClientMessage(playerid, COLOR_WHITE, "Вы уволились с работы");
	SendClientMessage(playerid, COLOR_WHITE, "Вы будете получать пособие по безработице каждый час");


	return 1;
}


DialogResponse:JobApply(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		g_tut_state[playerid] = -1;

		return 1;
	}


	new body[160];

	for(new i = 0; i < sizeof VACANCIES; i++)
		format(body, sizeof body, "%s- %s - %i уровень\n", body, VACANCIES[i][vc_name], VACANCIES[i][vc_level]);


	strcat(body, "- Уволиться с работы");


	return Dialog_Open(playerid, Dialog:JobList, DIALOG_STYLE_LIST, "Доступные вакансии", body, "Выбрать", "Выход");
}


DialogResponse:JobList(playerid, response, listitem, inputtext[])
{
	g_tut_state[playerid] = -1;

	if(!response)
		return 1;


	if(0 <= listitem < sizeof VACANCIES)
		JobHire(playerid, listitem);

	else if(listitem == sizeof VACANCIES)
		JobQuit(playerid);


	return 1;
}


DialogResponse:MineStart(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobStartOnFoot(playerid, FOOT_JOB_MINE, 1.5);
	SetPlayerAttachedObjectEx(playerid, 7, 18634, 14, 0.333391, 0.000000, 0.042249, 358.219909, 268.014739, 170.032974, 2.003867, 1.764811, 1.579773); // the pick
	SendClientMessage(playerid, COLOR_INFO, "Вы начали работу шахтёра");
	SendClientMessage(playerid, COLOR_INFO, "Место добычи руды помечено красным маркером на карте");
	ClearAnimations(playerid, SYNC_ALL);
	JimmyOnFirstJob(playerid);


	return 1;
}


DialogResponse:MineEnd(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobQuitOnFoot(playerid);


	return JobTellHowToSell(playerid, "Руду можно продать возле спуска в шахту");
}


DialogResponse:LumberStart(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobStartOnFoot(playerid, FOOT_JOB_SAWMILL, 1.5);
	SetPlayerAttachedObjectEx(playerid, 7, 341, 6, -0.000000, 0.010000, 0.004000, 17.699996, -10.299964, -1.899997, 0.970999, 0.692999, 0.832999); // the chainsaw
	SendClientMessage(playerid, COLOR_INFO, "Вы устроились на работу лесоруба");
	SendClientMessage(playerid, COLOR_INFO, "Место добычи древесины помечено красным маркером на карте");
	JimmyOnFirstJob(playerid);


	return 1;
}


DialogResponse:LumberEnd(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	JobQuitOnFoot(playerid);


	return JobTellHowToSell(playerid, "Древесину можно продать на складе, спустившись с горы");
}
