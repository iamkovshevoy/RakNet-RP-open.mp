#if defined _player_player_reset_included
	#endinput
#endif
#define _player_player_reset_included

// A free slot: nothing of the player who has left goes to the next one with the same id.

static const PlayerEnum:RESET_FIELDS[] =
{
	pID, pAdminLevel, pPanelCode, pReg, pQuestStage,
	pLevel, pExp, pSex, pRace, pSkin, pSkinWear, pHygiene, pEat, pDrink,
	pItalian, pSpanish, pJapanese, pRussian, pGerman,
	pLeader, pMember, pRank, pFDuty, pJob, pJobCash, pCarLic, pWeaponWipe,
	pRCash, pBank, pDonateMoney, pDonate_Rank, pMobile, pPhoneNumber,
	pMuteTime, pWarns, pWarnsNumeric, pWantedPoints, pJailedTime, pJailPlace, pCuffed, pRope,
	pDrugUse, pUnDrugUse, pHealthUse, pWithdrawal,
	pNewsChat, pFactionChat, pAdminChat, pOOCChat, pOnline
};

static stock Reset_Timers(playerid)
{
	Timer_Stop(g_DrinkTimer[playerid]);
	Timer_Stop(g_WashroomTimer[playerid]);
	Timer_Stop(g_TimerOnPlayer2[playerid]);
	Timer_Stop(g_Kicktime[playerid]);
	Timer_Stop(g_Removecartime[playerid]);
	Timer_Stop(g_ActiveTime[playerid]);
	Timer_Stop(g_MessageTimer[playerid]);
	Timer_Stop(g_StolenTimer[playerid]);
	Timer_Stop(g_StolenTimerFarm[playerid]);
	Timer_Stop(g_CarRepairTimer[playerid]);
	Timer_Stop(g_CarResprayTimer[playerid]);
	Timer_Stop(g_DeathTimer[playerid]);
	Timer_Stop(g_ReanimationTimer[playerid]);
	Timer_Stop(g_SearchcoopTimer[playerid]);
	Timer_Stop(g_DoropenTimer[playerid]);
	Timer_Stop(g_ClearwantedTimer[playerid]);
	Timer_Stop(g_HideObjHands[playerid]);
	Timer_Stop(g_ChatAnim[playerid]);
	Timer_Stop(g_GiverTimers[playerid]);
	if(g_CarRefillTimer[playerid] != -1)
	{
		PlayerPlaySound(playerid, 0, 0.0, 0.0, 0.0); // the sound of the pump
		Timer_Stop(g_CarRefillTimer[playerid]);
	}
}

static stock Reset_Account(playerid)
{
	for(new i; i < sizeof(RESET_FIELDS); i++) g_PlayerInfo[playerid][RESET_FIELDS[i]] = 0;
	for(new i; i < 6; i++) g_PlayerInfo[playerid][pGunSkill][i] = 0;
	for(new i; i < 6; i++) g_PlayerInfo[playerid][pGunShoot][i] = 0;
	for(new i; i < 3; i++) g_PlayerInfo[playerid][pSellMessage][i] = 0;
	g_PlayerInfo[playerid][pHouse1] = g_PlayerInfo[playerid][pBiz] = g_PlayerInfo[playerid][pBiz2] = -1;
	g_PlayerInfo[playerid][pAFK] = -2;
	g_PlayerInfo[playerid][pClock] = 1;

	g_PlayerInfo[playerid][pass_hash][0] = g_PlayerInfo[playerid][pass_salt][0] = g_PlayerInfo[playerid][pass_bcrypt][0] = EOS;
	g_PlayerInfo[playerid][pCode][0] = g_PlayerInfo[playerid][pAuthCode][0] = g_PlayerInfo[playerid][pServerCode][0] = EOS;
	g_AccountLevel[playerid] = 0;
	g_HasAccess[playerid] = false;
}

static stock Reset_Inventory(playerid)
{
	for(new i; i < INV_CELLS; i++) g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][i] = g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY_VALUE][i] = 0;
	for(new i; i < 5; i++) g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][i] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][i] = 0;
	for(new i; i < MAX_PLAYER_ATTACHED_OBJECTS; i++)
	{
		if(IsPlayerAttachedObjectSlotUsed(playerid, i)) RemovePlayerAttachedObject_R(playerid, i);
	}
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = g_IdList[playerid] = g_OldList[playerid] = g_OldListOver[playerid] = -1;
	g_IdHouse[playerid] = g_IdFaction[playerid] = g_IdBiz[playerid] = g_IdVehicleinv[playerid] = -1;
	g_LeftSlotId[playerid] = g_Shower[playerid] = g_Showerbuy[playerid] = g_FactionWarehouseId[playerid] = 0;
	g_RubberAmmo[playerid] = g_Tazer[playerid] = g_BoomboxID[playerid] = 0;
}

// Offers between players, dialogs and lists
static stock Reset_Deals(playerid)
{
	g_PlayerFree[playerid] = g_MoneyFree[playerid] = g_PlayerSell[playerid] = g_MoneySell[playerid] = g_ZoneSellId[playerid] = -1;
	g_VehSellId[playerid] = g_VehSellPrice[playerid] = g_SellPrice[playerid] = g_HouseSellId[playerid] = g_HouseSellPrice[playerid] = 0;
	g_DialogSlot[playerid] = g_NumberBiz[playerid] = g_NumberList[playerid] = g_NumberOFSMS[playerid] = 0;
	g_PumpNumber[playerid] = g_AtmId[playerid] = g_AdId[playerid] = g_DealershipPage[playerid] = 0;
	g_PlayeridLeader[playerid] = g_CalledStudio[playerid] = 0;
	g_LoadList[playerid] = g_LoadValue[playerid] = g_LoadIndex[playerid] = 0;
	g_ArmyPass[playerid][0] = g_ArmyPass[playerid][1] = 0;
	g_Mobile[playerid] = INVALID_PLAYER_ID;
	g_PhoneOff[playerid] = 1;
}

static stock Reset_Jobs(playerid)
{
	Job_ClearOnFoot(playerid);
	g_JobDuty[playerid] = g_PlayerJobKey[playerid] = g_PlayerJobCount[playerid] = g_PaydayValue[playerid] = 0;
	g_BusStop[playerid] = g_BusRouteNumber[playerid] = g_BusStopTime[playerid] = g_LastBUS[playerid] = 0;
	g_TransportDuty[playerid] = g_TaxiCash[playerid] = 0;
	g_Practice[playerid] = g_PracticeCheckPoint[playerid] = g_TheoryErrors[playerid] = 0;
	g_BusPoint[playerid] = g_TransportDriver[playerid] = g_WantedMission[playerid] = -1;
	g_AtBusStop[playerid] = false;
}

static stock Reset_Vehicle(playerid)
{
	g_Targetcar[playerid] = g_PlayerRentCar[playerid] = g_IdVeh[playerid] = -1;
	g_CarId[playerid] = g_Rentid[playerid] = g_AntiRemoveCar[playerid] = g_PlayerEnterCheck[playerid] = 0;
	g_DriveDistance[playerid] = 0.0;
	g_UseEnter[playerid] = g_SpeedLimiter[playerid] = false;
}

static stock Reset_World(playerid)
{
	g_Targetplayer[playerid] = g_PlayerAreaID[playerid] = g_PlayerExitCount[playerid] = g_TutState[playerid] = -1;
	g_Spectate[playerid] = g_SpectateID[playerid] = -1;
	g_RequestClass[playerid] = g_ChangeSkinRegStart[playerid] = g_ChangeSkinReg[playerid] = g_ChangeSkin[playerid] = 0;
	g_DeathReason[playerid] = g_DeathCount[playerid] = g_IsAnimating[playerid] = g_AudioStream[playerid] = g_Gateway[playerid] = 0;
	g_PlayerTickCount[playerid] = g_SkipTicks[playerid] = g_BunnyHopTime[playerid] = 0;
	g_OldPos[playerid][0] = g_OldPos[playerid][1] = g_OldPos[playerid][2] = 0.0;
	g_LegalDistance[playerid] = ON_FREEZE_DISTANCE;
	g_AirbreakWait[playerid] = g_Unix + 5;
	SetPlayerColor(playerid, COLOR_WHITE);
}

// Pauses between actions, the warnings of the green zone and the calls to the services
static stock Reset_Pauses(playerid)
{
	g_FloodTickPASS[playerid] = g_FloodTickMYSQL[playerid] = g_FloodTickBIZS[playerid] = g_FloodReport[playerid] = 0;
	Calls_Reset(playerid);
	g_Antidm[playerid] = 0;
}

stock Player_Reset(playerid)
{
	Reset_Timers(playerid);
	Reset_Account(playerid);
	Reset_Inventory(playerid);
	Reset_Deals(playerid);
	Reset_Jobs(playerid);
	Reset_Vehicle(playerid);
	Reset_World(playerid);
	Reset_Pauses(playerid);
	Auth_Reset(playerid);
}
