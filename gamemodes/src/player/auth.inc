#if defined _player_auth_included
	#endinput
#endif
#define _player_auth_included

// Sign-in and registration: password and e-mail dialogs, the on-screen code keypad.
// Reading and writing the account itself lives in src/db/accounts.inc.

const LEN_KEYPAD_DIGIT = 2;

forward OnAccountFound(playername[], playerid, SessionToken:session);
forward OnLastIpLoaded(player_account_id, playerid, SessionToken:session);
forward OnEmailChecked(playerid, inputtext[], SessionToken:session);
forward OnPasswordChecked(playerid, bool:success, SessionToken:session);
forward OnPasswordHashed(playerid, SessionToken:session);
forward OnPasswordUpgraded(playerid, account);

const AUTH_MAX_TRIES = 3;
const AUTH_PASSWORD_MIN = 6;
const AUTH_PASSWORD_MAX = 24;

const AUTH_CODE_MIN = 5;
const AUTH_CODE_COOLDOWN = 300; // seconds between code changes


static enum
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

static g_login_tries[MAX_PLAYERS];
static g_email_tries[MAX_PLAYERS];
static g_email_code[MAX_PLAYERS];
static bool:g_login_pending[MAX_PLAYERS];
static bool:g_registration_unfinished[MAX_PLAYERS];

static g_keypad_mode[MAX_PLAYERS];
static g_keypad_digit[MAX_PLAYERS][KEYPAD_DIGITS];
static PlayerText:g_keypad_td[MAX_PLAYERS][KEYPAD_PARTS];

// ---------------------------------------------------------------- State

stock AuthReset(playerid)
{
	g_login_tries[playerid] = g_email_code[playerid] = 0;
	g_login_pending[playerid] = g_registration_unfinished[playerid] = false;
	g_keypad_mode[playerid] = KEYPAD_CLOSED;
}


stock AuthBegin(playerid)
{
	g_login_tries[playerid] = AUTH_MAX_TRIES;
	g_login_pending[playerid] = true;
}


// Called once the account has been loaded.
stock AuthFinish(playerid)
{
	g_login_tries[playerid] = 0;
	g_login_pending[playerid] = false;
}


stock bool:AuthIsPending(playerid)
{
	return g_login_pending[playerid];
}


// Called when the character has been created: the account is kept from now on.
stock AuthRegistrationDone(playerid)
{
	g_registration_unfinished[playerid] = false;
}


// Deletes the account of a player who left before creating the character.
stock AuthDropUnfinished(playerid)
{
	if(!g_registration_unfinished[playerid])
		return;


	g_registration_unfinished[playerid] = false;

	new query[70];

	mysql_format(g_sql, query, sizeof query, "DELETE FROM `"TBL_MEMBERS"` WHERE `name` = '%e'", g_player_info[playerid][pi_name]);
	mysql_tquery(g_sql, query, "", "");

	strdel(g_player_info[playerid][pi_pass_hash], 0, 33);
	strdel(g_player_info[playerid][pi_pass_salt], 0, 6);
	strdel(g_player_info[playerid][pi_pass_bcrypt], 0, BCRYPT_HASH_LENGTH);
	strdel(g_player_info[playerid][pi_name], 0, 24);
	strdel(g_player_info[playerid][pi_code], 0, 11);
	strdel(g_player_info[playerid][pi_auth_code], 0, 11);
	strdel(g_player_info[playerid][pi_server_code], 0, 11);
	g_player_info[playerid][pi_id] = 0;
	g_account_level[playerid] = 0;
}


// ---------------------------------------------------------------- Password

static stock AuthGenerateSalt(salt[], size = sizeof salt)
{
	new const symbols[] =
	{
		'a', 'A', 'b', 'B', 'c', 'C', 'd', 'D', 'e', 'E', 'f', 'F', 'g', 'G', 'h', 'H', 'i', 'I', 'j', 'J', 'k', 'K', 'l', 'L', 'm', 'M',
		'n', 'N', 'o', 'O', 'p', 'P', 'r', 'R', 's', 'S', 't', 'T', 'u', 'U', 'v', 'V', 'w', 'W', 'x', 'X', 'y', 'Y', 'z', 'Z', '0', '1',
		'2', '3', '4', '5', '6', '7', '8', '9'
	};

	for(new i = 0; i < size - 1; i++)
		salt[i] = symbols[random(sizeof symbols)];


	salt[size - 1] = EOS;
}


// md5(md5(salt) + md5(password)) in lower case, the same as on the forum.
// The database holds bcrypt of this value; only accounts not converted yet are compared with it directly.
static stock AuthHashPassword(const salt[], const password[], hash[], size = sizeof hash)
{
	new parts[2 * LEN_MD5_HASH - 1];

	format(parts, sizeof parts, "%s%s", MD5_Hash(salt), MD5_Hash(password));

	StringToLower(parts);

	format(hash, size, "%s", MD5_Hash(parts));
	StringToLower(hash);
}


static stock bool:AuthIsPasswordLengthValid(const password[])
{
	new length = strlen(password);

	return AUTH_PASSWORD_MIN <= length <= AUTH_PASSWORD_MAX;
}


// The first character is not checked.
static stock bool:AuthHasWrongLayout(const password[])
{
	for(new i = strlen(password); i > 0; --i)
	{
		switch(password[i])
		{
			case 'А'..'Я', 'а'..'я', ' ':
				return true;
		}
	}

	return false;
}


// Only for new passwords: the forum changes & < > " ' $ ! \ before hashing, so such a password would not work there.
// The sites check the same: Param::isPasswordValid and isGamePassword.
static stock bool:AuthHasForbiddenSymbol(const password[])
{
	for(new i = 0; password[i]; i++)
	{
		switch(password[i])
		{
			case '&', '<', '>', '"', '\'', '$', '!', '\\':
				return true;

			case '#', '%', '('..';', '=', '?'..'[', ']'..'~':
				continue;

			default:
				return true;
		}
	}

	return false;
}


// ---------------------------------------------------------------- Dialogs

stock AuthShowLogin(playerid)
{
	new
		caption[41],
		text[162];

	format(caption, sizeof caption, "Авторизация | попыток {ae433d}%i", g_login_tries[playerid]);
	format(text, sizeof text,
		"Добро пожаловать на сервер RakNet\n\
		Этот аккаунт зарегистрирован\n\n\
		Логин: %s\n\
		Введите пароль:", g_player_info[playerid][pi_name]);
	Dialog_Open(playerid, Dialog:Login, DIALOG_STYLE_PASSWORD, caption, text, "Войти", "Отмена");
}


static stock AuthShowRegister(playerid)
{
	new text[330];

	format(text, sizeof text,
		"Добро пожаловать на сервер RakNet\n\
		Этот аккаунт не зарегистрирован\n\n\
		Логин: %s\n\
		Введите пароль и нажмите \"Далее\"\n\n\
		Примечания:\n\
		- Пароль чувствителен к регистру\n\
		- Длина пароля от 6 до 24 символов\n\
		- Нельзя использовать пробел и знаки & < > \" ' $ ! \\\n", g_player_info[playerid][pi_name]);
	Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_INPUT, "Регистрация", text, "Далее", "Отмена");
}


static stock AuthShowEmail(playerid)
{
	Dialog_Open(playerid, Dialog:Email, DIALOG_STYLE_INPUT, "Электронная почта",
		"Введите адрес вашей электронной почты\nТак вы подтверждаете владение аккаунтом\nЕсли вы потеряете доступ, мы сможем помочь вам\nНа этот адрес будет выслан код подтверждения", "Отправить", "");
}


static stock AuthShowEmailCode(playerid)
{
	Dialog_Open(playerid, Dialog:EmailCode, DIALOG_STYLE_INPUT, "Подтверждение Email",
		"На указанный Email отправлено письмо с коротким номером\nВведите его в поле ниже\n\nЧтобы свернуть игру, используйте кнопки ALT + TAB\n\nЕсли сообщение не пришло, подождите пару минут", "Далее", "");
}


static stock AuthLeave(playerid)
{
	SendClientMessage(playerid, COLOR_DANGER, " * Для выхода из игры используйте /q(uit)");
	KickPlayer(playerid, KICK_SILENT);
}


static stock AuthFailLogin(playerid, const reason[])
{
	if(--g_login_tries[playerid] == 0)
	{
		if(g_kick_timer[playerid] == -1)
			KickPlayer(playerid, KICK_SILENT);

		return;
	}


	AuthShowLogin(playerid);
	SendClientMessage(playerid, COLOR_DANGER, reason);
	SendClientMessage(playerid, COLOR_DANGER, "[!] Убедитесь, что выключен 'Caps Lock' и повторите ввод заново");
}


static stock AuthFailEmail(playerid, colour, const reason[])
{
	SendClientMessage(playerid, colour, reason);

	if(--g_email_tries[playerid] == 0)
	{
		SendClientMessage(playerid, COLOR_WARNING, "Вы исчерпали лимит попыток");
		AuthLeave(playerid);

		return;
	}


	AuthShowEmail(playerid);
}


DialogResponse:Login(playerid, response, listitem, inputtext[])
{
	if(!response)
	{
		if(g_kick_timer[playerid] == -1)
			AuthLeave(playerid);

		return 1;
	}


	if(!AuthIsPasswordLengthValid(inputtext))
	{
		AuthFailLogin(playerid, "[!] Пароль неверный");

		return 1;
	}


	if(AuthHasWrongLayout(inputtext))
	{
		AuthFailLogin(playerid, "[!] Смените раскладку клавиатуры");

		return 1;
	}


	new hash[LEN_MD5_HASH];

	AuthHashPassword(g_player_info[playerid][pi_pass_salt], inputtext, hash);

	if(g_player_info[playerid][pi_pass_bcrypt][0] != EOS)
	{
		bcrypt_verify(playerid, "OnPasswordChecked", hash, g_player_info[playerid][pi_pass_bcrypt], "i", _:SessionGet(playerid));

		return 1;
	}


	if(strlen(g_player_info[playerid][pi_pass_hash]) != 32 || strcmp(hash, g_player_info[playerid][pi_pass_hash], true) != 0)
	{
		AuthFailLogin(playerid, "[!] Пароль неверный");

		return 1;
	}


	bcrypt_hash(playerid, "OnPasswordUpgraded", hash, BCRYPT_COST, "i", g_player_info[playerid][pi_id]);
	AuthPasswordAccepted(playerid);


	return 1;
}


static stock AuthPasswordAccepted(playerid)
{
	if(strlen(g_player_info[playerid][pi_code]) < AUTH_CODE_MIN)
	{
		AccountLoad(playerid);

		return;
	}


	new query[130];

	format(query, sizeof query, "SELECT `ip` FROM `"TBL_SMEMBER_LOG"` WHERE `userid` = '%i' ORDER BY `id` DESC LIMIT 1", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "OnLastIpLoaded", "iii", g_player_info[playerid][pi_id], playerid, _:SessionGet(playerid));
}


DialogResponse:Register(playerid, response, listitem, inputtext[])
{
	if(!response && g_kick_timer[playerid] == -1)
	{
		AuthLeave(playerid);

		return 1;
	}


	if(!AuthIsPasswordLengthValid(inputtext))
	{
		AuthShowRegister(playerid);

		return 1;
	}


	if(AuthHasWrongLayout(inputtext))
	{
		Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_MSGBOX, "Ошибка", "Смените раскладку клавиатуры с русского на английский", "Отмена", "");

		return 1;
	}


	if(AuthHasForbiddenSymbol(inputtext))
	{
		Dialog_Open(playerid, Dialog:Register, DIALOG_STYLE_MSGBOX, "Ошибка",
			"Пароль может состоять только из латинских букв, цифр и знаков\n\
			Нельзя использовать пробел и знаки & < > \" ' $ ! \\", "Назад", "");

		return 1;
	}


	new hash[LEN_MD5_HASH];

	AuthGenerateSalt(g_player_info[playerid][pi_pass_salt], LEN_PASS_SALT);
	AuthHashPassword(g_player_info[playerid][pi_pass_salt], inputtext, hash);
	bcrypt_hash(playerid, "OnPasswordHashed", hash, BCRYPT_COST, "i", _:SessionGet(playerid));


	return 1;
}


DialogResponse:Email(playerid, response, listitem, inputtext[])
{
	if(!response && g_kick_timer[playerid] == -1)
	{
		g_email_tries[playerid] = 0;
		AuthLeave(playerid);

		return 1;
	}


	if(!IsValidMail(inputtext))
	{
		AuthFailEmail(playerid, COLOR_DANGER, "[!] Неверно введена почта | Пример: example@example.ru");

		return 1;
	}


	new query[144];

	mysql_format(g_sql, query, sizeof query, "SELECT * FROM `"TBL_MEMBERS"` WHERE `email` = '%e' LIMIT 1", inputtext);
	mysql_tquery(g_sql, query, "OnEmailChecked", "isi", playerid, inputtext, _:SessionGet(playerid));


	return 1;
}


DialogResponse:EmailCode(playerid, response, listitem, inputtext[])
{
	if(!response && g_kick_timer[playerid] == -1)
	{
		AuthLeave(playerid);

		return 1;
	}


	if(inputtext[0] == EOS)
	{
		AuthShowEmailCode(playerid);

		return 1;
	}


	if(g_email_code[playerid] != strval(inputtext))
	{
		AuthLeave(playerid);

		return 1;
	}


	g_email_code[playerid] = 0;
	AuthShowLogin(playerid);


	return 1;
}


// ---------------------------------------------------------------- Password callbacks

// The plugin passes no hashid to bcrypt_hash callbacks, although samp_bcrypt.inc says it does.

// PHP before 7 knows only the $2y$ name of this format.
static stock AuthReadBcrypt(hash[], size = sizeof hash)
{
	bcrypt_get_hash(hash, size);
	hash[2] = 'y';
}


public OnPasswordChecked(playerid, bool:success, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(success)
		AuthPasswordAccepted(playerid);
	else
		AuthFailLogin(playerid, "[!] Пароль неверный");


	return 1;
}


// Registration: the account is created once the password has been hashed.
public OnPasswordHashed(playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	AuthReadBcrypt(g_player_info[playerid][pi_pass_bcrypt], BCRYPT_HASH_LENGTH);
	GetPlayerIp(playerid, g_player_info[playerid][pi_ip], 16);

	AccountCreate(playerid);
	g_registration_unfinished[playerid] = true;
	g_email_tries[playerid] = AUTH_MAX_TRIES;
	AuthShowEmail(playerid);


	return 1;
}


// Saves bcrypt for an account that had only MD5. Works by account, so the player may have left already.
public OnPasswordUpgraded(playerid, account)
{
	new
		query[186],
		hash[BCRYPT_HASH_LENGTH];

	AuthReadBcrypt(hash);
	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` \
			SET `members_pass_bcrypt` = '%e' \
			WHERE `member_id` = '%i' \
			AND `members_pass_bcrypt` = ''",
		hash,
		account
	);
	mysql_tquery(g_sql, query, "", "");

	return 1;
}


// ---------------------------------------------------------------- Code keypad

// Marks the textdraws as not created. Needed before the first player connects.
stock AuthInitKeypad(playerid)
{
	for(new i = 0; i < KEYPAD_PARTS; i++)
		g_keypad_td[playerid][i] = PlayerText:INVALID_TEXT_DRAW;
}


static stock AuthStyleKeypadPart(playerid, part, Float:letterX, Float:letterY, Float:size_x, Float:size_y, colour, box, font)
{
	new PlayerText:td = g_keypad_td[playerid][part];

	PlayerTextDrawLetterSize(playerid, td, letterX, letterY);
	PlayerTextDrawTextSize(playerid, td, size_x, size_y);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, td, colour);
	PlayerTextDrawUseBox(playerid, td, true);
	PlayerTextDrawBoxColour(playerid, td, box);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT:font);
}


// Creation order matters: textdraws created later are drawn on top.
stock AuthCreateKeypad(playerid)
{
	static const Float:digits[KEYPAD_DIGITS][LEN_KEYPAD_DIGIT] =
	{
		{292.666809, 260.503753}, {320.666870, 260.503753}, {348.333404, 260.503753},
		{292.666809, 289.222290}, {320.666870, 289.222290}, {348.333404, 289.222290},
		{292.666809, 319.185302}, {320.666870, 319.185302}, {348.333404, 319.185302},
		{320.666870, 348.733154}
	};

	g_keypad_td[playerid][KEYPAD_BACKGROUND] = CreatePlayerTextDraw(playerid, 319.999816, 217.618606, "_");
	AuthStyleKeypadPart(playerid, KEYPAD_BACKGROUND, 0.013665, 20.611402, 278.666503, -104.533378, 0, BOX_COLOR_GLOBAL_2, 0);

	for(new i = 0; i < KEYPAD_DIGITS; i++)
	{
		g_keypad_td[playerid][i] = CreatePlayerTextDraw(playerid, digits[i][0], digits[i][1], "_");
		AuthStyleKeypadPart(playerid, i, 0.344999, 2.562370, 21.0, 23.229631, -1, BOX_COLOR_ON_OVER_GLOBAL, 2);
		PlayerTextDrawSetProportional(playerid, g_keypad_td[playerid][i], true);
		PlayerTextDrawSetSelectable(playerid, g_keypad_td[playerid][i], true);
	}


	g_keypad_td[playerid][KEYPAD_OK] = CreatePlayerTextDraw(playerid, 321.000274, 382.088867, "OK");
	AuthStyleKeypadPart(playerid, KEYPAD_OK, 0.220666, 1.102222, 10.0, 77.985183, -1, BOX_COLOR_ON_OVER_GLOBAL, 2);
	PlayerTextDrawSetProportional(playerid, g_keypad_td[playerid][KEYPAD_OK], true);
	PlayerTextDrawSetSelectable(playerid, g_keypad_td[playerid][KEYPAD_OK], true);

	g_keypad_td[playerid][KEYPAD_FIELD] = CreatePlayerTextDraw(playerid, 320.333435, 229.233337, "_");
	AuthStyleKeypadPart(playerid, KEYPAD_FIELD, 0.057666, 2.294197, 250.333358, 78.814888, 0, BOX_COLOR_ON_OVER_GLOBAL, 0);

	new PlayerText:td = CreatePlayerTextDraw(playerid, 320.666595, 231.051895, "_");

	g_keypad_td[playerid][KEYPAD_TEXT] = td;
	PlayerTextDrawLetterSize(playerid, td, 0.277666, 1.749333);
	PlayerTextDrawAlignment(playerid, td, TEXT_DRAW_ALIGN:2);
	PlayerTextDrawColour(playerid, td, -1);
	PlayerTextDrawSetShadow(playerid, td, 0);
	PlayerTextDrawSetOutline(playerid, td, 0);
	PlayerTextDrawFont(playerid, td, TEXT_DRAW_FONT:2);
	PlayerTextDrawSetProportional(playerid, td, true);
}


stock AuthDestroyKeypad(playerid)
{
	for(new i = 0; i < KEYPAD_PARTS; i++)
		PlayerTextDrawDestroy(playerid, g_keypad_td[playerid][i]);


	AuthInitKeypad(playerid);
}


// Shows the keypad with the digits in random order.
static stock AuthOpenKeypad(playerid, keypad)
{
	new digits[KEYPAD_DIGITS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

	for(new i, other, digit; i < KEYPAD_DIGITS; i++)
	{
		while((other = random(KEYPAD_DIGITS)) == i)
		{
		}


		digit = digits[i];
		digits[i] = digits[other];
		digits[other] = digit;
	}


	for(new i = 0; i < KEYPAD_PARTS; i++)
	{
		if(i < KEYPAD_DIGITS)
		{
			g_keypad_digit[playerid][i] = digits[i];
			PlayerTextDrawSetString(playerid, g_keypad_td[playerid][i], "%i", digits[i]);
		}


		PlayerTextDrawShow(playerid, g_keypad_td[playerid][i]);
	}


	g_keypad_mode[playerid] = keypad;
	SelectTextDraw(playerid, SLOT_HIGHLIGHT);
}


static stock AuthCloseKeypad(playerid)
{
	strdel(g_player_info[playerid][pi_auth_code], 0, 11);
	strdel(g_player_info[playerid][pi_server_code], 0, 11);
	// Must be cleared first: CancelSelectTextDraw reports a click on "nothing".
	g_keypad_mode[playerid] = KEYPAD_CLOSED;
	CancelSelectTextDraw(playerid);

	for(new i = 0; i < KEYPAD_PARTS; i++)
		PlayerTextDrawHide(playerid, g_keypad_td[playerid][i]);
}


stock bool:AuthIsKeypadOpen(playerid)
{
	return g_keypad_mode[playerid] != KEYPAD_CLOSED;
}


// Opens the keypad from the settings menu.
stock AuthChangeCode(playerid)
{
	AuthOpenKeypad(playerid, KEYPAD_SETUP);
}


// Esc: leaving the sign-in keypad means leaving the server.
stock AuthOnKeypadEscape(playerid)
{
	new keypad = g_keypad_mode[playerid];

	AuthCloseKeypad(playerid);

	if(keypad == KEYPAD_LOGIN)
		KickPlayer(playerid, KICK_SILENT);
}


static stock AuthSaveCode(playerid)
{
	g_flood_tick_pass[playerid] = g_unix + AUTH_CODE_COOLDOWN;

	new query[81];

	mysql_format(
		g_sql,
		query,
		sizeof query,
		"UPDATE `"TBL_MEMBERS"` SET `code` = '%e' WHERE `member_id` = '%i'",
		g_player_info[playerid][pi_auth_code],
		g_player_info[playerid][pi_id]
	);
	mysql_tquery(g_sql, query, "", "");
	strmid(g_player_info[playerid][pi_code], g_player_info[playerid][pi_auth_code], 0, strlen(g_player_info[playerid][pi_auth_code]), 11);

	SendClientMessage(playerid, COLOR_SUCCESS, "[-] Пароль безопасности: %s", g_player_info[playerid][pi_code]);
	SendClientMessage(playerid, COLOR_SUCCESS, "[-] Пароль успешно установлен | Нажмите F8, чтобы сделать скриншот экрана");
	SendClientMessage(playerid, COLOR_SUCCESS, "[-] Для доступа в настройки на сайте используйте этот пароль");
	SendClientMessage(playerid, COLOR_SUCCESS, "[-] Для доступа на сервер при смене IP используйте этот пароль");
	SendClientMessage(playerid, COLOR_SUCCESS, "[-] Забыли пароль? Его можно восстановить на сайте raknet.ru");
}


// Returns false when the textdraw is not a keypad button.
stock bool:AuthOnKeypadClick(playerid, PlayerText:clicked)
{
	for(new i = 0; i < KEYPAD_DIGITS; i++)
	{
		if(clicked != g_keypad_td[playerid][i])
			continue;


		new text[LEN_CODE];

		format(text, sizeof text, "%s%i", g_player_info[playerid][pi_auth_code], g_keypad_digit[playerid][i]);
		strmid(g_player_info[playerid][pi_auth_code], text, 0, strlen(text), 11);
		format(text, sizeof text, "%sX", g_player_info[playerid][pi_server_code]);
		strmid(g_player_info[playerid][pi_server_code], text, 0, strlen(text), 11);

		PlayerTextDrawSetString(playerid, g_keypad_td[playerid][KEYPAD_TEXT], "%s", g_player_info[playerid][pi_server_code]);
		PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);


		return true;
	}


	if(clicked != g_keypad_td[playerid][KEYPAD_OK])
		return false;


	if(g_keypad_mode[playerid] == KEYPAD_LOGIN)
	{
		new bool:correct = strlen(g_player_info[playerid][pi_auth_code]) >= AUTH_CODE_MIN
			&& strcmp(g_player_info[playerid][pi_auth_code], g_player_info[playerid][pi_code], true) == 0;

		AuthCloseKeypad(playerid);

		if(correct)
		{
			Dialog_Hide(playerid);
			AccountLoad(playerid);
			PlayerPlaySound(playerid, 17803, 0.0, 0.0, 0.0);
		}
		else
			KickPlayer(playerid, KICK_SILENT);
	}

	else if(g_keypad_mode[playerid] == KEYPAD_SETUP)
	{
		if(IsValidCode(g_player_info[playerid][pi_auth_code]))
			AuthSaveCode(playerid);
		else
			SendClientMessage(playerid, COLOR_WARNING, "[!] Код не изменён: введите не меньше 5 цифр");


		AuthCloseKeypad(playerid);
	}


	return true;
}


// ---------------------------------------------------------------- Database callbacks

// Finds out whether the name is registered.
public OnAccountFound(playername[], playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	new name[LEN_PLAYER_NAME];

	GetPlayerName(playerid, name, sizeof name);

	if(strcmp(playername, name, true) != 0)
		return 1;


	if(cache_num_rows() == 0)
	{
		if(!IsNewNameAllowed(name))
		{
			KickPlayer(playerid, KICK_NAME);

			return 1;
		}


		g_login_pending[playerid] = false;
		AuthShowRegister(playerid);

		return 1;
	}


	new registered_name[LEN_PLAYER_NAME];

	cache_get_value_name(0, "name", registered_name, sizeof registered_name);

	if(strcmp(registered_name, name) != 0)
	{
		SendClientMessage(playerid, COLOR_DANGER, "[!] Этот ник уже занят. Если это ваш аккаунт, зайдите с ником %s", registered_name);
		KickPlayer(playerid, KICK_SILENT);

		return 1;
	}


	g_player_info[playerid][pi_id] = CacheGetInt(0, "member_id");
	g_account_level[playerid] = CacheGetInt(0, "Admin");
	cache_get_value_name(0, "members_pass_hash", g_player_info[playerid][pi_pass_hash], 33);
	cache_get_value_name(0, "members_pass_salt", g_player_info[playerid][pi_pass_salt], 6);
	cache_get_value_name(0, "members_pass_bcrypt", g_player_info[playerid][pi_pass_bcrypt], BCRYPT_HASH_LENGTH);
	cache_get_value_name(0, "code", g_player_info[playerid][pi_code], 11);

	new query[120];

	format(query, sizeof query, "SELECT * FROM `"TBL_BANLOG"` WHERE `tid` = '%i' ORDER BY `id` DESC LIMIT 1", g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "OnBanAccountLoaded", "iii", g_player_info[playerid][pi_id], playerid, _:SessionGet(playerid));


	return 1;
}


// Asks for the code when the last sign-in was from another IP.
public OnLastIpLoaded(player_account_id, playerid, SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(player_account_id != g_player_info[playerid][pi_id])
		return 1;


	if(cache_num_rows() > 0)
	{
		cache_get_value_name(0, "ip", g_player_info[playerid][pi_last_ip], 16);
		GetPlayerIp(playerid, g_player_info[playerid][pi_ip], 16);

		if(strcmp(g_player_info[playerid][pi_last_ip], g_player_info[playerid][pi_ip], true) != 0)
		{
			AuthOpenKeypad(playerid, KEYPAD_LOGIN);

			return 1;
		}
	}


	AccountLoad(playerid);


	return 1;
}


public OnEmailChecked(playerid, inputtext[], SessionToken:session)
{
	if(!SessionIsValid(playerid, session))
		return 1;


	if(cache_num_rows() > 0)
	{
		AuthFailEmail(playerid, COLOR_WARNING, "Введённый Email уже зарегистрирован");

		return 1;
	}


	g_email_code[playerid] = random(1024) + 1000;

	new url[200];

	format(
		url,
		sizeof url,
		"mail.raknet.ru/mail.php?authkey=emailactiv&email=%s&code=%i&name=%s&ip=%s",
		inputtext,
		g_email_code[playerid],
		g_player_info[playerid][pi_name],
		g_player_info[playerid][pi_ip]
	);

	if(!HTTP(playerid, HTTP_HEAD, url, "", ""))
	{
		SendClientMessage(playerid, COLOR_WARNING, "Произошла ошибка при HTTP-запросе");
		AuthShowEmail(playerid); // not the player's fault, so the attempt is not counted

		return 1;
	}


	new query[162];

	mysql_format(g_sql, query, sizeof query, "UPDATE `"TBL_MEMBERS"` SET `email` = '%e' WHERE `member_id` = '%i'", inputtext, g_player_info[playerid][pi_id]);
	mysql_tquery(g_sql, query, "", "");
	AuthShowEmailCode(playerid);


	return 1;
}
