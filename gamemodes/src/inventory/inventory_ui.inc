#if defined _inventory_inventory_ui_included
	#endinput
#endif
#define _inventory_inventory_ui_included

// The inventory window: its textdraws, tabs, opening and closing.

const LEN_ITEM_STATE = 80;
const LEN_ITEM_TITLE = LEN_ITEM_NAME + LEN_ITEM_STATE + 12;

const LEN_LAYOUT_TEXT = 12;

// The window is made of 86 textdraws: every one has a style, the 48 slots stand in a grid.

static enum E_INVENTORY_STYLE
{
	INV_STYLE_WINDOW,
	INV_STYLE_SLOTS_PANEL,
	INV_STYLE_BUTTON,
	INV_STYLE_BUTTON_PRESSED,
	INV_STYLE_MENU,
	INV_STYLE_SLOT,
	INV_STYLE_EQUIP_PANEL,
	INV_STYLE_EDGE,
	INV_STYLE_BIG_SLOT,
	INV_STYLE_SIDE_SLOT,
	INV_STYLE_HANDS,
	INV_STYLE_AMMO,
	INV_STYLE_LABEL,
	INV_STYLE_CRAFT_RESULT,
	INV_STYLE_NEED,
	INV_STYLE_TITLE
}

static enum E_INVENTORY_STYLE_INFO
{
	TEXT_DRAW_FONT:isi_font,
	TEXT_DRAW_ALIGN:isi_align,
	Float:isi_letter_x,
	Float:isi_letter_y,
	Float:isi_size_x,
	Float:isi_size_y,
	isi_colour,
	isi_background,
	isi_box, // 0 - without a box
	isi_outline,
	isi_shadow,
	bool:isi_selectable
}

static const INVENTORY_STYLES[E_INVENTORY_STYLE][E_INVENTORY_STYLE_INFO] =
{
	{TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.5, 36.0, 31.0, 200.0, COLOR_WHITE, BOX_BACKGROUND_COLOR, BOX_COLOR_GLOBAL, 0, 1, false},
	{TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.5, 23.2, 31.0, 186.0, COLOR_WHITE, BOX_COLOR_GLOBAL_2, BOX_COLOR_GLOBAL_2, 0, 1, false},
	{TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.3, 13.0, 57.0, COLOR_WHITE, BOX_COLOR_ON_OVER_GLOBAL, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.25, 1.3, 13.0, 57.0, COLOR_WHITE, BOX_COLOR_ON_OVER_GLOBAL, PRESS_BUTTON, 0, 0, true},
	{TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.16, 0.8, 8.0, 183.0, COLOR_WHITE, BOX_COLOR_ON_OVER_GLOBAL, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, true},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.35, 2.299999, 30.0, 25.0, COLOR_WHITE, BOX_BACKGROUND_COLOR, 0, 0, 1, true},
	{TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.509999, 9.799995, 232.0, 182.0, COLOR_WHITE, BOX_COLOR_GLOBAL_2, BOX_COLOR_GLOBAL_2, 0, 1, false},
	{TEXT_DRAW_FONT_0, TEXT_DRAW_ALIGN_LEFT, 0.0, 22.214609, 25.66674, 0.0, 0, 255, BOX_COLOR_GLOBAL_2, 0, 0, false},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 50.5, 10.0, 100.0, 124.0, COLOR_WHITE, BOX_BACKGROUND_COLOR, 0, 1, 1, true},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.5, 3.0, 30.0, 25.0, COLOR_WHITE, BOX_BACKGROUND_COLOR, 0, 0, 1, true},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.0, 0.0, 61.666683, 40.762962, COLOR_WHITE, BOX_BACKGROUND_COLOR, 0, 0, 0, true},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.0, 0.0, 19.000017, 15.874088, COLOR_WHITE, BOX_COLOR_ON_OVER_GLOBAL, 0, 0, 3, true},
	{TEXT_DRAW_FONT_2, TEXT_DRAW_ALIGN_CENTER, 0.215, 0.919703, 0.0, 0.0, -1, BOX_BACKGROUND_COLOR, 0, 0, 0, false},
	{TEXT_DRAW_FONT_MODEL_PREVIEW, TEXT_DRAW_ALIGN_CENTER, 0.5, 8.0, 100.0, 78.0, COLOR_WHITE, BOX_BACKGROUND_COLOR, 0, 0, 1, true},
	{TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.15, 0.599999, 8.0, 25.0, -1, 255, 255, 0, 0, true},
	{TEXT_DRAW_FONT_1, TEXT_DRAW_ALIGN_CENTER, 0.15, 0.599999, 8.0, 98.0, -1, 255, 0xB1413DFF, 0, 0, true}
};

static enum E_INVENTORY_LAYOUT
{
	E_INVENTORY_STYLE:il_style,
	Float:il_x,
	Float:il_y,
	il_text[LEN_LAYOUT_TEXT]
}

// All of them in the order of their numbers, only the slots 12-59 are left out.
static const INVENTORY_LAYOUT[MAX_INVENTORY_TD - INV_CELLS][E_INVENTORY_LAYOUT] =
{
	{INV_STYLE_WINDOW, 519.0, 109.399993, "_"}, // 0
	{INV_STYLE_SLOTS_PANEL, 518.5, 151.0, "_"}, // 1
	{INV_STYLE_BUTTON, 455.0, 114.0, "BUY"}, // 2
	{INV_STYLE_BUTTON, 455.0, 384.0, "INFO"}, // 3
	{INV_STYLE_BUTTON_PRESSED, 518.0, 114.0, "INV"}, // 4
	{INV_STYLE_BUTTON, 518.0, 384.0, "PARK"}, // 5
	{INV_STYLE_BUTTON, 581.0, 114.0, "SELL"}, // 6
	{INV_STYLE_BUTTON, 455.0, 131.0, "FRAC"}, // 7
	{INV_STYLE_BUTTON, 518.0, 131.0, "CAR"}, // 8
	{INV_STYLE_BUTTON, 581.0, 131.0, "HOUSE"}, // 9
	{INV_STYLE_MENU, 518.0, 402.0, "PLAYER MENU"}, // 10
	{INV_STYLE_BUTTON, 518.0, 415.0, "EXIT"}, // 11
	{INV_STYLE_BUTTON, 455.0, 367.0, "USE"}, // 60
	{INV_STYLE_BUTTON, 518.0, 367.0, "GIVE"}, // 61
	{INV_STYLE_BUTTON, 581.0, 367.0, "DROP"}, // 62
	{INV_STYLE_WINDOW, 121.0, 107.399993, "_"}, // 63
	{INV_STYLE_EQUIP_PANEL, 120.0, 321.0, "_"}, // 64
	{INV_STYLE_EDGE, 215.000076, 113.914794, "_"}, // 65
	{INV_STYLE_BIG_SLOT, 70.0, 120.0, "_"}, // 66
	{INV_STYLE_BUTTON, 581.0, 384.0, "DELETE"}, // 67
	{INV_STYLE_SIDE_SLOT, 30.0, 120.0, "_"}, // 68
	{INV_STYLE_SIDE_SLOT, 30.0, 170.0, "_"}, // 69
	{INV_STYLE_SIDE_SLOT, 30.0, 220.0, "_"}, // 70
	{INV_STYLE_SIDE_SLOT, 180.0, 120.0, "_"}, // 71
	{INV_STYLE_SIDE_SLOT, 180.5, 169.0, "_"}, // 72
	{INV_STYLE_SIDE_SLOT, 180.0, 220.0, "_"}, // 73
	{INV_STYLE_HANDS, 90.333244, 264.54074, "_"}, // 74
	{INV_STYLE_AMMO, 131.333312, 287.525726, "_"}, // 75
	{INV_STYLE_LABEL, 122.000068, 254.281494, "HANDS"}, // 76
	{INV_STYLE_SIDE_SLOT, 30.0, 353.0, "_"}, // 77
	{INV_STYLE_SIDE_SLOT, 180.0, 353.0, "_"}, // 78
	{INV_STYLE_CRAFT_RESULT, 70.0, 328.0, "_"}, // 79
	{INV_STYLE_BUTTON, 119.0, 415.0, "CRAFT"}, // 80
	{INV_STYLE_NEED, 84.0, 127.0, "EAT"}, // 81
	{INV_STYLE_NEED, 84.0, 138.0, "DRINK"}, // 82
	{INV_STYLE_NEED, 84.0, 149.0, "WASH"}, // 83
	{INV_STYLE_NEED, 84.0, 160.0, "DRUG"}, // 84
	{INV_STYLE_TITLE, 120.0, 241.0, "_"} // 85
};

static stock InventoryGetLayoutRow(id) return (id < INV_TD_FIRST_SLOT) ? id : id - INV_CELLS;

static stock InventoryCreateTextdraw(playerid, id, E_INVENTORY_STYLE:style, Float:x, Float:y, const text[])
{
	new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, "%s", text);

	g_gui_inventory[playerid][id] = textdraw;

	PlayerTextDrawAlignment(playerid, textdraw, INVENTORY_STYLES[style][isi_align]);
	PlayerTextDrawFont(playerid, textdraw, INVENTORY_STYLES[style][isi_font]);
	PlayerTextDrawLetterSize(playerid, textdraw, INVENTORY_STYLES[style][isi_letter_x], INVENTORY_STYLES[style][isi_letter_y]);
	PlayerTextDrawColour(playerid, textdraw, INVENTORY_STYLES[style][isi_colour]);
	PlayerTextDrawBackgroundColour(playerid, textdraw, INVENTORY_STYLES[style][isi_background]);
	PlayerTextDrawSetOutline(playerid, textdraw, INVENTORY_STYLES[style][isi_outline]);
	PlayerTextDrawSetShadow(playerid, textdraw, INVENTORY_STYLES[style][isi_shadow]);
	PlayerTextDrawSetProportional(playerid, textdraw, true);
	PlayerTextDrawSetSelectable(playerid, textdraw, INVENTORY_STYLES[style][isi_selectable]);

	if(INVENTORY_STYLES[style][isi_size_x] != 0.0)
		PlayerTextDrawTextSize(playerid, textdraw, INVENTORY_STYLES[style][isi_size_x], INVENTORY_STYLES[style][isi_size_y]);


	if(INVENTORY_STYLES[style][isi_box] != 0)
	{
		PlayerTextDrawUseBox(playerid, textdraw, true);
		PlayerTextDrawBoxColour(playerid, textdraw, INVENTORY_STYLES[style][isi_box]);
	}
}


// Creates the textdraws of the window once for a player.
stock InventoryCreateTextdraws(playerid)
{
	if(g_player_temp[playerid][pt_has_inventory])
		return;


	g_player_temp[playerid][pt_has_inventory] = true;

	for(new id = 0; id < MAX_INVENTORY_TD; id++)
	{
		if(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)
		{
			new cell = id - INV_TD_FIRST_SLOT;

			InventoryCreateTextdraw(playerid, id, INV_STYLE_SLOT, 426.0 + 31.0 * (cell % 6), 151.0 + 26.0 * (cell / 6), "_");
			continue;
		}


		new row = InventoryGetLayoutRow(id);

		InventoryCreateTextdraw(
			playerid,
			id,
			INVENTORY_LAYOUT[row][il_style],
			INVENTORY_LAYOUT[row][il_x],
			INVENTORY_LAYOUT[row][il_y],
			INVENTORY_LAYOUT[row][il_text]
		);
	}
}


stock InventorySetFree(playerid, id)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][id], OBJECT_FREE_SLOT);
	PlayerTextDrawSetPreviewRot(playerid, g_gui_inventory[playerid][id], FREE_SLOT_POS);
}


stock InventoryFreeSlot(playerid, slotid)
{
	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][slotid], BOX_BACKGROUND_COLOR);
	InventorySetFree(playerid, slotid);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][slotid]);
}


stock InventoryShowColour(playerid, id, colour)
{
	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], colour);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
}


static stock InventorySetItem(playerid, id, item)
{
	PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][id], ITEM_INFO[item][ii_objectid]);
	PlayerTextDrawSetPreviewRot(
		playerid,
		g_gui_inventory[playerid][id],
		ITEM_INFO[item][ii_coords_x],
		ITEM_INFO[item][ii_coords_y],
		ITEM_INFO[item][ii_coords_z],
		ITEM_INFO[item][ii_coords_r]
	);
}


// A slot out of the grid, 0 is an empty one
stock InventorySetSideItem(playerid, id, item)
{
	if(item > 0)
		InventorySetItem(playerid, id, item);
	else
		InventorySetFree(playerid, id);
}


stock InventoryShowPreview(playerid, id, item)
{
	InventorySetItem(playerid, id, item);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
}


stock InventoryShowItem(playerid, id, item, colour = BOX_BACKGROUND_COLOR)
{
	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], colour);
	InventoryShowPreview(playerid, id, item);
}


// The colour of the chosen slot; a can of paint is chosen in its own colour. It is seen after the next show.
stock InventoryHighlightSlot(playerid, id)
{
	new
		list = g_id_list[playerid],
		cell = id - INV_TD_FIRST_SLOT,
		colour = PRESS_SLOT;

	if(g_inventory_slot_object[playerid][list][isl_item][cell] == PAINT_CAN)
	{
		for(new i = 0; i < sizeof VEHICLE_COLOURS_TABLE_RGBA; i++)
		{
			if(g_inventory_slot_object[playerid][list][isl_amount][cell] == VEHICLE_COLOURS_TABLE_RGBA[i][0])
				colour = VEHICLE_COLOURS_TABLE_RGBA[i][1];
		}
	}


	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], colour);
}


// Releases the chosen slot at the left of the window.
stock InventoryUnselectLeft(playerid)
{
	if(g_id_slot_left[playerid] == -1)
		return;


	InventoryShowColour(playerid, g_id_slot_left[playerid], g_id_slot_left[playerid] == INV_TD_AMMO ? BOX_COLOR_ON_OVER_GLOBAL : BOX_BACKGROUND_COLOR);
	g_id_slot_left[playerid] = -1;
}


// Writes the cell of the window and of the store that the list belongs to.
stock InventorySetCell(playerid, list, cell, item, value)
{
	g_inventory_slot_object[playerid][list][isl_item][cell] = item;
	g_inventory_slot_object[playerid][list][isl_amount][cell] = value;

	if(list != INV_LIST_PLAYER)
		g_player_temp[playerid][pt_store_changed] = true;
	else
		g_player_temp[playerid][pt_items_changed] = true;


	switch(list)
	{
		case INV_LIST_VEHICLE:
		{
			g_vehicle_info[g_id_vehicle_inventory[playerid]][vi_items][cell] = item;
			g_vehicle_info[g_id_vehicle_inventory[playerid]][vi_amounts][cell] = value;
		}

		case INV_LIST_HOUSE:
		{
			g_house_info[g_id_house[playerid]][hi_items][cell] = item;
			g_house_info[g_id_house[playerid]][hi_amounts][cell] = value;
		}

		case INV_LIST_FACTION:
		{
			g_faction_info[g_id_faction[playerid]][fi_items][cell] = item;
			g_faction_info[g_id_faction[playerid]][fi_amounts][cell] = value;
		}
	}
}


// How many are in the cell of the store. The window has a copy that is made when it is opened.
static stock InventoryGetStored(playerid, list, cell)
{
	switch(list)
	{
		case INV_LIST_VEHICLE:
			return g_vehicle_info[g_id_vehicle_inventory[playerid]][vi_amounts][cell];

		case INV_LIST_HOUSE:
			return g_house_info[g_id_house[playerid]][hi_amounts][cell];

		case INV_LIST_FACTION:
			return g_faction_info[g_id_faction[playerid]][fi_amounts][cell];
	}

	return g_inventory_slot_object[playerid][list][isl_amount][cell];
}


// What is really left in the cell: another player could take it from the same storage after the window was opened
stock InventoryGetAmount(playerid, list, cell)
{
	return min(g_inventory_slot_object[playerid][list][isl_amount][cell], InventoryGetStored(playerid, list, cell));
}


// The item that is chosen in one of the 48 slots or in the hands, 0 - none
stock InventoryGetChosen(playerid, &amount = 0)
{
	if(g_id_slot[playerid] != -1)
	{
		new const
			list = g_old_list[playerid],
			cell = g_id_slot[playerid] - INV_TD_FIRST_SLOT;

		amount = g_inventory_slot_object[playerid][list][isl_amount][cell];

		return g_inventory_slot_object[playerid][list][isl_item][cell];
	}


	if(g_id_slot_left[playerid] == INV_TD_HANDS)
	{
		amount = g_left_inventory[playerid][li_amount][1];

		return g_left_inventory[playerid][li_item][1];
	}


	return 0;
}


// Takes the amount from the cell, the last one leaves it empty. Returns the item that is left there.
stock InventoryTakeFromCell(playerid, list, cell, amount)
{
	new item = g_inventory_slot_object[playerid][list][isl_item][cell];
	new left = InventoryGetAmount(playerid, list, cell) - amount;

	if(left <= 0)
		item = left = 0;


	InventorySetCell(playerid, list, cell, item, left);


	return item;
}


stock InventorySetBigSlot(playerid, object_model)
{
	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][66], BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][66], object_model);
	PlayerTextDrawSetPreviewRot(playerid, g_gui_inventory[playerid][66], 0.0, 0.0, 0.0, 1.0);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][66]);
}


// A button without a name is hidden and stays so, see ShopNameTabs
stock SetDefaultTd(playerid)
{
	new const BUTTONS[] = {INV_TD_BUY, INV_TD_INFO, INV_TD_PLAYER, INV_TD_PARK, INV_TD_SELL, INV_TD_FACTION, INV_TD_VEHICLE, INV_TD_HOUSE, INV_TD_USE, INV_TD_GIVE, INV_TD_DROP, INV_TD_DELETE};

	for(new i = 0; i < sizeof BUTTONS; i++)
	{
		PlayerTextDrawBoxColour(playerid, g_gui_inventory[playerid][BUTTONS[i]], BOX_COLOR_ON_OVER_GLOBAL);

		if(IsPlayerTextDrawVisible(playerid, g_gui_inventory[playerid][BUTTONS[i]]))
			PlayerTextDrawShow(playerid, g_gui_inventory[playerid][BUTTONS[i]]);
	}
}


// The storage is not available any more: the item chosen in it cannot be used
stock InventoryForgetStorage(playerid, list)
{
	InventoryStoreSave(playerid);

	switch(list)
	{
		case INV_LIST_VEHICLE:
			g_id_vehicle_inventory[playerid] = -1;

		case INV_LIST_HOUSE:
			g_id_house[playerid] = -1;

		case INV_LIST_FACTION:
			g_id_faction[playerid] = -1;
	}


	if(g_old_list[playerid] != list)
		return;


	g_id_slot[playerid] = -1;
	g_old_list[playerid] = (g_id_list[playerid] < INV_LIST_SHOP) ? g_id_list[playerid] : INV_LIST_PLAYER; // goods are bought, not chosen
}


// The button that opened the page stays pressed. The page is filled afterwards.
stock InventoryOpenPage(playerid, list, button)
{
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	InventoryUnselectLeft(playerid);
	SetDefaultTd(playerid);

	g_dealership_page[playerid] = 0;
	g_id_list[playerid] = g_old_list_over[playerid] = list;

	if(list < INV_LIST_SHOP)
		PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_MENU]);
	else
		PlayerTextDrawHide(playerid, g_gui_inventory[playerid][INV_TD_MENU]); // shops have no menu


	PlayerTextDrawBoxColour(playerid, g_gui_inventory[playerid][button], PRESS_BUTTON);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][button]);
}


// The cells of the open list, those after the count are hidden
stock InventoryShowCells(playerid, count = INV_CELLS)
{
	new list = g_id_list[playerid];

	for(new i = 0; i < INV_CELLS; i++)
	{
		new id = INV_TD_FIRST_SLOT + i;

		if(i >= count)
		{
			PlayerTextDrawHide(playerid, g_gui_inventory[playerid][id]);
			continue;
		}


		PlayerTextDrawFont(playerid, g_gui_inventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
		PlayerTextDrawColour(playerid, g_gui_inventory[playerid][id], -1);

		new item = g_inventory_slot_object[playerid][list][isl_item][i];

		if(item == 0)
		{
			InventoryFreeSlot(playerid, id);
			continue;
		}


		if(g_old_list[playerid] == list && g_id_slot[playerid] == id)
			InventoryHighlightSlot(playerid, id);
		else
			PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], BOX_BACKGROUND_COLOR);


		InventoryShowPreview(playerid, id, item);
	}
}


// The slot of a list that is not open now is left alone: its textdraw shows a cell of another list
stock UpdateInventorySlot(playerid, item, id, update = -1)
{
	if(g_inventory_open[playerid] == 1 && (update == g_id_list[playerid] || !(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)))
	{
		PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][id], ITEM_INFO[item][ii_color]); // не выбран
		PlayerTextDrawSetPreviewModel(playerid, g_gui_inventory[playerid][id], ITEM_INFO[item][ii_objectid]);
		PlayerTextDrawSetPreviewRot(
			playerid,
			g_gui_inventory[playerid][id],
			ITEM_INFO[item][ii_coords_x],
			ITEM_INFO[item][ii_coords_y],
			ITEM_INFO[item][ii_coords_z],
			ITEM_INFO[item][ii_coords_r]
		);

		if(update == g_id_list[playerid])
			PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
	}


	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	return 1;
}


const ITEM_ARMOUR = 13;
const CLOTHES_DROP_OBJECT = 2386;

// The line about the amount or the condition of the item, some have none
static stock ItemFormatState(item, value, text[], size)
{
	switch(item)
	{
		case ITEM_ARMOUR:
		{
			format(text, size, "\nСостояние: %i%%", value);

			return;
		}

		case 502..504, 567..569, 701:
		{
			format(text, size, "\nКоличество: %i", value);

			return;
		}
	}


	if(ITEM_INFO[item][ii_type] == 0 || ITEM_INFO[item][ii_type_used] == 6)
		format(text, size, "\nКоличество: %i", value);

	else if(ITEM_INFO[item][ii_hands_gun] == 2)
		format(text, size, "\nПатроны: %i шт", value);

	else if(ITEM_INFO[item][ii_hands_gun] == 4)
		format(text, size, "\nПатроны: 0 шт");

	else if(ITEM_INFO[item][ii_drop_objectid] == CLOTHES_DROP_OBJECT)
	{
		new
			skin = GetItemSkin(item),
			faction = SKIN_DATA[skin][sk_faction],
			collection[20] = "Нет"; // 255 is a skin of nobody

		if(0 <= faction < sizeof FACTION_NAMES)
			format(collection, sizeof collection, "%s", FACTION_NAMES[faction]);


		format(text, size, "\nСостояние: %i%%\nКоллекция: %s\nЦена: %i$", value, collection, SKIN_DATA[skin][sk_price]);
	}
}


// The name of the item and its amount or condition, for the dialogs
stock ItemFormatTitle(item, value, text[], size)
{
	new item_state[LEN_ITEM_STATE];

	ItemFormatState(item, value, item_state, sizeof item_state);
	format(text, size, "Предмет: %s%s", ITEM_NAMES[item][in_name], item_state);
}


stock ShowPlayerInventoryDialog(playerid, item, value, bool:can_split)
{
	new
		title[LEN_ITEM_TITLE],
		text[660];

	ItemFormatTitle(item, value, title, sizeof title);
	format(text, sizeof text, "%s\n\n%s", title, ITEM_NAMES[item][in_description]);
	Dialog_Open(playerid, Dialog:ItemInfo, DIALOG_STYLE_MSGBOX, "Информация", text, can_split ? "Разделить" : "Отмена", can_split ? "Отмена" : "");

	return 1;
}


// The window as it was created: the names and the colours of the buttons, empty slots
static stock InventoryResetLook(playerid)
{
	for(new id = 0; id < MAX_INVENTORY_TD; id++)
	{
		new PlayerText:textdraw = g_gui_inventory[playerid][id];

		PlayerTextDrawHide(playerid, textdraw);

		if(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)
		{
			PlayerTextDrawSetString(playerid, textdraw, "_");
			PlayerTextDrawFont(playerid, textdraw, TEXT_DRAW_FONT_MODEL_PREVIEW);
			PlayerTextDrawBackgroundColour(playerid, textdraw, BOX_BACKGROUND_COLOR);
			PlayerTextDrawColour(playerid, textdraw, -1);
			continue;
		}


		if(id == INV_TD_HANDS || id > INV_TD_AMMO)
			PlayerTextDrawBackgroundColour(playerid, textdraw, BOX_BACKGROUND_COLOR);

		else if(id == INV_TD_AMMO)
			PlayerTextDrawBackgroundColour(playerid, textdraw, BOX_COLOR_ON_OVER_GLOBAL);


		new
			row = InventoryGetLayoutRow(id),
			E_INVENTORY_STYLE:style = INVENTORY_LAYOUT[row][il_style];

		if(style != INV_STYLE_BUTTON && style != INV_STYLE_BUTTON_PRESSED && style != INV_STYLE_NEED)
			continue;


		PlayerTextDrawSetString(playerid, textdraw, "%s", INVENTORY_LAYOUT[row][il_text]);

		if(style != INV_STYLE_NEED)
			PlayerTextDrawBoxColour(playerid, textdraw, INVENTORY_STYLES[style][isi_box]);
	}
}


// Closes the window; it was open only if g_inventory_open is set.
stock HidePlayerInventory(playerid, bool:sound = true, bool:cancel_select = true)
{
	if(g_inventory_open[playerid] != 1)
		return 1;


	Dialog_Hide(playerid);
	InventoryStoreSave(playerid);
	InventoryResetLook(playerid);

	for(new cell = 0; cell < INV_CELLS; cell++)
		g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_item][cell] = g_inventory_slot_object[playerid][INV_LIST_SHOP][isl_amount][cell] = 0;


	g_dialog_slot[playerid] = g_dealership_page[playerid] = 0;
	g_id_slot[playerid] = g_id_slot_left[playerid] = g_id_list[playerid] = g_old_list[playerid] = g_old_list_over[playerid] = -1;
	g_id_vehicle_inventory[playerid] = g_id_house[playerid] = g_id_faction[playerid] = g_id_biz[playerid] = -1;

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new vehicleid = GetPlayerVehicleID(playerid);

		if(SPEEDOMETER_SHOWN[g_vehicle_info[vehicleid][vi_model]])
			SpeedometerShow(playerid, vehicleid);
	}


	if(sound)
		PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


	if(cancel_select)
		CancelSelectTextDraw(playerid);


	g_inventory_open[playerid] = 0;
	g_ticks_flood[playerid][3] = g_unix;


	return 1;
}


// Fills the slot in the hands and the one of its ammo
static stock InventoryLoadHands(playerid)
{
	new item = g_left_inventory[playerid][li_item][1];

	InventorySetSideItem(playerid, INV_TD_HANDS, item);

	if(item <= 0)
	{
		ResetPlayerGun(playerid);

		return;
	}


	g_id_slot_left[playerid] = INV_TD_HANDS;
	PlayerTextDrawBackgroundColour(playerid, g_gui_inventory[playerid][INV_TD_HANDS], PRESS_SLOT);

	new kind = ITEM_INFO[item][ii_hands_gun];

	if(kind != 2 && kind != 4) // not a firearm or its dummy
		return;


	new bool:loaded = (kind == 2 && g_left_inventory[playerid][li_amount][1] > 0);

	InventorySetSideItem(playerid, INV_TD_AMMO, loaded ? ITEM_INFO[item][ii_gun_ammo_id] : 0);
	PlayerTextDrawShow(playerid, g_gui_inventory[playerid][INV_TD_AMMO]);
}


static stock InventoryLoadArmour(playerid)
{
	new bool:worn = (g_player_info[playerid][pi_armour] > 0.0);

	g_left_inventory[playerid][li_item][0] = worn ? ITEM_ARMOUR_VEST : 0;
	g_left_inventory[playerid][li_amount][0] = worn ? floatround(g_player_info[playerid][pi_armour]) : 0;
	InventorySetSideItem(playerid, INV_TD_ARMOUR, g_left_inventory[playerid][li_item][0]);
}


// The left side: GPS, documents, phone, money, armour, watch
stock InventoryLoadSide(playerid)
{
	new const member = g_player_info[playerid][pi_member];

	InventorySetSideItem(playerid, INV_TD_GPS, 580);
	InventorySetSideItem(playerid, INV_TD_DOCUMENTS, member > 0 ? member + 514 : 594); // the pass of the faction or a passport
	InventorySetSideItem(playerid, INV_TD_PHONE, g_player_info[playerid][pi_phone_number] > 0 ? 505 : 0);
	InventorySetSideItem(playerid, INV_TD_MONEY, 593);
	InventoryLoadArmour(playerid);
	InventorySetSideItem(playerid, INV_TD_CLOCK, g_player_info[playerid][pi_clock] > 0 ? 539 : 0);
}


static stock InventoryOpen(playerid)
{
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);

	for(new i = 0; i < INV_CELLS; i++)
		InventorySetItem(playerid, INV_TD_FIRST_SLOT + i, g_inventory_slot_object[playerid][INV_LIST_PLAYER][isl_item][i]);


	InventoryLoadSide(playerid);
	InventoryLoadHands(playerid);

	for(new i = 0; i < 3; i++)
		InventorySetSideItem(playerid, INV_TD_CRAFT_LEFT + i, g_left_inventory[playerid][li_item][2 + i]);


	g_id_list[playerid] = g_old_list_over[playerid] = g_old_list[playerid] = INV_LIST_PLAYER;
	g_id_slot[playerid] = g_id_vehicle_inventory[playerid] = g_id_house[playerid] = g_id_faction[playerid] = g_id_biz[playerid] = -1;
	g_inventory_open[playerid] = 1;
	NeedShowAll(playerid);

	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_TITLE], "%s", g_player_info[playerid][pi_name]);
	PlayerTextDrawSetString(playerid, g_gui_inventory[playerid][INV_TD_MENU], "PLAYER MENU");
	InventorySetBigSlot(playerid, g_player_info[playerid][pi_skin]);

	for(new id = 0; id < MAX_INVENTORY_TD; id++)
	{
		if(id != INV_TD_AMMO && id != INV_TD_BIG_SLOT) // these two are shown above
			PlayerTextDrawShow(playerid, g_gui_inventory[playerid][id]);
	}


	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}


// The key Y: picks up or plants what is near, answers or ends a call, opens the inventory
stock ToggleInventory(playerid)
{
	if(g_inventory_open[playerid] != 0)
		return 1;


	if(g_unix == g_ticks_flood[playerid][3])
		return 1;


	g_ticks_flood[playerid][3] = g_unix;

	if(g_player_info[playerid][pi_registered] == 0)
		return 1;


	if(g_tazer[playerid] > 0)
		return 1;


	if(g_player_info[playerid][pi_cuffed] == 1)
		return 1;


	if(g_player_info[playerid][pi_rope] == 1)
		return 1;


	if(g_death_timer[playerid] != -1)
		return 1;


	new PLAYER_STATE:player_state = GetPlayerState(playerid);

	if(g_player_area_id[playerid] != -1)
	{
		new type = g_area_type[g_player_area_id[playerid]];

		if(type == AREA_TYPE_ITEM || type == AREA_TYPE_PLANT)
		{
			if(player_state != PLAYER_STATE_ONFOOT)
				return 1;


			if(type == AREA_TYPE_ITEM)
				GroundItemPick(playerid);
			else
				GroundItemPlant(playerid);


			return 1;
		}


		if(CargoOpen(playerid))
			return 1;
	}


	if(PhoneOnKey(playerid))
		return 1;


	if(player_state == PLAYER_STATE_DRIVER)
		HideSpeedometer(playerid);


	if(player_state == PLAYER_STATE_PASSENGER)
		SetPlayerArmedWeapon(playerid, WEAPON_FIST);


	InventoryOpen(playerid);


	return 1;
}
