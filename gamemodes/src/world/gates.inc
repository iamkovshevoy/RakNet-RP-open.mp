#if defined _world_gates_included
	#endinput
#endif
#define _world_gates_included

#include <YSI_Coding\y_hooks>

// Gates and barriers. The objects and the buttons are in the table GATES of world_data.inc, with the same index.

const MAX_GATES = 11;
const GATE_DRIVING_SCHOOL = 0; // the only one that closes by itself
const Float:GATE_SHIFT = 0.004; // an object that only turns does not move without it

enum
{
	GATE_CLOSED,
	GATE_OPENING,
	GATE_OPEN,
	GATE_CLOSING
};

enum GateMoveEnum
{
	Float:gmX,
	Float:gmY,
	Float:gmZ,
	Float:gmSpeed,
	Float:gmRotX,
	Float:gmRotY,
	Float:gmRotZ
};

new g_GateObjects[MAX_GATES];
static g_GateStatus[MAX_GATES];

static const OPEN_GATES[MAX_GATES][GateMoveEnum] =
{
	{-2074.83203125, -88.336456298828, 34.864063262939, 0.002, 0.0, 0.0, 90.0},
	{343.5809937, 1796.6629639, 18.0799999, 0.002, 0.0, 360.0, 213.9971924},
	{285.9739990, 1833.5340576, 20.0939999, 1.0, 0.0, 0.0, 90.0},
	{120.9931641, 1941.5478516, 21.7779999, 1.0, 0.0, 0.0, 180.0},
	{1544.6999512, -1630.7469482, 13.0450001, 0.002, 0.0, 0.0, 270.0},
	{-1572.2070312, 658.8759766, 6.8530002, 0.002, 0.0, 0.0, 270.0},
	{-1526.3066406, 481.3867188, 7.0300002, 0.002, 0.0, 0.0, 0.0},
	{-1701.4260254, 687.5479736, 24.7579994, 0.002, 0.0, 0.0, 270.0},
	{2334.5585938, 2440.1953125, 5.7779999, 0.002, 0.0, 0.0, 238.0},
	{2238.2001953, 2450.4257812, 10.5380001, 0.002, 0.0, 0.0, 270.0},
	{-1468.5999756, 501.3999939, 10.8000002, 1.0, 0.0, 0.0, 0.0}
};

static const CLOSED_GATES[MAX_GATES][GateMoveEnum] =
{
	{-2074.83203125, -88.336456298828, 34.864063262939, 0.002, 0.0, 270.0, 90.0},
	{343.5809937, 1796.6629639, 18.0799999, 0.002, 0.0, 270.0, 213.9971924},
	{285.9739990, 1824.5340576, 20.0939999, 1.0, 0.0, 0.0, 90.0},
	{134.9931641, 1941.5478516, 21.7779999, 1.0, 0.0, 0.0, 180.0},
	{1544.6999512, -1630.7469482, 13.0450001, 0.002, 0.0, 270.0, 270.0},
	{-1572.2070312, 658.8759766, 6.8530002, 0.002, 0.0, 270.0, 270.0},
	{-1526.3066406, 481.3867188, 7.0300002, 0.002, 0.0, 270.0, 0.0},
	{-1701.4260254, 687.5479736, 24.7579994, 0.002, 0.0, 90.0, 270.0},
	{2334.5585938, 2440.1953125, 5.7779999, 0.002, 0.0, 270.0, 238.0},
	{2238.2001953, 2450.4257812, 10.5380001, 0.002, 0.0, 270.0, 270.0},
	{-1465.9000244, 501.3999939, 1.5000000, 0.5, 0.0, 0.0, 0.0}
};

static stock Gate_Move(gate, const place[GateMoveEnum], Float:shift)
{
	MoveDynamicObject(g_GateObjects[gate], place[gmX], place[gmY], place[gmZ] + shift, place[gmSpeed], place[gmRotX], place[gmRotY], place[gmRotZ]);
}

stock bool:Gate_Open(gate)
{
	if(g_GateStatus[gate] != GATE_CLOSED) return false;

	g_GateStatus[gate] = GATE_OPENING;
	Gate_Move(gate, OPEN_GATES[gate], GATE_SHIFT);
	return true;
}

static stock bool:Gate_Close(gate)
{
	if(g_GateStatus[gate] != GATE_OPEN) return false;

	g_GateStatus[gate] = GATE_CLOSING;
	Gate_Move(gate, CLOSED_GATES[gate], -GATE_SHIFT);
	return true;
}

// The button at the gate, only for the state factions
stock Gate_OnButton(playerid, gate)
{
	if(!GATES_USED[g_PlayerInfo[playerid][pMember]]) return;
	if(!Gate_Open(gate) && !Gate_Close(gate)) return; // it is moving

	PlayerPlaySound(playerid, 45400, 0.0, 0.0, 0.0);
	Gesture_ShowCard(playerid);
	ApplyAnimation_R(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
}

hook OnDynamicObjectMoved(objectid)
{
	for(new i; i < MAX_GATES; i++)
	{
		if(g_GateObjects[i] != objectid) continue;
		if(g_GateStatus[i] != GATE_OPENING)
		{
			g_GateStatus[i] = GATE_CLOSED;
			break;
		}

		g_GateStatus[i] = GATE_OPEN;
		StopDynamicObject(objectid);
		if(i == GATE_DRIVING_SCHOOL) Gate_Close(i);
		break;
	}
	return 1;
}
