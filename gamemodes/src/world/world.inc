#if defined _world_world_included
	#endinput
#endif
#define _world_world_included

// Creates what the tables of world_data.inc describe.

static stock World_CreateArea(type, Float:x, Float:y, Float:z, Float:radius, worldid = -1, interiorid = -1)
{
	new area = CreateDynamicSphere(x, y, z, radius, worldid, interiorid);
	g_AreaType[area] = type;
	return area;
}

static stock World_CreateLabel(const text[], Float:x, Float:y, Float:z, Float:distance, worldid = 0, interiorid = 0)
{
	CreateDynamic3DTextLabel(text, COLOR_WHITE, x, y, z, distance, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, worldid, interiorid, -1, distance);
}

// A pickup that opens a dialog when a player stands at it. Returns the area.
static stock World_CreateMarker(modelid, Float:x, Float:y, Float:z, worldid, interiorid = -1)
{
	CreateDynamicPickup(modelid, 23, x, y, z, worldid, interiorid);
	return World_CreateArea(D_GUN_AREA_TYPE_3, x, y, z, 1.0, worldid, interiorid);
}

static stock World_CreatePickups()
{
	for(new i; i < sizeof(ARMY_MATERIAL_POINTS); i++)
	{
		g_ArmyMaterialPickup[i] = CreateDynamicPickup(2358, 2, ARMY_MATERIAL_POINTS[i][0], ARMY_MATERIAL_POINTS[i][1], ARMY_MATERIAL_POINTS[i][2], 0);
	}
	for(new i; i < sizeof(FACTION_WAREHOUSES); i++)
	{
		new Float:x = FACTION_WAREHOUSES[i][whX], Float:y = FACTION_WAREHOUSES[i][whY], Float:z = FACTION_WAREHOUSES[i][whZ];
		new worldid = FACTION_WAREHOUSES[i][whWorld], interiorid = FACTION_WAREHOUSES[i][whInterior];
		World_CreateLabel("Склад", x, y, z, 5.0, worldid, interiorid);
		World_CreateArea(D_GUN_AREA_TYPE_2, x, y, z, 1.0, worldid, interiorid);
		CreateDynamicPickup(1314, 23, x, y, z, worldid, interiorid);
	}
	g_MineInfoArea = World_CreateMarker(1239, 816.6060,856.6012,12.7891, 0);
	g_MineClothesArea = World_CreateMarker(1275, 725.2131,854.6655,2982.4453, -1);
	g_TrafficRulesArea = World_CreateMarker(1239, -2022.0226,-116.8287,1035.1719, 1);
	g_JobAreaLumber = World_CreateMarker(1275, -491.6967,-194.3757,78.3937, 0);
	g_JobAreaLs = World_CreateMarker(1239, 1796.1890,-1300.2203,13.4693, 0);
	g_FactoryArea = World_CreateMarker(1275, 2564.1899,-1281.3265,1044.1250, 2, 2);
	g_ArmsFactoryArea = World_CreateMarker(1275, 2564.1899,-1281.3265,1044.1250, 3, 2);
}

static stock World_CreateAreas()
{
	g_AmmoBargeArea = World_CreateArea(D_GUN_AREA_TYPE_3, -1408.0854,1490.1045,2.3503, 30.0, 0);
	World_CreateArea(D_GUN_AREA_TYPE_22, -1408.0854,1490.1045,2.3503, 1.0, 0, 0);
	for(new i; i < sizeof(CASH_MACHINES); i++)
	{
		World_CreateArea(D_GUN_AREA_TYPE_22, CASH_MACHINES[i][0], CASH_MACHINES[i][1], CASH_MACHINES[i][2], 1.0, 0, 0);
	}
	for(new i; i < sizeof(SHOP_AREAS); i++)
	{
		World_CreateArea(SHOP_AREAS[i][saType], SHOP_AREAS[i][saX], SHOP_AREAS[i][saY], SHOP_AREAS[i][saZ], SHOP_AREAS[i][saRadius], SHOP_AREAS[i][saWorld], SHOP_AREAS[i][saInterior]);
	}
}

static stock World_CreateMapIcon(type, Float:x, Float:y, Float:z)
{
	CreateDynamicMapIcon(x, y, z, type, 0, 0, 0, -1, 150.0);
}

static stock World_CreateMapIcons()
{
	for(new i; i < sizeof(MAP_ICONS); i++)
	{
		World_CreateMapIcon(MAP_ICONS[i][miType], MAP_ICONS[i][miX], MAP_ICONS[i][miY], MAP_ICONS[i][miZ]);
	}
	for(new i; i < sizeof(CASH_MACHINES); i++)
	{
		World_CreateMapIcon(52, CASH_MACHINES[i][0], CASH_MACHINES[i][1], CASH_MACHINES[i][2]);
	}
}

static stock World_CreateLabelledAreas()
{
	for(new i; i < sizeof(LABELLED_AREAS); i++)
	{
		World_CreateLabel(LABELLED_AREAS[i][laText], LABELLED_AREAS[i][laX], LABELLED_AREAS[i][laY], LABELLED_AREAS[i][laZ], 5.0);
		World_CreateArea(LABELLED_AREAS[i][laType], LABELLED_AREAS[i][laX], LABELLED_AREAS[i][laY], LABELLED_AREAS[i][laZ], LABELLED_AREAS[i][laRadius], 0, 0);
	}
}

static stock World_CreateLabels()
{
	World_CreateLabel("Работа шахтёра", 725.2131,854.6655,2982.4453, 5.0);
	World_CreateLabel("Место продажи\n~ Товара на экспорт ~\n\nЕсли вы с грузом\n~Нажмите кнопку H~", -1669.2607,-46.7725,4.9562, 30.0);
	for(new i; i < sizeof(HARVEST_POINTS); i++)
	{
		World_CreateLabel("Для разгрузки комбайна\n~Нажмите H~\n\nДля загрузки грузовика\n~Нажмите H~", HARVEST_POINTS[i][0], HARVEST_POINTS[i][1], HARVEST_POINTS[i][2], 20.0);
	}
	// farm shops: one interior, a world for each farm
	for(new worldid = 48; worldid <= 53; worldid++)
	{
		World_CreateLabel("Для покупки семян\n~Нажмите кнопку Y и вкладку BUY в инвентаре~\n\nДля продажи плодов\n~Нажмите кнопку Y и вкладку SELL в инвентаре~", 413.9524,2537.5369,10.0077, 30.0, worldid, 10);
	}
}

static stock World_CreateObjects()
{
	for(new i; i < sizeof(SIGNS); i++)
	{
		new object = CreateDynamicObject(4238, SIGNS[i][sgX], SIGNS[i][sgY], SIGNS[i][sgZ], SIGNS[i][sgRotX], SIGNS[i][sgRotY], SIGNS[i][sgRotZ], -1, -1, -1,
			SIGNS[i][sgFar] ? 600.0 : STREAMER_OBJECT_SD, SIGNS[i][sgFar] ? 600.0 : STREAMER_OBJECT_DD);
		SetDynamicObjectMaterialText(object, 0, SIGNS[i][sgText], SIGNS[i][sgSize], "Tahoma", SIGNS[i][sgFontSize], SIGNS[i][sgBold], COLOR_WHITE, 0, OBJECT_MATERIAL_TEXT_ALIGN_CENTER);
	}
	for(new i; i < sizeof(STATIC_OBJECTS); i++)
	{
		CreateDynamicObject(STATIC_OBJECTS[i][soModel], STATIC_OBJECTS[i][soX], STATIC_OBJECTS[i][soY], STATIC_OBJECTS[i][soZ], STATIC_OBJECTS[i][soRotX], STATIC_OBJECTS[i][soRotY], STATIC_OBJECTS[i][soRotZ]);
	}
}

static stock World_CreateGates()
{
	for(new i; i < sizeof(GATES); i++)
	{
		g_GateObjects[i] = CreateDynamicObject(GATES[i][gtModel], GATES[i][gtX], GATES[i][gtY], GATES[i][gtZ], GATES[i][gtRotX], GATES[i][gtRotY], GATES[i][gtRotZ]);
		// only the barrier of the driving school is tied to the street
		new place = (GATES[i][gtAreaType] == D_GUN_AREA_TYPE_24) ? 0 : -1;
		new area = World_CreateArea(GATES[i][gtAreaType], GATES[i][gtButtonX], GATES[i][gtButtonY], GATES[i][gtButtonZ], GATES[i][gtButtonRadius], place, place);
		g_AreaId[area] = i;
	}
}

static stock World_CreateFactoryAreas()
{
	for(new i; i < sizeof(FACTORY_AREAS); i++)
	{
		World_CreateArea(FACTORY_AREAS[i][faType], FACTORY_AREAS[i][faX], FACTORY_AREAS[i][faY], FACTORY_AREAS[i][faZ], 20.0, 0, 0);
	}
}

stock World_CreateActors()
{
	for(new i; i < sizeof(ACTORS); i++)
	{
		for(new worldid = ACTORS[i][acWorldFrom]; worldid <= ACTORS[i][acWorldTo]; worldid++)
		{
			new actor = CreateActor(ACTORS[i][acSkin], ACTORS[i][acX], ACTORS[i][acY], ACTORS[i][acZ], ACTORS[i][acAngle]);
			SetActorInvulnerable(actor, true);
			SetActorVirtualWorld(actor, worldid);
		}
	}
}

// Areas overlap, so the order of the calls that make them matters.
stock World_CreateAll()
{
	World_CreateLabelledAreas();
	World_CreatePickups();
	World_CreateAreas();
	World_CreateMapIcons();
	World_CreateLabels();
	World_CreateObjects();
	World_CreateGates();
	World_CreateFactoryAreas();
}
