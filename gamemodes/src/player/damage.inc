#if defined _player_damage_included
	#endinput
#endif
#define _player_damage_included

#include <YSI_Coding\y_hooks>

// Shots and damage. The health and the armour are counted on the server.

static stock Weapon_Break(playerid)
{
	ResetPlayerGun(playerid);
	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid,"сломал(а) оружие",COLOR_PURPLE,RADIUS_TAG,10000);
	SendClientMessage(playerid, COLOR_WARNING,"[!] Вы сломали оружие");
}

// Takes one cartridge. Returns false when the shot must be ignored: wrong weapon or no ammo on the server.
static stock bool:Weapon_SpendAmmo(playerid, WEAPON:weaponid)
{
	if(g_PlayerInfo[playerid][PlayerWeapon_R] != weaponid)
	{
		Kick_R(playerid, KICK_WEAPON, _:g_PlayerInfo[playerid][PlayerWeapon_R], _:weaponid); // the values are only written to the log
		return false;
	}
	if(g_PlayerInfo[playerid][PlayerWeaponAmmo_R] <= 0)
	{
		Kick_R(playerid, KICK_AMMO, g_PlayerInfo[playerid][PlayerWeaponAmmo_R]);
		return false;
	}

	g_PlayerInfo[playerid][PlayerWeaponAmmo_R] --;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = g_PlayerInfo[playerid][PlayerWeaponAmmo_R];

	new ammo = GetPlayerAmmo(playerid)-1;
	if(ammo > g_PlayerInfo[playerid][PlayerWeaponAmmo_R])
	{
		if(g_SkipTicks[playerid] > 2) Weapon_Break(playerid);
		else g_SkipTicks[playerid]++;
		return false;
	}

	if(ammo < 1)
	{
		Hands_UnloadGun(playerid);
		ApplyAnimation_R(playerid, "CRIB","CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
		SetCameraBehindPlayer(playerid);
		g_RubberAmmo[playerid] = 1;
	}
	else
	{
		g_PlayerInfo[playerid][PlayerWeaponAmmo_R] = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] = ammo;
		g_SkipTicks[playerid] = 0;
	}
	return true;
}

static stock Weapon_TrainSkill(playerid, WEAPON:weaponid)
{
	new skill, shots;
	switch(weaponid)
	{
		case WEAPON_SILENCED: skill = 0, shots = 30;
		case WEAPON_DEAGLE: skill = 1, shots = 30;
		case WEAPON_SHOTGUN: skill = 2, shots = 20;
		case WEAPON_MP5: skill = 3, shots = 90;
		case WEAPON_AK47: skill = 4, shots = 100;
		case WEAPON_M4: skill = 5, shots = 90;
		default: return;
	}

	g_PlayerInfo[playerid][pGunShoot][skill] ++;
	if(g_PlayerInfo[playerid][pGunShoot][skill] >= shots && g_PlayerInfo[playerid][pGunSkill][skill] < 100)
	{
		g_PlayerInfo[playerid][pGunSkill][skill]++;
		g_PlayerInfo[playerid][pGunShoot][skill] = 0;
	}
}

// The silenced pistol is a stun gun.
static stock Weapon_Stun(playerid, hitid)
{
	if(GetPlayerDistanceFromPoint(hitid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) > 20) return;

	TogglePlayerControllable_R(hitid, 0);
	g_Tazer[hitid] = 15;
	if(g_PlayerInfo[hitid][pCuffed] == 0) ApplyAnimation_R(hitid,"CRACK","crckdeth2",4.1,0,1,1,1,1,1);
	if(g_CarryAnim[hitid])DGun_DropHands(hitid,1);

	Weapon_TrainSkill(playerid, WEAPON_SILENCED);

	Action_Stop(playerid, g_StolenTimer[playerid]);
	Action_Stop(playerid, g_StolenTimerFarm[playerid]);

	new string[128];
	format(string, sizeof(string), "%s оглушил шокером %s", g_PlayerInfo[playerid][pName], g_PlayerInfo[hitid][pName]);
	ProxDetector(30.0, playerid, string,COLOR_PURPLE);
}

// Three warnings for a fight in the green zone, then the kick
static stock bool:GreenZone_Punish(playerid)
{
	if(g_Antidm[playerid] <= 2)
	{
		Dialog_Message(playerid, "Зелёная зона", "В Зелёной зоне нельзя драться!\nесли вы продолжите будете кикнуты", "Выбрать");
		g_Antidm[playerid]++;
		return true;
	}
	if(g_Antidm[playerid] != 3) return false;

	ResetPlayerGun(playerid);
	g_Antidm[playerid] = 0;
	Kick_R(playerid, KICK_GREEN_ZONE);
	return true;
}

static stock Weapon_HitPlayer(playerid, WEAPON:weaponid, hitid, Float:fX, Float:fY, Float:fZ)
{
	if(BadFloat(fX) || BadFloat(fY) || BadFloat(fZ)) return 0;
	if(!Weapon_SpendAmmo(playerid, weaponid)) return 0;
	if(hitid == INVALID_PLAYER_ID) return 0;

	if(g_Kicktime[playerid] == -1 && IsAAntidm(playerid) && GreenZone_Punish(playerid)) return 0;
	if(g_Tazer[hitid] != 0) return 0;

	new wear; // damage to the clothes of the target
	switch(weaponid)
	{
		case WEAPON_SILENCED:
		{
			Weapon_Stun(playerid, hitid);
			return 0;
		}
		case WEAPON_DEAGLE: wear = 10;
		case WEAPON_SHOTGUN: wear = 15;
		case WEAPON_MP5, WEAPON_AK47, WEAPON_M4: wear = 5;
		case WEAPON_COLT45, WEAPON_SAWEDOFF, WEAPON_SHOTGSPA, WEAPON_UZI, WEAPON_TEC9, WEAPON_RIFLE, WEAPON_SNIPER: return 1;
		default: return 0;
	}

	Weapon_TrainSkill(playerid, weaponid);
	if(SKIN_DATA[g_PlayerInfo[hitid][pSkin]][sWear] == 0)
	{
		g_PlayerInfo[hitid][pSkinWear] -= wear;
		if(g_PlayerInfo[hitid][pSkinWear] <= 0) Skin_Tear(hitid,"порвал(а) одежду");
	}
	return 1;
}

// A hit stops the animation that the player has chosen himself
static stock Damage_StopAnimation(playerid)
{
	if(g_IsAnimating[playerid] == 1) Animation_Stop(playerid);
}

// The player will lie and wait for the medics, see spawn.inc
static stock Damage_KnockDown(playerid)
{
	SetPlayerWeather(playerid,50);
	SetPlayerTime(playerid,809,999);

	g_AirbreakWait[playerid] = g_Unix+50;
	SetPVarInt(playerid,"deathVAR",1);
	GetPlayerPos(playerid,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	SetPlayerCameraPos(playerid,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]-0.2);
	SetPlayerCameraLookAt(playerid,g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]+10);
}

static stock Damage_Take(playerid, Float:amount)
{
	new Float:loss = amount, Float:armour = g_PlayerInfo[playerid][pArmour];
	if(armour > 0.0) // the armour takes a half of the damage
	{
		loss = amount/2;
		g_PlayerInfo[playerid][pArmour] = (armour - amount > 0.0) ? armour - amount : 0.0;
	}

	if(g_PlayerInfo[playerid][pHealth] - loss > 0.0) g_PlayerInfo[playerid][pHealth] -= loss;
	else if(g_DeathTimer[playerid] == -1 && g_PlayerInfo[playerid][pAdminLevel] == 0) Damage_KnockDown(playerid);
	else cancel_death_func(playerid); // finished off while lying

	SetPlayerArmour(playerid,g_PlayerInfo[playerid][pArmour]);
	SetPlayerHealth(playerid,g_PlayerInfo[playerid][pHealth]);
}

// Is it the weapon that the server has given to the player, or not a weapon at all
static stock bool:Damage_IsOwnWeapon(playerid, WEAPON:weaponid)
{
	switch(weaponid)
	{
		case WEAPON_FIST, WEAPON_BRASSKNUCKLE, WEAPON_PARACHUTE, (WEAPON:47), (WEAPON:48), (WEAPON:52): return true;
		case REASON_VEHICLE, REASON_HELICOPTER_BLADES, REASON_EXPLOSION, REASON_DROWN, REASON_COLLISION: return true;
	}
	return g_RubberAmmo[playerid] != 0 || g_PlayerInfo[playerid][PlayerWeapon_R] == weaponid;
}

// The item 729 in the hands stuns every second time
static stock Damage_Stun(playerid, issuerid)
{
	if(!random(2)) return;

	SendClientMessage(issuerid,COLOR_NEON_STAGE_4, "Вы оглушили %s, эффект пройдёт через 15 секунд", g_PlayerInfo[playerid][pName]);
	SendClientMessage(playerid,COLOR_NEON_STAGE_4, "Вас оглушил %s", g_PlayerInfo[issuerid][pName]);
	TogglePlayerControllable_R(playerid, 0);
	g_Tazer[playerid] = 15;
	Damage_StopAnimation(playerid);
}

hook OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
	// The hooks of damage are called before the checks of rakcheat: a negative amount would heal.
	if(!(amount >= 0.0) || issuerid != INVALID_PLAYER_ID && !(0 <= issuerid < MAX_PLAYERS)) return 1;

	InterruptActions(playerid);
	Damage_Take(playerid, amount);

	if(issuerid == INVALID_PLAYER_ID) return 0;
	if(!g_PlayerInfo[playerid][pOnline] || !g_PlayerInfo[issuerid][pOnline]) return 1;
	if(!Damage_IsOwnWeapon(issuerid, weaponid))
	{
		// issuerid and weaponid come from the victim's client: believe them only if the issuer really holds this weapon
		if(GetPlayerWeapon(issuerid) == weaponid) Weapon_Break(issuerid);
		return 0;
	}
	g_RubberAmmo[issuerid] = 0;

	if(g_LeftInventory[issuerid][SLOT_LEFT_INVENTORY][1] == 729)
	{
		if(g_Tazer[playerid] > 0 || g_DeathTimer[playerid] != -1) return 0;
		Damage_Stun(playerid, issuerid);
	}
	return 1;
}

hook OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
	if(!(0 <= damagedid < MAX_PLAYERS)) return 1;
	if(g_PlayerInfo[playerid][pOnline] && g_PlayerInfo[damagedid][pOnline]) Damage_StopAnimation(damagedid);
	return 1;
}

hook OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	//Desync weapon IDs that don't fire bullets
	if(weaponid < WEAPON_COLT45 || weaponid > WEAPON_MINIGUN) return 0;

	//Desync shots with Z pos out of bounds
	new Float:x, Float:y, Float:z;
	GetPlayerPos(playerid, x, y, z);
	if(!(-20000.0 <= z <= 20000.0)) return 0;

	switch(hittype)
	{
		case BULLET_HIT_TYPE_PLAYER: return Weapon_HitPlayer(playerid, weaponid, hitid, fX, fY, fZ);
		case BULLET_HIT_TYPE_NONE: if(hitid != 65535) return 1;
		case BULLET_HIT_TYPE_VEHICLE, BULLET_HIT_TYPE_OBJECT, BULLET_HIT_TYPE_PLAYER_OBJECT: {}
		default: return 1;
	}

	if(!Weapon_SpendAmmo(playerid, weaponid)) return 0;
	// the last cartridge does not train the skill
	if(g_PlayerInfo[playerid][PlayerWeaponAmmo_R] > 0) Weapon_TrainSkill(playerid, weaponid);
	return 1;
}
