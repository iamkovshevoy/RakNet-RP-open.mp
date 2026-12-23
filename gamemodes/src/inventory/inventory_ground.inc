#if defined _inventory_inventory_ground_included
	#endinput
#endif
#define _inventory_inventory_ground_included

// Items lying on the ground: dropping, picking up and stealing.

forward STOLENTIMER(playerid,time);

const D_EVIDENCE = 737;
const D_EVIDENCE_TABLET = 740; // the police studies evidence with it
const D_EVIDENCE_CLEANER = 739; // the mafia destroys evidence with it

// Lays the item on the ground. Returns false if the streamer has no place for it.
static stock bool:DGun_Place(ownerid, number, item, amount, Float:x, Float:y, Float:z, Float:angle, world, interior)
{
	new areaid = CreateDynamicSphere(x, y, z, 1.5, world, interior);
	if(areaid >= MAX_AREAS)
	{
		DestroyDynamicArea(areaid);
		return false;
	}
	new id = g_DGunId[g_DGunCount]; // the next free index
	g_DGunId[g_DGunCount++] = 0;
	g_AreaType[areaid] = D_GUN_AREA_TYPE_1;
	g_AreaId[areaid] = id;

	g_DGunOwnerId[id] = ownerid;
	g_DGunNumberId[id] = number;
	g_DGunItemId[id] = item;
	g_DGunAmmo[id] = amount;
	g_DGunObjectId[id] = CreateDynamicObject(ITEM_INFO[item][Drop_Objectid], x, y, z + ITEM_INFO[item][Drop_coords_z], ITEM_INFO[item][Drop_coords_r], 0.0, angle, world, interior);
	return true;
}

// Removes the item, its area and its object: the index is free again.
stock DGun_Remove(areaid, id)
{
	g_DGunId[--g_DGunCount] = id;
	DestroyDynamicArea(areaid);
	DestroyDynamicObject(g_DGunObjectId[id]);
	g_AreaType[areaid] = g_AreaId[areaid] = g_DGunItemId[id] = g_DGunAmmo[id] = g_DGunType[id] = g_DGunExpireTime[id] = 0;
}

// An item that belongs to nobody, the number of evidence is the account of the criminal.
stock DGun_Object(shopItem,ownerNumber,value,Float:x,Float:y,Float:z,inter,virt)
{
	if(g_DGunCount < MAX_DGUNS) DGun_Place(-1, ownerNumber, shopItem, value, x, y, z, 0.0, virt, inter);
	return 1;
}

static stock bool:DGun_CanDrop(playerid)
{
	if(IsPlayerInAnyVehicle(playerid)) SendClientMessage(playerid, COLOR_WARNING, "[!] Вы находитесь в транспорте");
	else if(g_DGunCount >= MAX_DGUNS) SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Объекты]");
	else return g_PlayerInfo[playerid][pCuffed] != 1 && g_PlayerInfo[playerid][pRope] != 1;
	return false;
}

// Lays the item in front of the player
static stock bool:DGun_Drop(playerid, item, amount)
{
	new Float:x, Float:y, Float:z, Float:angle;
	GetPlayerPos(playerid, x, y, z);
	GetPlayerFacingAngle(playerid, angle);
	x += 0.8 * floatsin(-angle, degrees);
	y += 0.8 * floatcos(-angle, degrees);
	if(!DGun_Place(g_PlayerInfo[playerid][pID], g_PlayerInfo[playerid][pPhoneNumber], item, amount, x, y, z, angle, g_PlayerInfo[playerid][pVirtualWorld], g_PlayerInfo[playerid][pInterior]))
	{
		SendClientMessage(playerid, COLOR_WARNING, "[!] Превышен лимит наземных объектов. [Стример]");
		return false;
	}
	Streamer_Update(playerid); // to see it at once
	return true;
}

stock DGun_DropInventory(playerid)
{
	new id = g_IdSlot[playerid];
	if(g_FloodDropPick[playerid] == g_Unix || id == -1 || !DGun_CanDrop(playerid)) return 1;
	g_FloodDropPick[playerid] = g_Unix;

	new list = g_OldList[playerid], cell = id - INV_TD_FIRST_SLOT;
	if(!DGun_Drop(playerid, g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell], g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell])) return 1;

	Inventory_SetCell(playerid, list, cell, 0, 0);
	UpdateInventorySlot(playerid, 0, id, list);
	g_IdSlot[playerid] = -1;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	return 1;
}

// type: 0 - the player drops it, 1 - it falls out of the hands
stock DGun_DropHands(playerid,type)
{
	new item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
	if(g_FloodDropPick[playerid] == g_Unix || item <= 0 || !DGun_CanDrop(playerid)) return 1;
	g_FloodDropPick[playerid] = g_Unix;

	if(type == 1) ApplyAnimation_R(playerid, "CRIB","CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	else if(type == 0)
	{
		if(ITEM_INFO[item][hands_type] == 1) ApplyAnimation_R(playerid, "CARRY", "putdwn", 6.1, 0, 0, 0, 0, 0,1);
		else ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0,1);
	}
	if(!DGun_Drop(playerid, item, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1])) return 1;

	if(g_Shower[playerid] == 1)
	{
		freeslot(playerid, INV_TD_HANDS);
		PlayerTextDrawHide(playerid, g_GuiInventory[playerid][INV_TD_AMMO]);
	}
	SetPlayerSpecialAction_R(playerid, SPECIAL_ACTION_NONE);
	ResetPlayerGun(playerid);
	g_CarryAnim[playerid] = 0;
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	g_IdSlot[playerid] = -1;
	return 1;
}

// The item goes from the ground to the hands. Returns 0 if there is no space for what was in them.
static stock DGun_Take(playerid, areaid, id)
{
	if(GiveHandsEx(playerid, g_DGunAmmo[id], g_DGunItemId[id]) == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING,"[!] Инвентарь переполнен");
		return 0;
	}
	ShowMessageTD(playerid,"+", 1, g_DGunItemId[id], g_DGunAmmo[id]);
	DGun_Remove(areaid, id);
	return 1;
}

// The police studies evidence, the mafia destroys it, the others call the police.
static stock Evidence_OnFound(playerid)
{
	new hands = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
	if(IsLawFaction(playerid))
	{
		if(hands != D_EVIDENCE_TABLET) SendClientMessage(playerid, COLOR_WARNING,"[!] [Улики] Чтобы изучить улики вам нужен КПК");
		else Dialog_Open(playerid,Dialog:EvidenceStudy,DIALOG_STYLE_MSGBOX,"Улики","Вы нашли улики!\nХотите изучить их?","Ок","Отмена");
	}
	else if(17 <= g_PlayerInfo[playerid][pMember] <= 20)
	{
		if(hands != D_EVIDENCE_CLEANER) SendClientMessage(playerid, COLOR_WARNING,"[!] [Улики] Чтобы уничтожить улики вам нужен Кейс чистильщика");
		else Dialog_Open(playerid,Dialog:EvidenceClean,DIALOG_STYLE_MSGBOX,"Улики","Вы нашли улики!\nХотите уничтожить их?","Ок","Отмена");
	}
	else Dialog_Open(playerid,Dialog:EvidenceReport,DIALOG_STYLE_MSGBOX,"Улики","Вы нашли улики!\nХотите вызвать полицию?","Ок","Отмена");
}

// Picks up what lies near: the police takes the things of others, for the rest it is a theft.
stock DGun_Pick(playerid)
{
	if(g_FloodDropPick[playerid] == g_Unix) return 0;
	g_FloodDropPick[playerid] = g_Unix;

	new areaid = g_PlayerAreaID[playerid];
	if(areaid == -1 || g_AreaType[areaid] != D_GUN_AREA_TYPE_1) return 0;
	new id = g_AreaId[areaid];
	if(g_DGunType[id] != 0) return 0;

	if(g_DGunOwnerId[id] != g_PlayerInfo[playerid][pID])
	{
		if(g_DGunItemId[id] == D_EVIDENCE)
		{
			Evidence_OnFound(playerid);
			return 0;
		}
		if(!IsLawFaction(playerid))
		{
			Dialog_Open(playerid,Dialog:ItemSteal,DIALOG_STYLE_MSGBOX,"Воровство","Вы уверены что хотите украсть это?\nПолиция будет искать вас!","Выбрать","Отмена");
			return 0;
		}
	}
	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 0, 0, 0, 0, 0,1);
	return DGun_Take(playerid, areaid, id);
}

stock stolen_object(playerid,time)
{
	if(g_FloodEnterExit[playerid] > g_Unix) return 1;
	g_FloodEnterExit[playerid] = g_Unix+2;

	Timer_Stop(g_StolenTimer[playerid]);
	ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0,1);
	g_StolenTimer[playerid] = SetTimerEx("STOLENTIMER", 2000, true, "ii", playerid,g_Unix + time);
	return 1;
}

static stock Theft_Stop(playerid)
{
	ApplyAnimation_R(playerid, "CRIB","CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
	Timer_Stop(g_StolenTimer[playerid]);
}

static stock Theft_TakeItem(playerid, areaid, id)
{
	PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0);
	if(!DGun_Take(playerid, areaid, id)) return;

	// evidence for the police
	if(g_PlayerInfo[playerid][pInterior] == 0) DGun_Object(D_EVIDENCE,g_PlayerInfo[playerid][pID],1,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2],g_PlayerInfo[playerid][pInterior],g_PlayerInfo[playerid][pVirtualWorld]);
	SetPlayerChatBubble(playerid,"Что-то украл",COLOR_NEON_STAGE_3,RADIUS_TAG,10000);
}

public STOLENTIMER(playerid,time)
{
	new areaid = g_PlayerAreaID[playerid];
	if(areaid != -1 && g_AreaType[areaid] == D_GUN_AREA_TYPE_1 && g_DGunType[g_AreaId[areaid]] == 0)
	{
		if(g_Unix < time)
		{
			PlayerPlaySound(playerid, 20802, 0.0, 0.0, 0.0);
			ApplyAnimation_R(playerid, "BOMBER", "BOM_Plant_Loop", 4.0, 1, 0, 0, 0, 0,1);
			return 1;
		}
		Theft_TakeItem(playerid, areaid, g_AreaId[areaid]);
	}
	Theft_Stop(playerid);
	return 1;
}
