#if defined _player_spawn_included
	#endinput
#endif
#define _player_spawn_included

#include <YSI_Coding\y_hooks>

// Where the player appears: the registration, the prison, the hospital or the place where he left.

enum JailCellEnum
{
	Float:jcX,
	Float:jcY,
	Float:jcZ,
	jcWorld,
	jcInterior
}

// pJailPlace 1-3: Los Santos, San Fierro, Las Venturas. 4 is the prison of the administration, everybody is alone there.
static const JAIL_CELLS[4][JailCellEnum] =
{
	{264.1425, 77.4712, 1001.0391, 0, 6},
	{264.1425, 77.4712, 1001.0391, 10, 6},
	{193.7528, 175.2419, 1003.0234, 122, 3},
	{348.4100, 308.2050, 999.1484, 0, 6}
};

static const Float:HOSPITAL_BEDS[5][3] =
{
	{1354.0219,-45.9295,1617.5299},
	{1362.7159,-35.5639,1617.5299},
	{1372.6603,-35.0987,1617.5299},
	{1373.3306,-55.5438,1617.5299},
	{1363.1343,-55.0743,1617.5299}
};

static stock Spawn_ToSkinChoice(playerid)
{
	SetPlayerHealth_R(playerid, 100);
	Character_EnterRoom(playerid);
	SetPlayerSkin(playerid, g_PlayerInfo[playerid][pSkin]);
	g_ChangeSkinRegStart[playerid] = 0;
}

static stock Spawn_ToRegistration(playerid)
{
	g_OldPos[playerid][0] = 2526.5283;
	g_OldPos[playerid][1] = 464.6654;
	g_OldPos[playerid][2] = 2635.8408;

	SetPlayerHealth_R(playerid, 100);
	SetPlayerSkin(playerid,g_PlayerInfo[playerid][pSkin]);
	InterpolateCameraLookAt(playerid, 0, 0, 0, 2129.2029,2026.5090,77.6365, 300,CAMERA_CUT);
	SetPlayerVirtualWorld_R(playerid, 2);
	SetPlayerInterior_R(playerid,0);
	SetPlayerCameraPos(playerid,-2770.5613,2126.1594,160.1641);
	SetPlayerCameraLookAt(playerid,-2707.2617,1851.1492,110.6356);
	Dialog_Open(playerid,Dialog:CharSex,DIALOG_STYLE_MSGBOX,"Выбор пола","Выберите пол персонажа","Мужской","Женский");
}

static stock Spawn_AfterCamera(playerid)
{
	SetPlayerPos_R(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	SetCameraBehindPlayer(playerid);
	g_IsCamMoving[playerid] = false;
	g_Death[playerid] = 0;
}

stock Spawn_ToOldPlace(playerid)
{
	Streamer_UpdateEx(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2], g_PlayerInfo[playerid][pVirtualWorld], g_PlayerInfo[playerid][pInterior]);
	SetPlayerVirtualWorld_R(playerid, g_PlayerInfo[playerid][pVirtualWorld]);
	SetPlayerInterior_R(playerid,g_PlayerInfo[playerid][pInterior]);
	SetPlayerPos_R(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	SetCameraBehindPlayer(playerid);
}

// The one who died gets to the prison instead of the hospital
static stock Spawn_ToCell(playerid)
{
	g_Death[playerid] = 0;

	new place = g_PlayerInfo[playerid][pJailPlace], cell = place - 1;
	if(cell < 0 || cell >= sizeof(JAIL_CELLS)) return;

	SetPlayerVirtualWorld_R(playerid, place == 4 ? playerid : JAIL_CELLS[cell][jcWorld]);
	SetPlayerPos_R(playerid, JAIL_CELLS[cell][jcX], JAIL_CELLS[cell][jcY], JAIL_CELLS[cell][jcZ]);
	SetPlayerInterior_R(playerid, JAIL_CELLS[cell][jcInterior]);
	if(place != 4) SetPlayerFacingAngle(playerid, 263.0160);
}

// Killed in handcuffs while wanted: 5 minutes of prison for a star
static stock Spawn_ToArrest(playerid)
{
	new points = g_PlayerInfo[playerid][pWantedPoints], minutes = points <= 6 ? points * 5 : 0, text[88];
	g_PlayerInfo[playerid][pJailPlace] = 1;
	Spawn_ToCell(playerid);
	SetCameraBehindPlayer(playerid);
	SetPlayerWantedLevel_R(playerid, 0,-1,"-1");

	format(text, sizeof(text), "UPDATE members SET MestoJail=%i,WantedPoints= 0 WHERE member_id=%i", g_PlayerInfo[playerid][pJailPlace], g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, text, "", "");

	g_PlayerInfo[playerid][pJailedTime] = minutes * 60;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы аррестованы время прибывания в тюрьме %i минут", minutes);
}

static stock Spawn_ToHospital(playerid)
{
	new city = random(2), bed = random(sizeof(HOSPITAL_BEDS));
	g_Death[playerid] = 0;
	SetPlayerVirtualWorld_R(playerid, 1 + city);
	SetPlayerPos_R(playerid, HOSPITAL_BEDS[bed][0], HOSPITAL_BEDS[bed][1], HOSPITAL_BEDS[bed][2]);
	SetPlayerInterior_R(playerid,6);
	SendClientMessage(playerid,COLOR_NEON_STAGE_4,"Вас привезли на скорой в больницу %s", city == 0 ? "Лос Сантос" : "Сан Фиерро");
	SendClientMessage(playerid,COLOR_NEON_STAGE_4,"Вы были под анестезией будьте осторожны");

	GivePlayerMoney_J(playerid,-g_PlayerInfo[playerid][pLevel]*100);
	SetPlayerHealth_R(playerid, 20);
	g_PlayerInfo[playerid][pEat] = g_PlayerInfo[playerid][pDrink] = 50;
	setdrink(playerid, 300);
	SetCameraBehindPlayer(playerid);
}

// g_Death is 0 for the living, or the time until which the player waits for the medics
static stock Spawn_ToGame(playerid)
{
	if(g_SpectateID[playerid] != -1) StopSpectate(playerid);
	else if(g_PlayerInfo[playerid][pCuffed] == 1 && g_PlayerInfo[playerid][pWantedPoints] > 0) Spawn_ToArrest(playerid);
	else if(g_PlayerInfo[playerid][pJailedTime] > 0) Spawn_ToCell(playerid);
	else if(g_Death[playerid] == 0) Spawn_ToOldPlace(playerid);
	else if(g_Unix >= g_Death[playerid]) Spawn_ToHospital(playerid);
	else
	{
		Spawn_ToOldPlace(playerid);
		start_death_func(playerid,g_Death[playerid]-g_Unix);
		return;
	}
	SetPlayerTime(playerid,g_Tmphour, g_Tmpminute);
}

hook OnPlayerSpawn(playerid)
{
	g_AirbreakWait[playerid] = g_Unix+10;
	g_PlayerInfo[playerid][pAntiAttack] = g_DeathCount[playerid] = 0;
	if(GetPVarInt(playerid,"deathVAR") == 1) return 1;

	TogglePlayerControllable_R(playerid, 3);
	g_FactionWarehouseId[playerid] = 0;
	if(g_ChangeSkinRegStart[playerid] == 1) Spawn_ToSkinChoice(playerid);
	else if(g_IsCamMoving[playerid]) Spawn_AfterCamera(playerid);
	else if(g_PlayerInfo[playerid][pReg] == 0) Spawn_ToRegistration(playerid);
	else Spawn_ToGame(playerid);
	return 1;
}
