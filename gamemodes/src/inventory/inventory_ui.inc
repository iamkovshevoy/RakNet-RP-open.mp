#if defined _inventory_inventory_ui_included
	#endinput
#endif
#define _inventory_inventory_ui_included

// The inventory window: its textdraws, tabs, opening and closing.

// The window is made of 86 textdraws: every one has a style, the 48 slots stand in a grid.

enum InventoryStyle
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

enum InventoryStyleEnum
{
	TEXT_DRAW_FONT:isFont,
	TEXT_DRAW_ALIGN:isAlign,
	Float:isLetterX,
	Float:isLetterY,
	Float:isSizeX,
	Float:isSizeY,
	isColour,
	isBackground,
	isBox, // 0 - without a box
	isOutline,
	isShadow,
	bool:isSelectable
}

stock const INVENTORY_STYLES[InventoryStyle][InventoryStyleEnum] =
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

enum InventoryLayoutEnum
{
	InventoryStyle:ilStyle,
	Float:ilX,
	Float:ilY,
	ilText[12]
}

// All of them in the order of their numbers, only the slots 12-59 are left out.
stock const INVENTORY_LAYOUT[MAX_INVENTORY_TD - INV_CELLS][InventoryLayoutEnum] =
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

static stock Inventory_GetLayoutRow(id) return (id < INV_TD_FIRST_SLOT) ? id : id - INV_CELLS;

static stock Inventory_CreateTextdraw(playerid, id, InventoryStyle:style, Float:x, Float:y, const text[])
{
	new PlayerText:textdraw = CreatePlayerTextDraw(playerid, x, y, "%s", text);
	g_GuiInventory[playerid][id] = textdraw;

	PlayerTextDrawAlignment(playerid, textdraw, INVENTORY_STYLES[style][isAlign]);
	PlayerTextDrawFont(playerid, textdraw, INVENTORY_STYLES[style][isFont]);
	PlayerTextDrawLetterSize(playerid, textdraw, INVENTORY_STYLES[style][isLetterX], INVENTORY_STYLES[style][isLetterY]);
	PlayerTextDrawColour(playerid, textdraw, INVENTORY_STYLES[style][isColour]);
	PlayerTextDrawBackgroundColour(playerid, textdraw, INVENTORY_STYLES[style][isBackground]);
	PlayerTextDrawSetOutline(playerid, textdraw, INVENTORY_STYLES[style][isOutline]);
	PlayerTextDrawSetShadow(playerid, textdraw, INVENTORY_STYLES[style][isShadow]);
	PlayerTextDrawSetProportional(playerid, textdraw, true);
	PlayerTextDrawSetSelectable(playerid, textdraw, INVENTORY_STYLES[style][isSelectable]);
	if(INVENTORY_STYLES[style][isSizeX] != 0.0) PlayerTextDrawTextSize(playerid, textdraw, INVENTORY_STYLES[style][isSizeX], INVENTORY_STYLES[style][isSizeY]);
	if(INVENTORY_STYLES[style][isBox] != 0)
	{
		PlayerTextDrawUseBox(playerid, textdraw, true);
		PlayerTextDrawBoxColour(playerid, textdraw, INVENTORY_STYLES[style][isBox]);
	}
}

// Creates the textdraws of the window once for a player.
stock Load_TD(playerid)
{
	if(GetPVarInt(playerid, "TDLOAD") != 0) return;
	SetPVarInt(playerid, "TDLOAD", 1);

	for(new id; id < MAX_INVENTORY_TD; id++)
	{
		if(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)
		{
			new cell = id - INV_TD_FIRST_SLOT;
			Inventory_CreateTextdraw(playerid, id, INV_STYLE_SLOT, 426.0 + 31.0 * (cell % 6), 151.0 + 26.0 * (cell / 6), "_");
			continue;
		}
		new row = Inventory_GetLayoutRow(id);
		Inventory_CreateTextdraw(playerid, id, INVENTORY_LAYOUT[row][ilStyle], INVENTORY_LAYOUT[row][ilX], INVENTORY_LAYOUT[row][ilY], INVENTORY_LAYOUT[row][ilText]);
	}
}

stock Inventory_SetFree(playerid, id)
{
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInventory[playerid][id], OBJECT_FREE_SLOT);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInventory[playerid][id], FREE_SLOT_POS);
}

stock freeslot(playerid, slotid)
{
	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][slotid], BOX_BACKGROUND_COLOR);
	Inventory_SetFree(playerid, slotid);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][slotid]);
}

stock Inventory_ShowColour(playerid, id, colour)
{
	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][id], colour);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);
}

stock Inventory_SetItem(playerid, id, item)
{
	PlayerTextDrawSetPreviewModel(playerid, g_GuiInventory[playerid][id], ITEM_INFO[item][Objectid]);
	PlayerTextDrawSetPreviewRot(playerid, g_GuiInventory[playerid][id], ITEM_INFO[item][coords_x], ITEM_INFO[item][coords_y], ITEM_INFO[item][coords_z], ITEM_INFO[item][coords_r]);
}

// A slot out of the grid, 0 is an empty one
stock Inventory_SetSideItem(playerid, id, item)
{
	if(item > 0) Inventory_SetItem(playerid, id, item);
	else Inventory_SetFree(playerid, id);
}

stock Inventory_ShowPreview(playerid, id, item)
{
	Inventory_SetItem(playerid, id, item);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);
}

stock Inventory_ShowItem(playerid, id, item, colour = BOX_BACKGROUND_COLOR)
{
	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][id], colour);
	Inventory_ShowPreview(playerid, id, item);
}

// The colour of the chosen slot; a can of paint is chosen in its own colour. It is seen after the next show.
stock Inventory_HighlightSlot(playerid, id)
{
	new list = g_IdList[playerid], cell = id - INV_TD_FIRST_SLOT, colour = PRESS_SLOT;
	if(g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] == PAINT_CAN)
	{
		for(new i; i < sizeof(VEHICLE_COLOURS_TABLE_RGBA); i++)
		{
			if(g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] == VEHICLE_COLOURS_TABLE_RGBA[i][0]) colour = VEHICLE_COLOURS_TABLE_RGBA[i][1];
		}
	}
	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][id], colour);
}

// Releases the chosen slot at the left of the window.
stock Inventory_UnselectLeft(playerid)
{
	if(g_IdSlotLeft[playerid] == -1) return;

	Inventory_ShowColour(playerid, g_IdSlotLeft[playerid], BOX_BACKGROUND_COLOR);
	g_IdSlotLeft[playerid] = -1;
}

// Writes the cell of the window and of the store that the list belongs to.
stock Inventory_SetCell(playerid, list, cell, item, value)
{
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell] = item;
	g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell] = value;
	switch(list)
	{
		case INV_LIST_VEHICLE:
		{
			g_VehicleInfo[g_IdVehicleinv[playerid]][Inventory_Car][cell] = item;
			g_VehicleInfo[g_IdVehicleinv[playerid]][Inventory_Car_Value][cell] = value;
		}
		case INV_LIST_HOUSE:
		{
			g_HouseInfo[g_IdHouse[playerid]][hInventory][cell] = item;
			g_HouseInfo[g_IdHouse[playerid]][hInventory_Value][cell] = value;
		}
		case INV_LIST_FACTION:
		{
			g_FactionInfo[g_IdFaction[playerid]][Inventory_Faction][cell] = item;
			g_FactionInfo[g_IdFaction[playerid]][Inventory_Faction_Value][cell] = value;
		}
	}
}

// How many are in the cell of the store. The window has a copy that is made when it is opened.
static stock Inventory_GetStored(playerid, list, cell)
{
	switch(list)
	{
		case INV_LIST_VEHICLE: return g_VehicleInfo[g_IdVehicleinv[playerid]][Inventory_Car_Value][cell];
		case INV_LIST_HOUSE: return g_HouseInfo[g_IdHouse[playerid]][hInventory_Value][cell];
		case INV_LIST_FACTION: return g_FactionInfo[g_IdFaction[playerid]][Inventory_Faction_Value][cell];
	}
	return g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell];
}

// What is really left in the cell: another player could take it from the same storage after the window was opened
stock Inventory_GetAmount(playerid, list, cell)
{
	return min(g_InventorySlotObject[playerid][list][SLOT_INVENTORY_VALUE][cell], Inventory_GetStored(playerid, list, cell));
}

// Takes the amount from the cell, the last one leaves it empty. Returns the item that is left there.
stock Inventory_TakeFromCell(playerid, list, cell, amount)
{
	new item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][cell];
	new left = Inventory_GetAmount(playerid, list, cell) - amount;
	if(left <= 0) item = left = 0;
	Inventory_SetCell(playerid, list, cell, item, left);
	return item;
}

stock setbuttonpressed(playerid,buttonIndex,const buttonText[])
{
	PlayerTextDrawSetString(playerid,g_GuiInventory[playerid][buttonIndex], "%s", buttonText);
	PlayerTextDrawBoxColour(playerid,g_GuiInventory[playerid][buttonIndex], PRESS_BUTTON);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][buttonIndex]);
}

stock changebigslot(playerid,object_model)
{
	PlayerTextDrawBackgroundColour(playerid,g_GuiInventory[playerid][66], BOX_BACKGROUND_COLOR);
	PlayerTextDrawSetPreviewModel(playerid,g_GuiInventory[playerid][66], object_model);
	PlayerTextDrawSetPreviewRot(playerid,g_GuiInventory[playerid][66], 0.0, 0.0, 0.0, 1.0);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][66]);
}

stock SetDefaultTD(playerid)
{
	new const BUTTONS[] = {INV_TD_BUY, INV_TD_INFO, INV_TD_PLAYER, INV_TD_PARK, INV_TD_SELL, INV_TD_FACTION, INV_TD_VEHICLE, INV_TD_HOUSE, INV_TD_USE, INV_TD_GIVE, INV_TD_DROP, INV_TD_DELETE};
	for(new i; i < sizeof(BUTTONS); i++)
	{
		PlayerTextDrawBoxColour(playerid, g_GuiInventory[playerid][BUTTONS[i]], BOX_COLOR_ON_OVER_GLOBAL);
		PlayerTextDrawShow(playerid, g_GuiInventory[playerid][BUTTONS[i]]);
	}
}

// The storage is not available any more: the item chosen in it cannot be used
stock Inventory_ForgetStorage(playerid, list)
{
	switch(list)
	{
		case INV_LIST_VEHICLE: g_IdVehicleinv[playerid] = -1;
		case INV_LIST_HOUSE: g_IdHouse[playerid] = -1;
		case INV_LIST_FACTION: g_IdFaction[playerid] = -1;
	}
	if(g_OldList[playerid] != list) return;
	g_IdSlot[playerid] = -1;
	g_OldList[playerid] = g_IdList[playerid];
}

// The button that opened the page stays pressed. The page is filled afterwards.
stock Inventory_OpenPage(playerid, list, button)
{
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	Inventory_UnselectLeft(playerid);
	SetDefaultTD(playerid);

	g_IdList[playerid] = g_OldListOver[playerid] = list;
	PlayerTextDrawBoxColour(playerid, g_GuiInventory[playerid][button], PRESS_BUTTON);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][button]);
}

// The cells of the open list, those after the count are hidden
stock Inventory_ShowCells(playerid, count = INV_CELLS)
{
	new list = g_IdList[playerid];
	for(new i; i < INV_CELLS; i++)
	{
		new id = INV_TD_FIRST_SLOT + i;
		if(i >= count)
		{
			PlayerTextDrawHide(playerid, g_GuiInventory[playerid][id]);
			continue;
		}
		PlayerTextDrawFont(playerid, g_GuiInventory[playerid][id], TEXT_DRAW_FONT_MODEL_PREVIEW);
		PlayerTextDrawColour(playerid, g_GuiInventory[playerid][id], -1);

		new item = g_InventorySlotObject[playerid][list][SLOT_INVENTORY][i];
		if(item == 0)
		{
			freeslot(playerid, id);
			continue;
		}
		if(g_OldList[playerid] == list && g_IdSlot[playerid] == id) Inventory_HighlightSlot(playerid, id);
		else PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][id], BOX_BACKGROUND_COLOR);
		Inventory_ShowPreview(playerid, id, item);
	}
}

// The slot of a list that is not open now is left alone: its textdraw shows a cell of another list
stock UpdateInventorySlot(playerid,item,id,update = -1)
{
	if(g_Shower[playerid] == 1 && (update == g_IdList[playerid] || !(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)))
	{
		PlayerTextDrawBackgroundColour(playerid,g_GuiInventory[playerid][id], ITEM_INFO[item][Color]);//не выбран
		PlayerTextDrawSetPreviewModel(playerid,g_GuiInventory[playerid][id], ITEM_INFO[item][Objectid]);
		PlayerTextDrawSetPreviewRot(playerid,g_GuiInventory[playerid][id], ITEM_INFO[item][coords_x],ITEM_INFO[item][coords_y],ITEM_INFO[item][coords_z],ITEM_INFO[item][coords_r]);
		if(update == g_IdList[playerid]) PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]);
	}
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	return 1;
}

const ITEM_ARMOUR = 13;
const CLOTHES_DROP_OBJECT = 2386;

// The line about the amount or the condition of the item, some have none
static stock Item_FormatState(item, value, text[], size)
{
	switch(item)
	{
		case ITEM_ARMOUR:
		{
			format(text, size, "\nСостояние: %i%%", value);
			return;
		}
		case 502, 503, 567..569:
		{
			format(text, size, "\nКоличество: %i", value);
			return;
		}
	}
	if(ITEM_INFO[item][itemType] == 0 || ITEM_INFO[item][type_used] == 6) format(text, size, "\nКоличество: %i", value);
	else if(ITEM_INFO[item][hands_gun] == 2) format(text, size, "\nПатроны: %i шт", value);
	else if(ITEM_INFO[item][hands_gun] == 4) format(text, size, "\nПатроны: 0 шт");
	else if(ITEM_INFO[item][Drop_Objectid] == CLOTHES_DROP_OBJECT)
	{
		new skin = GetItemSkin(item), faction = SKIN_DATA[skin][sFaction], collection[20] = "Нет"; // 255 is a skin of nobody
		if(0 <= faction < sizeof(FACTION_NAMES)) format(collection, sizeof(collection), "%s", FACTION_NAMES[faction]);
		format(text, size, "\nСостояние: %i%%\nКоллекция: %s\nЦена: %d$", value, collection, SKIN_DATA[skin][sPrice]);
	}
}

stock ShowPlayerInventoryDialog(playerid, item, value, bool:canSplit)
{
	new itemState[80], text[660];
	Item_FormatState(item, value, itemState, sizeof(itemState));
	format(text, sizeof(text), "Предмет: %s%s\n\n%s", ITEM_NAMES[item][itemName], itemState, ITEM_NAMES[item][itemDescription]);
	Dialog_Open(playerid, Dialog:ItemInfo, DIALOG_STYLE_MSGBOX, "Информация", text, canSplit ? "Разделить" : "Отмена", canSplit ? "Отмена" : "");
	return 1;
}

// The window as it was created: the names and the colours of the buttons, empty slots
static stock Inventory_ResetLook(playerid)
{
	for(new id; id < MAX_INVENTORY_TD; id++)
	{
		new PlayerText:textdraw = g_GuiInventory[playerid][id];
		PlayerTextDrawHide(playerid, textdraw);
		if(INV_TD_FIRST_SLOT <= id < MAX_SLOT_TD)
		{
			PlayerTextDrawSetString(playerid, textdraw, "_");
			PlayerTextDrawFont(playerid, textdraw, TEXT_DRAW_FONT_MODEL_PREVIEW);
			PlayerTextDrawBackgroundColour(playerid, textdraw, BOX_BACKGROUND_COLOR);
			PlayerTextDrawColour(playerid, textdraw, -1);
			continue;
		}
		if(id == INV_TD_HANDS || id > INV_TD_AMMO) PlayerTextDrawBackgroundColour(playerid, textdraw, BOX_BACKGROUND_COLOR);

		new row = Inventory_GetLayoutRow(id), InventoryStyle:style = INVENTORY_LAYOUT[row][ilStyle];
		if(style != INV_STYLE_BUTTON && style != INV_STYLE_BUTTON_PRESSED && style != INV_STYLE_NEED) continue;
		PlayerTextDrawSetString(playerid, textdraw, "%s", INVENTORY_LAYOUT[row][ilText]);
		if(style != INV_STYLE_NEED) PlayerTextDrawBoxColour(playerid, textdraw, INVENTORY_STYLES[style][isBox]);
	}
}

// Closes the window; it was open only if g_Shower is set.
stock HidePlayerInventory(playerid, bool:sound = true, bool:cancel_select = true)
{
	if(g_Shower[playerid] != 1) return 1;

	Dialog_Hide(playerid);
	Inventory_ResetLook(playerid);
	for(new cell; cell < INV_CELLS; cell++) g_InventorySlotObject[playerid][INV_LIST_SHOP][SLOT_INVENTORY][cell] = g_InventorySlotObject[playerid][INV_LIST_SHOP][SLOT_INVENTORY_VALUE][cell] = 0;
	g_DialogSlot[playerid] = g_DealershipPage[playerid] = 0;
	g_IdSlot[playerid] = g_IdSlotLeft[playerid] = g_IdList[playerid] = g_OldList[playerid] = g_OldListOver[playerid] = -1;
	g_IdVehicleinv[playerid] = g_IdHouse[playerid] = g_IdFaction[playerid] = g_IdBiz[playerid] = -1;

	if(GetPlayerState(playerid) == PLAYER_STATE_DRIVER)
	{
		new vehicleid = GetPlayerVehicleID(playerid);
		if(SPEEDOMETER_SHOWN[g_VehicleInfo[vehicleid][Model]]) Speedometer_Show(playerid, vehicleid);
	}
	if(sound) PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
	if(cancel_select) CancelSelectTextDraw(playerid);
	g_Shower[playerid] = 0;
	g_TicksFlood[playerid][3] = g_Unix;
	return 1;
}

// Fills the slot in the hands and the one of its ammo
static stock Inventory_LoadHands(playerid)
{
	new item = g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1];
	Inventory_SetSideItem(playerid, INV_TD_HANDS, item);
	if(item <= 0)
	{
		ResetPlayerGun(playerid);
		return;
	}
	g_IdSlotLeft[playerid] = INV_TD_HANDS;
	PlayerTextDrawBackgroundColour(playerid, g_GuiInventory[playerid][INV_TD_HANDS], PRESS_SLOT);

	new kind = ITEM_INFO[item][hands_gun];
	if(kind != 2 && kind != 4) return; // not a firearm or its dummy
	new bool:loaded = (kind == 2 && g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 0);
	Inventory_SetSideItem(playerid, INV_TD_AMMO, loaded ? ITEM_INFO[item][gun_ammo_id] : 0);
	PlayerTextDrawShow(playerid, g_GuiInventory[playerid][INV_TD_AMMO]);
}

stock Inventory_LoadArmour(playerid)
{
	new bool:worn = (g_PlayerInfo[playerid][pArmour] > 0.0);
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][0] = worn ? ARMOUR : 0;
	g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][0] = worn ? floatround(g_PlayerInfo[playerid][pArmour]) : 0;
	Inventory_SetSideItem(playerid, INV_TD_ARMOUR, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][0]);
}

// The left side: GPS, documents, phone, money, armour, watch
stock Inventory_LoadSide(playerid)
{
	new const member = g_PlayerInfo[playerid][pMember];
	Inventory_SetSideItem(playerid, INV_TD_GPS, 580);
	Inventory_SetSideItem(playerid, INV_TD_DOCUMENTS, member > 0 ? member + 514 : 594); // the pass of the faction or a passport
	Inventory_SetSideItem(playerid, INV_TD_PHONE, g_PlayerInfo[playerid][pPhoneNumber] > 0 ? 505 : 0);
	Inventory_SetSideItem(playerid, INV_TD_MONEY, 593);
	Inventory_LoadArmour(playerid);
	Inventory_SetSideItem(playerid, INV_TD_CLOCK, g_PlayerInfo[playerid][pClock] > 0 ? 539 : 0);
}

static stock Inventory_Open(playerid)
{
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);
	for(new i; i < INV_CELLS; i++) Inventory_SetItem(playerid, INV_TD_FIRST_SLOT + i, g_InventorySlotObject[playerid][INV_LIST_PLAYER][SLOT_INVENTORY][i]);

	Inventory_LoadSide(playerid);
	Inventory_LoadHands(playerid);
	for(new i; i < 3; i++) Inventory_SetSideItem(playerid, INV_TD_CRAFT_LEFT + i, g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][2 + i]);

	g_IdList[playerid] = g_OldListOver[playerid] = g_OldList[playerid] = INV_LIST_PLAYER;
	g_IdSlot[playerid] = g_IdVehicleinv[playerid] = g_IdHouse[playerid] = g_IdFaction[playerid] = g_IdBiz[playerid] = -1;
	g_Shower[playerid] = 1;
	Need_ShowAll(playerid);

	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_TITLE], "%s", g_PlayerInfo[playerid][pName]);
	PlayerTextDrawSetString(playerid, g_GuiInventory[playerid][INV_TD_MENU], "PLAYER MENU");
	changebigslot(playerid, g_PlayerInfo[playerid][pSkin]);
	for(new id; id < MAX_INVENTORY_TD; id++)
	{
		if(id != INV_TD_AMMO && id != INV_TD_BIG_SLOT) PlayerTextDrawShow(playerid, g_GuiInventory[playerid][id]); // these two are shown above
	}
	PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
}

// The key Y: picks up or plants what is near, answers or ends a call, opens the inventory
stock ToggleInventory(playerid)
{
	if(g_Shower[playerid] != 0 || g_Unix == g_TicksFlood[playerid][3]) return 1;
	g_TicksFlood[playerid][3] = g_Unix;
	if(!g_PlayerInfo[playerid][pReg]) return 1;
	if(g_PlayerInfo[playerid][pCuffed] == 1 || g_PlayerInfo[playerid][pRope] == 1 || g_DeathTimer[playerid] != -1) return 1;

	new PLAYER_STATE:playerState = GetPlayerState(playerid);
	if(g_PlayerAreaID[playerid] != -1)
	{
		new type = g_AreaType[g_PlayerAreaID[playerid]];
		if(type == D_GUN_AREA_TYPE_1 || type == D_GUN_AREA_TYPE_14)
		{
			if(playerState != PLAYER_STATE_ONFOOT) return 1;
			if(type == D_GUN_AREA_TYPE_1) DGun_Pick(playerid);
			else DGun_Plant(playerid);
			return 1;
		}
		if(Cargo_Open(playerid)) return 1;
	}
	if(Phone_OnKey(playerid)) return 1;

	if(playerState == PLAYER_STATE_DRIVER) HideSpeedometer(playerid);
	if(playerState == PLAYER_STATE_PASSENGER) SetPlayerArmedWeapon(playerid, WEAPON_FIST);
	Inventory_Open(playerid);
	return 1;
}
