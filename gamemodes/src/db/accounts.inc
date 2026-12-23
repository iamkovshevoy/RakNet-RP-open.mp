#if defined _db_accounts_included
	#endinput
#endif
#define _db_accounts_included

forward OnPlayerRegisterID(playerid,SessionToken:session);
forward OnPlayerLoginPASS(playerAccountId,playerid,SessionToken:session);
forward GetOWNER(playerAccountId,playerid,ownerTable,SessionToken:session);

// Loads the account and the player's house, business and petrol station.
stock Account_Load(playerid)
{
	new query[80], account = g_PlayerInfo[playerid][pID];
	format(query, sizeof(query), "SELECT * FROM members WHERE member_id=%i LIMIT 0,1", account);
	mysql_tquery(g_SQL, query, "OnPlayerLoginPASS", "iii", account, playerid, _:Session_Get(playerid));

	format(query, sizeof(query), "SELECT ID FROM house WHERE Owned=%i LIMIT 0,1", account);
	mysql_tquery(g_SQL, query, "GetOWNER", "iiii", account, playerid, 1, _:Session_Get(playerid));

	format(query, sizeof(query), "SELECT ID FROM bizzes WHERE Owned=%i LIMIT 0,1", account);
	mysql_tquery(g_SQL, query, "GetOWNER", "iiii", account, playerid, 2, _:Session_Get(playerid));

	format(query, sizeof(query), "SELECT id FROM bizzes_zapravki WHERE Owned=%i LIMIT 0,1", account);
	mysql_tquery(g_SQL, query, "GetOWNER", "iiii", account, playerid, 3, _:Session_Get(playerid));
}

// members_pass_hash gets a random value: the password itself is only in members_pass_bcrypt.
stock Account_Create(playerid)
{
	Database_DisableStrictMode();

	new updateQuery[540];
	mysql_format(g_SQL, updateQuery,sizeof(updateQuery),"INSERT INTO members (name,ip_address,members_pass_hash,members_pass_bcrypt,members_pass_salt,members_display_name,members_seo_name,members_l_display_name,members_l_username,joined,member_group_id) VALUES ('%e','%e',CONCAT('x',LEFT(MD5(UUID()),31)),'%e','%e','%e','%e','%e','%e','%i','3')",
	g_PlayerInfo[playerid][pName],
	g_PlayerInfo[playerid][pIP],
	g_PlayerInfo[playerid][pass_bcrypt],
	g_PlayerInfo[playerid][pass_salt],
	g_PlayerInfo[playerid][pName],
	tolowerR(replaceString(g_PlayerInfo[playerid][pName], "_", "-")),
	tolowerR(g_PlayerInfo[playerid][pName]),
	tolowerR(g_PlayerInfo[playerid][pName]),
	g_Unix);
	mysql_tquery(g_SQL, updateQuery, "OnPlayerRegisterID","ii",playerid, _:Session_Get(playerid));
}

enum AccountFieldEnum
{
	PlayerEnum:afField,
	afColumn[21],
	bool:afSaved // written when the player leaves, the others at the moment they change
};

// The whole numbers of the account and their columns in the table members
static const ACCOUNT_FIELDS[][AccountFieldEnum] =
{
	{pID, "member_id", false},
	{pAdminLevel, "Admin", false},
	{pRace, "Rassa", false},
	{pItalian, "Italy", true},
	{pSpanish, "Ispan", true},
	{pJapanese, "Japan", true},
	{pRussian, "Russia", true},
	{pGerman, "Nemec", true},
	{pCarLic, "CarLic", false},
	{pPanelCode, "Dostup", false},
	{pQuestStage, "Ogran", false}, // Jimmy
	{pLevel, "Level", true},
	{pExp, "Exp", true},
	{pGunSkill, "S_SDPistol", true},
	{pGunSkill + PlayerEnum:1, "S_DesertEagle", true},
	{pGunSkill + PlayerEnum:2, "S_ShotGun", true},
	{pGunSkill + PlayerEnum:3, "S_MP5", true},
	{pGunSkill + PlayerEnum:4, "S_AK47", true},
	{pGunSkill + PlayerEnum:5, "S_M4", true},
	{pReg, "Reg", false},
	{pSkin, "Char", true},
	{pWeaponWipe, "WeaponWipe", false},
	{pLeader, "Leader", true},
	{pMember, "Member", true},
	{pRank, "Rank", true},
	{pJob, "Job", true},
	{pJobCash, "JobCash", true},
	{pSex, "Sex", false},
	{pRCash, "Cash", false},
	{pFDuty, "FDuty", false}, // the gag
	{pBank, "Bank", true},
	{pHygiene, "Gigitna", true},
	{pEat, "DonateMLast", true}, // the hunger
	{pDrink, "Drink", true},
	{pMuteTime, "MuteTime", true},
	{pDonateMoney, "DonateMREAL", false},
	{pDonate_Rank, "DonateRank", false},
	{pMobile, "Mobile", true},
	{pPhoneNumber, "Pnumber", true},
	{pWarns, "Warns", true},
	{pJailedTime, "JailedTime", true},
	{pWantedPoints, "WantedPoints", true},
	{pJailPlace, "MestoJail", true},
	{pCuffed, "Cuffed", false},
	{pSellMessage, "SellMesage0", false},
	{pSellMessage + PlayerEnum:1, "SellMesage1", false},
	{pSellMessage + PlayerEnum:2, "SellMesage2", false},
	{pInterior, "pint", true},
	{pVirtualWorld, "pvir", true},
	{pWarnsNumeric, "WarnsNumeric", true},
	{pTotalDate, "date", true},
	{pHangar, "BanTime", false}, // the hangar
	{pRefer_ID, "ReferID", false},
	{pLastLoginOnServer, "last_login_on_server", true},
	{pLogin_Level, "login_lvl", true},
	{pSkinWear, "Char_Valve", true}
};

stock Account_Save(playerid)
{
	new query[1400] = "UPDATE members SET Online=0";
	for(new i; i < sizeof(ACCOUNT_FIELDS); i++)
	{
		if(!ACCOUNT_FIELDS[i][afSaved]) continue;
		format(query, sizeof(query), "%s,`%s`=%i", query, ACCOUNT_FIELDS[i][afColumn], g_PlayerInfo[playerid][ACCOUNT_FIELDS[i][afField]]);
	}
	format(query, sizeof(query), "%s,Health=%.1f,Bronga=%.1f,Pistol=%i,PistolAmmo=%i,posX=%f,posY=%f,posZ=%f,death=%i WHERE member_id=%i", query,
	g_PlayerInfo[playerid][pHealth],
	g_PlayerInfo[playerid][pArmour],
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1], // what is in the hands
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1],
	g_OldPos[playerid][0],
	g_OldPos[playerid][1],
	g_OldPos[playerid][2],
	g_Death[playerid],
	g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");

	mysql_player_INVENTORY_ALL(playerid);
}

stock mysql_player_update_int(playerid,const VarName[],VarValue)
{
	new bufferText[127];
	format(bufferText,sizeof(bufferText),"UPDATE members SET %s=%i WHERE member_id=%i",VarName,VarValue,g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, bufferText, "", "");
	return 1;
}

public OnPlayerRegisterID(playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	g_PlayerInfo[playerid][pID] = cache_insert_id();
	return 1;
}

static stock Account_ReadFields(playerid)
{
	for(new i; i < sizeof(ACCOUNT_FIELDS); i++)
	{
		g_PlayerInfo[playerid][ACCOUNT_FIELDS[i][afField]] = Cache_GetInt(0, ACCOUNT_FIELDS[i][afColumn]);
	}
	cache_get_value_name(0, "name", g_PlayerInfo[playerid][pName], MAX_PLAYER_NAME);
	cache_get_value_name(0, "email", g_PlayerInfo[playerid][pEmail], 64);
	cache_get_value_name(0, "Refer", g_PlayerInfo[playerid][pRefer], MAX_PLAYER_NAME);
	g_PlayerInfo[playerid][pHealth] = Cache_GetFloat(0, "Health");
	g_PlayerInfo[playerid][pArmour] = Cache_GetFloat(0, "Bronga");

	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] = Cache_GetInt(0, "Pistol"); // what is in the hands
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = Cache_GetInt(0, "PistolAmmo");

	g_OldPos[playerid][0] = Cache_GetFloat(0, "posX");
	g_OldPos[playerid][1] = Cache_GetFloat(0, "posY");
	g_OldPos[playerid][2] = Cache_GetFloat(0, "posZ");
	g_Death[playerid] = Cache_GetInt(0, "death");

	g_PlayerInfo[playerid][pClock] = 1;
	g_PlayerInfo[playerid][pLoginDate] = g_Unix;
}

static stock Account_ReadInventory(playerid)
{
	new column[4];
	for(new i; i < INV_CELLS; i++)
	{
		format(column, sizeof(column), "P%i", i);
		g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][i] = Cache_GetInt(0, column);
		format(column, sizeof(column), "V%i", i);
		g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY_VALUE][i] = Cache_GetInt(0, column);
	}
}

static stock Account_WriteLog(playerid)
{
	new query[150];
	mysql_format(g_SQL, query, sizeof(query), "INSERT INTO smember_log (name,userid,browser,ip,time) VALUES ('%e',%i,'%e','%e',%i)",
	g_PlayerInfo[playerid][pName], g_PlayerInfo[playerid][pID], g_PlayerInfo[playerid][pClientV], g_PlayerInfo[playerid][pIP], g_PlayerInfo[playerid][pLoginDate]);
	mysql_tquery(g_SQL, query, "", "");
}

// What was taken away for the debts and the protection of the account
static stock Account_ShowNotices(playerid)
{
	if(g_PlayerInfo[playerid][pSellMessage][0] > 0)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Забрать часть стоимости дома можно в городском банке");
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Дом был изъят за неуплату по счетам");
	}
	if(g_PlayerInfo[playerid][pSellMessage][1] > 0)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Забрать часть стоимости бизнеса можно в городском банке");
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Бизнес был изъят за неуплату по счетам");
	}
	if(g_PlayerInfo[playerid][pSellMessage][2] > 0)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Забрать часть стоимости бизнеса можно в городском банке");
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Автозаправка изъята за неуплату по счетам");
	}
	if(strlen(g_PlayerInfo[playerid][pCode]) < 5)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Не установлены настройки безопасности");
		SendClientMessage(playerid,COLOR_NEON_STAGE_3,"- Включите максимальную защиту аккаунта в настройках | /mm - меню персонажа");
	}
}

static stock Account_ShowZones(playerid)
{
	GangZoneShowForPlayer(playerid, g_ArmyZones[0], COLOR_ARMY_LV);
	GangZoneShowForPlayer(playerid, g_ArmyZones[1], COLOR_ARMY_SF);
	GangZoneShowForPlayer(playerid, g_ArmyZones[2], COLOR_ARMY_SF);
	for(new i; i < sizeof(g_ZoneInfo); i++) GangZoneShowForPlayer(playerid, g_ZoneIDs[i], TEAM_ZONE_COLORS[g_ZoneInfo[i][zTeam]]);
	for(new i; i < MAX_GANGS; i++) // the zone of a war has the colour of the attackers, as after /capture
	{
		new zoneid = g_GangStats[i][0];
		if(zoneid != -1 && g_ZoneInfo[zoneid][zTeam] == TEAM_GROVE + i) GangZoneFlashForPlayer(playerid, g_ZoneIDs[zoneid], TEAM_ZONE_COLORS[g_GangStats[i][2]]);
	}

}

// Once a day: 4 small gifts, 3 better ones and the main one. The count begins again after a missed day.
static stock Account_GiveDailyGift(playerid)
{
	new level = g_PlayerInfo[playerid][pLogin_Level], gift, away = g_Unix - g_PlayerInfo[playerid][pLastLoginOnServer];
	if(away <= 0) return;

	if(away > 172800) level = 0;
	else if(level < 0) return;
	else
	{
		switch(level)
		{
			case 0..3: gift = 541;
			case 4..6: gift = 542;
			default: gift = 543;
		}
		if(!GiveInventory(playerid,1,gift))
		{
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Инвентарь переполнен, нет места для подарка");
			SendClientMessage(playerid, BOX_COLOR_ON_OVER_GLOBAL, "[Инвентарь] Освободите место в инвентаре и перезайдите в игру");
			return;
		}
		level = level >= 7 ? 0 : level + 1;
	}
	g_PlayerInfo[playerid][pLastLoginOnServer] = g_Unix+86400;
	g_PlayerInfo[playerid][pLogin_Level] = level;
	SendClientMessage(playerid,COLOR_NEON_STAGE_2, "- [%d/7] - Заходи каждый день и получай новые подарки!", level);
	if(gift != 0) ShowMessageTD(playerid,"+",1,gift,1);
}

public OnPlayerLoginPASS(playerAccountId,playerid,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if(!rows) return 1;

	Account_ReadFields(playerid);
	Account_ReadInventory(playerid);
	Auth_Finish(playerid);
	Account_WriteLog(playerid);

	if(g_PlayerInfo[playerid][pAdminLevel] >= 1) Admin_AskPassword(playerid);
	Account_ShowNotices(playerid);
	if(g_PlayerInfo[playerid][pWantedPoints] > 0) SetPlayerWantedLevel(playerid, g_PlayerInfo[playerid][pWantedPoints]);
	GivePlayerMoney(playerid,g_PlayerInfo[playerid][pRCash]);
	Account_ShowZones(playerid);
	SpawnPlayer(playerid);

	if(g_PlayerInfo[playerid][pLevel] < 3 && g_PlayerInfo[playerid][pRefer_ID] == 0)
	{
		SendClientMessage(playerid,COLOR_NEON_STAGE_2,"- Пригласи друга и получайте Призы!");
		SendClientMessage(playerid,COLOR_NEON_STAGE_2,"- Вы пригласили друга или вас пригласили? вам нужно ввести ник вашего друга в настройках персонажа");
	}
	Account_GiveDailyGift(playerid);
	SendClientMessage(playerid,COLOR_NEON_STAGE_2, "- Следующий раз вы получите подарок, при подключении в игру - %s", timestamp_to_date(g_PlayerInfo[playerid][pLastLoginOnServer]));
	return 1;
}

// Asks if the account of an owner still exists, the callback gets the number of the property
stock Owner_Find(owner, const callback[], property)
{
	new query[76];
	format(query, sizeof(query), "SELECT `member_id` FROM `members` WHERE member_id=%i", owner);
	mysql_tquery(g_SQL, query, callback, "i", property);
}

// What the owner gets for the property taken away, at the next login. index: 0 - house, 1 - business, 2 - petrol station
stock Owner_SavePayout(owner, index, payout)
{
	new query[83];
	format(query, sizeof(query), "UPDATE members SET SellMesage%i=%i WHERE member_id=%i", index, payout, owner);
	mysql_tquery(g_SQL, query, "", "");
}

// ownerTable: 1 - house, 2 - business, 3 - petrol station
public GetOWNER(playerAccountId,playerid,ownerTable,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	switch(ownerTable)
	{
		case 1: g_PlayerInfo[playerid][pHouse1] = rows ? Cache_GetInt(0, "ID") : -1;
		case 2: g_PlayerInfo[playerid][pBiz] = rows ? Cache_GetInt(0, "ID") : -1;
		case 3: g_PlayerInfo[playerid][pBiz2] = rows ? Cache_GetInt(0, "id") : -1;
	}
	return 1;
}
