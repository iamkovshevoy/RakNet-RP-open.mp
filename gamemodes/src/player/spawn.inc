#if defined _player_spawn_included
	#endinput
#endif
#define _player_spawn_included

#include <YSI_Coding\y_hooks>

// Where the player appears: the registration, the prison, the hospital or the place where he left.

static enum E_JAIL_CELL
{
	Float:jc_x,
	Float:jc_y,
	Float:jc_z,
	jc_world,
	jc_interior
}

// pi_jail_place 1-3: Los Santos, San Fierro, Las Venturas. 4 is the prison of the administration, everybody is alone there.
static const JAIL_CELLS[][E_JAIL_CELL] =
{
	{264.1425, 77.4712, 1001.0391, 0, 6},
	{264.1425, 77.4712, 1001.0391, 10, 6},
	{193.7528, 175.2419, 1003.0234, 122, 3},
	{348.4100, 308.2050, 999.1484, 0, 6}
};

static const Float:HOSPITAL_BEDS[][MAX_COORDS] =
{
	{1354.0219, -45.9295, 1617.5299},
	{1362.7159, -35.5639, 1617.5299},
	{1372.6603, -35.0987, 1617.5299},
	{1373.3306, -55.5438, 1617.5299},
	{1363.1343, -55.0743, 1617.5299}
};

static stock SpawnToSkinChoice(playerid)
{
	SetPlayerHealthEx(playerid, 100);
	CharacterEnterRoom(playerid);
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);
	g_change_skin_reg_start[playerid] = 0;
}


static stock SpawnToRegistration(playerid)
{
	g_old_pos[playerid][0] = 2526.5283;
	g_old_pos[playerid][1] = 464.6654;
	g_old_pos[playerid][2] = 2635.8408;

	SetPlayerHealthEx(playerid, 100);
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);
	InterpolateCameraLookAt(playerid, 0, 0, 0, 2129.2029, 2026.5090, 77.6365, 300, CAMERA_CUT);
	SetPlayerVirtualWorldEx(playerid, 2);
	SetPlayerInteriorEx(playerid, 0);
	SetPlayerCameraPos(playerid, -2770.5613, 2126.1594, 160.1641);
	SetPlayerCameraLookAt(playerid, -2707.2617, 1851.1492, 110.6356);
	Dialog_Open(playerid, Dialog:CharSex, DIALOG_STYLE_MSGBOX, "Выбор пола", "Выберите пол персонажа", "Мужской", "Женский");
}


static stock SpawnAfterCamera(playerid)
{
	SetPlayerPosEx(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	SetCameraBehindPlayer(playerid);
	g_is_cam_moving[playerid] = false;
	g_death[playerid] = 0;
}


stock SpawnToOldPlace(playerid)
{
	Streamer_UpdateEx(
		playerid,
		g_old_pos[playerid][0],
		g_old_pos[playerid][1],
		g_old_pos[playerid][2],
		g_player_info[playerid][pi_virtual_world],
		g_player_info[playerid][pi_interior]
	);
	SetPlayerVirtualWorldEx(playerid, g_player_info[playerid][pi_virtual_world]);
	SetPlayerInteriorEx(playerid, g_player_info[playerid][pi_interior]);
	SetPlayerPosEx(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	SetCameraBehindPlayer(playerid);
}


// The one who died gets to the prison instead of the hospital
static stock SpawnToCell(playerid)
{
	g_death[playerid] = 0;

	new
		place = g_player_info[playerid][pi_jail_place],
		cell = place - 1;

	if(cell < 0 || cell >= sizeof JAIL_CELLS)
		return;


	SetPlayerVirtualWorldEx(playerid, place == 4 ? playerid : JAIL_CELLS[cell][jc_world]);
	SetPlayerPosEx(playerid, JAIL_CELLS[cell][jc_x], JAIL_CELLS[cell][jc_y], JAIL_CELLS[cell][jc_z]);
	SetPlayerInteriorEx(playerid, JAIL_CELLS[cell][jc_interior]);

	if(place != 4)
		SetPlayerFacingAngle(playerid, 263.0160);
}


// Killed in handcuffs while wanted: 5 minutes of prison for a star
static stock SpawnToArrest(playerid)
{
	new
		points = g_player_info[playerid][pi_wanted_points],
		minutes = points <= 6 ? points * 5 : 0,
		text[108];

	g_player_info[playerid][pi_jail_place] = 1;
	SpawnToCell(playerid);
	SetCameraBehindPlayer(playerid);
	SetPlayerWantedLevelEx(playerid, 0, -1, "-1");

	format(
		text,
		sizeof text,
		"UPDATE `"TBL_MEMBERS"` SET `MestoJail` = '%i', `WantedPoints` = '0' WHERE `member_id` = '%i'",
		g_player_info[playerid][pi_jail_place],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, text, "", "");

	g_player_info[playerid][pi_jailed_time] = minutes * 60;
	SendClientMessage(playerid, COLOR_SUCCESS, "Вы арестованы, время пребывания в тюрьме %i минут", minutes);
}


static stock SpawnToHospital(playerid)
{
	new
		city = random(2),
		bed = random(sizeof HOSPITAL_BEDS);

	g_death[playerid] = 0;
	SetPlayerVirtualWorldEx(playerid, 1 + city);
	SetPlayerPosEx(playerid, HOSPITAL_BEDS[bed][0], HOSPITAL_BEDS[bed][1], HOSPITAL_BEDS[bed][2]);
	SetPlayerInteriorEx(playerid, 6);
	SendClientMessage(playerid, COLOR_INFO, "Вас привезли на скорой в больницу %s", city == 0 ? "Лос-Сантос" : "Сан-Фиерро");
	SendClientMessage(playerid, COLOR_INFO, "Вы были под анестезией, будьте осторожны");

	MoneyGiveCash(playerid, -g_player_info[playerid][pi_level] * 100);
	SetPlayerHealthEx(playerid, 20);
	g_player_info[playerid][pi_eat] = g_player_info[playerid][pi_drink] = 50;
	DrinkStart(playerid, 300);
	SetCameraBehindPlayer(playerid);
}


// g_death is 0 for the living, or the time until which the player waits for the medics
static stock SpawnToGame(playerid)
{
	if(g_spectate_id[playerid] != -1)
		StopSpectate(playerid);

	else if(g_player_info[playerid][pi_cuffed] == 1 && g_player_info[playerid][pi_wanted_points] > 0)
		SpawnToArrest(playerid);

	else if(g_player_info[playerid][pi_jailed_time] > 0)
		SpawnToCell(playerid);

	else if(g_death[playerid] == 0)
		SpawnToOldPlace(playerid);

	else if(g_unix >= g_death[playerid])
		SpawnToHospital(playerid);

	else
	{
		SpawnToOldPlace(playerid);
		DeathStart(playerid, g_death[playerid] - g_unix);

		return;
	}


	SetPlayerTime(playerid, g_hour, g_minute);
}


hook OnPlayerSpawn(playerid)
{
	g_airbreak_wait[playerid] = g_unix + 10;
	g_player_info[playerid][pi_anti_attack] = g_death_count[playerid] = 0;

	if(g_player_temp[playerid][pt_wounded])
		return 1;


	TogglePlayerControllableEx(playerid, 3);
	g_faction_warehouse_id[playerid] = 0;

	if(g_change_skin_reg_start[playerid] == 1)
		SpawnToSkinChoice(playerid);

	else if(g_is_cam_moving[playerid])
		SpawnAfterCamera(playerid);

	else if(g_player_info[playerid][pi_registered] == 0)
		SpawnToRegistration(playerid);

	else
		SpawnToGame(playerid);


	return 1;
}
