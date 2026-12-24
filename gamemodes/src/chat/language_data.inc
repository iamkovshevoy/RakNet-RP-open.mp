#if defined _chat_language_data_included
	#endinput
#endif
#define _chat_language_data_included

// The languages besides English, everybody speaks it in the usual chat.

const LEN_LANGUAGE_COMMAND = 3;
const LEN_LANGUAGE_LABEL = 9;

const LANGUAGE_SKILL_MAX = 5000; // from here a player understands the language and speaks it

enum E_LANGUAGE
{
	E_PLAYER_INFO:lng_skill,
	lng_command[LEN_LANGUAGE_COMMAND],
	lng_name[LEN_LANGUAGE_NAME],
	lng_spoken[LEN_LANGUAGE_NAME], // the same word after "на"
	lng_label[LEN_LANGUAGE_LABEL]
}

enum
{
	LANGUAGE_ITALIAN,
	LANGUAGE_SPANISH,
	LANGUAGE_JAPANESE,
	LANGUAGE_RUSSIAN,
	LANGUAGE_GERMAN
}

stock const LANGUAGES[][E_LANGUAGE] =
{
	{pi_italian, "it", "Итальянский", "Итальянском", "Italian"},
	{pi_spanish, "is", "Испанский", "Испанском", "Spanish"},
	{pi_japanese, "ja", "Японский", "Японском", "Japanese"},
	{pi_russian, "ru", "Русский", "Русском", "Russian"},
	{pi_german, "ne", "Немецкий", "Немецком", "German"}
};
