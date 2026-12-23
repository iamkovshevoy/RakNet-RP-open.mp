#if defined _vehicle_vehicle_target_included
	#endinput
#endif
#define _vehicle_vehicle_target_included

#include <YSI_Coding\y_hooks>

// The panel of the vehicle the player is looking at.

forward Detect_Active_Car(playerid,vehicleid);

const Float:VEHICLE_AIM_RADIUS = 30.0;
const Float:VEHICLE_REACH = 5.0; // to the centre of a small vehicle
const Float:VEHICLE_PANEL_RADIUS = 60.0; // farther the panel is removed

stock target_car(playerid)
{
	new targetVehicle = GetPlayerCameraTargetVehicle(playerid);
	if(targetVehicle == INVALID_VEHICLE_ID) targetVehicle = Vehicle_FindInFront(playerid, VEHICLE_AIM_RADIUS);
	if(targetVehicle == INVALID_VEHICLE_ID)
	{
		untarget(playerid);
		return INVALID_VEHICLE_ID;
	}
	Vehicle_SetTarget(playerid, targetVehicle);
	return targetVehicle;
}

stock Vehicle_SetTarget(playerid, targetVehicle)
{
	g_Targetcar[playerid] = targetVehicle;

	new targetText[30];
	format(targetText,sizeof(targetText),"%s - %i",CAR_DATA[g_VehicleInfo[targetVehicle][Model]][vName],targetVehicle);
	Target_SetName(playerid, targetText);
	Target_UpdateVehicle(playerid, targetVehicle);
	Target_ShowPanel(playerid);

	Timer_Stop(g_ActiveTime[playerid]);
	g_ActiveTime[playerid] = SetTimerEx("Detect_Active_Car", 500, true, "ii", playerid,targetVehicle);
}

// The nearest vehicle within 60 degrees of where the player faces
stock Vehicle_FindInFront(playerid, Float:radius)
{
	new Float:x, Float:y, Float:z, Float:angle;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	new const Float:forwardX = -floatsin(angle, degrees), Float:forwardY = floatcos(angle, degrees);

	new nearest = INVALID_VEHICLE_ID, Float:best = radius;
	for(new vehicleid = 1; vehicleid < MAX_VEHICLES; vehicleid++)
	{
		if(!IsVehicleStreamedIn(vehicleid, playerid)) continue;
		new const Float:distance = GetVehicleDistanceFromPoint(vehicleid, x, y, z);
		if(distance > best) continue;

		new Float:vehicleX, Float:vehicleY, Float:vehicleZ;
		GetVehiclePos(vehicleid, vehicleX, vehicleY, vehicleZ);
		vehicleX -= x, vehicleY -= y;
		if(vehicleX * forwardX + vehicleY * forwardY < 0.5 * floatsqroot(vehicleX * vehicleX + vehicleY * vehicleY)) continue;
		best = distance;
		nearest = vehicleid;
	}
	return nearest;
}

// A long vehicle is reached at its ends too
stock Vehicle_IsWithinReach(playerid, vehicleid)
{
	if(GetPlayerVehicleID(playerid) == vehicleid) return true;
	if(!IsVehicleStreamedIn(vehicleid, playerid)) return false;

	new Float:x, Float:y, Float:z, Float:width, Float:length, Float:height;
	GetPlayerPos(playerid, x, y, z);
	GetVehicleModelInfo(GetVehicleModel(vehicleid), VEHICLE_MODEL_INFO_SIZE, width, length, height);
	new Float:reach = length / 2.0 + 3.0;
	if(reach < VEHICLE_REACH) reach = VEHICLE_REACH;
	return GetVehicleDistanceFromPoint(vehicleid, x, y, z) <= reach;
}

// The vehicle whose inventory the player can open: the own one inside, otherwise the one they stand at
stock Vehicle_FindToOpen(playerid)
{
	new vehicleid = GetPlayerVehicleID(playerid);
	if(vehicleid != 0) return vehicleid;

	vehicleid = GetPlayerCameraTargetVehicle(playerid);
	if(vehicleid != INVALID_VEHICLE_ID && Vehicle_IsWithinReach(playerid, vehicleid)) return vehicleid;
	vehicleid = Vehicle_FindInFront(playerid, VEHICLE_AIM_RADIUS);
	if(vehicleid != INVALID_VEHICLE_ID && Vehicle_IsWithinReach(playerid, vehicleid)) return vehicleid;
	return INVALID_VEHICLE_ID;
}

stock untarget(playerid)
{
	Timer_Stop(g_ActiveTime[playerid]);
	g_Targetplayer[playerid] = g_Targetcar[playerid] = -1;
	
	Target_HidePanel(playerid);
	return 1;
}

static stock bool:Vehicle_KeepsPanel(playerid, vehicleid)
{
	if(g_Targetcar[playerid] != vehicleid || !GetVehicleModel(vehicleid) || IsPlayerInAnyVehicle(playerid)) return false;

	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	return GetVehicleDistanceFromPoint(vehicleid, x, y, z) <= VEHICLE_PANEL_RADIUS;
}

public Detect_Active_Car(playerid,vehicleid)
{
	if(g_ActiveTime[playerid] == -1) return 1;
	if(Vehicle_KeepsPanel(playerid, vehicleid)) Target_UpdateVehicle(playerid, vehicleid);
	else untarget(playerid);
	return 1;
}

// The panel is only for the ones on foot
hook OnPlayerStateChange(playerid, PLAYER_STATE:newstate, PLAYER_STATE:oldstate)
{
	if((newstate == PLAYER_STATE_DRIVER || newstate == PLAYER_STATE_PASSENGER) && g_ActiveTime[playerid] != -1) untarget(playerid);
	return 1;
}
