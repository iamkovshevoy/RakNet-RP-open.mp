#if defined _admin_noclip_included
	#endinput
#endif
#define _admin_noclip_included

// The flying camera of the administrators.

const Float:ACCEL_RATE = 0.03;

const Float:FLY_REACH = 6000.0; // the camera goes to a point this far away until the key is released

// up_down and left_right are the keys of GetPlayerKeys: negative - forward and to the left
static stock NoclipMove(playerid, up_down, left_right)
{
	new
		Float:position[MAX_COORDS],
		Float:front[MAX_COORDS];

	GetPlayerCameraPos(playerid, position[0], position[1], position[2]);
	GetPlayerCameraFrontVector(playerid, front[0], front[1], front[2]);

	new const
		Float:forth = -float(clamp(up_down, -1, 1)) * FLY_REACH,
		Float:right = float(clamp(left_right, -1, 1)) * FLY_REACH;

	position[0] += front[0] * forth + front[1] * right;
	position[1] += front[1] * forth - front[0] * right;
	position[2] += front[2] * forth;

	if(g_noclip_data[playerid][nc_accelmul] <= 1)
		g_noclip_data[playerid][nc_accelmul] += ACCEL_RATE;


	MovePlayerObject(
		playerid,
		g_noclip_data[playerid][nc_flyobject],
		position[0],
		position[1],
		position[2],
		g_move_speed[playerid] * g_noclip_data[playerid][nc_accelmul]
	);
	g_noclip_data[playerid][nc_lastmove] = GetTickCount();
}


stock CancelFlyMode(playerid)
{
	g_player_temp[playerid][pt_flying] = false;
	TogglePlayerSpectating(playerid, false);
	DestroyPlayerObject(playerid, g_noclip_data[playerid][nc_flyobject]);
	g_noclip_data[playerid][nc_cameramode] = CAMERA_MODE_NONE;
	g_legal_distance[playerid] = ON_FOOT_DISTANCE;

	return 1;
}


stock FlyMode(playerid)
{
	GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	g_noclip_data[playerid][nc_flyobject] = CreatePlayerObject(
		playerid,
		19300,
		g_old_pos[playerid][0],
		g_old_pos[playerid][1],
		g_old_pos[playerid][2],
		0.0,
		0.0,
		0.0
	); // 19300
	TogglePlayerSpectating(playerid, true);
	AttachCameraToPlayerObject(playerid, g_noclip_data[playerid][nc_flyobject]);

	g_legal_distance[playerid] = ON_FLY_DISTANCE;
	g_player_temp[playerid][pt_flying] = true;
	g_noclip_data[playerid][nc_cameramode] = CAMERA_MODE_FLY;

	return 1;
}


// Called 8 times in a second, see clock.inc
stock NoclipReadKeys(playerid)
{
	new
		KEY:keys,
		ud,
		lr;

	GetPlayerKeys(playerid, keys, ud, lr);

	new
		old_ud = g_noclip_data[playerid][nc_old_up_down],
		old_lr = g_noclip_data[playerid][nc_old_left_right];

	if((old_ud != 0 || old_lr != 0) && GetTickCount() - g_noclip_data[playerid][nc_lastmove] > 100)
		NoclipMove(playerid, old_ud, old_lr);


	if(old_ud != ud || old_lr != lr)
	{
		if(ud == 0 && lr == 0) // released
		{
			StopPlayerObject(playerid, g_noclip_data[playerid][nc_flyobject]);
			g_noclip_data[playerid][nc_accelmul] = 0.0;
		}
		else
			NoclipMove(playerid, ud, lr);
	}


	g_noclip_data[playerid][nc_old_up_down] = ud;
	g_noclip_data[playerid][nc_old_left_right] = lr;
}
