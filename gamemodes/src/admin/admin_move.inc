#if defined _admin_admin_move_included
	#endinput
#endif
#define _admin_admin_move_included

// How administrators move themselves and others: teleports, flight, spectating.

static enum E_ADMIN_INTERIOR
{
	Float:ai_x,
	Float:ai_y,
	Float:ai_z,
	ai_id
}

// /inter, numbered from 1
static const ADMIN_INTERIORS[][E_ADMIN_INTERIOR] =
{
	{-25.884499, -185.868988, 1003.549988, 17},
	{6.091180, -29.271898, 1003.549988, 10},
	{-30.946699, -89.609596, 1003.549988, 18},
	{-25.132599, -139.066986, 1003.549988, 16},
	{-27.312300, -29.277599, 1003.549988, 4},
	{-26.691599, -55.714897, 1003.549988, 6},
	{-1827.147338, 7.207418, 1061.143554, 14},
	{2.384830, 33.103397, 1199.849976, 1},
	{315.856170, 1024.496459, 1949.797363, 9},
	{286.148987, -40.644398, 1001.569946, 1},
	{286.800995, -82.547600, 1001.539978, 4},
	{296.919983, -108.071999, 1001.569946, 6},
	{314.820984, -141.431992, 999.661987, 7},
	{316.524994, -167.706985, 999.661987, 6},
	{302.292877, -143.139099, 1004.062500, 7},
	{235.508994, 1189.169897, 1080.339966, 3},
	{225.756989, 1240.000000, 1082.149902, 2},
	{223.043991, 1289.259888, 1082.199951, 1},
	{225.630997, 1022.479980, 1084.069946, 7},
	{295.138977, 1474.469971, 1080.519897, 15},
	{328.493988, 1480.589966, 1084.449951, 15},
	{385.803986, 1471.769897, 1080.209961, 15},
	{375.971985, 1417.269897, 1081.409912, 15},
	{490.810974, 1401.489990, 1080.339966, 2},
	{447.734985, 1400.439941, 1084.339966, 2},
	{227.722992, 1114.389893, 1081.189941, 5},
	{260.983978, 1286.549927, 1080.299927, 4},
	{221.666992, 1143.389893, 1082.679932, 4},
	{27.132700, 1341.149902, 1084.449951, 10},
	{-262.601990, 1456.619995, 1084.449951, 4},
	{22.778299, 1404.959961, 1084.449951, 5},
	{140.278000, 1368.979980, 1083.969971, 5},
	{234.045990, 1064.879883, 1084.309937, 6},
	{-68.294098, 1353.469971, 1080.279907, 6},
	{-285.548981, 1470.979980, 1084.449951, 15},
	{-42.581997, 1408.109985, 1084.449951, 8},
	{83.345093, 1324.439941, 1083.889893, 9},
	{260.941986, 1238.509888, 1084.259888, 9},
	{1038.509888, -0.663752, 1001.089966, 3},
	{446.622986, 509.318970, 1001.419983, 12},
	{2216.339844, -1150.509888, 1025.799927, 15},
	{833.818970, 7.418000, 1004.179993, 3},
	{-100.325996, -22.816500, 1000.741943, 3},
	{964.376953, 2157.329834, 1011.019958, 1},
	{-2239.569824, 130.020996, 1035.419922, 6},
	{662.641601, -571.398803, 16.343263, 0},
	{614.581420, -23.066856, 1004.781250, 1},
	{612.508605, -129.236114, 1001.992187, 3},
	{-1786.603759, 1215.553466, 28.531250, 0},
	{-2048.605957, 162.093444, 28.835937, 1},
	{2170.284, 1618.629, 999.9766, 1},
	{1889.975, 1018.055, 31.88281, 10},
	{-2158.719971, 641.287964, 1052.369995, 1},
	{1133.069946, -9.573059, 1000.750000, 12},
	{207.737991, -109.019997, 1005.269958, 15},
	{204.332993, -166.694992, 1000.578979, 14},
	{207.054993, -138.804993, 1003.519958, 3},
	{203.778000, -48.492397, 1001.799988, 1},
	{226.293991, -7.431530, 1002.259949, 5},
	{161.391006, -93.159156, 1001.804687, 18},
	{493.390991, -22.722799, 1000.686951, 17},
	{501.980988, -69.150200, 998.834961, 11},
	{-227.028000, 1401.229980, 27.769798, 18},
	{460.099976, -88.428497, 999.621948, 4},
	{454.973950, -110.104996, 999.717957, 5},
	{452.489990, -18.179699, 1001.179993, 1},
	{681.474976, -451.150970, -25.616798, 1},
	{366.923980, -72.929359, 1001.507812, 10},
	{365.672974, -10.713200, 1001.869995, 9},
	{372.351990, -131.650986, 1001.449951, 5},
	{377.098999, -192.439987, 1000.643982, 17},
	{244.411987, 305.032990, 999.231995, 1},
	{271.884979, 306.631989, 999.325989, 2},
	{291.282990, 310.031982, 999.154968, 3},
	{302.181000, 300.722992, 999.231995, 4},
	{322.197998, 302.497986, 999.231995, 5},
	{346.870025, 309.259033, 999.155700, 6},
	{-959.873962, 1952.000000, 9.044310, 17},
	{388.871979, 173.804993, 1008.389954, 3},
	{220.4109, 1862.277, 13.147, 0},
	{772.112000, -3.898650, 1000.687988, 5},
	{774.213989, -48.924297, 1000.687988, 6},
	{773.579956, -77.096695, 1000.687988, 7},
	{1527.229980, -11.574499, 1002.269958, 3},
	{1523.509888, -47.821198, 1002.269958, 2},
	{2496.049805, -1693.929932, 1014.750000, 3},
	{1263.079956, -785.308960, 1091.959961, 5},
	{1291.725341, -788.319885, 96.460937, 0},
	{516.650, -18.611898, 1001.459961, 3},
	{2464.109863, -1698.659912, 1013.509949, 2},
	{2526.459961, -1679.089966, 1015.500000, 1},
	{2543.659912, -1303.629883, 1025.069946, 2},
	{1212.019897, -28.663099, 1001.089966, 3},
	{744.542969, 1437.669922, 1102.739990, 6},
	{1204.809937, -11.586800, 1001.089966, 2},
	{1204.809937, 13.586800, 1001.089966, 2},
	{940.921997, -17.007000, 1001.179993, 3},
	{964.106995, -53.205498, 1001.179993, 3},
	{-2661.009766, 1415.739990, 923.305969, 3},
	{-2637.449951, 1404.629883, 906.457947, 3},
	{-735.5619504, 484.351318, 1371.952270, 1},
	{-794.8064, 491.6866, 1376.195, 1},
	{-835.2504, 500.9161, 1358.305, 1},
	{-813.431518, 533.231079, 1390.782958, 1},
	{2350.339844, -1181.649902, 1028.000000, 5},
	{2807.619873, -1171.899902, 1025.579956, 8},
	{318.564972, 1118.209961, 1083.979980, 5},
	{1412.639893, -1.787510, 1000.931946, 1},
	{1302.519897, -1.787510, 1000.931946, 18},
	{2522.0, -1673.383911, 14.8, 0},
	{-219.322601, 1410.444824, 27.773437, 18},
	{2324.419922, -1147.539917, 1050.719971, 12},
	{-972.4957, 1060.983, 1358.914, 10},
	{411.625977, -21.433298, 1001.799988, 2},
	{418.652985, -82.639793, 1001.959961, 3},
	{412.021973, -52.649899, 1001.959961, 12},
	{-204.439987, -26.453999, 1002.299988, 16},
	{-204.439987, -8.469600, 1002.299988, 17},
	{-204.439987, -43.652496, 1002.299988, 3},
	{246.783997, 63.900200, 1003.639954, 6},
	{246.375992, 109.245995, 1003.279968, 10},
	{288.745972, 169.350998, 1007.179993, 3},
	{1494.429932, 1305.629883, 1093.289917, 3},
	{-2029.719971, -115.067993, 1035.169922, 3},
	{420.484985, 2535.589844, 10.020289, 10},
	{-2184.751464, 2413.111816, 5.156250, 0},
	{-1397.782470, -203.723114, 1051.346801, 7},
	{-1398.103515, 933.445434, 1041.531250, 15},
	{-1428.809448, -663.595886, 1060.219848, 4},
	{-1486.861816, 1642.145996, 1060.671875, 14},
	{-1401.830000, 107.051300, 1032.273000, 1},
	{1382.615600, 2184.345703, 11.023437, 0},
	{297.9414, -64.3876, 1001.5156, 4},
	{302.1602, -164.7588, 999.6105, 6},
	{614.31, -125.22, 997.99, 3},
	{72.03800201, 394.72299194, 1041.23596191, 5},
	{258.6563, -42.7578, 1001.0234, 14},
	{1887.25000000, 508.48001099, 1204.37194824, 5},
	{1583.48498535, 534.78302002, 1128.39794922, 5},
	{2527.09692383, 464.17098999, 2636.01293945, 8}
};

CMD:inter(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new number;

	if(sscanf(params, "i", number) || !(1 <= number <= sizeof ADMIN_INTERIORS))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /inter [1-%i]", sizeof ADMIN_INTERIORS);


	number--;
	SetPlayerPosEx(playerid, ADMIN_INTERIORS[number][ai_x], ADMIN_INTERIORS[number][ai_y], ADMIN_INTERIORS[number][ai_z]);
	SetPlayerInteriorEx(playerid, ADMIN_INTERIORS[number][ai_id]);


	return 1;
}


CMD:gi(playerid, params[])
{
	if(!AdminHasLevel(playerid, 9))
		return 1;


	new interior;

	if(sscanf(params, "i", interior))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gi [интерьер]");


	SetPlayerInteriorEx(playerid, interior);
	SendClientMessage(playerid, COLOR_DANGER, "Вы в интерьере %i", interior);


	return 1;
}


CMD:gv(playerid, params[])
{
	if(!AdminHasLevel(playerid, 9))
		return 1;


	new world;

	if(sscanf(params, "i", world))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gv [виртуальный мир]");


	SetPlayerVirtualWorldEx(playerid, world);
	SendClientMessage(playerid, COLOR_DANGER, "Вы в мире %i", world);


	return 1;
}


CMD:gc(playerid, params[])
{
	if(!AdminHasLevel(playerid, 9))
		return 1;


	new
		Float:x,
		Float:y,
		Float:z;

	if(sscanf(params, "fff", x, y, z))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gc [x] [y] [z]");


	SetPlayerPosEx(playerid, x, y, z);
	SendClientMessage(playerid, COLOR_DANGER, "Вы телепортировались на координаты %f %f %f", x, y, z);


	return 1;
}


CMD:tp(playerid)
{
	if(AdminHasLevel(playerid, 3))
		AdminTeleportOpen(playerid);

	return 1;
}


// ------------------------------ the marked place ------------------------------

CMD:mark(playerid)
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	g_player_temp[playerid][pt_mark_world] = g_player_info[playerid][pi_virtual_world];
	g_player_temp[playerid][pt_mark_interior] = g_player_info[playerid][pi_interior];
	g_player_temp[playerid][pt_mark_pos][0] = g_old_pos[playerid][0];
	g_player_temp[playerid][pt_mark_pos][1] = g_old_pos[playerid][1];
	g_player_temp[playerid][pt_mark_pos][2] = g_old_pos[playerid][2];
	g_player_temp[playerid][pt_mark_set] = true;
	SendClientMessage(playerid, -1, "Точка телепортирования установлена");


	return 1;
}


CMD:gotomark(playerid)
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	if(!g_player_temp[playerid][pt_mark_set])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Сначала поставьте метку: /mark");


	new
		Float:x = g_player_temp[playerid][pt_mark_pos][0],
		Float:y = g_player_temp[playerid][pt_mark_pos][1],
		Float:z = g_player_temp[playerid][pt_mark_pos][2];

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		SetVehiclePos(GetPlayerVehicleID(playerid), x, y, z);
		g_old_pos[playerid][0] = x;
		g_old_pos[playerid][1] = y;
		g_old_pos[playerid][2] = z;
	}
	else
		SetPlayerPosEx(playerid, x, y, z);


	SetPlayerInteriorEx(playerid, g_player_temp[playerid][pt_mark_interior]);
	SetPlayerVirtualWorldEx(playerid, g_player_temp[playerid][pt_mark_world]);
	SendClientMessage(playerid, COLOR_WHITE, "Вы были телепортированы");


	return 1;
}


// ------------------------------ to a player and back ------------------------------

// Together with the car when the one who moves drives it
static stock AdminMoveTo(playerid, targetid)
{
	SetPlayerInteriorEx(playerid, g_player_info[targetid][pi_interior]);
	SetPlayerVirtualWorldEx(playerid, g_player_info[targetid][pi_virtual_world]);

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
		SetVehiclePosition(GetPlayerVehicleID(playerid), g_old_pos[targetid][0], g_old_pos[targetid][1] + 4, g_old_pos[targetid][2]);
	else
		SetPlayerPosEx(playerid, g_old_pos[targetid][0], g_old_pos[targetid][1] + 2, g_old_pos[targetid][2]);
}


static stock bool:AdminCanMoveTarget(playerid, targetid)
{
	if(!AdminIsTargetOnline(playerid, targetid))
		return false;


	if(GetPlayerState(targetid) != PLAYER_STATE_SPECTATING)
		return true;


	SendClientMessage(playerid, COLOR_WARNING, "[!] Администратор в слежении за игроком");


	return false;
}


CMD:go(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	new targetid = AdminReadTarget(playerid, params, "/go [id]");

	if(targetid != INVALID_PLAYER_ID && AdminCanMoveTarget(playerid, targetid))
		AdminMoveTo(playerid, targetid);


	return 1;
}


CMD:gethere(playerid, params[])
{
	if(!AdminHasLevel(playerid, 4))
		return 1;


	new targetid = AdminReadJunior(playerid, params, "/gethere [id]");

	if(targetid == INVALID_PLAYER_ID)
		return 1;


	if(!AdminCanMoveTarget(playerid, targetid))
		return 1;


	if(g_player_info[targetid][pi_afk] > 2)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в АФК");


	if(g_player_info[targetid][pi_jailed_time] > 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок за решёткой");


	AdminMoveTo(targetid, playerid);
	SendClientMessage(targetid, COLOR_DANGER, "Вас телепортировал администратор RAKNET RP");


	return 1;
}


// ------------------------------ flight and spectating ------------------------------

CMD:look(playerid, params[])
{
	if(!AdminHasLevel(playerid, 3))
		return 1;


	if(GetPlayerState(playerid) == PLAYER_STATE_SPECTATING && !g_player_temp[playerid][pt_flying])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] /reoff - для выхода из режима слежения");


	if(g_player_unofficial_job[playerid][FOOT_JOB_SAWMILL] || g_player_unofficial_job[playerid][FOOT_JOB_MINE] || g_player_unofficial_job[playerid][FOOT_JOB_FACTORY])
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок должен сначала уволиться с работы");


	if(g_is_cam_moving[playerid])
		return 1;


	if(g_player_temp[playerid][pt_flying])
		CancelFlyMode(playerid);
	else
		FlyMode(playerid);


	return 1;
}


CMD:recon(playerid, params[])
{
	if(!g_has_access[playerid])
		return 1;


	if(g_death_timer[playerid] != -1)
		return 1;


	if(IsPlayerInAnyVehicle(playerid))
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть пешком");


	new targetid = AdminReadTarget(playerid, params, "/recon [ID игрока]");

	if(targetid == INVALID_PLAYER_ID || targetid == playerid)
		return 1;


	switch(GetPlayerState(targetid))
	{
		case PLAYER_STATE_ONFOOT, PLAYER_STATE_DRIVER, PLAYER_STATE_PASSENGER:
		{
		}

		default:
		{
			if(g_spectate_id[targetid] != -1 && GetPlayerState(targetid) == PLAYER_STATE_SPECTATING)
				return 1;

			return SendClientMessage(playerid, COLOR_DANGER, "Игрок не вступил в игру");
		}
	}


	if(g_washroom_timer[targetid] != -1)
		return SendClientMessage(playerid, COLOR_DANGER, "Игрок моется, слежение невозможно");


	g_airbreak_wait[playerid] = g_unix + 10;

	if(g_spectate_id[playerid] == -1) // going on to the next player keeps the place
		SpectateSavePlace(playerid);


	StartSpectate(playerid, targetid);
	g_spectate[playerid] = targetid;
	ShowMenuForPlayer(g_recon_menu, playerid);


	return 1;
}


CMD:reoff(playerid)
{
	if(g_has_access[playerid] && g_spectate_id[playerid] != -1)
		StopSpectate(playerid);

	return 1;
}
