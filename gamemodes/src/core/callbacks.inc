#if defined _core_callbacks_included
	#endinput
#endif
#define _core_callbacks_included

// The callbacks with one answer. Without them the server or rakcheat would answer another way.
// Everything else is a "hook" of the callback in the module it belongs to. rakcheat checks the connection,
// the spawn, the death, the state, the shots, the pickups and getting into vehicles before the hooks,
// but the keys, clicks, text, damage, checkpoints, areas and leaving a vehicle after them.

// no "Unknown command" from the server
public OnPlayerCommandPerformed(playerid, cmd[], params[], result, flags)
{
	return 1;
}


// the mod spawns the player itself after the login
public OnPlayerRequestSpawn(playerid)
{
	return 0;
}


// not handled by the mod
public OnRconCommand(cmd[])
{
	return 0;
}


// a towed vehicle is not shown moving to the others
public OnTrailerUpdate(playerid, vehicleid)
{
	return 0;
}


// the mod has no editors of objects
public OnPlayerEditAttachedObject(playerid, EDIT_RESPONSE:response, index, modelid, boneid,
Float:fOffsetX, Float:fOffsetY, Float:fOffsetZ,
Float:fRotX, Float:fRotY, Float:fRotZ,
Float:fScaleX, Float:fScaleY, Float:fScaleZ)
{
	return 0;
}


public OnPlayerEditObject(playerid, playerobject, objectid, EDIT_RESPONSE:response,
Float:fX, Float:fY, Float:fZ, Float:fRotX, Float:fRotY, Float:fRotZ)
{
	return 0;
}


public OnPlayerSelectObject(playerid, SELECT_OBJECT:type, objectid, modelid, Float:fX, Float:fY, Float:fZ)
{
	return 0;
}
