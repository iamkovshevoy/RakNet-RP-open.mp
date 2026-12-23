#if defined _player_needs_included
	#endinput
#endif
#define _player_needs_included

// Eat, drink, hygiene and withdrawal of a player, and the four bars of the inventory window that show them.
// The same bars show the state of a vehicle and the account of a house.

enum
{
	BAR_EAT,
	BAR_DRINK,
	BAR_HYGIENE,
	BAR_WITHDRAWAL
};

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
static stock Bar_Show(playerid, list, bar, Float:value, Float:good, Float:low)
{
	if(g_Shower[playerid] != 1 || g_IdList[playerid] != list) return;

	new const PlayerText:textdraw = g_GuiInventory[playerid][INV_TD_NEED + bar];
	PlayerTextDrawBoxColour(playerid, textdraw, value >= good ? COLOR_NEON_STAGE_1 : value >= low ? COLOR_NEON_STAGE_2 : COLOR_NEON_STAGE_3);
	PlayerTextDrawShow(playerid, textdraw);
}

stock Need_ShowEat(playerid) Bar_Show(playerid, INV_LIST_PLAYER, BAR_EAT, float(g_PlayerInfo[playerid][pEat]), 70.0, 30.0);
stock Need_ShowDrink(playerid) Bar_Show(playerid, INV_LIST_PLAYER, BAR_DRINK, float(g_PlayerInfo[playerid][pDrink]), 70.0, 30.0);
stock Need_ShowHygiene(playerid) Bar_Show(playerid, INV_LIST_PLAYER, BAR_HYGIENE, float(g_PlayerInfo[playerid][pHygiene]), 70.0, 30.0);

// The less the better
stock Need_ShowWithdrawal(playerid) Bar_Show(playerid, INV_LIST_PLAYER, BAR_WITHDRAWAL, float(-g_PlayerInfo[playerid][pWithdrawal]), float(1 - WITHDRAWAL_YELLOW), float(1 - WITHDRAWAL_RED));

stock Need_ShowAll(playerid)
{
	Need_ShowEat(playerid);
	Need_ShowDrink(playerid);
	Need_ShowHygiene(playerid);
	Need_ShowWithdrawal(playerid);
}

// The four bars with their names, after a list that has others
stock Need_ShowPage(playerid)
{
	new const NAMES[][] = {"EAT", "DRINK", "WASH", "DRUG"};
	for(new i; i < sizeof(NAMES); i++) PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_NEED + i], NAMES[i]);
	Need_ShowAll(playerid);
}

stock Vehicle_ShowBars(playerid, vehicleid)
{
	Bar_Show(playerid, INV_LIST_VEHICLE, BAR_VEHICLE_HEALTH, g_VehicleInfo[vehicleid][vehicleHealth], 700.0, 300.0);
	Bar_Show(playerid, INV_LIST_VEHICLE, BAR_VEHICLE_FUEL, g_VehicleInfo[vehicleid][Fuel], 40.0, 10.0);
}

stock House_ShowRentBar(playerid, houseid)
{
	Bar_Show(playerid, INV_LIST_HOUSE, BAR_HOUSE_RENT, float(g_HouseInfo[houseid][hCash]), float(HOUSE_RENT_GOOD), float(g_HouseInfo[houseid][hTakings]));
}

// ------------------------------ values ------------------------------

stock Need_AddEat(playerid, amount) g_PlayerInfo[playerid][pEat] = clamp(g_PlayerInfo[playerid][pEat] + amount, 0, 100);
stock Need_AddDrink(playerid, amount) g_PlayerInfo[playerid][pDrink] = clamp(g_PlayerInfo[playerid][pDrink] + amount, 0, 100);

// Hunger and thirst. Administrators do not suffer.
stock Need_Hurt(playerid)
{
	if(g_PlayerInfo[playerid][pAdminLevel] != 0) return;
	SetPlayerHealth_R(playerid, g_PlayerInfo[playerid][pHealth] - (g_PlayerInfo[playerid][pHealth] > 50.0 ? 10.0 : 5.0));
}

// Puts the skin of the player on, for a dirty one it becomes the skin of a homeless
stock Need_UpdateSkin(playerid)
{
	new const race = g_PlayerInfo[playerid][pRace] - 1;
	if(g_PlayerInfo[playerid][pAdminLevel] == 0 && g_PlayerInfo[playerid][pHygiene] <= 0 && 0 <= race < sizeof(HOMELESS_SKINS_MAN))
	{
		g_PlayerInfo[playerid][pSkin] = g_PlayerInfo[playerid][pSex] == 1 ? HOMELESS_SKINS_MAN[race] : HOMELESS_SKIN_WOMAN;
	}
	SetPlayerSkin(playerid, g_PlayerInfo[playerid][pSkin]);
	PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
}

// ------------------------------ without clothes ------------------------------

// By the sex and the race, the skins that a player has without any clothes
static const DEFAULT_SKINS[2][] =
{
	{251, 139, 138, 140},
	{154, 18, 252, 45}
};

stock bool:Skin_TakeOff(playerid)
{
	new const race = g_PlayerInfo[playerid][pRace] - 1;
	if(!(0 <= race < sizeof(DEFAULT_SKINS[]))) return false;
	g_PlayerInfo[playerid][pSkin] = DEFAULT_SKINS[g_PlayerInfo[playerid][pSex] == 1][race];
	return true;
}

// The clothes are worn out
stock Skin_Tear(playerid, const text[])
{
	if(Skin_TakeOff(playerid)) g_PlayerInfo[playerid][pSkinWear] = 0;
	SetPlayerSkin(playerid, g_PlayerInfo[playerid][pSkin]);
	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
}
