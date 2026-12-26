#if defined _player_needs_included
	#endinput
#endif
#define _player_needs_included

// Eat, drink, hygiene and withdrawal of a player, and the four bars of the inventory window that show them.
// The same bars show the state of a vehicle and the account of a house.

static enum
{
	BAR_EAT,
	BAR_DRINK,
	BAR_HYGIENE,
	BAR_WITHDRAWAL
}

const BAR_VEHICLE_HEALTH = 0;
const BAR_VEHICLE_FUEL = 1;
const BAR_HOUSE_RENT = 0;
const HOUSE_RENT_GOOD = 7000;

// Minutes without a drug, for an addict. The withdrawal itself is in minute.inc.
const WITHDRAWAL_YELLOW = 8;
const WITHDRAWAL_RED = 13;
const WITHDRAWAL_START = 16; // falls down every minute
const WITHDRAWAL_END = 20;

const HOMELESS_SKIN_WOMAN = 77;
static const HOMELESS_SKINS_MAN[] = {78, 230, 212, 200}; // by the race

// ------------------------------ bars ------------------------------

// Green, yellow or red. The bar is seen only while its list is open.
static stock BarShow(playerid, list, bar, Float:value, Float:good, Float:low)
{
	if(g_inventory_open[playerid] != 1)
		return;


	new const page = g_id_list[playerid];

	if((page >= INV_LIST_SHOP ? INV_LIST_PLAYER : page) != list) // a shop shows the needs of the player
		return;


	new const PlayerText:textdraw = g_gui_inventory[playerid][INV_TD_NEED + bar];

	PlayerTextDrawBoxColour(playerid, textdraw, value >= good ? COLOR_SUCCESS : value >= low ? COLOR_NOTICE : COLOR_DANGER);
	PlayerTextDrawShow(playerid, textdraw);
}


stock NeedShowEat(playerid) BarShow(playerid, INV_LIST_PLAYER, BAR_EAT, float(g_player_info[playerid][pi_eat]), 70.0, 30.0);
stock NeedShowDrink(playerid) BarShow(playerid, INV_LIST_PLAYER, BAR_DRINK, float(g_player_info[playerid][pi_drink]), 70.0, 30.0);
stock NeedShowHygiene(playerid) BarShow(playerid, INV_LIST_PLAYER, BAR_HYGIENE, float(g_player_info[playerid][pi_hygiene]), 70.0, 30.0);

// The less the better
stock NeedShowWithdrawal(playerid) BarShow(playerid, INV_LIST_PLAYER, BAR_WITHDRAWAL, float(-g_player_info[playerid][pi_withdrawal]), float(1 - WITHDRAWAL_YELLOW), float(1 - WITHDRAWAL_RED));

stock NeedShowAll(playerid)
{
	NeedShowEat(playerid);
	NeedShowDrink(playerid);
	NeedShowHygiene(playerid);
	NeedShowWithdrawal(playerid);
}


// The four bars with their names, after a list that has others
stock NeedShowPage(playerid)
{
	new const NAMES[][] = {"EAT", "DRINK", "WASH", "DRUG"};

	for(new i = 0; i < sizeof NAMES; i++)
		PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_NEED + i], NAMES[i]);


	NeedShowAll(playerid);
}


stock VehicleShowBars(playerid, vehicleid)
{
	BarShow(playerid, INV_LIST_VEHICLE, BAR_VEHICLE_HEALTH, g_vehicle_info[vehicleid][vi_vehicle_health], 700.0, 300.0);
	BarShow(playerid, INV_LIST_VEHICLE, BAR_VEHICLE_FUEL, g_vehicle_info[vehicleid][vi_fuel], 40.0, 10.0);
}


stock HouseShowRentBar(playerid, houseid)
{
	BarShow(playerid, INV_LIST_HOUSE, BAR_HOUSE_RENT, float(g_house_info[houseid][hi_cash]), float(HOUSE_RENT_GOOD), float(g_house_info[houseid][hi_takings]));
}


// ------------------------------ values ------------------------------

stock NeedAddEat(playerid, amount) g_player_info[playerid][pi_eat] = clamp(g_player_info[playerid][pi_eat] + amount, 0, 100);
stock NeedAddDrink(playerid, amount) g_player_info[playerid][pi_drink] = clamp(g_player_info[playerid][pi_drink] + amount, 0, 100);

// Hunger and thirst. Administrators do not suffer.
stock NeedHurt(playerid)
{
	if(g_player_info[playerid][pi_admin_level] != 0)
		return;


	SetPlayerHealthEx(playerid, g_player_info[playerid][pi_health] - (g_player_info[playerid][pi_health] > 50.0 ? 10.0 : 5.0));
}


// The skin has changed by itself: the big picture of the open inventory too
static stock SkinShow(playerid)
{
	SetPlayerSkin(playerid, g_player_info[playerid][pi_skin]);

	if(g_inventory_open[playerid] == 1 && g_id_list[playerid] == INV_LIST_PLAYER)
		InventorySetBigSlot(playerid, g_player_info[playerid][pi_skin]);
}


// Clothes put on by a dirty player would be lost. Administrators do not get dirty.
stock bool:NeedIsDirty(playerid)
{
	return g_player_info[playerid][pi_admin_level] == 0 && g_player_info[playerid][pi_hygiene] <= 0;
}


// Puts the skin of the player on, for a dirty one it becomes the skin of a homeless
stock NeedUpdateSkin(playerid)
{
	new const race = g_player_info[playerid][pi_race] - 1;

	if(NeedIsDirty(playerid) && 0 <= race < sizeof HOMELESS_SKINS_MAN)
	{
		if(SKIN_DATA[g_player_info[playerid][pi_skin]][sk_wear] == 0)
			SendClientMessage(playerid, COLOR_WARNING, "[!] Ваша одежда пришла в негодность от грязи. Примите ванну в своём или открытом доме: /hm");


		g_player_info[playerid][pi_skin] = g_player_info[playerid][pi_sex] == 1 ? HOMELESS_SKINS_MAN[race] : HOMELESS_SKIN_WOMAN;
		g_player_info[playerid][pi_skin_wear] = 0;
	}


	SkinShow(playerid);
	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
}


// ------------------------------ without clothes ------------------------------

// By the sex and the race, the skins that a player has without any clothes
static const DEFAULT_SKINS[MAX_SEXES][] =
{
	{251, 139, 138, 140},
	{154, 18, 252, 45}
};

stock bool:SkinTakeOff(playerid)
{
	new const race = g_player_info[playerid][pi_race] - 1;

	if(!(0 <= race < sizeof DEFAULT_SKINS[]))
		return false;


	g_player_info[playerid][pi_skin] = DEFAULT_SKINS[g_player_info[playerid][pi_sex] == 1][race];


	return true;
}


// The clothes are worn out
stock SkinTear(playerid, const text[])
{
	if(SkinTakeOff(playerid))
		g_player_info[playerid][pi_skin_wear] = 0;


	SkinShow(playerid);
	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
}
