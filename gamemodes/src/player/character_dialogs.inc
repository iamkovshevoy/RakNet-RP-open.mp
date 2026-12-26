#if defined _player_character_dialogs_included
	#endinput
#endif
#define _player_character_dialogs_included

// The skins to choose from when the character is created: by the sex (women, men) and the race. The lists end with 0.

const MAX_CREATION_RACES = 4;
const MAX_CREATION_SKINS = 9;
static const CREATION_SKINS[MAX_SEXES][MAX_CREATION_RACES][MAX_CREATION_SKINS] =
{
	{
		{55, 56, 75, 90, 207, 0}, // Europeans
		{55, 56, 65, 195, 215, 226, 0}, // African Americans
		{55, 56, 90, 193, 224, 0}, // Asians
		{41, 56, 69, 207, 151, 0} // Latin Americans
	},
	{
		{2, 23, 26, 29, 37, 259, 3, 0}, // Europeans
		{7, 14, 22, 36, 66, 136, 143, 222, 0}, // African Americans
		{210, 229, 250, 170, 58, 0}, // Asians
		{3, 35, 184, 258, 44, 72, 0} // Latin Americans
	}
};

static const STARTING_ITEMS[] = {551, 552, 553, 554, 556, 557, 558, 555, 195, 195, 188};

// Puts on the skin with this index, after the last one comes the first one.
static stock CharacterShowSkin(playerid, index)
{
	new
		sex = g_player_info[playerid][pi_sex] == 1 ? 1 : 0,
		race = g_player_info[playerid][pi_race] - 1,
		count;

	if(!(0 <= race < sizeof CREATION_SKINS[]))
		return;


	while(CREATION_SKINS[sex][race][count] != 0)
		count++;


	if(index >= count)
		index = 0;

	else if(index < 0)
		index = count - 1;


	g_change_skin[playerid] = index;
	g_player_info[playerid][pi_skin] = CREATION_SKINS[sex][race][index];
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);
}


// The character is ready: the account is written, the player gets the first items and goes to the city.
static stock CharacterFinish(playerid)
{
	g_player_info[playerid][pi_skin_wear] = 100;
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);
	g_player_info[playerid][pi_registered] = g_player_info[playerid][pi_level] = 1;
	AuthRegistrationDone(playerid);
	g_change_skin[playerid] = g_change_skin_reg[playerid] = 0;
	PhoneChooseNumber(playerid, false);

	new query[190];

	format(query, sizeof query, "UPDATE `"TBL_MEMBERS"` \
		SET `Rassa` = '%i', `Sex` = '%i', `Char` = '%i', `Reg` = '1', `Level` = '1' \
		WHERE `member_id` = '%i'",
		g_player_info[playerid][pi_race], g_player_info[playerid][pi_sex], g_player_info[playerid][pi_skin], g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "", "");

	for(new i = 0; i < sizeof STARTING_ITEMS; i++)
		GiveInventory(playerid, 1, STARTING_ITEMS[i]);


	ShowMessageTd(playerid, "+", 1, 555, 8);
	SendClientMessage(playerid, COLOR_WARNING, "[!] В инвентаре есть новые предметы, используйте клавишу Y");
	SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы посмотреть информацию о предмете, используйте кнопку 'i' в инвентаре");
	SendClientMessage(playerid, COLOR_WARNING, "[!] Чтобы использовать предмет, выберите его, затем нажмите на иконку игрока");
	HideMenuForPlayer(g_homeless_menu, playerid);

	g_airbreak_wait[playerid] = g_unix + 5;
	g_old_pos[playerid][0] = 1742.3113;
	g_old_pos[playerid][1] = -1860.0815;
	g_old_pos[playerid][2] = 13.5792;
	g_player_info[playerid][pi_virtual_world] = 0;
	g_player_info[playerid][pi_interior] = 0;
	SpawnPlayer(playerid);
}


// The menu of the skins: next, back, save.
stock CharacterOnMenu(playerid, row)
{
	if(g_player_info[playerid][pi_registered] != 0)
		return;


	switch(row)
	{
		case 0:
			CharacterShowSkin(playerid, g_change_skin[playerid] + 1);

		case 1:
			CharacterShowSkin(playerid, g_change_skin[playerid] - 1);

		case 2:
		{
			CharacterFinish(playerid);

			return;
		}

		default:
			return;
	}


	ShowMenuForPlayer(g_homeless_menu, playerid);
}


static stock CharacterAskRace(playerid)
{
	return Dialog_Open(
		playerid,
		Dialog:CharRace,
		DIALOG_STYLE_LIST,
		"Выберите расу персонажа",
		"Европеец\nАфроамериканец\nАзиат\nЛатиноамериканец",
		"Выбрать",
		""
	);
}


// Nobody can play without a character
static stock CharacterRefuse(playerid)
{
	if(g_kick_timer[playerid] != -1) // is being kicked already
		return 1;


	SendClientMessage(playerid, COLOR_DANGER, " * Для выхода из игры используйте /q(uit)");
	KickPlayer(playerid, KICK_SILENT);


	return 1;
}


DialogResponse:CharSex(playerid, response, listitem, inputtext[])
{
	g_player_info[playerid][pi_sex] = response ? 1 : 0; // the buttons are a man and a woman

	return CharacterAskRace(playerid);
}


DialogResponse:CharRace(playerid, response, listitem, inputtext[])
{
	new const RACES[][] = {"Европейскую", "Афроамериканскую", "Азиатскую", "Латиноамериканскую"};

	if(!response)
		return CharacterRefuse(playerid);


	if(!(0 <= listitem < sizeof RACES))
		return 1;


	g_player_info[playerid][pi_race] = listitem + 1;

	new text[64];

	format(text, sizeof text, "Вы уверены, что хотите выбрать %s расу?", RACES[listitem]);


	return Dialog_Open(playerid, Dialog:CharRaceConfirm, DIALOG_STYLE_MSGBOX, "Подтверждение", text, "ОК", "Отмена");
}


static stock CharacterAskLanguage(playerid)
{
	new list[80] = "Английский";

	for(new i = 0; i < sizeof LANGUAGES; i++)
		format(list, sizeof list, "%s\n%s", list, LANGUAGES[i][lng_name]);

	return Dialog_Open(playerid, Dialog:CharLanguage, DIALOG_STYLE_LIST, "Выберите язык персонажа:", list, "Выбрать", "");
}


DialogResponse:CharRaceConfirm(playerid, response, listitem, inputtext[])
{
	return response ? CharacterAskLanguage(playerid) : CharacterAskRace(playerid);
}


DialogResponse:CharLanguage(playerid, response, listitem, inputtext[])
{
	if(!response)
		return CharacterRefuse(playerid);


	if(!(0 <= listitem <= sizeof LANGUAGES))
		return 1;


	new
		name[LEN_LANGUAGE_NAME] = "Английский",
		spoken[LEN_LANGUAGE_NAME] = "Английском",
		usage[16] = "стандартный чат",
		text[320];

	if(listitem > 0)
	{
		new
			language = listitem - 1,
			E_PLAYER_INFO:skill = LANGUAGES[language][lng_skill];

		g_player_info[playerid][skill] = LANGUAGE_SKILL_MAX;
		format(name, sizeof name, "%s", LANGUAGES[language][lng_name]);
		format(spoken, sizeof spoken, "%s", LANGUAGES[language][lng_spoken]);
		format(usage, sizeof usage, "/%s текст", LANGUAGES[language][lng_command]);
	}


	format(
		text,
		sizeof text,
		"Вы уверены, что хотите выбрать основным языком персонажа %s?\n\n\
		- Во время развития персонажа вы сможете изучить несколько языков\n\
		- Для изучения языка слушайте речь собеседника\n\
		- Для разговора на %s языке используйте: %s",
		name,
		spoken,
		usage
	);


	return Dialog_Open(playerid, Dialog:CharLanguageConfirm, DIALOG_STYLE_MSGBOX, "Подтверждение", text, "ОК", "Отмена");
}


// The room where the clothes are chosen, in a random virtual world
stock CharacterEnterRoom(playerid)
{
	SetPlayerVirtualWorldEx(playerid, 2 + random(100));
	SetPlayerPosEx(playerid, 2526.5283, 464.6654, 2635.8408);
	SetPlayerFacingAngle(playerid, 330.7263);
	SetPlayerInteriorEx(playerid, 8);
	SetPlayerCameraPos(playerid, 2527.9097, 467.9457, 2636.8408);
	SetPlayerCameraLookAt(playerid, 2526.5283, 464.6654, 2635.8408);
	ShowMenuForPlayer(g_homeless_menu, playerid);
}


DialogResponse:CharLanguageConfirm(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		g_player_info[playerid][pi_italian] = g_player_info[playerid][pi_japanese] = g_player_info[playerid][pi_russian] = g_player_info[playerid][pi_german] = g_player_info[playerid][pi_spanish] = 0;

		return CharacterAskLanguage(playerid);
	}


	CharacterShowSkin(playerid, 0);
	CharacterEnterRoom(playerid);
	g_change_skin_reg[playerid] = 1;
	SendClientMessage(playerid, COLOR_WARNING, "Используйте клавишу 'Пробел'");
	SendClientMessage(playerid, COLOR_WARNING, "Используйте клавиши 'Вверх' и 'Вниз'");


	return 1;
}


static const JIMMY_BUSES[] =
	"Я тебе уже рассказывал про номера автобусов\n\
	Хочу напомнить:\n\
	\n\
	№ 32 - < внутригородской >\n\
	1. ЖД - железнодорожный вокзал\n\
	2. Бюро LS - Бюро вакансий Лос-Сантос\n\
	3. Автопарк - парк общественного транспорта\n\
	4. Больница LS - Больница Лос-Сантос\n\
	\n\
	№ 33 - < внутригородской >\n\
	1. ЖД - железнодорожный вокзал\n\
	2. Шахта - Работа\n\
	3. Лесопилка - Работа\n\
	4. Завод - Работа\n\
	\n\
	№ 34 - < внутригородской >\n\
	1. ЖД - железнодорожный вокзал\n\
	2. Бюро LS - Бюро вакансий Лос-Сантос\n\
	3. Автошкола - Сан-Фиерро\n\
	4. Бюро SF - Бюро вакансий Сан-Фиерро\n\
	5. Victim - Магазин одежды в Сан-Фиерро\n\
	6. Завод - Работа\n\
	7. Лесопилка - Работа\n\
	\n\
	Также Вокзал предоставляет транспорт в аренду\n\
	Подыщи себе на парковке вокзала подходящий транспорт\n\
	\n\
	И ещё можешь вызвать такси, чтобы тебя забрали\n\
	Воспользуйся телефоном\n\
	\n\
	Я тебе позвоню, когда доберёшься до места";

// The answers to the questions of JimmyCall from the third one
const JIMMY_FIRST_ANSWER = 2;

static const JIMMY_ANSWERS[][] =
{
	"транспорт, как и мопед, можно арендовать, к примеру\n\
	за вокзалом или рядом с больницей в Лос-Сантос\n\
	и ещё где-то, я уж и не помню, на машине ведь езжу!\n\
	Поспрашивай у местных, может, подскажут",
	"Разве я не рассказывал? Хм, видимо, нет\n\
	Права можно получить в городе Сан-Фиерро\n\
	Автошкола находится рядом с вокзалом,\n\
	найти будет не трудно. Используй навигатор! (( /gps ))",
	"Всего на рынке конкурируют 2 фирмы: «Binco» и «Victim»\n\
	Если денег мало, дуй в Binco, там одежда подешевле,\n\
	но минимум потратишь где-то 5 000$\n\
	Если хочешь выглядеть как босс, отправляйся в Victim,\n\
	но и влетит тебе одежда от этой фирмы в 'копеечку'\n\
	Каждый из магазинов есть в GPS-навигаторе\n\
	Проще спросить у него, чем у меня, хехе",
	"Есть два вида рынка. Чёрный рынок – подержанные авто и автосалоны – новые авто\n\
	На первое время я бы посоветовал тебе приобрести авто на чёрном рынке\n\
	Хоть и состояние похуже,\n\
	но если разобьёшь, хоть жалко не будет\n\
	Покупка самого плохонького транспорта обойдётся тебе примерно в 15 000$\n\
	Данные о местонахождении салонов у тебя в GPS, удачи",
	"Хе-хе, какой шустрый\n\
	Сначала тебе нужно набраться опыта на таких работах, как лесопилка или шахта\n\
	Потом рекомендую тебе зайти на биржу труда – это большой небоскрёб недалеко от мэрии\n\
	Биржа есть в навигаторе\n\
	Когда отработаешь какое-то время на бирже, можешь податься хоть в мэрию!\n\
	Но, прежде чем сделать это, зайди на официальный портал штата www.raknet.ru\n\
	",
	"Ну, во-первых, тебе нужно будет накопить хотя бы 45 000$\n\
	После этого можешь спокойно идти и выбирать любой из свободных домов\n\
	Перед входом каждого свободного дома есть табличка, на которой указана вся важная информация,\n\
	такая, как: цена, класс и количество комнат\n\
	Дальше, я думаю, сам разберёшься\n\
	Не болей",
	"Тут всё просто,\n\
	Слушай больше людей, говорящих на другом языке!\n\
	И ты начнёшь запоминать слова и обучаться",
	"Ого, серьёзные намерения\n\
	Если честно, я не много знаю об этом деле\n\
	Говорят, что для своего дела в нашем городе понадобится капитал как минимум в 100 000$!\n\
	Говорили что-то о сложной системе налогов, о проблемах с мафией…\n\
	я бы на твоём месте в это не лез, пока не встанешь на ноги"
};

static stock JimmyOfferWork(playerid)
{
	return Dialog_Open(playerid, Dialog:JimmyWork, DIALOG_STYLE_MSGBOX, "Старый друг",
	"Джимми:\n\n\
	Окей\n\
	У нас в городе без опыта тебя возьмут только на Завод, Лесопилку и Шахту\n\
	В принципе, платят везде одинаково, да и работа одинаково пыльная\n\
	Поэтому выбирай, что приятнее звучит, хе-хе",
	"Ответить", "");
}


static stock JimmyOfferPlaces(playerid)
{
	return Dialog_Open(playerid, Dialog:JimmyWorkChoice, DIALOG_STYLE_LIST, "Куда отправишься?",
	"Я поеду на Завод\n\
	Я хочу поработать на Лесопилке\n\
	Я буду работать на Шахте",
	"Ответить", "");
}


static stock JimmySayBye(playerid, const text[], const button[])
{
	return Dialog_Open(playerid, Dialog:JimmyBye, DIALOG_STYLE_MSGBOX, "Старый друг", text, button, "");
}


static stock JimmyTellBuses(playerid, const intro[])
{
	new text[1200];

	format(text, sizeof text, "Джимми:\n\nОтлично\n%s\n", intro);
	strcat(text, JIMMY_BUSES);

	return JimmySayBye(playerid, text, "Спасибо");
}


stock JimmySaveStage(playerid, stage)
{
	g_player_info[playerid][pi_quest_stage] = stage;
	AccountUpdateInt(playerid, "Ogran", stage);
}


// The first call: the player is in the city and has not heard from Jimmy yet
stock JimmyGreet(playerid)
{
	if(g_player_info[playerid][pi_quest_stage] != 0)
		return;


	if(g_player_info[playerid][pi_level] != 1)
		return;


	Dialog_Open(playerid, Dialog:JimmyMeet, DIALOG_STYLE_MSGBOX, "Старый друг",
	"Джимми:\n\n\
	Наконец-то ты стал доступен!\n\
	Добрался, судя по всему\n\
	В поезде ты писал мне смс-ку, что хочешь найти работу в этом городе\n\
	Есть тут несколько вариантов… ой, я тебя там не отвлекаю?\n\n\
	Есть время выслушать?",
	"Да", "Позже");
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_USECELLPHONE);
	SetPlayerAttachedObjectEx(playerid, 9, 330, 6);
}


// The first job is found, the next aim is the driving school
stock JimmyOnFirstJob(playerid)
{
	if(g_player_info[playerid][pi_quest_stage] != 2)
		return;


	Dialog_Message(playerid, "Старый друг",
	"Джимми:\n\n\
	Отлично\n\
	Ты добрался до своей первой работы\n\
	Я же предупреждал, что тут не много платят?\n\
	Так вот, всё зависит от тебя самого, будешь прохлаждаться - получишь копейки\n\
	Я бы на твоём месте сейчас постарался заработать на права\n\
	Тебе всего лишь нужно накопить 50$ и отправляться в автошколу\n\
	Я тебе перезвоню, когда наберёшь деньги, удачи",
	"Спасибо");
	GpsStart(playerid, 1, -2026.0591, -100.1729, 35.1641, 0.0, 0.0, 0.0, 8);
	JimmySaveStage(playerid, 3);
}


// licensed - the player had got the licence before Jimmy asked for it
stock JimmyOfferArmy(playerid, bool:licensed)
{
	new text[360];

	format(
		text,
		sizeof text,
		"Джимми:\n\n\
	Привет\n\
	У меня возникли проблемы в Либерти-Сити\n\n\
	Давай я по-быстрому тебе объясню, что делать дальше\n\
	%s\
	Как я понимаю, ты уже освоился немного в городе\n\
	Я тут поговорил со знакомым насчёт тебя\n\n\
	Он служит в армии, попробуй попасть туда на службу\n\n\
	Что думаешь?",
		licensed ? "Я забыл, что у тебя уже есть права, прости\n" : ""
	);

	return Dialog_Open(playerid, Dialog:JimmyArmy, DIALOG_STYLE_MSGBOX, "Старый друг", text, "Ответить", "");
}


DialogResponse:JimmyMeet(playerid, response, listitem, inputtext[])
{
	if(!response)
		return JimmySayBye(playerid, "Джимми:\n\nЛады, тогда позвони, как освободишься. Мой номер: 555333", "Хорошо");


	JimmySaveStage(playerid, 1);


	return JimmyOfferWork(playerid);
}


DialogResponse:JimmyBye(playerid, response, listitem, inputtext[])
{
	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObjectEx(playerid, 9);

	return 1;
}


DialogResponse:JimmyWork(playerid, response, listitem, inputtext[])
{
	return response ? JimmyOfferPlaces(playerid) : JimmyOfferWork(playerid);
}


DialogResponse:JimmyCall(playerid, response, listitem, inputtext[])
{
	if(response)
	{
		Dialog_Open(
			playerid,
			Dialog:JimmyQuestions,
			DIALOG_STYLE_LIST,
			"Джимми: Я слушаю",
			"\
				Как заработать денег?\n\
				Как добраться до работы?\n\
				Где можно арендовать транспорт?\n\
				Как получить права?\n\
				Где купить одежду?\n\
				Где купить транспорт?\n\
				Я хочу устроиться в какую-нибудь организацию!\n\
				Хочу приобрести дом!\n\
				Где изучить другие языки?\n\
				Я хочу заняться бизнесом",
			"Сказать",
			"Позже"
		);
	}
	else
		JimmySayBye(playerid, "Джимми:\n\nЭмм.\nА что звонишь тогда?", "Случайно");

	return 1;
}


DialogResponse:JimmyQuestions(playerid, response, listitem, inputtext[])
{
	if(!response)
		return JimmySayBye(playerid, "Джимми:\n\nЭмм.\nА что звонишь тогда?", "Случайно");


	switch(listitem)
	{
		case 0:
			JimmyOfferWork(playerid);

		case 1:
			JimmyTellBuses(playerid, "");

		case JIMMY_FIRST_ANSWER..JIMMY_FIRST_ANSWER + sizeof JIMMY_ANSWERS - 1:
			Dialog_Open(playerid, Dialog:JimmyBye, DIALOG_STYLE_MSGBOX, "Джимми:", JIMMY_ANSWERS[listitem - JIMMY_FIRST_ANSWER], "Спасибо", "");
	}


	return 1;
}


DialogResponse:JimmyArmy(playerid, response, listitem, inputtext[])
{
	if(!response)
		return JimmyOfferArmy(playerid, g_player_info[playerid][pi_quest_stage] == 5);

	return Dialog_Open(playerid, Dialog:JimmyArmyChoice, DIALOG_STYLE_LIST, "Что думаешь?",
	"Я бы хотел пройти службу на авианосце!\n\
	Я бы хотел пройти службу в Зоне 51!\n\
	Что? Какая армия?! Я гангстер",
	"Ответить", "Позже");
}


DialogResponse:JimmyArmyChoice(playerid, response, listitem, inputtext[])
{
	if(!response)
		return JimmySayBye(playerid, "Джимми:\n\nЛады, тогда позвони, как освободишься. Мой номер: 555333", "Хорошо");


	switch(listitem)
	{
		case 0:
			GpsStart(playerid, 1, -1531.8759, 490.1662, 7.1797, 0.0, 0.0, 0.0, 8); // the aircraft carrier

		case 1:
			GpsStart(playerid, 1, 88.7147, 1921.0236, 17.8939, 0.0, 0.0, 0.0, 8); // area 51

		case 2:
			JimmySayBye(playerid, "Джимми:\n\nЛады, тогда отправляйся в гетто, нужна будет помощь - звони. Мой номер: 555333", "Хорошо");
	}


	SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObjectEx(playerid, 9);
	JimmySaveStage(playerid, 7);


	return 1;
}


DialogResponse:JimmyWorkChoice(playerid, response, listitem, inputtext[])
{
	if(!response)
		return JimmyOfferPlaces(playerid);


	switch(listitem)
	{
		case 0:
			GpsStart(playerid, 1, -95.3805, -310.4956, 1.4297, 0.0, 0.0, 0.0, 8);

		case 1:
			GpsStart(playerid, 1, -492.1485, -191.8417, 78.3486, 0.0, 0.0, 0.0, 8);

		case 2:
			GpsStart(playerid, 1, 587.7836, 869.9173, -42.4973, 0.0, 0.0, 0.0, 8);
	}


	if(g_player_info[playerid][pi_quest_stage] < 2) // the question can be asked again later
		JimmySaveStage(playerid, 2);


	return JimmyTellBuses(playerid, "Но тебе нужно добраться до неё\n\nВидишь остановку за забором?\nТебе туда, если ты хочешь сэкономить денег");
}
