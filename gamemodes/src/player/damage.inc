#if defined _player_damage_included
	#endinput
#endif
#define _player_damage_included

#include <YSI_Coding\y_hooks>

// Shots and damage. The health and the armour are counted on the server.

static stock WeaponBreak(playerid)
{
	ResetPlayerGun(playerid);
	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "сломал(а) оружие", COLOR_PURPLE, RADIUS_TAG, 10000);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Вы сломали оружие");
}


// Takes one cartridge. Returns false when the shot must be ignored: wrong weapon or no ammo on the server.
static stock bool:WeaponSpendAmmo(playerid, WEAPON:weaponid)
{
	if(g_player_info[playerid][pi_weapon] != weaponid)
	{
		KickPlayer(playerid, KICK_WEAPON, _:g_player_info[playerid][pi_weapon], _:weaponid); // the values are only written to the log

		return false;
	}


	if(g_player_info[playerid][pi_weapon_ammo] <= 0)
	{
		KickPlayer(playerid, KICK_AMMO, g_player_info[playerid][pi_weapon_ammo]);

		return false;
	}


	g_player_info[playerid][pi_weapon_ammo] --;
	g_left_inventory[playerid][li_amount][1] = g_player_info[playerid][pi_weapon_ammo];

	new ammo = GetPlayerAmmo(playerid) - 1;

	if(ammo > g_player_info[playerid][pi_weapon_ammo])
	{
		if(g_skip_ticks[playerid] > 2)
			WeaponBreak(playerid);
		else
			g_skip_ticks[playerid]++;

		return false;
	}


	if(ammo < 1)
	{
		HandsUnloadGun(playerid);
		ApplyAnimationEx(playerid, "CRIB", "CRIB_Use_Switch", 4.1, 0, 0, 0, 0, 1);
		SetCameraBehindPlayer(playerid);
		g_rubber_ammo[playerid] = 1;
	}
	else
	{
		g_player_info[playerid][pi_weapon_ammo] = g_left_inventory[playerid][li_amount][1] = ammo;
		g_skip_ticks[playerid] = 0;
	}


	return true;
}


static stock WeaponTrainSkill(playerid, WEAPON:weaponid)
{
	new
		skill,
		shots;

	switch(weaponid)
	{
		case WEAPON_SILENCED:
			skill = 0, shots = 30;

		case WEAPON_DEAGLE:
			skill = 1, shots = 30;

		case WEAPON_SHOTGUN:
			skill = 2, shots = 20;

		case WEAPON_MP5:
			skill = 3, shots = 90;

		case WEAPON_AK47:
			skill = 4, shots = 100;

		case WEAPON_M4:
			skill = 5, shots = 90;

		default:
			return;
	}


	g_player_info[playerid][pi_gun_shoot][skill] ++;

	if(g_player_info[playerid][pi_gun_shoot][skill] >= shots && g_player_info[playerid][pi_gun_skill][skill] < 100)
	{
		g_player_info[playerid][pi_gun_skill][skill]++;
		g_player_info[playerid][pi_gun_shoot][skill] = 0;
	}
}


// The player can not move, his windows are closed: the things can not be hidden before a search
static stock StunApply(playerid)
{
	InterruptActions(playerid);
	Dialog_Hide(playerid); // the question about a theft can not be answered any more

	if(g_inventory_open[playerid] == 1)
		HidePlayerInventory(playerid);

	else if(g_shop_open[playerid] == 1)
		HidePlayerBuy(playerid);


	TogglePlayerControllableEx(playerid, 0);
	g_tazer[playerid] = 15;
}


// The silenced pistol is a stun gun.
static stock WeaponStun(playerid, hitid)
{
	if(GetPlayerDistanceFromPoint(hitid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) > 20)
		return;


	StunApply(hitid);

	if(g_player_info[hitid][pi_cuffed] == 0)
		ApplyAnimationEx(hitid, "CRACK", "crckdeth2", 4.1, 0, 1, 1, 1, 1, 1);


	if(g_carry_anim[hitid] != 0)
		GroundItemDropHands(hitid, 1);


	WeaponTrainSkill(playerid, WEAPON_SILENCED);

	new string[128];

	format(string, sizeof string, "%s оглушил шокером %s", g_player_info[playerid][pi_name], g_player_info[hitid][pi_name]);
	SendNearbyMessage(30.0, playerid, string, COLOR_PURPLE);
}


// Three warnings for a fight in the green zone, then the kick
static stock bool:GreenZonePunish(playerid)
{
	if(g_green_zone_warns[playerid] <= 2)
	{
		Dialog_Message(playerid, "Зелёная зона", "В Зелёной зоне нельзя драться!\nЕсли вы продолжите, то будете кикнуты", "Выбрать");
		g_green_zone_warns[playerid]++;

		return true;
	}


	if(g_green_zone_warns[playerid] != 3)
		return false;


	ResetPlayerGun(playerid);
	g_green_zone_warns[playerid] = 0;
	KickPlayer(playerid, KICK_GREEN_ZONE);


	return true;
}


static stock WeaponHitPlayer(playerid, WEAPON:weaponid, hitid, Float:fX, Float:fY, Float:fZ)
{
	if(BadFloat(fX))
		return 0;


	if(BadFloat(fY))
		return 0;


	if(BadFloat(fZ))
		return 0;


	if(!WeaponSpendAmmo(playerid, weaponid))
		return 0;


	if(hitid == INVALID_PLAYER_ID)
		return 0;


	if(g_kick_timer[playerid] == -1 && IsAAntidm(playerid) && GreenZonePunish(playerid))
		return 0;


	if(g_tazer[hitid] != 0)
		return 0;


	new wear; // damage to the clothes of the target

	switch(weaponid)
	{
		case WEAPON_SILENCED:
		{
			WeaponStun(playerid, hitid);

			return 0;
		}

		case WEAPON_DEAGLE:
			wear = 10;

		case WEAPON_SHOTGUN:
			wear = 15;

		case WEAPON_MP5, WEAPON_AK47, WEAPON_M4:
			wear = 5;

		case WEAPON_COLT45, WEAPON_SAWEDOFF, WEAPON_SHOTGSPA, WEAPON_UZI, WEAPON_TEC9, WEAPON_RIFLE, WEAPON_SNIPER:
			return 1;

		default:
			return 0;
	}


	WeaponTrainSkill(playerid, weaponid);

	if(SKIN_DATA[g_player_info[hitid][pi_skin]][sk_wear] == 0)
	{
		g_player_info[hitid][pi_skin_wear] -= wear;

		if(g_player_info[hitid][pi_skin_wear] <= 0)
			SkinTear(hitid, "порвал(а) одежду");
	}


	return 1;
}


// A hit stops the animation that the player has chosen himself
static stock DamageStopAnimation(playerid)
{
	if(g_is_animating[playerid] == 1)
		AnimationStop(playerid);
}


// The player will lie and wait for the medics, see spawn.inc
static stock DamageKnockDown(playerid)
{
	SetPlayerWeather(playerid, 50);
	SetPlayerTime(playerid, 809, 999);

	g_airbreak_wait[playerid] = g_unix + 50;
	g_player_temp[playerid][pt_wounded] = true;
	GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	SetPlayerCameraPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2] - 0.2);
	SetPlayerCameraLookAt(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2] + 10);
}


static stock DamageTake(playerid, Float:amount)
{
	new
		Float:loss = amount,
		Float:armour = g_player_info[playerid][pi_armour];

	if(armour > 0.0) // the armour takes a half of the damage
	{
		loss = amount / 2;
		g_player_info[playerid][pi_armour] = (armour - amount > 0.0) ? armour - amount : 0.0;
	}


	if(g_player_info[playerid][pi_health] - loss > 0.0) // finished off while lying
		g_player_info[playerid][pi_health] -= loss;

	else if(g_death_timer[playerid] == -1 && g_player_info[playerid][pi_admin_level] == 0)
		DamageKnockDown(playerid);

	else
		DeathCancel(playerid);


	SetPlayerArmour(playerid, g_player_info[playerid][pi_armour]);
	SetPlayerHealth(playerid, g_player_info[playerid][pi_health]);
}


// Is it the weapon that the server has given to the player, or not a weapon at all
static stock bool:DamageIsOwnWeapon(playerid, WEAPON:weaponid)
{
	switch(weaponid)
	{
		case WEAPON_FIST, WEAPON_BRASSKNUCKLE, WEAPON_PARACHUTE, (WEAPON:47), (WEAPON:48), (WEAPON:52):
			return true;

		case REASON_VEHICLE, REASON_HELICOPTER_BLADES, REASON_EXPLOSION, REASON_DROWN, REASON_COLLISION:
			return true;
	}

	return g_rubber_ammo[playerid] != 0 || g_player_info[playerid][pi_weapon] == weaponid;
}


// The item 729 in the hands stuns every second time
static stock DamageStun(playerid, issuerid)
{
	if(!random(2))
		return;


	SendClientMessage(issuerid, COLOR_INFO, "Вы оглушили %s, эффект пройдёт через 15 секунд", g_player_info[playerid][pi_name]);
	SendClientMessage(playerid, COLOR_INFO, "Вас оглушил %s", g_player_info[issuerid][pi_name]);
	StunApply(playerid);
	DamageStopAnimation(playerid);
}


hook OnPlayerTakeDamage(playerid, issuerid, Float:amount, WEAPON:weaponid, bodypart)
{
	// The hooks of damage are called before the checks of rakcheat: a negative amount would heal.
	if(!(amount >= 0.0) || issuerid != INVALID_PLAYER_ID && !(0 <= issuerid < MAX_PLAYERS))
		return 1;


	InterruptActions(playerid);
	DamageTake(playerid, amount);

	if(issuerid == INVALID_PLAYER_ID)
		return 0;


	if(g_player_info[playerid][pi_online] == 0)
		return 1;


	if(g_player_info[issuerid][pi_online] == 0)
		return 1;


	if(!DamageIsOwnWeapon(issuerid, weaponid))
	{
		// issuerid and weaponid come from the victim's client: believe them only if the issuer really holds this weapon
		if(GetPlayerWeapon(issuerid) == weaponid)
			WeaponBreak(issuerid);

		return 0;
	}


	g_rubber_ammo[issuerid] = 0;

	if(g_left_inventory[issuerid][li_item][1] == 729)
	{
		if(g_tazer[playerid] > 0)
			return 0;


		if(g_death_timer[playerid] != -1)
			return 0;


		DamageStun(playerid, issuerid);
	}


	return 1;
}


hook OnPlayerGiveDamage(playerid, damagedid, Float:amount, WEAPON:weaponid, bodypart)
{
	if(!(0 <= damagedid < MAX_PLAYERS))
		return 1;


	if(g_player_info[playerid][pi_online] != 0 && g_player_info[damagedid][pi_online] != 0)
		DamageStopAnimation(damagedid);


	return 1;
}


hook OnPlayerWeaponShot(playerid, WEAPON:weaponid, BULLET_HIT_TYPE:hittype, hitid, Float:fX, Float:fY, Float:fZ)
{
	// Desync weapon IDs that don't fire bullets
	if(weaponid < WEAPON_COLT45 || weaponid > WEAPON_MINIGUN)
		return 0;


	// Desync shots with Z pos out of bounds
	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(playerid, x, y, z);

	if(!(-20000.0 <= z <= 20000.0))
		return 0;


	switch(hittype)
	{
		case BULLET_HIT_TYPE_PLAYER:
			return WeaponHitPlayer(playerid, weaponid, hitid, fX, fY, fZ);

		case BULLET_HIT_TYPE_NONE:
			if(hitid != 65535)
				return 1;

		case BULLET_HIT_TYPE_VEHICLE, BULLET_HIT_TYPE_OBJECT, BULLET_HIT_TYPE_PLAYER_OBJECT:
		{
		}

		default:
			return 1;
	}


	if(!WeaponSpendAmmo(playerid, weaponid))
		return 0;


	// the last cartridge does not train the skill
	if(g_player_info[playerid][pi_weapon_ammo] > 0)
		WeaponTrainSkill(playerid, weaponid);


	return 1;
}
