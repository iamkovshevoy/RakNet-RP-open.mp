#if defined _world_gates_included
	#endinput
#endif
#define _world_gates_included

#include <YSI_Coding\y_hooks>

// Gates and barriers. The objects and the buttons are in the table GATES of world_data.inc, with the same index.

const MAX_GATES = 11;
const GATE_DRIVING_SCHOOL = 0; // the only one that closes by itself
const Float:GATE_SHIFT = 0.004; // an object that only turns does not move without it

static enum
{
	GATE_CLOSED,
	GATE_OPENING,
	GATE_OPEN,
	GATE_CLOSING
}

static enum E_GATE_MOVE
{
	Float:gmv_x,
	Float:gmv_y,
	Float:gmv_z,
	Float:gmv_speed,
	Float:gmv_rot_x,
	Float:gmv_rot_y,
	Float:gmv_rot_z
}

new g_gate_objects[MAX_GATES];
static g_gate_status[MAX_GATES];

static const OPEN_GATES[MAX_GATES][E_GATE_MOVE] =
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

static const CLOSED_GATES[MAX_GATES][E_GATE_MOVE] =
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

static stock GateMove(gate, const place[E_GATE_MOVE], Float:shift)
{
	MoveDynamicObject(
		g_gate_objects[gate],
		place[gmv_x],
		place[gmv_y],
		place[gmv_z] + shift,
		place[gmv_speed],
		place[gmv_rot_x],
		place[gmv_rot_y],
		place[gmv_rot_z]
	);
}


stock bool:GateOpen(gate)
{
	if(g_gate_status[gate] != GATE_CLOSED)
		return false;


	g_gate_status[gate] = GATE_OPENING;
	GateMove(gate, OPEN_GATES[gate], GATE_SHIFT);


	return true;
}


static stock bool:GateClose(gate)
{
	if(g_gate_status[gate] != GATE_OPEN)
		return false;


	g_gate_status[gate] = GATE_CLOSING;
	GateMove(gate, CLOSED_GATES[gate], -GATE_SHIFT);


	return true;
}


// The button at the gate, only for the state factions
stock GateOnButton(playerid, gate)
{
	if(!GATES_USED[g_player_info[playerid][pi_member]])
		return;


	if(!GateOpen(gate) && !GateClose(gate)) // it is moving
		return;


	PlayerPlaySound(playerid, 45400, 0.0, 0.0, 0.0);
	GestureShowCard(playerid);
	ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.0, 0, 0, 0, 0, 0, 1);
}


hook OnDynamicObjectMoved(objectid)
{
	for(new i = 0; i < MAX_GATES; i++)
	{
		if(g_gate_objects[i] != objectid)
			continue;


		if(g_gate_status[i] != GATE_OPENING)
		{
			g_gate_status[i] = GATE_CLOSED;
			break;
		}


		g_gate_status[i] = GATE_OPEN;
		StopDynamicObject(objectid);

		if(i == GATE_DRIVING_SCHOOL)
			GateClose(i);


		break;
	}

	return 1;
}
