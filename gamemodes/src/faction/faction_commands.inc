#if defined _faction_faction_commands_included
	#endinput
#endif
#define _faction_faction_commands_included

// Commands: member and radio first, then leader, lawyer, army pass and studio, administrator last.

CMD:members(playerid)
{
	new const faction = g_PlayerInfo[playerid][pLeader] != 0 ? g_PlayerInfo[playerid][pLeader] : g_PlayerInfo[playerid][pMember];
	if(faction == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы ни где не состоите");

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Члены организации Он-лайн:");
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline]) continue;
		if(g_PlayerInfo[i][pLeader] == faction) SendClientMessage(playerid, 0x1C8DFFC8, "[%i] %s ранг: Лидер", i, g_PlayerInfo[i][pName]);
		else if(g_PlayerInfo[i][pMember] == faction) SendClientMessage(playerid, 0x1C8DFFC8, "[%i] %s ранг: %i", i, g_PlayerInfo[i][pName], g_PlayerInfo[i][pRank]);
	}
	return 1;
}

CMD:dir(playerid) return callcmd::leaders(playerid);

CMD:leaders(playerid)
{
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Лидеры Он-лайн:");
	foreach(new i: Player)
	{
		if(g_PlayerInfo[i][pOnline] && g_PlayerInfo[i][pLeader] >= 1) SendClientMessage(playerid, 0x1C8DFFC8, "(%s) %s", FACTION_NAMES[g_PlayerInfo[i][pMember]], g_PlayerInfo[i][pName]);
	}
	return 1;
}

const TREASURY_MAX_SUM = 10000; // at once

// The money of the player goes to the treasury of their faction
stock Treasury_Put(playerid, money)
{
	new const faction = g_PlayerInfo[playerid][pMember];
	GivePlayerMoney_J(playerid, -money);
	g_FactionInfo[faction][fTreasury] += money;
	Faction_SaveTreasury(faction);
	SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы положили на счёта фракции %i$", money);
	SetPlayerChatBubble(playerid, "положил деньги на счёта фракции", COLOR_PURPLE, RADIUS_TAG, 10000);
}

CMD:fbankput(playerid, params[])
{
	new money;
	if(g_PlayerInfo[playerid][pMember] == 0) return 1;
	if(sscanf(params, "i", money)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Положить деньги в банк фракци: /fbankput [1 - 10 000$]");
	if(!Faction_IsAtBase(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть на базе фракции");
	if(!(1 <= money <= TREASURY_MAX_SUM)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Положить деньги в банк фракци: /fbankput [1 - 10 000$]");
	if(g_PlayerInfo[playerid][pRCash] < money) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас нет столько денег");
	Treasury_Put(playerid, money);
	return 1;
}

CMD:r(playerid, params[])
{
	new const faction = g_PlayerInfo[playerid][pMember];
	new text[RADIO_MAX], message[180]; // a long one takes two lines in the chat
	if(faction == 0 || Speech_IsBlocked(playerid) || !Radio_Read(playerid, params, "/r [текст]", text)) return 1;

	g_FloodTick2[playerid] = g_Unix + 1;
	format(message, sizeof(message), "[r] [%s] %s: %s", FACTION_RANKS[faction][g_PlayerInfo[playerid][pRank]], g_PlayerInfo[playerid][pName], text);
	FMessage(faction, COLOR_ORANGE, message);
	SetPlayerChatBubble(playerid, "[Рация] %s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
	return 1;
}

// The factions with the radio of the department: the sign in the chat and the lowest rank that may speak
enum DepartmentEnum
{
	dpTag[9],
	dpMinRank
}

static const DEPARTMENTS[12][DepartmentEnum] =
{
	{"", 0},
	{"CH LS", 8},
	{"CH SF", 8},
	{"CH LV", 8},
	{"LSPD", 7},
	{"SFPD", 7},
	{"LVPD", 7},
	{"Medic LS", 5},
	{"Medic SF", 5},
	{"A69", 10},
	{"A51", 10},
	{"FBI", 8}
};

CMD:d(playerid,params[])
{
	new const member = g_PlayerInfo[playerid][pMember], rank = g_PlayerInfo[playerid][pRank];
	new text[RADIO_MAX];
	if(member == 0 || Speech_IsBlocked(playerid) || !Radio_Read(playerid, params, "/d(Департамент) [текст]", text)) return 1;
	if(member < 0 || member >= sizeof(DEPARTMENTS)) return 1;
	if(rank < DEPARTMENTS[member][dpMinRank] || rank > FACTION_RANK_QUANTITY[member]) return SendClientMessage(playerid, COLOR_WARNING,"[!] Вы не уполномочены писать в департамент");

	new message[180]; // a long one takes two lines in the chat
	format(message, sizeof(message), "[D][%s][%s] %s: %s", DEPARTMENTS[member][dpTag], FACTION_RANKS[member][rank], g_PlayerInfo[playerid][pName], text);
	SendTeamMessage(0x00A865C8, message);
	format(message, sizeof(message), "%s сообщает в департамент", g_PlayerInfo[playerid][pName]);
	ProxDetector(5.0, playerid, message, COLOR_PURPLE);
	g_FloodTick2[playerid] = g_Unix+5;
	return 1;
}

// Vehicles of the police, the armies and the FBI: they have a loudspeaker and a computer
stock bool:Police_IsServiceVehicle(vehicleid)
{
	switch(g_VehicleInfo[vehicleid][Faction])
	{
		case 81..83, 88..90: return true;
	}
	return false;
}

CMD:m(playerid, params[])
{
	new text[RADIO_MAX], message[128], name[12];
	if(g_PlayerInfo[playerid][pMember] == 0 || Speech_IsBlocked(playerid)) return 1;
	if(!IsPlayerInAnyVehicle(playerid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с громкоговорителем");
	if(!Radio_Read(playerid, params, "/m [текст]", text)) return 1;
	if(!Police_IsServiceVehicle(GetPlayerVehicleID(playerid))) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны находиться в транспорте с громкоговорителем");

	switch(g_PlayerInfo[playerid][pMember])
	{
		case 4: name = "Полиция ЛС";
		case 5: name = "Полиция СФ";
		case 6: name = "Полиция ЛВ";
		case 9: name = "База 69";
		case 10: name = "Зона 51";
		case 11: name = "FBI";
		default: return 1;
	}
	format(message, sizeof(message), "{{ %s %s: %s }}", name, g_PlayerInfo[playerid][pName], text);
	ProxDetector(80.0, playerid, message, COLOR_NEON_STAGE_2);
	g_FloodTick2[playerid] = g_Unix + 5;
	return 1;
}

CMD:lm(playerid)
{
	return IsDeputy(playerid) ? Leader_OpenMenu(playerid) : 1;
}

stock Faction_Invite(playerid, targetid)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid || !g_PlayerInfo[targetid][pOnline]) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[targetid][pJailedTime] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок в тюрьме");
	if(g_PlayerInfo[targetid][pWarns] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");
	if(g_PlayerInfo[targetid][pMember] >= 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Данный игрок уже где-то состоит");
	if(Business_IsOwner(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");

	new const faction = g_PlayerInfo[playerid][pMember];
	new text[112];
	format(text, sizeof(text), "%s приглашает Вас присоединиться к %s\n- Вы согласны?", g_PlayerInfo[playerid][pName], FACTION_NAMES[faction]);
	if(!Dialog_OpenPartner(targetid, playerid, Dialog:FactionInvite, DIALOG_STYLE_MSGBOX, "Приглашение", text, "Да", "Нет")) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок занят, повторите позже");

	g_PlayeridLeader[targetid] = faction;
	return SendClientMessage(playerid, COLOR_NEON_STAGE_4, "Вы пригласили %s присоединится к %s", g_PlayerInfo[targetid][pName], FACTION_NAMES[faction]);
}

CMD:invite(playerid, params[])
{
	new targetid;
	if(!IsDeputy(playerid)) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /invite [id]");
	return Faction_Invite(playerid, targetid);
}

stock Faction_Fire(playerid, targetid)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	new const faction = g_PlayerInfo[playerid][pMember];
	if(g_PlayerInfo[targetid][pMember] != faction) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в вашей фракции");
	if(g_PlayerInfo[targetid][pLeader] == faction) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете уволить лидера");

	Faction_Leave(targetid);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Лидер %s выгнал вас,теперь вы обычный гражданин", g_PlayerInfo[playerid][pName]);
	return SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы сняли с фракции %s", g_PlayerInfo[targetid][pName]);
}

CMD:uninvite(playerid, params[])
{
	new targetid;
	if(!IsDeputy(playerid)) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите /uninvite [id]");
	return Faction_Fire(playerid, targetid);
}

// The player is not on the server
CMD:ouninvite(playerid, params[])
{
	new name[25], query[100];
	if(!IsDeputy(playerid) || !Offline_ReadName(playerid, params, "/ouninvite [имя_игрока]", "/uninvite", name)) return 1;

	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM members WHERE name='%e' LIMIT 0,1", name);
	mysql_tquery(g_SQL, query, "PlayerOFFdetect", "iisi", g_PlayerInfo[playerid][pID], playerid, name, _:Session_Get(playerid));
	return 1;
}

stock Faction_GiveRank(playerid, targetid, rank)
{
	if(targetid == INVALID_PLAYER_ID || targetid == playerid) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не рядом с вами");
	if(g_PlayerInfo[targetid][pOnline] != 1) return 1;

	new const faction = g_PlayerInfo[playerid][pMember];
	if(g_PlayerInfo[targetid][pMember] != faction) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не состоит в вашей организации");
	if(g_PlayerInfo[targetid][pRank] > g_PlayerInfo[playerid][pRank]) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы не можете понижать лидера");
	if(!(1 <= rank < FACTION_RANK_QUANTITY[faction])) return SendClientMessage(playerid, COLOR_WARNING, "[!] Ошибка, ранг не доступен"); // the last one is of the leader

	HidePlayerInventory(targetid);
	g_PlayerInfo[targetid][pRank] = rank;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы выдали %s ранг: %s", g_PlayerInfo[targetid][pName], FACTION_RANKS[faction][rank]);
	return SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Вам выдали %s ранг: %s", g_PlayerInfo[playerid][pName], FACTION_RANKS[faction][rank]);
}

CMD:giverank(playerid, params[])
{
	new targetid, rank;
	if(!IsDeputy(playerid)) return 1;
	if(sscanf(params, "ui", targetid, rank)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Используй /giverank [playerid] [ранг]");
	return Faction_GiveRank(playerid, targetid, rank);
}

// The rank of a leader by the faction
stock const LEADER_RANKS[sizeof(FACTION_NAMES)] = {0, 13, 13, 13, 14, 14, 14, 8, 8, 20, 20, 11, 10, 10, 10, 10, 10, 10, 10, 10, 10, 9, 9, 6};

enum GovTitleEnum
{
	gtDeputy[24], // one rank below the leader
	gtLeader[24]
};

// Who speaks in the state news, by the faction
static const GOV_TITLES[][GovTitleEnum] =
{
	{"", ""},
	{"Зам. Мэра ЛС", "Мэр ЛС"},
	{"Зам. Мэра СФ", "Мэр СФ"},
	{"Зам. Мэра ЛВ", "Мэр ЛВ"},
	{"Полковник LSPD", "Генерал LSPD"},
	{"Полковник SFPD", "Генерал SFPD"},
	{"Полковник LVPD", "Генерал LVPD"},
	{"Терапевт LS", "Глав. Врач LS"},
	{"Терапевт SF", "Глав. Врач SF"},
	{"Вице-Адмирал", "Адмирал"},
	{"Генерал", "Маршал"},
	{"Зам.Директора FBI", "Директор FBI"}
};

stock Gov_FormatTitle(playerid, title[], size = sizeof(title))
{
	new member = g_PlayerInfo[playerid][pMember], rank = g_PlayerInfo[playerid][pRank];
	if(rank == LEADER_RANKS[member]) format(title, size, "%s", GOV_TITLES[member][gtLeader]);
	else if(rank == LEADER_RANKS[member] - 1) format(title, size, "%s", GOV_TITLES[member][gtDeputy]);
	else format(title, size, "%s", FACTION_RANKS[member][rank]);
}

CMD:gov(playerid, params[])
{
	if(!(1 <= g_PlayerInfo[playerid][pMember] < sizeof(GOV_TITLES)) || !(1 <= g_PlayerInfo[playerid][pLeader] < sizeof(GOV_TITLES))) return 1;
	if(Speech_IsBlocked(playerid)) return 1;
	if(g_Unix < g_FloodTick3[playerid]) return SendClientMessage(playerid, COLOR_WARNING, "[!] В гос новости можно писать раз в 1 минуту");
	if(strlen(params) >= 80) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");

	new text[80], title[50];
	if(sscanf(params, "s[80]", text)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /gov [текст]");
	if(IsMessageAdvert(playerid, text)) return 1;

	Gov_FormatTitle(playerid, title);
	SendClientMessageToAll(0x489191C8, "================== {C0C0C0}[ Государственные новости ]{489191} ==================");
	SendClientMessageToAll(0xD6D6D6C8, "%s %s сообщает: %s", title, g_PlayerInfo[playerid][pName], text);
	SendClientMessageToAll(0xD6D6D6C8, "%s", timestamp_to_date(g_Unix));
	SendClientMessageToAll(0x489191C8, "=============================================================");
	g_FloodTick3[playerid] = g_Unix + 60;
	return 1;
}

const LAWYER_RANK = 7;

// A lawyer of the mayor's office offers to leave the prison
CMD:free(playerid, params[])
{
	new targetid, price;
	if(!(1 <= g_PlayerInfo[playerid][pMember] <= 3) || g_PlayerInfo[playerid][pRank] != LAWYER_RANK) return 1;
	if(sscanf(params, "ui", targetid, price)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Введите: /free [id игрока] [цена]");
	if(!(1000 <= price <= 2000)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Нельзя вводить более 2000 и меньше 1000$");
	if(targetid == INVALID_PLAYER_ID || targetid == playerid || !g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");
	if(g_PlayerInfo[targetid][pJailedTime] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не в тюрьме");

	g_PlayerFree[targetid] = playerid;
	g_PlayerFreeSession[targetid] = Session_Get(playerid);
	g_MoneyFree[targetid] = price;
	SetPlayerChatBubble(playerid, "предлагает свободу %s", COLOR_PURPLE, RADIUS_TAG, 10000, g_PlayerInfo[targetid][pName]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы предложили услуги адвоката %s за %i$", g_PlayerInfo[targetid][pName], price);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Адвокат %s предлагает вам выйти на свободу за %i$", g_PlayerInfo[playerid][pName], price);
	return SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Желаете выйдти за %i$? Введите /accept для подтверждения", price);
}

static stock Accept_Lawyer(playerid)
{
	new const lawyer = g_PlayerFree[playerid], price = g_MoneyFree[playerid];
	if(!Session_IsValid(lawyer, g_PlayerFreeSession[playerid]) || g_PlayerInfo[playerid][pJailedTime] <= 0)
	{
		g_PlayerFree[playerid] = g_MoneyFree[playerid] = -1;
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Предложение адвоката больше не действует");
	}
	if(!ProxDetectorS(8.0, playerid, lawyer)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Ваш адвокат не рядом с вами");
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас не хватает денег");

	GivePlayerMoney_J(playerid, -price);
	GivePlayerMoney_J(lawyer, price);
	g_PlayerInfo[playerid][pJailedTime] = 1; // it ends with the next second
	g_PlayerFree[playerid] = g_MoneyFree[playerid] = -1;
	return 1;
}

static stock Accept_Zone(playerid)
{
	new const seller = g_PlayerSell[playerid], price = g_MoneySell[playerid], zoneid = g_ZoneSellId[playerid], gang = g_PlayerInfo[playerid][pMember];
	// Продавец мог выйти, сменить банду или уже отдать эту территорию, а покупателя могли выгнать из банды.
	if(!(TEAM_GROVE <= gang <= TEAM_RIFA) || !Session_IsValid(seller, g_PlayerSellSession[playerid]) || g_ZoneInfo[zoneid][zTeam] != g_PlayerInfo[seller][pMember])
	{
		g_PlayerSell[playerid] = g_MoneySell[playerid] = g_ZoneSellId[playerid] = -1;
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Предложение о продаже территории больше не действует");
	}
	if(Gang_IsWarOn(playerid)) return 1;
	if(!ProxDetectorS(8.0, playerid, seller)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Вы должны быть рядом с продавцом ");
	if(g_PlayerInfo[playerid][pRCash] < price) return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас не хватает денег");

	GivePlayerMoney_J(playerid, -price);
	GivePlayerMoney_J(seller, price);

	g_ZoneInfo[zoneid][zTeam] = gang;
	GangZoneHideForAll(g_ZoneIDs[zoneid]);
	GangZoneShowForAll(g_ZoneIDs[zoneid], TEAM_ZONE_COLORS[gang]);
	SaveGangZone(zoneid);

	new text[79], sellerGang = g_PlayerInfo[seller][pMember];
	format(text, sizeof(text), "Ваша банда купила территорию у %s за %i$", FACTION_NAMES[sellerGang], price);
	FMessage(gang, BOX_COLOR_GLOBAL_2, text);
	format(text, sizeof(text), "Ваша банда продала %s территорию за %i$", FACTION_NAMES[gang], price);
	FMessage(sellerGang, BOX_COLOR_GLOBAL_2, text);

	g_PlayerSell[playerid] = g_MoneySell[playerid] = g_ZoneSellId[playerid] = -1;
	return 1;
}

CMD:accept(playerid)
{
	if(g_PlayerFree[playerid] != -1) return Accept_Lawyer(playerid);
	if(g_PlayerSell[playerid] != -1) return Accept_Zone(playerid);
	return SendClientMessage(playerid, COLOR_WARNING, "[!] Вам не предлагали услуги");
}

// The pass to the base of the army: the carrier gives its own one, the Area 51 its own
CMD:skip(playerid, params[])
{
	new targetid, give;
	if(sscanf(params, "ui", targetid, give)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Используй /skip [playerid] [ 1-выдать | 0-забрать ]");
	if(targetid == INVALID_PLAYER_ID) return 1;
	if(!ProxDetectorS(8.0, playerid, targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Не рядом с вами");

	new const faction = g_PlayerInfo[playerid][pMember];
	if(faction != 9 && faction != 10) return 1;
	if(g_PlayerInfo[playerid][pRank] < 4) return SendClientMessage(playerid, COLOR_WARNING, "[!] Доступно с 4 ранга");
	if(give != 0 && give != 1) return SendClientMessage(playerid, COLOR_WARNING, "[!] Используй /skip [playerid] [ 1-выдать | 0-забрать ]");

	new const base = faction - 9;
	if(!give && g_ArmyPass[targetid][base] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У него нет пропуска");
	g_ArmyPass[targetid][base] = give;

	new text[70];
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "- Вы %s %s", give ? "выдали пропуск" : "забрали пропуск у", g_PlayerInfo[targetid][pName]);
	format(text, sizeof(text), "%s %s %s", g_PlayerInfo[playerid][pName], give ? "выдал пропуск" : "забрал пропуск у", g_PlayerInfo[targetid][pName]);
	ProxDetector(30.0, playerid, text, COLOR_PURPLE);
	return 1;
}

// Takes a call to the studio to the air
CMD:yes(playerid, params[])
{
	new targetid;
	if(g_PlayerInfo[playerid][pMember] != 23) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /yes [id]");
	if(targetid == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключен к серверу");
	if(g_CalledStudio[targetid] == 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не звонил в студию");
	if(!g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return 1;

	g_CalledStudio[targetid] = 2;
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы подключили %s к прямому эфиру", g_PlayerInfo[targetid][pName]);
	return SendClientMessage(targetid, COLOR_NEON_STAGE_2, "Вы попали в студию, говорите..");
}

CMD:off(playerid, params[])
{
	new targetid;
	if(g_PlayerInfo[playerid][pMember] != 23) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: /off [id]");
	if(targetid == INVALID_PLAYER_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Игрок не подключен к серверу");
	if(!g_PlayerInfo[targetid][pOnline] || g_PlayerInfo[targetid][pAFK] > 2) return 1;
	if(g_CalledStudio[targetid] != 2) return SendClientMessage(playerid, COLOR_WARNING, "[!] Этот человек не звонил в студию");

	g_CalledStudio[targetid] = 0;
	g_Mobile[targetid] = INVALID_PLAYER_ID;
	SetPlayerSpecialAction_R(targetid, SPECIAL_ACTION_STOPUSECELLPHONE);
	RemovePlayerAttachedObject_R(targetid, 9);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Звонок %s завершён", g_PlayerInfo[targetid][pName]);
	return SendClientMessage(targetid, COLOR_NEON_STAGE_2, "Звонок завершён");
}

// Tells both that the player is not in a faction any more
static stock Leader_ReportRemoval(playerid, targetid)
{
	SendClientMessage(targetid, COLOR_NEON_STAGE_3, "Администратор %s снял с фракции,теперь вы обычный гражданин", g_PlayerInfo[playerid][pName]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "Вы сняли с фракции %s", g_PlayerInfo[targetid][pName]);
}

CMD:makeleader(playerid, params[])
{
	new targetid, faction;
	if(!Admin_HasLevel(playerid, 5)) return 1;
	if(sscanf(params, "ui", targetid, faction)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Используй /makeleader [playerid] [FracID]");
	if(targetid == INVALID_PLAYER_ID || g_PlayerInfo[targetid][pOnline] != 1) return 1;
	if(g_PlayerInfo[targetid][pWarns] > 0) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока варн");
	if(!(0 <= faction < sizeof(LEADER_RANKS))) return 1;
	if(faction != 0 && Business_IsOwner(targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] У игрока есть бизнес, сначала продайте его");

	g_PlayerInfo[targetid][pLeader] = g_PlayerInfo[targetid][pMember] = faction;
	g_PlayerInfo[targetid][pRank] = LEADER_RANKS[faction];
	SetPlayerColor(targetid, PLAYER_TEAM_COLORS[faction]);
	g_PlayerInfo[targetid][pJob] = 0;
	if(g_PlayerInfo[targetid][pAdminLevel] == 0) mysql_player_update_int(targetid, "member_group_id", faction ? 10 : 3); // the group on the site

	if(faction == 0)
	{
		Leader_ReportRemoval(playerid, targetid);
		HidePlayerInventory(targetid);
		return 1;
	}
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Администратор %s назначил Вас контролировать фракцию %s", g_PlayerInfo[playerid][pName], FACTION_NAMES[faction]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "Вы назначили %s контролировать фракцию %s", g_PlayerInfo[targetid][pName], FACTION_NAMES[faction]);
	SendClientMessage(targetid, COLOR_NEON_STAGE_1, "Доступна новая команда: /invite | /uninvite | /r");
	return 1;
}

CMD:uval(playerid, params[])
{
	new targetid;
	if(!Admin_HasLevel(playerid, 4)) return 1;
	if(sscanf(params, "u", targetid)) return SendClientMessage(playerid, COLOR_WARNING, "[!] Используй /uval [playerid]");
	if(targetid == INVALID_PLAYER_ID) return 1;

	Faction_Leave(targetid);
	if(g_PlayerInfo[targetid][pOnline] && g_PlayerInfo[targetid][pAdminLevel] == 0) mysql_player_update_int(targetid, "member_group_id", 3);
	HidePlayerInventory(targetid);
	Leader_ReportRemoval(playerid, targetid);
	return 1;
}
