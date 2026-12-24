#if defined _world_world_included
	#endinput
#endif
#define _world_world_included

// Creates what the tables of world_data.inc describe.

static stock WorldCreateArea(type, Float:x, Float:y, Float:z, Float:radius, worldid = -1, interiorid = -1)
{
	new area = CreateDynamicSphere(x, y, z, radius, worldid, interiorid);

	g_area_type[area] = type;

	return area;
}


static stock WorldCreateLabel(const text[], Float:x, Float:y, Float:z, Float:distance, worldid = 0, interiorid = 0)
{
	CreateDynamic3DTextLabel(text, COLOR_WHITE, x, y, z, distance, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, worldid, interiorid, -1, distance);
}


// A pickup that opens a dialog when a player stands at it. Returns the area.
static stock WorldCreateMarker(modelid, Float:x, Float:y, Float:z, worldid, interiorid = -1)
{
	CreateDynamicPickup(modelid, 23, x, y, z, worldid, interiorid);

	return WorldCreateArea(AREA_TYPE_MARKER, x, y, z, 1.0, worldid, interiorid);
}


static stock WorldCreatePickups()
{
	for(new i = 0; i < sizeof ARMY_MATERIAL_POINTS; i++)
		g_army_material_pickup[i] = CreateDynamicPickup(2358, 2, ARMY_MATERIAL_POINTS[i][0], ARMY_MATERIAL_POINTS[i][1], ARMY_MATERIAL_POINTS[i][2], 0);


	for(new i = 0; i < sizeof FACTION_WAREHOUSES; i++)
	{
		new
			Float:x = FACTION_WAREHOUSES[i][wh_x],
			Float:y = FACTION_WAREHOUSES[i][wh_y],
			Float:z = FACTION_WAREHOUSES[i][wh_z];
		new
			worldid = FACTION_WAREHOUSES[i][wh_world],
			interiorid = FACTION_WAREHOUSES[i][wh_interior];

		WorldCreateLabel("Склад", x, y, z, 5.0, worldid, interiorid);
		WorldCreateArea(AREA_TYPE_FACTION_DEPOT, x, y, z, 1.0, worldid, interiorid);
		CreateDynamicPickup(1314, 23, x, y, z, worldid, interiorid);
	}


	g_mine_info_area = WorldCreateMarker(1239, 816.6060, 856.6012, 12.7891, 0);
	g_mine_clothes_area = WorldCreateMarker(1275, 725.2131, 854.6655, 2982.4453, -1);
	g_traffic_rules_area = WorldCreateMarker(1239, -2022.0226, -116.8287, 1035.1719, 1);
	g_job_area_lumber = WorldCreateMarker(1275, -491.6967, -194.3757, 78.3937, 0);
	g_job_area_ls = WorldCreateMarker(1239, 1796.1890, -1300.2203, 13.4693, 0);
	g_factory_area = WorldCreateMarker(1275, 2564.1899, -1281.3265, 1044.1250, 2, 2);
	g_arms_factory_area = WorldCreateMarker(1275, 2564.1899, -1281.3265, 1044.1250, 3, 2);
}


static stock WorldCreateAreas()
{
	g_ammo_barge_area = WorldCreateArea(AREA_TYPE_MARKER, -1408.0854, 1490.1045, 2.3503, 30.0, 0);
	WorldCreateArea(AREA_TYPE_CASH_MACHINE, -1408.0854, 1490.1045, 2.3503, 1.0, 0, 0);

	for(new i = 0; i < sizeof CASH_MACHINES; i++)
		WorldCreateArea(AREA_TYPE_CASH_MACHINE, CASH_MACHINES[i][0], CASH_MACHINES[i][1], CASH_MACHINES[i][2], 1.0, 0, 0);


	for(new i = 0; i < sizeof SHOP_AREAS; i++)
	{
		WorldCreateArea(
			SHOP_AREAS[i][sa_type],
			SHOP_AREAS[i][sa_x],
			SHOP_AREAS[i][sa_y],
			SHOP_AREAS[i][sa_z],
			SHOP_AREAS[i][sa_radius],
			SHOP_AREAS[i][sa_world],
			SHOP_AREAS[i][sa_interior]
		);
	}
}


static stock WorldCreateMapIcon(type, Float:x, Float:y, Float:z)
{
	CreateDynamicMapIcon(x, y, z, type, 0, 0, 0, -1, 150.0);
}


static stock WorldCreateMapIcons()
{
	for(new i = 0; i < sizeof MAP_ICONS; i++)
		WorldCreateMapIcon(MAP_ICONS[i][mi_type], MAP_ICONS[i][mi_x], MAP_ICONS[i][mi_y], MAP_ICONS[i][mi_z]);


	for(new i = 0; i < sizeof CASH_MACHINES; i++)
		WorldCreateMapIcon(52, CASH_MACHINES[i][0], CASH_MACHINES[i][1], CASH_MACHINES[i][2]);
}


static stock WorldCreateLabelledAreas()
{
	for(new i = 0; i < sizeof LABELLED_AREAS; i++)
	{
		WorldCreateLabel(LABELLED_AREAS[i][la_text], LABELLED_AREAS[i][la_x], LABELLED_AREAS[i][la_y], LABELLED_AREAS[i][la_z], 5.0);
		WorldCreateArea(
			LABELLED_AREAS[i][la_type],
			LABELLED_AREAS[i][la_x],
			LABELLED_AREAS[i][la_y],
			LABELLED_AREAS[i][la_z],
			LABELLED_AREAS[i][la_radius],
			0,
			0
		);
	}
}


static stock WorldCreateLabels()
{
	WorldCreateLabel("Работа шахтёра", 725.2131, 854.6655, 2982.4453, 5.0);
	WorldCreateLabel("Место продажи\n~ Товара на экспорт ~\n\nЕсли вы с грузом\n~Нажмите кнопку H~", -1669.2607, -46.7725, 4.9562, 30.0);

	for(new i = 0; i < sizeof HARVEST_POINTS; i++)
	{
		WorldCreateLabel(
			"Для разгрузки комбайна\n~Нажмите H~\n\nДля загрузки грузовика\n~Нажмите H~",
			HARVEST_POINTS[i][0],
			HARVEST_POINTS[i][1],
			HARVEST_POINTS[i][2],
			20.0
		);
	}


	// farm shops: one interior, a world for each farm
	for(new worldid = 48; worldid <= 53; worldid++)
	{
		WorldCreateLabel(
			"Для покупки семян\n~Нажмите кнопку Y и вкладку BUY в инвентаре~\n\nДля продажи плодов\n~Нажмите кнопку Y и вкладку SELL в инвентаре~",
			413.9524,
			2537.5369,
			10.0077,
			30.0,
			worldid,
			10
		);
	}
}


static stock WorldCreateObjects()
{
	for(new i = 0; i < sizeof SIGNS; i++)
	{
		new object = CreateDynamicObject(4238, SIGNS[i][sg_x], SIGNS[i][sg_y], SIGNS[i][sg_z], SIGNS[i][sg_rot_x], SIGNS[i][sg_rot_y], SIGNS[i][sg_rot_z], -1, -1, -1,
			SIGNS[i][sg_far] ? 600.0 : STREAMER_OBJECT_SD, SIGNS[i][sg_far] ? 600.0 : STREAMER_OBJECT_DD);

		SetDynamicObjectMaterialText(
			object,
			0,
			SIGNS[i][sg_text],
			SIGNS[i][sg_size],
			"Tahoma",
			SIGNS[i][sg_font_size],
			SIGNS[i][sg_bold],
			COLOR_WHITE,
			0,
			OBJECT_MATERIAL_TEXT_ALIGN_CENTER
		);
	}


	for(new i = 0; i < sizeof STATIC_OBJECTS; i++)
	{
		CreateDynamicObject(
			STATIC_OBJECTS[i][so_model],
			STATIC_OBJECTS[i][so_x],
			STATIC_OBJECTS[i][so_y],
			STATIC_OBJECTS[i][so_z],
			STATIC_OBJECTS[i][so_rot_x],
			STATIC_OBJECTS[i][so_rot_y],
			STATIC_OBJECTS[i][so_rot_z]
		);
	}
}


static stock WorldCreateGates()
{
	for(new i = 0; i < sizeof GATES; i++)
	{
		g_gate_objects[i] = CreateDynamicObject(
			GATES[i][gt_model],
			GATES[i][gt_x],
			GATES[i][gt_y],
			GATES[i][gt_z],
			GATES[i][gt_rot_x],
			GATES[i][gt_rot_y],
			GATES[i][gt_rot_z]
		);

		// only the barrier of the driving school is tied to the street
		new place = (GATES[i][gt_area_type] == AREA_TYPE_GATE_BUTTON_SCHOOL) ? 0 : -1;
		new area = WorldCreateArea(
			GATES[i][gt_area_type],
			GATES[i][gt_button_x],
			GATES[i][gt_button_y],
			GATES[i][gt_button_z],
			GATES[i][gt_button_radius],
			place,
			place
		);

		g_area_id[area] = i;
	}
}


static stock WorldCreateFactoryAreas()
{
	for(new i = 0; i < sizeof FACTORY_AREAS; i++)
		WorldCreateArea(FACTORY_AREAS[i][fa_type], FACTORY_AREAS[i][fa_x], FACTORY_AREAS[i][fa_y], FACTORY_AREAS[i][fa_z], 20.0, 0, 0);
}


stock WorldCreateActors()
{
	for(new i = 0; i < sizeof ACTORS; i++)
	{
		for(new worldid = ACTORS[i][act_world_from]; worldid <= ACTORS[i][act_world_to]; worldid++)
		{
			new actor = CreateActor(ACTORS[i][act_skin], ACTORS[i][act_x], ACTORS[i][act_y], ACTORS[i][act_z], ACTORS[i][act_angle]);

			SetActorInvulnerable(actor, true);
			SetActorVirtualWorld(actor, worldid);
		}
	}
}


// Areas overlap, so the order of the calls that make them matters.
stock WorldCreateAll()
{
	WorldCreateLabelledAreas();
	WorldCreatePickups();
	WorldCreateAreas();
	WorldCreateMapIcons();
	WorldCreateLabels();
	WorldCreateObjects();
	WorldCreateGates();
	WorldCreateFactoryAreas();
}
