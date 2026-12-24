#if defined _admin_admin_dialogs_included
	#endinput
#endif
#define _admin_admin_dialogs_included

// Lines of /ahelp: the index is the admin level, the last row is only for level 8.
// 4096 characters is the limit of a dialog. Add new admin commands here too.

const LEN_PLACE_NAME = 25;
static const ADMIN_HELP[][] =
{
	"",
	"\
	1\t/ahelp\tЭтот список\n\
	1\t/a [текст]\tЧат администрации\n\
	1\t/pm [id] [текст]\tОтветить на жалобу\n\
	1\t/admins\tАдминистраторы в сети\n\
	1\t/ss [id]\tСтатистика игрока\n\
	1\t/recon [id]\tСледить за игроком\n\
	1\t/reoff\tЗакончить слежку\n",
	"\
	2\t/kick [id] [причина]\tКикнуть\n\
	2\t/mute [id] [сек] [причина]\tЗакрыть чат\n\
	2\t/unmute [id]\tОткрыть чат\n\
	2\t/gag [id]\tВынуть кляп\n\
	2\t/morgan [id] [мин] [причина]\tПосадить в тюрьму\n\
	2\t/unmorgan [id]\tВыпустить из тюрьмы\n\
	2\t/freeze [id]\tЗаморозить / разморозить\n\
	2\t/slap [id]\tПодбросить\n\
	2\t/hp\tВылечить себя, починить авто\n\
	2\t/sp\tУбить себя\n\
	2\t/bizf [номер]\tТелепорт к АЗС\n\
	2\t/plrnt [id]\tСеть игрока\n\
	2\t/svrnt\tСеть сервера\n\
	2\t/strtr\tЧастота стримера\n",
	"\
	3\t/ban [id] [дни] [причина]\tЗабанить\n\
	3\t/warn [id] [причина]\tВыдать варн\n\
	3\t/unwarn [id]\tСнять варн\n\
	3\t/skick [id] [причина]\tТихий кик\n\
	3\t/gm [id]\tПроверка на GM взрывом\n\
	3\t/cp [id]\tОчистить чат игроку\n\
	3\t/go [id]\tТелепорт к игроку\n\
	3\t/tp\tСписок мест\n\
	3\t/house [номер]\tТелепорт к дому\n\
	3\t/biz [номер]\tТелепорт к бизнесу\n\
	3\t/gocar [id авто]\tТелепорт к авто\n\
	3\t/inter [1-140]\tТелепорт в интерьер\n\
	3\t/look\tСвободная камера\n\
	3\t/setfuel\tЗаправить своё авто\n",
	"\
	4\t/aban [ник] [дни] [причина]\tБан игрока не в сети\n\
	4\t/unban [ник]\tСнять бан\n\
	4\t/banip [id] [дни] [причина]\tБан по IP\n\
	4\t/uval [id]\tУволить из фракции\n\
	4\t/gethere [id]\tИгрока к себе\n\
	4\t/sethp [id] [кол-во]\tЗадать здоровье\n\
	4\t/mark\tЗапомнить точку\n\
	4\t/gotomark\tТелепорт на точку\n\
	4\t/veh [модель] [цвет] [цвет]\tСоздать авто\n\
	4\t/dveh\tУдалить авто от /veh\n\
	4\t/daveh\tУдалить все авто от /veh\n\
	4\t/scars [id авто]\tРеспавн авто\n\
	4\t/weather [1-50]\tПогода\n\
	4\t/aad [текст]\tОбъявление всем\n\
	4\t/setooc\tОбщий чат вкл / выкл\n\
	4\t/cc\tОчистить чат всем\n",
	"\
	5\t/makeleader [id] [фракция]\tНазначить лидера\n\
	5\t/alead [ник]\tСнять лидера не в сети\n\
	5\t/agiverank [id] [0-4]\tНазначить админа\n\
	5\t/uvaladmin [id]\tСнять админа\n\
	5\t/aadmin [ник]\tСнять админа не в сети\n",
	"\
	6\t/clearinventory [id]\tОчистить инвентарь\n",
	"\
	7\t/setadmin [id] [уровень]\tУровень админа\n",
	"\
	8\t/give [предмет] [кол-во]\tВыдать себе предмет\n\
	8\t/changeskin [1-299]\tСменить свой скин\n\
	8\t/changerakname [ник]\tСменить свой ник\n\
	8\t/ip [id]\tIP игрока\n\
	8\t/banipsvr [IP]\tБан IP на сервере\n\
	8\t/unbanipsvr [IP]\tСнять бан IP\n\
	8\t/reloadbansvr\tОбновить список банов\n\
	8\t/aadr [текст]\tОбъявление от RAKNET\n",
	"\
	9\t/settime [час] [мин]\tВремя\n\
	9\t/setcarhp [id авто] [кол-во]\tПрочность авто\n\
	9\t/gc [x] [y] [z]\tТелепорт по координатам\n\
	9\t/gi [интерьер]\tСменить интерьер\n\
	9\t/gv [мир]\tСменить мир\n\
	9\t/test8 [модель] [x] [y] [z] [r]\tПроверка иконки\n\
	9\t/endserverwork\tВыключить сервер\n",
	"\
	8\t/raknet [id] [текст]\tСказать от лица игрока\n\
	8\t/restart\tПодготовить перезагрузку\n"
};

CMD:ahelp(playerid)
{
	if(g_has_access[playerid] != true)
		return 1;


	static text[MDIALOG_MAX_INFO_SIZE];
	new const level = g_player_info[playerid][pi_admin_level];

	text = "Уровень\tКоманда\tЧто делает\n";

	for(new i = 1; i <= level && i < sizeof ADMIN_HELP - 1; i++)
		strcat(text, ADMIN_HELP[i]);


	if(level == 8)
		strcat(text, ADMIN_HELP[sizeof ADMIN_HELP - 1]);


	Dialog_Open(playerid, Dialog:AdminHelp, DIALOG_STYLE_TABLIST_HEADERS, "Команды администратора", text, "Закрыть", "");


	return 1;
}


DialogResponse:AdminHelp(playerid, response, listitem, inputtext[])
{
	return 1;
}


stock AdminAskPassword(playerid)
{
	return Dialog_Open(playerid, Dialog:AdminPassword, DIALOG_STYLE_INPUT, "Активация", "Введите пароль от административной панели", "Войти", "Отмена");
}


DialogResponse:AdminPassword(playerid, response, listitem, inputtext[])
{
	new const level = g_player_info[playerid][pi_admin_level];

	if(!response)
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы отключены: без пароля от административной панели администратор не может играть");
		KickPlayer(playerid, KICK_SILENT);

		return 1;
	}


	if(level <= 0)
		return 1;


	if(!(5 <= strlen(inputtext) <= 9))
		return AdminAskPassword(playerid);


	if(strval(inputtext) != g_player_info[playerid][pi_panel_code])
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Вы отключены: неверный пароль от административной панели");
		KickPlayer(playerid, KICK_SILENT);

		return 1;
	}


	g_has_access[playerid] = true;
	SendClientMessage(playerid, COLOR_NOTICE, "Вы авторизовались как администратор %i уровня. Список команд: /ahelp", level);

	if(level < 6)
	{
		new text[60];

		format(text, sizeof text, "[A%i][%i] %s авторизовался", level, playerid, g_player_info[playerid][pi_name]);
		AdminMessage(text, COLOR_WHITE);
	}


	if(g_player_info[playerid][pi_registered] == 1)
		JimmyGreet(playerid);


	return 1;
}


DialogResponse:AdminRules(playerid, response, listitem, inputtext[])
{
	if(response)
		AdminAskPassword(playerid);

	return 1;
}


// case 199: return ShowTutorial(playerid);
static enum E_ADMIN_PLACE
{
	ap_name[LEN_PLACE_NAME],
	Float:ap_x,
	Float:ap_y,
	Float:ap_z
}

// The places of /tp, the menu is made of them in this order.
static const ADMIN_PLACES[][E_ADMIN_PLACE] =
{
	{"Мэрия LS", 1432.9669, -1840.0210, 13.5469},
	{"Мэрия SF", -2784.7202, 444.1684, 4.4321},
	{"Мэрия LV", 2548.4746, 1282.9244, 10.6621},
	{"Автошкола", -2107.2996, -88.7908, 35.3273},
	{"Автопарк LS", 832.6531, -1217.1193, 16.9766},
	{"Автопарк SF", -1864.3356, -857.3603, 32.1162},
	{"Автопарк LV", 2810.6990, 1264.5681, 10.7500},
	{"Шахта", 576.7062, 924.7888, -42.9609},
	{"Лесопилка", -454.3372, -15.9536, 55.4036},
	{"Чёрный рынок", -2069.7656, -2436.0923, 30.6250},
	{"Завод", -201.6170, -267.1193, 1.4297},
	{"Бюро LS 21 этаж", 1798.9414, -1303.3754, 125.7266},
	{"Бюро LS 1 этаж", 1787.6660, -1258.2151, 13.6593},
	{"LSPD гараж", 1600.7406, -1688.9608, 5.8906},
	{"SFPD гараж", -1632.2762, 659.5944, -5.2422},
	{"LVPD гараж", 2244.8982, 2485.8613, 3.2734},
	{"FBI", 999.3605, 1077.4600, 10.8203},
	{"Армия LV", 195.1463, 1878.9617, 17.6406},
	{"Армия SF", -1229.9248, 451.9868, 7.1875},
	{"Дальнобойщики LS", 2196.3103, -2283.1555, 13.5469},
	{"Дальнобойщики SF", -1702.7129, -64.8762, 3.5607},
	{"Альхамбра", 1805.9399, -1637.4009, 13.5315},
	{"Автовокзал", 1838.8174, -1864.7212, 13.3828},
	{"Заправка и 24/7 в Getto", 1923.1768, -1792.0381, 13.3828},
	{"Varios Los Aztecas Gang", 1654.3511, -2131.9885, 13.5547},
	{"The Rifa Gang", 2789.0330, -1995.2368, 13.3828},
	{"The Grove St", 2428.7227, -1644.7686, 13.5067},
	{"Ballas Gang", 2152.7524, -1501.2424, 23.9539},
	{"Los Santos Vagos Gang", 2256.7935, -995.1536, 60.7225},
	{"РМ деревня", -2070.9744, -2575.0901, 30.6250},
	{"ЛКН деревня", 281.2757, -145.5145, 1.4297},
	{"Yakuza деревня", -299.5544, 2721.7373, 62.4601},
	{"Triada деревня", -1538.8115, 2513.7961, 56.0024},
	{"SA NEWS LS", 765.3568, -1375.0428, 13.5838},
	{"SA NEWS SF", -1776.0676, 821.4780, 24.8906},
	{"SA NEWS LV", 2493.6809, 981.4066, 10.8203},
	{"Банк LS", 1410.0906, -1649.7352, 13.3828},
	{"Автосалон LS", 1138.1354, -1754.4789, 13.5795},
	{"Маяк", 144.1997, -1949.3585, 3.7734},
	{"Винвуд", 673.7213, -993.2618, 52.5109},
	{"Нефтезавод", 299.7814, 1389.4619, 9.7723},
	{"Казино '4 Дракона'", 2021.9053, 1007.4904, 10.8203},
	{"Казино 'Калигула'", 2194.4907, 1677.4407, 12.3672},
	{"Казино 'Клоунс Покет'", 2224.4739, 1837.2283, 10.8203},
	{"Ферма 50", 1098.7489, -337.5318, 73.9922},
	{"Ферма 72", -1068.8507, -1222.1489, 129.2188},
	{"Ферма 73", -6.6354, 99.6127, 3.1172},
	{"Ферма 74", -78.1084, 66.5577, 3.1172},
	{"Ферма 75", 1926.7415, 135.7675, 33.3741},
	{"Ферма 79", -404.2222, -1481.2859, 25.3882},
	{"Лоурайдер", -2104.9814, -2404.5757, 31.2220},
	{"Легковой", 1139.5615, -1755.1880, 13.2848},
	{"Спорт кары", 2201.0796, 1386.6229, 10.6573},
	{"Байк", -2710.3784, 207.9156, 3.7492},
	{"Внедорожники", 2457.9568, 1007.6469, 10.5815},
	{"Кабриолет", -1977.6523, 1047.4998, 55.4796},
	{"Вагоны", 2136.4189, -1119.4972, 25.1682}
};

stock AdminTeleportOpen(playerid)
{
	new
		menu[sizeof ADMIN_PLACES * 32],
		line[36];

	for(new i = 0; i < sizeof ADMIN_PLACES; i++)
	{
		format(line, sizeof line, "%s%i-%s", i ? "\n" : "", i + 1, ADMIN_PLACES[i][ap_name]);
		strcat(menu, line);
	}


	Dialog_Open(playerid, Dialog:AdminTeleport, DIALOG_STYLE_LIST, "Admin TPL", menu, "Выбрать", "Отмена");
}


DialogResponse:AdminTeleport(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	if(!(0 <= listitem < sizeof ADMIN_PLACES))
		return 1;


	new
		Float:x = ADMIN_PLACES[listitem][ap_x],
		Float:y = ADMIN_PLACES[listitem][ap_y],
		Float:z = ADMIN_PLACES[listitem][ap_z];

	SetPlayerVirtualWorldEx(playerid, 0);

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SetVehiclePosition(GetPlayerVehicleID(playerid), x, y, z);
	else
		SetPlayerPosEx(playerid, x, y, z);


	SetPlayerInteriorEx(playerid, 0);


	return 1;
}


DialogResponse:NickColor(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;


	new colorname;

	switch(listitem)
	{
		case 0:
			colorname = HexToInt("0xFFFFFFFF");

		case 1:
			colorname = HexToInt("0x40808000");

		case 2:
			colorname = HexToInt("0x0080FF00");

		case 3:
			colorname = HexToInt("0x0000FF00");

		case 4:
			colorname = HexToInt("0x0000A000");

		case 5:
			colorname = HexToInt("0x00800000");

		case 6:
			colorname = HexToInt("0x82D3E100");

		case 7:
			colorname = HexToInt("0x70703800");

		case 8:
			colorname = HexToInt("0x82828200");

		case 9:
			colorname = HexToInt("0x00970000");

		case 10:
			colorname = HexToInt("0xB0005800");

		case 11:
			colorname = HexToInt("0x00EAEA00");

		case 12:
			colorname = HexToInt("0xFDCD2B00");

		case 13:
			colorname = HexToInt("0x00808000");

		case 14:
			colorname = HexToInt("0xD3AA2C00");

		case 15:
			colorname = HexToInt("0x91484800");

		case 16:
			colorname = HexToInt("0xD7D70000");

		case 17:
			colorname = HexToInt("0xB50B0B00");

		case 18:
			colorname = HexToInt("0xBF02C100");

		case 19:
			colorname = HexToInt("0xAA980000");

		case 20:
			colorname = HexToInt("0xFFC5A800");
	}


	SendClientMessage(playerid, colorname, "[!] Цвет ника изменён");
	SetPlayerColor(playerid, colorname);


	return 1;
}


DialogResponse:AdminMessage(playerid, response, listitem, inputtext[])
{
	if(!response)
		return 1;

	else if(inputtext[0] == EOS)
		return Dialog_Open(playerid, Dialog:AdminMessage, DIALOG_STYLE_INPUT, "Администрация", "Введите текст сообщения", "Отправить", "Отмена");


	g_flood_report[playerid] = g_unix + 60;

	new string[256];

	format(string, sizeof string, "Жалоба: %s", inputtext);
	SendClientMessage(playerid, 0x0080C0C8, "%s", string);

	SendClientMessage(playerid, 0x0072A8C8, "Ваша жалоба отправлена, ждите ответа");
	format(string, sizeof string, "[PM] Жалоба от %s[%i]: %s", g_player_info[playerid][pi_name], playerid, inputtext);
	AdminMessage(string, 0x009393C8);


	return 1;
}


// ------------------------------------------------------------------ the menu of the admin who watches a player

// The nearest player in this direction (1 or -1) that can be watched, the list goes round. -1 - there is nobody else.
static stock ReconFindNext(playerid, step)
{
	new
		players = GetMaxPlayers(),
		id = g_spectate[playerid];

	for(new i = 1; i < players; i++)
	{
		id = (id + step + players) % players;

		if(g_player_info[id][pi_online] == 0)
			continue;


		if(g_washroom_timer[id] != -1)
			continue;


		switch(GetPlayerState(id))
		{
			case PLAYER_STATE_ONFOOT..PLAYER_STATE_PASSENGER:
				return id;
		}
	}

	return -1;
}


static stock ReconSwitch(playerid, step)
{
	if(g_flood_enter_exit[playerid] > g_unix)
		return;


	g_flood_enter_exit[playerid] = g_unix + 3;

	new
		id = ReconFindNext(playerid, step),
		command_param[5];

	if(id == -1)
		return;


	format(command_param, sizeof command_param, "%i", id);
	callcmd::recon(playerid, command_param);
}


stock ReconOnMenu(playerid, row)
{
	if(g_spectate[playerid] <= -1)
		return;


	new level = g_has_access[playerid] ? g_player_info[playerid][pi_admin_level] : 0;

	switch(row)
	{
		case 0:
			ReconSwitch(playerid, 1);

		case 1:
			ReconSwitch(playerid, -1);

		case 2:
			UpdateSpectate(playerid, g_spectate[playerid]);

		case 3:
			ShowStats(playerid, g_spectate[playerid]);

		case 4:
			if(level >= 2 && AdminIsJunior(playerid, g_spectate[playerid]))
				AdminToggleFreeze(playerid, g_spectate[playerid]);

		case 5:
			if(level >= 3 && AdminIsJunior(playerid, g_spectate[playerid]))
				AdminTestImmortality(playerid, g_spectate[playerid]);

		case 6:
			if(level >= 2 && AdminIsJunior(playerid, g_spectate[playerid]))
				AdminSlap(g_spectate[playerid]);

		case 7:
		{
			if(g_spectate_id[playerid] != -1)
				StopSpectate(playerid);

			return;
		}
	}


	ShowMenuForPlayer(g_recon_menu, playerid);
}
