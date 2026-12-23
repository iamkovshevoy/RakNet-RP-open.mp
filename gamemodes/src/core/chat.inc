#if defined _core_chat_included
	#endinput
#endif
#define _core_chat_included

// Longest message SendClientMessage accepts.
const CHAT_LINE_MAX = 144;

static stock bool:Chat_IsColourTag(const text[], pos)
{
	if(text[pos] != '{') return false;
	for(new i = pos + 1; i < pos + 7; i++)
	{
		switch(text[i])
		{
			case '0'..'9', 'a'..'f', 'A'..'F': continue;
			default: return false;
		}
	}
	return text[pos + 7] == '}';
}

// Chat_Send splits long text on spaces, never inside {RRGGBB}, and repeats the last colour on the next line.
stock Chat_Send(playerid, colour, const text[])
{
	new len = strlen(text);
	if(len <= CHAT_LINE_MAX)
	{
		SendClientMessage(playerid, colour, "%s", text);
		return 1;
	}

	new line[CHAT_LINE_MAX + 1], carry[9], pos;
	do
	{
		new room = CHAT_LINE_MAX - strlen(carry), take = len - pos;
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
			for(new i = 1; i < 8; i++)
			{
				if(Chat_IsColourTag(text, pos + take - i))
				{
					take -= i;
					break;
				}
			}
		}
		strmid(line, text, pos, pos + take);
		SendClientMessage(playerid, colour, "%s%s", carry, line);
		for(new i = 0; i + 8 <= take; i++)
		{
			if(Chat_IsColourTag(line, i)) strmid(carry, line, i, i + 8);
		}
		pos += take;
		if(text[pos] == ' ') pos++;
	}
	while(pos < len);
	return 1;
}

stock emptyMessage(const string[])
{
    for(new i; string[i] != 0x0; i++)
    {
        switch(string[i])
        {
            case 0x20: continue;
            default: return 0;
        }
    }
    return 1;
}

stock IsMessageHaveIP(const string[])
{
    new len = strlen(string), blocks, digits;
    for(new pos, bool: LastCharWasDigit; pos < len; pos++)
    {
        switch(string[pos])
        {
            case '0'..'9':
            {
                digits ++;
                if(!LastCharWasDigit) blocks ++, LastCharWasDigit = true;
            }
            default: if(LastCharWasDigit) LastCharWasDigit = false;
        }
    }
    return (digits >= 6 && blocks >= 4) ? (true) : (false);
}

// Tells the player why they can not speak
stock bool:Speech_IsBlocked(playerid)
{
	if(g_PlayerInfo[playerid][pMuteTime] > 0) Muted(playerid);
	else if(g_PlayerInfo[playerid][pFDuty] == 1) GagNotice(playerid);
	else return false;
	return true;
}

const RADIO_MAX = 80; // the longest text of the radio and the loudspeaker, with the end of the string

// The text of a command of the radio, when it may be sent
stock bool:Radio_Read(playerid, const params[], const usage[], text[RADIO_MAX])
{
	if(g_Unix < g_FloodTick2[playerid]) SendClientMessage(playerid, COLOR_WARNING, "[!] Попробуйте повторить через пару секунд.");
	else if(strlen(params) >= RADIO_MAX) SendClientMessage(playerid, COLOR_WARNING, "[!] Сократите количество вводимых символов");
	else if(sscanf(params, "s[80]", text)) SendClientMessage(playerid, COLOR_WARNING, "[!] Использование: %s", usage);
	else return !IsMessageAdvert(playerid, text);
	return false;
}

stock IsMessageAdvert(playerid,string[])
{
	if(IsMessageHaveIP(string))
	{
		new labelText[160];
		format(labelText, sizeof(labelText), "[Попытка рекламы] %s[%i] Администраторы проверьте",g_PlayerInfo[playerid][pName],playerid);
		AdminMessage(labelText,COLOR_NEON_STAGE_4);
		
		format(labelText, sizeof(labelText), "[Рекламный текст] %s",string);
		AdminMessage(labelText,COLOR_NEON_STAGE_4);
		
		SendClientMessage(playerid,COLOR_WARNING,"[!] Мы не можем показать этот текст, введите меньше цифр");
		return 1;
	}
	return 0;
}

stock AdminToPlayerALL(color,const string[])
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
		else if(g_PlayerInfo[i][pAdminChat])continue;
		Chat_Send(i, color, string);
	}
	return 1;
}

stock OOCOff(const string[],color)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
		else if(g_PlayerInfo[i][pOOCChat])continue;
		Chat_Send(i, color, string);
	}
	return 1;
}

stock ProxDetector( Float:radius, playerid, const message[], colour)
{
	Chat_Send(playerid, colour, message);
    foreach(new i: g_OnPlayersStream[playerid])
    {
		if(GetPlayerDistanceFromPoint(i, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]) < radius) Chat_Send(i, colour, message);
	}
	return 1;
}

stock AdminMessage(const text[],color)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
 		else if(g_PlayerInfo[i][pAdminLevel] > 0) Chat_Send(i, color, text);
	}
	return 1;
}

stock SendAllMessage(const text[],color=COLOR_NEON_STAGE_4)
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
 		else if(g_TransportDuty[i] == 4 && g_VehicleInfo[GetPlayerVehicleID(i)][Faction] == 38) Chat_Send(i, color, text);
	}
	return 1;
}

stock FMessage(family, color, const text[])
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
		else if(g_PlayerInfo[i][pFactionChat])continue;
		else if(g_PlayerInfo[i][pMember] == family || g_PlayerInfo[i][pLeader] == family) Chat_Send(i, color, text);
	}
	return 1;
}

stock SendTeamMessage(color, const string[])
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline])continue;
		if(g_PlayerInfo[i][pMember] > 0 && g_PlayerInfo[i][pMember] < 12)
		{
			Chat_Send(i, color, string);
		}
	}
	return 1;
}
