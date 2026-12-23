#if defined _admin_noclip_included
	#endinput
#endif
#define _admin_noclip_included

// The flying camera of the administrators.

const Float:FLY_REACH = 6000.0; // the camera goes to a point this far away until the key is released

// upDown and leftRight are the keys of GetPlayerKeys: negative - forward and to the left
static stock Noclip_Move(playerid, upDown, leftRight)
{
	new Float:position[3], Float:front[3];
	GetPlayerCameraPos(playerid, position[0], position[1], position[2]);
	GetPlayerCameraFrontVector(playerid, front[0], front[1], front[2]);

	new const Float:forth = -float(clamp(upDown, -1, 1)) * FLY_REACH, Float:right = float(clamp(leftRight, -1, 1)) * FLY_REACH;
	position[0] += front[0] * forth + front[1] * right;
	position[1] += front[1] * forth - front[0] * right;
	position[2] += front[2] * forth;

	if(g_Noclipdata[playerid][accelmul] <= 1) g_Noclipdata[playerid][accelmul] += ACCEL_RATE;
	MovePlayerObject(playerid, g_Noclipdata[playerid][flyobject], position[0], position[1], position[2], g_MoveSpeed[playerid] * g_Noclipdata[playerid][accelmul]);
	g_Noclipdata[playerid][lastmove] = GetTickCount();
}

stock CancelFlyMode(playerid)
{
	DeletePVar(playerid, "FlyMode");
	TogglePlayerSpectating(playerid, false);
	DestroyPlayerObject(playerid, g_Noclipdata[playerid][flyobject]);
	g_Noclipdata[playerid][cameramode] = CAMERA_MODE_NONE;
	g_LegalDistance[playerid] = ON_FOOT_DISTANCE;
	return 1;
}

stock FlyMode(playerid)
{
	g_IsCreating[playerid] = true;
	GetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	g_Noclipdata[playerid][flyobject] = CreatePlayerObject(playerid, 19300,  g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2], 0.0, 0.0, 0.0); // 19300
	TogglePlayerSpectating(playerid, true);
	AttachCameraToPlayerObject(playerid, g_Noclipdata[playerid][flyobject]);

	g_LegalDistance[playerid] = ON_FLY_DISTANCE;
	SetPVarInt(playerid, "FlyMode", 1);
	g_Noclipdata[playerid][cameramode] = CAMERA_MODE_FLY;
	return 1;
}

// Called 8 times in a second, see clock.inc
stock Noclip_ReadKeys(playerid)
{
	new KEY:keys, ud, lr;
	GetPlayerKeys(playerid, keys, ud, lr);

	new oldUd = g_Noclipdata[playerid][oldUpDown], oldLr = g_Noclipdata[playerid][oldLeftRight];
	if((oldUd != 0 || oldLr != 0) && GetTickCount() - g_Noclipdata[playerid][lastmove] > 100) Noclip_Move(playerid, oldUd, oldLr);
	if(oldUd != ud || oldLr != lr)
	{
		if(ud == 0 && lr == 0) // released
		{
			StopPlayerObject(playerid, g_Noclipdata[playerid][flyobject]);
			g_Noclipdata[playerid][accelmul] = 0.0;
		}
		else Noclip_Move(playerid, ud, lr);
	}
	g_Noclipdata[playerid][oldUpDown] = ud;
	g_Noclipdata[playerid][oldLeftRight] = lr;
}
