#if defined _nav_road_included
	#endinput
#endif
#define _nav_road_included

// Road graph lookups. The graph is scriptfiles/GPS.dat, loaded by samp-gps-plugin.

// The next node only gives the road direction when it is this close.
const Float:NAV_NEXT_NODE_MAX_DIST = 100.0;

// Facing angle from the first point to the second: 0 is north, 90 is west.
static stock Float:GetAngleBetweenPoints(Float:X1, Float:Y1, Float:X2, Float:Y2)
{
	new Float:angle = atan2(X1 - X2, Y2 - Y1);

	if(angle > 360)
		angle -= 360;

	else if(angle < 0)
		angle += 360;

	return angle;
}


// Finds the road point closest to the player and the facing angle towards the next one
// (0.0 when there is no next one nearby). Returns false when no road point is found.
stock bool:NavGetRoadPoint(playerid, &Float:x, &Float:y, &Float:z, &Float:angle)
{
	new
		Float:px,
		Float:py,
		Float:pz,
		MapNode:node;

	GetPlayerPos(playerid, px, py, pz);

	if(GetClosestMapNodeToPoint(px, py, pz, node) != GPS_ERROR_NONE)
		return false;


	if(GetMapNodePos(node, x, y, z) != GPS_ERROR_NONE)
		return false;


	new
		MapNode:next,
		Float:distance;

	angle = 0.0;

	if(GetClosestMapNodeToPoint(x, y, z, next, node) == GPS_ERROR_NONE
		&& GetDistanceBetweenMapNodes(node, next, distance) == GPS_ERROR_NONE
		&& distance <= NAV_NEXT_NODE_MAX_DIST)
	{
		new
			Float:nx,
			Float:ny,
			Float:nz;

		GetMapNodePos(next, nx, ny, nz);
		angle = GetAngleBetweenPoints(x, y, nx, ny);
	}


	return true;
}
