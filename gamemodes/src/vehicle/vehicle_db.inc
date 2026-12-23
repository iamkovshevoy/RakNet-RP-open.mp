#if defined _vehicle_vehicle_db_included
	#endinput
#endif
#define _vehicle_vehicle_db_included

// Loading, saving, buying and selling vehicles.

forward LoadVeh();
forward LoadVeh2();
forward LoadPlayerVehicle(playerAccountId,playerid,Float:posX,Float:posY,Float:posZ,Float:posR,interior,vworld,SessionToken:session);
forward AddVehicleBuyCar(playerAccountId,playerid,modelid,color1,color2,Float:posX,Float:posY,Float:posZ,Float:posR,Float:hp,Float:fuel,unix_date,SessionToken:session);

// ------------------------------ public vehicles ------------------------------

enum VehicleKindEnum
{
	vkFaction, // the column Faction: whose it is or for which work
	vkRespawn, // seconds
	bool:vkSign, // a taxi has the fare on the roof
	bool:vkRent,
	bool:vkFullTank // the fuel from the database is not used
};

static const VEHICLE_KINDS[][VehicleKindEnum] =
{
	{5, 1800, false, false, false},
	{6, 1800, false, false, false},
	{7, 1800, false, false, false},
	{8, 1800, false, false, false},
	{9, 1800, false, false, false},
	{10, 1800, false, false, false},
	{30, 150, true, true, true}, // taxi LS
	{31, 15, false, false, true}, // driving school
	{32, 150, false, false, true}, // buses LS
	{33, 150, false, false, true}, // intercity buses LS
	{34, 1800, false, true, true},
	{38, 1800, false, true, false},
	{45, 1800, false, false, false},
	{150, 1800, false, true, false},
	{300, 150, true, true, true}, // taxi SF
	{301, 150, true, true, true}, // taxi LV
	{322, 150, false, false, true},
	{332, 150, false, false, true}, // buses SF
	{333, 150, false, false, true}, // intercity buses SF
	{334, 150, false, false, true} // buses LV
};

const FACTION_VEHICLE_RESPAWN = 900;
const FACTION_VEHICLE_RESPAWN_LONG = 1800; // of the ones that are in the table of public vehicles

static stock bool:Vehicle_IsOfFaction(faction)
{
	for(new i; i < sizeof(VEHICLE_ACCESS); i++)
	{
		if(VEHICLE_ACCESS[i][vaFaction] == faction) return true;
	}
	return false;
}

static stock VehicleKind_Find(faction)
{
	for(new i; i < sizeof(VEHICLE_KINDS); i++)
	{
		if(VEHICLE_KINDS[i][vkFaction] == faction) return i;
	}
	return -1;
}

static stock Vehicle_SetPosition(vehicleid, Float:x, Float:y, Float:z, Float:angle)
{
	g_VehicleInfo[vehicleid][vCurrentPos][0] = x;
	g_VehicleInfo[vehicleid][vCurrentPos][1] = y;
	g_VehicleInfo[vehicleid][vCurrentPos][2] = z;
	g_VehicleInfo[vehicleid][vCurrentPos][3] = angle;
}

// What all the tables of vehicles have in common
static stock Vehicle_LoadRow(vehicleid, row)
{
	g_VehicleInfo[vehicleid][Model] = Cache_GetInt(row, "Model");
	g_VehicleInfo[vehicleid][vColor][0] = max(Cache_GetInt(row, "vColor1"), 0); // -1 is a random colour
	g_VehicleInfo[vehicleid][vColor][1] = max(Cache_GetInt(row, "vColor2"), 0);
	g_VehicleInfo[vehicleid][vID] = Cache_GetInt(row, "ID");
	g_VehicleInfo[vehicleid][Owned] = Cache_GetInt(row, "Owned");
	g_VehicleInfo[vehicleid][Key] = Cache_GetInt(row, "KeyBroken");
	g_VehicleInfo[vehicleid][Locked] = Cache_GetInt(row, "Locked");
	g_VehicleInfo[vehicleid][Faction] = Cache_GetInt(row, "Faction");
	g_VehicleInfo[vehicleid][Fuel] = Cache_GetFloat(row, "Fuel");
	g_VehicleInfo[vehicleid][vDate] = Cache_GetInt(row, "vDate");
	g_VehicleInfo[vehicleid][Mileage] = Cache_GetFloat(row, "Probeg");
	g_VehicleInfo[vehicleid][BASE_TYPE] = Cache_GetInt(row, "BASE_TYPE");

	new column[16];
	for(new i; i < VEHICLE_COMPONENTS; i++)
	{
		format(column, sizeof(column), "Car_Component%i", i);
		g_VehicleInfo[vehicleid][Car_Component][i] = Cache_GetInt(row, column);
	}
	g_DriverVehicle[vehicleid] = g_DriverVehicleOld[vehicleid] = -1;
	g_AdminVehicle[vehicleid] = false;
}

// A vehicle that always stands at its place on the map. Returns its id or INVALID_VEHICLE_ID.
static stock Vehicle_AddStatic(row, respawn)
{
	new const Float:x = Cache_GetFloat(row, "CurrentPos1");
	new const Float:y = Cache_GetFloat(row, "CurrentPos2");
	new const Float:z = Cache_GetFloat(row, "CurrentPos3");
	new const Float:angle = Cache_GetFloat(row, "CurrentPos4");
	new const vehicleid = AddStaticVehicleEx(Cache_GetInt(row, "Model"), x, y, z, angle, Cache_GetInt(row, "vColor1"), Cache_GetInt(row, "vColor2"), respawn);
	if(!(0 < vehicleid < MAX_VEHICLES))
	{
		printf("[VEHICLES] The vehicle %i is not created: a wrong model or too many vehicles", Cache_GetInt(row, "ID"));
		return INVALID_VEHICLE_ID;
	}
	Vehicle_LoadRow(vehicleid, row);
	Vehicle_SetPosition(vehicleid, x, y, z, angle);
	g_VehicleInfo[vehicleid][vInt] = Cache_GetInt(row, "vInt");
	g_VehicleInfo[vehicleid][vVirt] = Cache_GetInt(row, "vVirt");
	SetVehicleHealth_R(vehicleid, 1000.0);
	SetVehicleNumberPlate(vehicleid, "RakNet");
	return vehicleid;
}

static stock Vehicle_FillTank(vehicleid)
{
	g_VehicleInfo[vehicleid][Fuel] = CAR_DATA[g_VehicleInfo[vehicleid][Model]][vMaxFuel];
}

static stock Taxi_AddSign(vehicleid)
{
	new fare[20], sign = CreateDynamicObject(19477, 0.0, 0.0, -10.0, -50.0, 0.0, 0.0);
	format(fare, sizeof(fare), "%i$", g_TaxiFare);
	g_VehicleInfo[vehicleid][Car_Objects][0] = sign;
	AttachDynamicObjectToVehicle(sign, vehicleid, -0.389999, 1.540000, 0.119999, 3.099999, 306.100006, 81.300056);
	SetDynamicObjectMaterialText(sign, 0, fare);
}

static stock Vehicle_ReportKind(row)
{
	printf("[VEHICLES] The vehicle %i is skipped: unknown Faction %i", Cache_GetInt(row, "ID"), Cache_GetInt(row, "Faction"));
}

// The table vehicles: rent, taxi, buses, driving school
public LoadVeh()
{
	if(!g_VehiclesLoad) return 1;

	new rows;
	cache_get_row_count(rows);
	for(new row; row < rows; row++)
	{
		new faction = Cache_GetInt(row, "Faction"), kind = VehicleKind_Find(faction);
		if(kind == -1)
		{
			if(Vehicle_IsOfFaction(faction)) Vehicle_AddStatic(row, FACTION_VEHICLE_RESPAWN_LONG);
			else Vehicle_ReportKind(row);
			continue;
		}
		new vehicleid = Vehicle_AddStatic(row, VEHICLE_KINDS[kind][vkRespawn]);
		if(vehicleid == INVALID_VEHICLE_ID) continue;
		if(VEHICLE_KINDS[kind][vkSign]) Taxi_AddSign(vehicleid);
		if(VEHICLE_KINDS[kind][vkRent]) g_RentCarTF[vehicleid] = true;
		if(VEHICLE_KINDS[kind][vkFullTank]) Vehicle_FillTank(vehicleid);
	}
	return 1;
}

// The table vehicles_frac
public LoadVeh2()
{
	if(!g_FactionVehiclesLoad) return 1;

	new rows;
	cache_get_row_count(rows);
	for(new row; row < rows; row++)
	{
		if(!Vehicle_IsOfFaction(Cache_GetInt(row, "Faction")))
		{
			Vehicle_ReportKind(row);
			continue;
		}
		new vehicleid = Vehicle_AddStatic(row, FACTION_VEHICLE_RESPAWN);
		if(vehicleid != INVALID_VEHICLE_ID) Vehicle_FillTank(vehicleid);
	}
	return 1;
}

// ------------------------------ vehicles of players ------------------------------

static stock Vehicle_LoadBoot(vehicleid)
{
	new column[4];
	for(new i; i < INV_CELLS; i++)
	{
		format(column, sizeof(column), "C%i", i);
		g_VehicleInfo[vehicleid][Inventory_Car][i] = Cache_GetInt(0, column);
		format(column, sizeof(column), "V%i", i);
		g_VehicleInfo[vehicleid][Inventory_Car_Value][i] = Cache_GetInt(0, column);
	}
}

// Puts what is loaded into g_VehicleInfo on the vehicle itself
static stock Vehicle_Apply(vehicleid, const plate[])
{
	for(new i; i < VEHICLE_COMPONENTS; i++) AddVehicleComponent(vehicleid, ITEM_INFO[g_VehicleInfo[vehicleid][Car_Component][i]][Objectid]);

	LinkVehicleToInterior(vehicleid, g_VehicleInfo[vehicleid][vInt]);
	SetVehicleVirtualWorld(vehicleid, g_VehicleInfo[vehicleid][vVirt]);
	SetVehicleHealth_R(vehicleid, (g_VehicleInfo[vehicleid][vehicleHealth] < 250.0) ? 250.0 : g_VehicleInfo[vehicleid][vehicleHealth]);
	Vehicle_ApplyParams(vehicleid);
	SetVehicleNumberPlate(vehicleid, plate);
	if(g_VehicleInfo[vehicleid][vPaintJob] != -1) ChangeVehiclePaintjob(vehicleid, g_VehicleInfo[vehicleid][vPaintJob]);
}

public LoadPlayerVehicle(playerAccountId,playerid,Float:posX,Float:posY,Float:posZ,Float:posR,interior,vworld,SessionToken:session)
{
	if(!Session_IsValid(playerid, session)) return 1;
	if(playerAccountId != g_PlayerInfo[playerid][pID]) return 1;
	for(new i; i < MAX_VEHICLES; i++)
	{
		if(g_VehicleInfo[i][Owned] == g_PlayerInfo[playerid][pID]) return 1;
	}

	new rows;
	cache_get_row_count(rows);
	if(!rows || g_PlayerInfo[playerid][pPLAYER_CAR] != 0) return 1;

	new modelid = Cache_GetInt(0, "Model");
	new vehicleid = CreateVehicle(modelid, posX, posY, (modelid == 553) ? posZ + 1.0 : posZ, posR, Cache_GetInt(0, "vColor1"), Cache_GetInt(0, "vColor2"), 43200);
	if(vehicleid == INVALID_VEHICLE_ID) return SendClientMessage(playerid, COLOR_WARNING, "[!] Сейчас мы не можем выдать транспорт. Попробуйте позже");

	g_PlayerInfo[playerid][pPLAYER_CAR] = vehicleid;
	Vehicle_LoadRow(vehicleid, 0);
	Vehicle_LoadBoot(vehicleid);
	Vehicle_SetPosition(vehicleid, posX, posY, posZ, posR);
	g_VehicleInfo[vehicleid][vInt] = interior;
	g_VehicleInfo[vehicleid][vVirt] = vworld;
	g_VehicleInfo[vehicleid][vPaintJob] = Cache_GetInt(0, "vPaintJob");
	g_VehicleInfo[vehicleid][vehicleHealth] = Cache_GetFloat(0, "vehicleHealth");
	g_VehicleInfo[vehicleid][Engine] = 0;
	g_RentCarTF[vehicleid] = g_CarWrecked[vehicleid] = false;
	Vehicle_Apply(vehicleid, g_PlayerInfo[playerid][pName]);
	return 1;
}

static stock Vehicle_DeleteUnpaid(rowId)
{
	new query[64];
	format(query, sizeof(query), "DELETE FROM vehicles_player WHERE ID=%i", rowId);
	mysql_tquery(g_SQL, query, "", "");
}

// Saves and hides the vehicle that the player has now, the place is free for another one.
stock Vehicle_PutAway(playerid)
{
	if(g_PlayerInfo[playerid][pPLAYER_CAR] == 0) return;
	mysql_vehicle_INVENTORY_ALL(g_PlayerInfo[playerid][pPLAYER_CAR]);
	g_PlayerInfo[playerid][pPLAYER_CAR] = 0;
}

// Brings the player's vehicle chosen in the list (LoadID) instead of the present one.
stock Vehicle_Deliver(playerid, Float:x, Float:y, Float:z, Float:angle, interior, world)
{
	Vehicle_PutAway(playerid);

	new query[100];
	format(query, sizeof(query), "SELECT * FROM vehicles_player WHERE ID=%i AND Owned=%i LIMIT 0,1", GetPVarInt(playerid, "LoadID"), g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "LoadPlayerVehicle", "iiffffiii", g_PlayerInfo[playerid][pID], playerid, x, y, z, angle, interior, world, _:Session_Get(playerid));
}

// A new vehicle right from the dealer: locked, with an empty boot
static stock Vehicle_InitBought(vehicleid, playerid, rowId, modelid, color1, color2, Float:hp, Float:fuel, date)
{
	Vehicle_ClearData(vehicleid);
	g_VehicleInfo[vehicleid][vID] = rowId;
	g_VehicleInfo[vehicleid][Model] = modelid;
	g_VehicleInfo[vehicleid][Owned] = g_PlayerInfo[playerid][pID];
	g_VehicleInfo[vehicleid][BASE_TYPE] = 3;
	g_VehicleInfo[vehicleid][Fuel] = fuel;
	g_VehicleInfo[vehicleid][vColor][0] = color1;
	g_VehicleInfo[vehicleid][vColor][1] = color2;
	g_VehicleInfo[vehicleid][vDate] = date;
	g_VehicleInfo[vehicleid][Locked] = 1;

	Vehicle_ApplyParams(vehicleid);
	SetVehicleNumberPlate(vehicleid, g_PlayerInfo[playerid][pName]);
	g_VehicleInfo[vehicleid][vehicleHealth] = hp;
	SetVehicleHealth_R(vehicleid, hp);
}

// The row of the vehicle is in the database: brings it and takes the money. The row is deleted if the player can not buy it any more.
public AddVehicleBuyCar(playerAccountId,playerid,modelid,color1,color2,Float:posX,Float:posY,Float:posZ,Float:posR,Float:hp,Float:fuel,unix_date,SessionToken:session)
{
	new rowId = cache_insert_id();
	if(!Session_IsValid(playerid, session) || playerAccountId != g_PlayerInfo[playerid][pID])
	{
		Vehicle_DeleteUnpaid(rowId); // the player left
		return 1;
	}
	if(g_PlayerInfo[playerid][pRCash] < CAR_DATA[modelid][vPrice])
	{
		Vehicle_DeleteUnpaid(rowId); // the money was spent during the query
		return SendClientMessage(playerid, COLOR_WARNING, "Продавец: У вас недостаточно денег для покупки");
	}

	new vehicleid = CreateVehicle(modelid, posX, posY, (modelid == 553) ? posZ + 1.0 : posZ, posR, color1, color2, 0);
	if(vehicleid == INVALID_VEHICLE_ID)
	{
		Vehicle_DeleteUnpaid(rowId);
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Сейчас мы не можем выдать транспорт, деньги не списаны. Попробуйте позже");
	}

	g_PlayerInfo[playerid][pPLAYER_CAR] = vehicleid;
	Vehicle_InitBought(vehicleid, playerid, rowId, modelid, color1, color2, hp, fuel, unix_date);
	Vehicle_SetPosition(vehicleid, posX, posY, posZ, posR);
	GivePlayerMoney_J(playerid, -CAR_DATA[modelid][vPrice]);
	SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Мы выгнали транспорт к входу в автосалон");
	SendClientMessage(playerid, COLOR_WARNING, "[!] Продавец: Спасибо за покупку, удачи на дорогах");
	return 1;
}


// The vehicle changes its owner. Without a house only its state is saved.
stock give_car(playerid, vehicleid)
{
	g_VehicleInfo[vehicleid][Owned] = g_PlayerInfo[playerid][pID];
	if(g_PlayerInfo[playerid][pHouse1] == -1)
	{
		mysql_vehicle_INVENTORY_ALL(vehicleid);
		return;
	}

	new query[80];
	format(query, sizeof(query), "UPDATE vehicles_player SET Owned=%i WHERE ID=%i", g_VehicleInfo[vehicleid][Owned], g_VehicleInfo[vehicleid][vID]);
	mysql_tquery(g_SQL, query, "", "");
	g_PlayerInfo[playerid][pPLAYER_CAR] = vehicleid;
	SetVehicleNumberPlate(vehicleid, g_PlayerInfo[playerid][pName]);
}

// The vehicle is sold to the state for a half of the price
stock DestroyVehMySQL(vehicleid, playerid)
{
	if(!GetVehicleModel(vehicleid) || !DestroyVehicle(vehicleid)) return 1;

	new sql[75];
	format(sql, sizeof(sql), "DELETE FROM vehicles_player WHERE ID=%i AND Owned=%i", g_VehicleInfo[vehicleid][vID], g_VehicleInfo[vehicleid][Owned]);
	mysql_tquery(g_SQL, sql, "", "");

	GivePlayerMoney_J(playerid, CAR_DATA[g_VehicleInfo[vehicleid][Model]][vPrice] / 2);
	Vehicle_ClearData(vehicleid);
	g_VehicleInfo[vehicleid][Model] = g_PlayerInfo[playerid][pPLAYER_CAR] = 0;
	return 1;
}

stock mysql_vehicle_update_int(vehicleid,VarName[],VarValue)
{
	if(g_VehicleInfo[vehicleid][BASE_TYPE] == 1)
	{
		new bufferText[130];
		format(bufferText,sizeof(bufferText),"UPDATE vehicles SET %s=%i WHERE ID=%i",VarName,VarValue,g_VehicleInfo[vehicleid][vID]);
		mysql_tquery(g_SQL, bufferText, "", "");
	}
	else if(g_VehicleInfo[vehicleid][BASE_TYPE] == 2)
	{
		new bufferText[130];
		format(bufferText,sizeof(bufferText),"UPDATE vehicles_frac SET %s=%i WHERE ID=%i",VarName,VarValue,g_VehicleInfo[vehicleid][vID]);
		mysql_tquery(g_SQL, bufferText, "", "");
	}
	else if(g_VehicleInfo[vehicleid][BASE_TYPE] == 3)
	{
		new bufferText[130];
		format(bufferText,sizeof(bufferText),"UPDATE vehicles_player SET %s=%i WHERE ID=%i",VarName,VarValue,g_VehicleInfo[vehicleid][vID]);
		mysql_tquery(g_SQL, bufferText, "", "");
	}
	return 1;
}
