#if defined _core_chat_included
	#endinput
#endif
#define _core_chat_included

// Longest message SendClientMessage accepts.

const LEN_COLOUR_TAG = 9; // {RRGGBB} and the end of the string

const CHAT_LINE_MAX = 144;

static stock bool:ChatIsColourTag(const text[], pos)
{
	if(text[pos] != '{')
		return false;


	for(new i = pos + 1; i < pos + 7; i++)
	{
		switch(text[i])
		{
			case '0'..'9', 'a'..'f', 'A'..'F':
				continue;

			default:
				return false;
		}
	}


	return text[pos + 7] == '}';
}


// ChatSend splits long text on spaces, never inside {RRGGBB}, and repeats the last colour on the next line.
stock ChatSend(playerid, colour, const text[])
{
	new len = strlen(text);

	if(len <= CHAT_LINE_MAX)
	{
		SendClientMessage(playerid, colour, "%s", text);

		return 1;
	}


	new
		line[CHAT_LINE_MAX + 1],
		carry[LEN_COLOUR_TAG],
		pos;

	do
	{
		new
			room = CHAT_LINE_MAX - strlen(carry),
			take = len - pos;

		if(take > room)
		{
			take = room;

			for(new i = room; i > room / 2; i--)
			{
				if(text[pos + i] == ' ')
				{
					take = i;
					break;
				}
			}


			for(new i = 1; i < LEN_COLOUR_TAG - 1; i++)
			{
				if(ChatIsColourTag(text, pos + take - i))
				{
					take -= i;
					break;
				}
			}
		}


		strmid(line, text, pos, pos + take);
		SendClientMessage(playerid, colour, "%s%s", carry, line);

		for(new i = 0; i + (LEN_COLOUR_TAG - 1) <= take; i++)
		{
			if(ChatIsColourTag(line, i))
				strmid(carry, line, i, i + (LEN_COLOUR_TAG - 1));
		}


		pos += take;

		if(text[pos] == ' ')
			pos++;
	}
	while(pos < len);


	return 1;
}


stock IsMessageEmpty(const string[])
{
	for(new i = 0; string[i] != 0x0; i++)
	{
		switch(string[i])
		{
			case 0x20:
				continue;

			default:
				return 0;
		}
	}

	return 1;
}


static stock IsMessageHaveIP(const string[])
{
	new
		len = strlen(string),
		blocks,
		digits;

	for(new pos, bool:LastCharWasDigit; pos < len; pos++)
	{
		switch(string[pos])
		{
			case '0'..'9':
			{
				digits ++;

				if(!LastCharWasDigit)
					blocks ++, LastCharWasDigit = true;
			}

			default:
				if(LastCharWasDigit)
					LastCharWasDigit = false;
		}
	}

	return (digits >= 6 && blocks >= 4) ? (true) : (false);
}


// Tells the player why they can not speak
stock bool:SpeechIsBlocked(playerid)
{
	if(g_player_info[playerid][pi_mute_time] > 0)
		SendMuteNotice(playerid);

	else if(g_player_info[playerid][pi_faction_duty] == 1)
		SendGagNotice(playerid);

	else
		return false;

	return true;
}


const RADIO_MAX = 80; // the longest text of the radio and the loudspeaker, with the end of the string

// The text of a command of the radio, when it may be sent
stock bool:RadioRead(playerid, const params[], const usage[], text[RADIO_MAX])
{
	if(g_unix < g_flood_tick2[playerid])
		SendClientMessage(playerid, COLOR_WARNING, "[!] Попробуйте повторить через пару секунд.");

	else if(strlen(params) >= RADIO_MAX)
		SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");

	else if(sscanf(params, "s[80]", text))
		SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);

	else
		return !IsMessageAdvert(playerid, text);

	return false;
}


stock IsMessageAdvert(playerid, string[])
{
	if(IsMessageHaveIP(string))
	{
		new label_text[160];

		format(label_text, sizeof label_text, "[Попытка рекламы] %s[%i]. Администраторы, проверьте", g_player_info[playerid][pi_name], playerid);
		AdminMessage(label_text, COLOR_INFO);

		format(label_text, sizeof label_text, "[Рекламный текст] %s", string);
		AdminMessage(label_text, COLOR_INFO);

		SendClientMessage(playerid, COLOR_WARNING, "[!] Мы не можем показать этот текст, введите меньше цифр");

		return 1;
	}

	return 0;
}


stock SendAdminMessage(color, const string[])
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;

		else if(g_player_info[i][pi_admin_chat] != 0)
			continue;


		ChatSend(i, color, string);
	}

	return 1;
}


stock SendOocMessage(const string[], color)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;

		else if(g_player_info[i][pi_ooc_chat] != 0)
			continue;


		ChatSend(i, color, string);
	}

	return 1;
}


stock SendNearbyMessage(Float:radius, playerid, const message[], colour)
{
	ChatSend(playerid, colour, message);

	foreach(new i: g_streamed_players[playerid])
	{
		if(GetPlayerDistanceFromPoint(i, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]) < radius)
			ChatSend(i, colour, message);
	}

	return 1;
}


stock AdminMessage(const text[], color)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;

		else if(g_player_info[i][pi_admin_level] > 0)
			ChatSend(i, color, text);
	}

	return 1;
}


stock SendAllMessage(const text[], color = COLOR_INFO)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;

		else if(g_transport_duty[i] == 4 && g_vehicle_info[GetPlayerVehicleID(i)][vi_faction] == 38)
			ChatSend(i, color, text);
	}

	return 1;
}


stock SendFactionMessage(family, color, const text[])
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;

		else if(g_player_info[i][pi_faction_chat] != 0)
			continue;

		else if(g_player_info[i][pi_member] == family || g_player_info[i][pi_leader] == family)
			ChatSend(i, color, text);
	}

	return 1;
}


stock SendTeamMessage(color, const string[])
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_player_info[i][pi_member] > 0 && g_player_info[i][pi_member] < 12)
			ChatSend(i, color, string);
	}

	return 1;
}
