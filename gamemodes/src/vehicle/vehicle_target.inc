#if defined _vehicle_vehicle_target_included
	#endinput
#endif
#define _vehicle_vehicle_target_included

#include <YSI_Coding\y_hooks>

// The panel of the vehicle the player is looking at.

forward TargetVehicleTimer(playerid, vehicleid);

const Float:VEHICLE_AIM_RADIUS = 30.0;
const Float:VEHICLE_REACH = 5.0; // to the centre of a small vehicle
const Float:VEHICLE_PANEL_RADIUS = 60.0; // farther the panel is removed

stock TargetFindVehicle(playerid)
{
	new target_vehicle = GetPlayerCameraTargetVehicle(playerid);

	if(target_vehicle == INVALID_VEHICLE_ID)
		target_vehicle = VehicleFindInFront(playerid, VEHICLE_AIM_RADIUS);


	if(target_vehicle == INVALID_VEHICLE_ID)
	{
		TargetClear(playerid);

		return INVALID_VEHICLE_ID;
	}


	VehicleSetTarget(playerid, target_vehicle);


	return target_vehicle;
}


stock VehicleSetTarget(playerid, target_vehicle)
{
	g_target_vehicle[playerid] = target_vehicle;

	new target_text[LEN_TARGET_NAME];

	format(target_text, sizeof target_text, "%s - %i", CAR_DATA[g_vehicle_info[target_vehicle][vi_model]][vm_name], target_vehicle);
	TargetSetName(playerid, target_text);
	TargetUpdateVehicle(playerid, target_vehicle);
	TargetShowPanel(playerid);

	TimerStop(g_active_time[playerid]);
	g_active_time[playerid] = SetTimerEx("TargetVehicleTimer", 500, true, "ii", playerid, target_vehicle);
}


// The nearest vehicle within 60 degrees of where the player faces
static stock VehicleFindInFront(playerid, Float:radius)
{
	new
		Float:x,
		Float:y,
		Float:z,
		Float:angle;

	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);

	new const
		Float:forward_x = -floatsin(angle, degrees),
		Float:forward_y = floatcos(angle, degrees);

	new
		nearest = INVALID_VEHICLE_ID,
		Float:best = radius;

	for(new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
	{
		if(!IsVehicleStreamedIn(vehicleid, playerid))
			continue;


		new const Float:distance = GetVehicleDistanceFromPoint(vehicleid, x, y, z);

		if(distance > best)
			continue;


		new
			Float:vehicle_x,
			Float:vehicle_y,
			Float:vehicle_z;

		GetVehiclePos(vehicleid, vehicle_x, vehicle_y, vehicle_z);
		vehicle_x -= x, vehicle_y -= y;

		if(vehicle_x * forward_x + vehicle_y * forward_y < 0.5 * floatsqroot(vehicle_x * vehicle_x + vehicle_y * vehicle_y))
			continue;


		best = distance;
		nearest = vehicleid;
	}

	return nearest;
}


// A long vehicle is reached at its ends too
stock VehicleIsWithinReach(playerid, vehicleid)
{
	if(GetPlayerVehicleID(playerid) == vehicleid)
		return true;


	if(!IsVehicleStreamedIn(vehicleid, playerid))
		return false;


	new
		Float:x,
		Float:y,
		Float:z,
		Float:width,
		Float:length,
		Float:height;

	GetPlayerPos(playerid, x, y, z);
	GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, width, length, height);

	new Float:reach = length / 2.0 + 3.0;

	if(reach < VEHICLE_REACH)
		reach = VEHICLE_REACH;


	return GetVehicleDistanceFromPoint(vehicleid, x, y, z) <= reach;
}


// The vehicle whose inventory the player can open: the own one inside, otherwise the one they stand at
stock VehicleFindToOpen(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);

	if(vehicleid != 0)
		return vehicleid;


	vehicleid = GetPlayerCameraTargetVehicle(playerid);

	if(vehicleid != INVALID_VEHICLE_ID && VehicleIsWithinReach(playerid, vehicleid))
		return vehicleid;


	vehicleid = VehicleFindInFront(playerid, VEHICLE_AIM_RADIUS);

	if(vehicleid != INVALID_VEHICLE_ID && VehicleIsWithinReach(playerid, vehicleid))
		return vehicleid;


	return INVALID_VEHICLE_ID;
}


stock TargetClear(playerid)
{
	TimerStop(g_active_time[playerid]);
	g_target_player[playerid] = g_target_vehicle[playerid] = -1;

	TargetHidePanel(playerid);

	return 1;
}


static stock bool:VehicleKeepsPanel(playerid, vehicleid)
{
	if(g_target_vehicle[playerid] != vehicleid)
		return false;


	if(!GetVehicleModel(vehicleid))
		return false;


	if(IsPlayerInAnyVehicle(playerid))
		return false;


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);


	return GetVehicleDistanceFromPoint(vehicleid, x, y, z) <= VEHICLE_PANEL_RADIUS;
}


public TargetVehicleTimer(playerid, vehicleid)
{
	if(g_active_time[playerid] == -1)
		return 1;


	if(VehicleKeepsPanel(playerid, vehicleid))
		TargetUpdateVehicle(playerid, vehicleid);
	else
		TargetClear(playerid);


	return 1;
}


// The panel is only for the ones on foot
hook OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if((newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER) && g_active_time[playerid] != -1)
		TargetClear(playerid);

	return 1;
}
