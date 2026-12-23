#if defined _player_auth_included
	#endinput
#endif
#define _player_auth_included

// Sign-in and registration: password and e-mail dialogs, the on-screen code keypad.
// Reading and writing the account itself lives in src/db/accounts.inc.

forward OnPlayerRequestDetect(playername[], playerid, SessionToken:session);
forward SelectPass(playerAccountId, playerid, SessionToken:session);
forward EmailDetect(playerid, inputtext[], SessionToken:session);
forward OnPasswordChecked(playerid, bool:success, SessionToken:session);
forward OnPasswordHashed(playerid, SessionToken:session);
forward OnPasswordUpgraded(playerid, account);

const AUTH_MAX_TRIES = 3;
const AUTH_PASSWORD_MIN = 6;
const AUTH_PASSWORD_MAX = 24;

const AUTH_CODE_MIN = 5;
const AUTH_CODE_COOLDOWN = 300; // seconds between code changes


enum
{
	KEYPAD_CLOSED,
	KEYPAD_LOGIN,	// asks for the code when the IP has changed
	KEYPAD_SETUP	// sets a new code from the settings menu
}

// Keypad textdraws: 0-9 are the digit buttons.
const KEYPAD_DIGITS = 10;
const KEYPAD_OK = 10;
const KEYPAD_BACKGROUND = 11;
const KEYPAD_FIELD = 12;
const KEYPAD_TEXT = 13;
const KEYPAD_PARTS = 14;

static g_LoginTries[MAX_PLAYERS];
static g_EmailTries[MAX_PLAYERS];
static g_EmailCode[MAX_PLAYERS];
static bool:g_LoginPending[MAX_PLAYERS];
static bool:g_RegistrationUnfinished[MAX_PLAYERS];

static g_KeypadMode[MAX_PLAYERS];
static g_KeypadDigit[MAX_PLAYERS][KEYPAD_DIGITS];
static PlayerText:g_KeypadTD[MAX_PLAYERS][KEYPAD_PARTS];

// ---------------------------------------------------------------- State

stock Auth_Reset(playerid)
{
	g_LoginTries[playerid] = g_EmailCode[playerid] = 0;
	g_LoginPending[playerid] = g_RegistrationUnfinished[playerid] = false;
	g_KeypadMode[playerid] = KEYPAD_CLOSED;
}

stock Auth_Begin(playerid)
{
	g_LoginTries[playerid] = AUTH_MAX_TRIES;
	g_LoginPending[playerid] = true;
}

// Called once the account has been loaded.
stock Auth_Finish(playerid)
{
	g_LoginTries[playerid] = 0;
	g_LoginPending[playerid] = false;
}

stock bool:Auth_IsPending(playerid)
{
	return g_LoginPending[playerid];
}

// Called when the character has been created: the account is kept from now on.
stock Auth_RegistrationDone(playerid)
{
	g_RegistrationUnfinished[playerid] = false;
}

// Deletes the account of a player who left before creating the character.
stock Auth_DropUnfinished(playerid)
{
	if (!g_RegistrationUnfinished[playerid]) return;
	g_RegistrationUnfinished[playerid] = false;

	new query[64];
	mysql_format(g_SQL, query, sizeof(query), "DELETE FROM members WHERE name='%e'", g_PlayerInfo[playerid][pName]);
	mysql_tquery(g_SQL, query, "", "");

	strdel(g_PlayerInfo[playerid][pass_hash], 0, 33);
	strdel(g_PlayerInfo[playerid][pass_salt], 0, 6);
	strdel(g_PlayerInfo[playerid][pass_bcrypt], 0, BCRYPT_HASH_LENGTH);
	strdel(g_PlayerInfo[playerid][pName], 0, 24);
	strdel(g_PlayerInfo[playerid][pCode], 0, 11);
	strdel(g_PlayerInfo[playerid][pAuthCode], 0, 11);
	strdel(g_PlayerInfo[playerid][pServerCode], 0, 11);
	g_PlayerInfo[playerid][pID] = 0;
	g_AccountLevel[playerid] = 0;
}

// ---------------------------------------------------------------- Password

static stock Auth_GenerateSalt()
{
	new const symbols[] =
	{
		'a', 'A', 'b', 'B', 'c', 'C', 'd', 'D', 'e', 'E', 'f', 'F', 'g', 'G', 'h', 'H', 'i', 'I', 'j', 'J' , 'k', 'K', 'l', 'L', 'm', 'M',
		'n', 'N', 'o', 'O', 'p', 'P', 'r', 'R', 's', 'S', 't', 'T', 'u', 'U', 'v', 'V', 'w', 'W', 'x', 'X', 'y', 'Y', 'z', 'Z', '0', '1',
		'2', '3', '4', '5', '6', '7', '8', '9'
	};

	new salt[6];
	for (new i; i < 5; i++) salt[i] = symbols[random(sizeof(symbols))];
	return salt;
}

// md5(md5(salt) + md5(password)) in lower case, the same as on the forum.
// The database holds bcrypt of this value; only accounts not converted yet are compared with it directly.
static stock Auth_HashPassword(const salt[], const password[])
{
	new parts[65], hash[33];
	format(parts, sizeof(parts), "%s%s", MD5_Hash(salt), MD5_Hash(password));
	for (new i; parts[i]; i++) parts[i] = tolower(parts[i]);

	format(hash, sizeof(hash), "%s", MD5_Hash(parts));
	for (new i; hash[i]; i++) hash[i] = tolower(hash[i]);
	return hash;
}

static stock bool:Auth_IsPasswordLengthValid(const password[])
{
	new length = strlen(password);
	return AUTH_PASSWORD_MIN <= length <= AUTH_PASSWORD_MAX;
}

// The first character is not checked.
static stock bool:Auth_HasWrongLayout(const password[])
{
	for (new i = strlen(password); i > 0; --i)
	{
		switch (password[i])
		{
			case 'А'..'Я', 'а'..'я', ' ': return true;
		}
	}
	return false;
}

// Only for new passwords: the forum changes & < > " ' $ ! \ before hashing, so such a password would not work there.
// The sites check the same: Param::isPasswordValid and isGamePassword.
static stock bool:Auth_HasForbiddenSymbol(const password[])
{
	for (new i; password[i]; i++)
	{
		switch (password[i])
		{
			case '&', '<', '>', '"', '\'', '$', '!', '\\': return true;
			case '#', '%', '('..';', '=', '?'..'[', ']'..'~': continue;
			default: return true;
		}
	}
	return false;
}

// ---------------------------------------------------------------- Dialogs

stock Auth_ShowLogin(playerid)
{
	new caption[41], text[162];
	format(caption, sizeof(caption), "Авторизация | попыток {ae433d}%i", g_LoginTries[playerid]);
	format(text, sizeof(text),
		"Добро пожаловать на сервер RakNet\n\
		Этот аккаунт зарегистрирован\n\n\
		Логин: %s\n\
		Введите пароль:", g_PlayerInfo[playerid][pName]);
	Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, caption, text, "Войти", "Отмена");
}

static stock Auth_ShowRegister(playerid)
{
	new text[330];
	format(text, sizeof(text),
		"Добро пожаловать на сервер RakNet\n\
		Этот аккаунт не зарегистрирован\n\n\
		Логин: %s\n\
		Введите пароль и нажмите \"Далее\"\n\n\
		Примечания:\n\
		- Пароль чувствительный к регистру\n\
		- Длина пароля от 6 до 24 символов\n\
		- Нельзя использовать пробел и знаки & < > \" ' $ ! \\\n", g_PlayerInfo[playerid][pName]);
	Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_INPUT, "Регистрация", text, "Далее", "Отмена");
}

static stock Auth_ShowEmail(playerid)
{
	Dialog_Open(playerid, Dialog:Email, DIALOG_STYLE_INPUT, "Электронная почта",
		"Введите адрес вашей Электронной почты\nТаким образом вы подтверждайте владение аккаунтом\nЕсли вы потеряйте доступ мы сможем помочь вам\nНа Email адрес будет выслан код подтверждения", "Отправить", "");
}

static stock Auth_ShowEmailCode(playerid)
{
	Dialog_Open(playerid, Dialog:EmailCode, DIALOG_STYLE_INPUT, "Подтверждение Email",
		"На указанный Email отправлено письмо с коротким номером\nВведите его в поле ниже\n\nЧтобы свернуть игру используйте кнопки ALT + TAB\n\nЕсли сообщение не пришло подождите пару минут","Далее","");
}

static stock Auth_Leave(playerid)
{
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, " * Для выхода из игры используйте /q(uit)");
	Kick_R(playerid, KICK_SILENT);
}

static stock Auth_FailLogin(playerid, const reason[])
{
	if (--g_LoginTries[playerid] == 0)
	{
		if (g_Kicktime[playerid] == -1) Kick_R(playerid, KICK_SILENT);
		return;
	}
	Auth_ShowLogin(playerid);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, reason);
	SendClientMessage(playerid, COLOR_NEON_STAGE_3, "[!] Убедитесь что выключен 'Caps Lock' и повторите ввод заново");
}

static stock Auth_FailEmail(playerid, colour, const reason[])
{
	SendClientMessage(playerid, colour, reason);
	if (--g_EmailTries[playerid] == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Вы исчерпали лимит попыток");
		Auth_Leave(playerid);
		return;
	}
	Auth_ShowEmail(playerid);
}

DialogResponse:Login(playerid, response, listitem, inputtext[])
{
	if (!response)
	{
		if (g_Kicktime[playerid] == -1) Auth_Leave(playerid);
		return 1;
	}
	if (!Auth_IsPasswordLengthValid(inputtext))
	{
		Auth_FailLogin(playerid, "[!] Пароль не верный");
		return 1;
	}
	if (Auth_HasWrongLayout(inputtext))
	{
		Auth_FailLogin(playerid, "[!] Смените раскладку клавиатуры");
		return 1;
	}
	new hash[33];
	hash = Auth_HashPassword(g_PlayerInfo[playerid][pass_salt], inputtext);
	if (g_PlayerInfo[playerid][pass_bcrypt][0])
	{
		bcrypt_verify(playerid, "OnPasswordChecked", hash, g_PlayerInfo[playerid][pass_bcrypt], "i", _:Session_Get(playerid));
		return 1;
	}
	if (strlen(g_PlayerInfo[playerid][pass_hash]) != 32 || strcmp(hash, g_PlayerInfo[playerid][pass_hash], true) != 0)
	{
		Auth_FailLogin(playerid, "[!] Пароль не верный");
		return 1;
	}
	bcrypt_hash(playerid, "OnPasswordUpgraded", hash, BCRYPT_COST, "i", g_PlayerInfo[playerid][pID]);
	Auth_PasswordAccepted(playerid);
	return 1;
}

static stock Auth_PasswordAccepted(playerid)
{
	if (strlen(g_PlayerInfo[playerid][pCode]) < AUTH_CODE_MIN)
	{
		Account_Load(playerid);
		return;
	}
	new query[120];
	format(query, sizeof(query), "SELECT ip FROM smember_log WHERE userid=%i ORDER BY id DESC LIMIT 0,1", g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "SelectPass", "iii", g_PlayerInfo[playerid][pID], playerid, _:Session_Get(playerid));
}

DialogResponse:Register(playerid, response, listitem, inputtext[])
{
	if (!response && g_Kicktime[playerid] == -1)
	{
		Auth_Leave(playerid);
		return 1;
	}
	if (!Auth_IsPasswordLengthValid(inputtext))
	{
		Auth_ShowRegister(playerid);
		return 1;
	}
	if (Auth_HasWrongLayout(inputtext))
	{
		Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_MSGBOX, "Ошибка", "Смените раскладку клавиатуры с русского на английский", "Отмена", "");
		return 1;
	}
	if (Auth_HasForbiddenSymbol(inputtext))
	{
		Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_MSGBOX, "Ошибка",
			"Пароль может состоять только из латинских букв, цифр и знаков\n\
			Нельзя использовать пробел и знаки & < > \" ' $ ! \\", "Назад", "");
		return 1;
	}

	strmid(g_PlayerInfo[playerid][pass_salt], Auth_GenerateSalt(), 0, 6, 6);
	bcrypt_hash(playerid, "OnPasswordHashed", Auth_HashPassword(g_PlayerInfo[playerid][pass_salt], inputtext), BCRYPT_COST, "i", _:Session_Get(playerid));
	return 1;
}

DialogResponse:Email(playerid, response, listitem, inputtext[])
{
	if (!response && g_Kicktime[playerid] == -1)
	{
		g_EmailTries[playerid] = 0;
		Auth_Leave(playerid);
		return 1;
	}
	if (!validmail(inputtext))
	{
		Auth_FailEmail(playerid, COLOR_NEON_STAGE_3, "[!] Не корректно введена почта | Пример: example@example.ru");
		return 1;
	}

	new query[140];
	mysql_format(g_SQL, query, sizeof(query), "SELECT * FROM members WHERE email='%e' LIMIT 0,1", inputtext);
	mysql_tquery(g_SQL, query, "EmailDetect", "isi", playerid, inputtext, _:Session_Get(playerid));
	return 1;
}

DialogResponse:EmailCode(playerid, response, listitem, inputtext[])
{
	if (!response && g_Kicktime[playerid] == -1)
	{
		Auth_Leave(playerid);
		return 1;
	}
	if (!strlen(inputtext))
	{
		Auth_ShowEmailCode(playerid);
		return 1;
	}
	if (g_EmailCode[playerid] != strval(inputtext))
	{
		Auth_Leave(playerid);
		return 1;
	}
	g_EmailCode[playerid] = 0;
	Auth_ShowLogin(playerid);
	return 1;
}

// ---------------------------------------------------------------- Password callbacks

// The plugin passes no hashid to bcrypt_hash callbacks, although samp_bcrypt.inc says it does.

// PHP before 7 knows only the $2y$ name of this format.
static stock Auth_ReadBcrypt()
{
	new hash[BCRYPT_HASH_LENGTH];
	bcrypt_get_hash(hash);
	hash[2] = 'y';
	return hash;
}

public OnPasswordChecked(playerid, bool:success, SessionToken:session)
{
	if (!Session_IsValid(playerid, session)) return 1;

	if (success) Auth_PasswordAccepted(playerid);
	else Auth_FailLogin(playerid, "[!] Пароль не верный");
	return 1;
}

// Registration: the account is created once the password has been hashed.
public OnPasswordHashed(playerid, SessionToken:session)
{
	if (!Session_IsValid(playerid, session)) return 1;

	strmid(g_PlayerInfo[playerid][pass_bcrypt], Auth_ReadBcrypt(), 0, BCRYPT_HASH_LENGTH, BCRYPT_HASH_LENGTH);
	GetPlayerIp(playerid, g_PlayerInfo[playerid][pIP], 16);

	Account_Create(playerid);
	g_RegistrationUnfinished[playerid] = true;
	g_EmailTries[playerid] = AUTH_MAX_TRIES;
	Auth_ShowEmail(playerid);
	return 1;
}

// Saves bcrypt for an account that had only MD5. Works by account, so the player may have left already.
public OnPasswordUpgraded(playerid, account)
{
	new query[170];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET members_pass_bcrypt='%e' WHERE member_id=%i AND members_pass_bcrypt=''", Auth_ReadBcrypt(), account);
	mysql_tquery(g_SQL, query, "", "");
	return 1;
}

// ---------------------------------------------------------------- Code keypad

// Marks the textdraws as not created. Needed before the first player connects.
stock Auth_InitKeypad(playerid)
{
	for (new i; i < KEYPAD_PARTS; i++) g_KeypadTD[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
}

static stock Auth_StyleKeypadPart(playerid, part, Float:letterX, Float:letterY, Float:sizeX, Float:sizeY, colour, box, font)
{
	new PlayerText:td = g_KeypadTD[playerid][part];
	PlayerTextDrawLetterSize(playerid, td, letterX, letterY);
	PlayerTextDrawTextSize(playerid, td, sizeX, sizeY);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, td, colour);
	PlayerTextDrawUseBox(playerid, td, true);
	PlayerTextDrawBoxColour(playerid, td, box);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT:font);
}

// Creation order matters: textdraws created later are drawn on top.
stock Auth_CreateKeypad(playerid)
{
	static const Float:digits[KEYPAD_DIGITS][2] =
	{
		{292.666809, 260.503753}, {320.666870, 260.503753}, {348.333404, 260.503753},
		{292.666809, 289.222290}, {320.666870, 289.222290}, {348.333404, 289.222290},
		{292.666809, 319.185302}, {320.666870, 319.185302}, {348.333404, 319.185302},
		{320.666870, 348.733154}
	};

	g_KeypadTD[playerid][KEYPAD_BACKGROUND] = CreatePlayerTextDraw(playerid, 319.999816, 217.618606, "_");
	Auth_StyleKeypadPart(playerid, KEYPAD_BACKGROUND, 0.013665, 20.611402, 278.666503, -104.533378, 0, BOX_COLOR_GLOBAL_2, 0);

	for (new i; i < KEYPAD_DIGITS; i++)
	{
		g_KeypadTD[playerid][i] = CreatePlayerTextDraw(playerid, digits[i][0], digits[i][1], "_");
		Auth_StyleKeypadPart(playerid, i, 0.344999, 2.562370, 21.0, 23.229631, -1, BOX_COLOR_ON_OVER_GLOBAL, 2);
		PlayerTextDrawSetProportional(playerid, g_KeypadTD[playerid][i], true);
		PlayerTextDrawSetSelectable(playerid, g_KeypadTD[playerid][i], true);
	}

	g_KeypadTD[playerid][KEYPAD_OK] = CreatePlayerTextDraw(playerid, 321.000274, 382.088867, "OK");
	Auth_StyleKeypadPart(playerid, KEYPAD_OK, 0.220666, 1.102222, 10.0, 77.985183, -1, BOX_COLOR_ON_OVER_GLOBAL, 2);
	PlayerTextDrawSetProportional(playerid, g_KeypadTD[playerid][KEYPAD_OK], true);
	PlayerTextDrawSetSelectable(playerid, g_KeypadTD[playerid][KEYPAD_OK], true);

	g_KeypadTD[playerid][KEYPAD_FIELD] = CreatePlayerTextDraw(playerid, 320.333435, 229.233337, "_");
	Auth_StyleKeypadPart(playerid, KEYPAD_FIELD, 0.057666, 2.294197, 250.333358, 78.814888, 0, BOX_COLOR_ON_OVER_GLOBAL, 0);

	new PlayerText:td = CreatePlayerTextDraw(playerid, 320.666595, 231.051895, "_");
	g_KeypadTD[playerid][KEYPAD_TEXT] = td;
	PlayerTextDrawLetterSize(playerid, td, 0.277666, 1.749333);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, td, -1);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT:2);
	PlayerTextDrawSetProportional(playerid, td, true);
}

stock Auth_DestroyKeypad(playerid)
{
	for (new i; i < KEYPAD_PARTS; i++) PlayerTextDrawDestroy(playerid, g_KeypadTD[playerid][i]);
	Auth_InitKeypad(playerid);
}

// Shows the keypad with the digits in random order.
static stock Auth_OpenKeypad(playerid, keypad)
{
	new digits[KEYPAD_DIGITS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
	for (new i, other, digit; i < KEYPAD_DIGITS; i++)
	{
		while ((other = random(KEYPAD_DIGITS)) == i) {}
		digit = digits[i];
		digits[i] = digits[other];
		digits[other] = digit;
	}

	for (new i; i < KEYPAD_PARTS; i++)
	{
		if (i < KEYPAD_DIGITS)
		{
			g_KeypadDigit[playerid][i] = digits[i];
			PlayerTextDrawSetString(playerid, g_KeypadTD[playerid][i], "%i", digits[i]);
		}
		PlayerTextDrawShow(playerid, g_KeypadTD[playerid][i]);
	}
	g_KeypadMode[playerid] = keypad;
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);
}

static stock Auth_CloseKeypad(playerid)
{
	strdel(g_PlayerInfo[playerid][pAuthCode], 0, 11);
	strdel(g_PlayerInfo[playerid][pServerCode], 0, 11);
	// Must be cleared first: CancelSelectTextDraw reports a click on "nothing".
	g_KeypadMode[playerid] = KEYPAD_CLOSED;
	CancelSelectTextDraw(playerid);
	for (new i; i < KEYPAD_PARTS; i++) PlayerTextDrawHide(playerid, g_KeypadTD[playerid][i]);
}

stock bool:Auth_IsKeypadOpen(playerid)
{
	return g_KeypadMode[playerid] != KEYPAD_CLOSED;
}

// Opens the keypad from the settings menu.
stock Auth_ChangeCode(playerid)
{
	Auth_OpenKeypad(playerid, KEYPAD_SETUP);
}

// Esc: leaving the sign-in keypad means leaving the server.
stock Auth_OnKeypadEscape(playerid)
{
	new keypad = g_KeypadMode[playerid];
	Auth_CloseKeypad(playerid);
	if (keypad == KEYPAD_LOGIN) Kick_R(playerid, KICK_SILENT);
}

static stock Auth_SaveCode(playerid)
{
	g_FloodTickPASS[playerid] = g_Unix + AUTH_CODE_COOLDOWN;

	new query[69];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET code='%e' WHERE member_id=%i", g_PlayerInfo[playerid][pAuthCode], g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");
	strmid(g_PlayerInfo[playerid][pCode], g_PlayerInfo[playerid][pAuthCode], 0, strlen(g_PlayerInfo[playerid][pAuthCode]), 11);

	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[-] Пароль безопастности: %s", g_PlayerInfo[playerid][pCode]);
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[-] Пароль успешно установлен | Нажмите F8 чтобы сделать скриншот экрана");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[-] Для доступа в настройки, на сайте, используйте этот пароль");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[-] Для доступа на сервер, при смене IP, используйте этот пароль");
	SendClientMessage(playerid, COLOR_NEON_STAGE_1, "[-] Забыли пароль, его можно восстановить на сайте raknet.ru");
}

// Returns false when the textdraw is not a keypad button.
stock bool:Auth_OnKeypadClick(playerid, PlayerText:clicked)
{
	for (new i; i < KEYPAD_DIGITS; i++)
	{
		if (clicked != g_KeypadTD[playerid][i]) continue;

		new text[11];
		format(text, sizeof(text), "%s%i", g_PlayerInfo[playerid][pAuthCode], g_KeypadDigit[playerid][i]);
		strmid(g_PlayerInfo[playerid][pAuthCode], text, 0, strlen(text), 11);
		format(text, sizeof(text), "%sX", g_PlayerInfo[playerid][pServerCode]);
		strmid(g_PlayerInfo[playerid][pServerCode], text, 0, strlen(text), 11);

		PlayerTextDrawSetString(playerid, g_KeypadTD[playerid][KEYPAD_TEXT], "%s", g_PlayerInfo[playerid][pServerCode]);
		PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
		return true;
	}
	if (clicked != g_KeypadTD[playerid][KEYPAD_OK]) return false;

	if (g_KeypadMode[playerid] == KEYPAD_LOGIN)
	{
		new bool:correct = strlen(g_PlayerInfo[playerid][pAuthCode]) >= AUTH_CODE_MIN
			&& strcmp(g_PlayerInfo[playerid][pAuthCode], g_PlayerInfo[playerid][pCode], true) == 0;
		Auth_CloseKeypad(playerid);
		if (correct)
		{
			Dialog_Hide(playerid);
			Account_Load(playerid);
			PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
		}
		else Kick_R(playerid, KICK_SILENT);
	}
	else if (g_KeypadMode[playerid] == KEYPAD_SETUP)
	{
		if (validcode(g_PlayerInfo[playerid][pAuthCode])) Auth_SaveCode(playerid);
		Auth_CloseKeypad(playerid);
	}
	return true;
}

// ---------------------------------------------------------------- Database callbacks

// Finds out whether the name is registered.
public OnPlayerRequestDetect(playername[], playerid, SessionToken:session)
{
	if (!Session_IsValid(playerid, session)) return 1;

	new name[MAX_PLAYER_NAME];
	GetPlayerName(playerid, name, sizeof(name));
	if (strcmp(playername, name, true) != 0) return 1;

	new rows;
	cache_get_row_count(rows);
	if (!rows)
	{
		g_LoginPending[playerid] = false;
		Auth_ShowRegister(playerid);
		return 1;
	}

	g_PlayerInfo[playerid][pID] = Cache_GetInt(0, "member_id");
	g_AccountLevel[playerid] = Cache_GetInt(0, "Admin");
	cache_get_value_name(0, "members_pass_hash", g_PlayerInfo[playerid][pass_hash], 33);
	cache_get_value_name(0, "members_pass_salt", g_PlayerInfo[playerid][pass_salt], 6);
	cache_get_value_name(0, "members_pass_bcrypt", g_PlayerInfo[playerid][pass_bcrypt], BCRYPT_HASH_LENGTH);
	cache_get_value_name(0, "code", g_PlayerInfo[playerid][pCode], 11);

	new query[120];
	format(query, sizeof(query), "SELECT * FROM banlog WHERE tid = %i ORDER BY `banlog`.`id` DESC LIMIT 0,1", g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "GetBanAccount", "iii", g_PlayerInfo[playerid][pID], playerid, _:Session_Get(playerid));
	return 1;
}

// Asks for the code when the last sign-in was from another IP.
public SelectPass(playerAccountId, playerid, SessionToken:session)
{
	if (!Session_IsValid(playerid, session)) return 1;
	if (playerAccountId != g_PlayerInfo[playerid][pID]) return 1;

	new rows;
	cache_get_row_count(rows);
	if (rows)
	{
		cache_get_value_name(0, "ip", g_PlayerInfo[playerid][pLast_IP], 16);
		GetPlayerIp(playerid, g_PlayerInfo[playerid][pIP], 16);
		if (strcmp(g_PlayerInfo[playerid][pLast_IP], g_PlayerInfo[playerid][pIP], true) != 0)
		{
			Auth_OpenKeypad(playerid, KEYPAD_LOGIN);
			return 1;
		}
	}
	Account_Load(playerid);
	return 1;
}

public EmailDetect(playerid, inputtext[], SessionToken:session)
{
	if (!Session_IsValid(playerid, session)) return 1;

	new rows;
	cache_get_row_count(rows);
	if (rows)
	{
		Auth_FailEmail(playerid, COLOR_WARNING, "Введенный Email уже зарегистрирован");
		return 1;
	}

	g_EmailCode[playerid] = random(1024) + 1000;

	new url[200];
	format(url, sizeof(url), "mail.raknet.ru/mail.php?authkey=emailactiv&email=%s&code=%i&name=%s&ip=%s", inputtext, g_EmailCode[playerid], g_PlayerInfo[playerid][pName], g_PlayerInfo[playerid][pIP]);
	if (!HTTP(playerid, HTTP_HEAD, url, "", ""))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Произошла ошибка при http запросе");
		Auth_ShowEmail(playerid); // not the player's fault, so the attempt is not counted
		return 1;
	}

	new query[150];
	mysql_format(g_SQL, query, sizeof(query), "UPDATE members SET email='%e' WHERE member_id=%i", inputtext, g_PlayerInfo[playerid][pID]);
	mysql_tquery(g_SQL, query, "", "");
	Auth_ShowEmailCode(playerid);
	return 1;
}
