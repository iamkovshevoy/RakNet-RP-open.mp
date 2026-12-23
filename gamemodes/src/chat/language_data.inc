#if defined _chat_language_data_included
	#endinput
#endif
#define _chat_language_data_included

// The languages besides English, everybody speaks it in the usual chat.

const LANGUAGE_SKILL_MAX = 5000; // from here a player understands the language and speaks it

enum LanguageEnum
{
	PlayerEnum:languageSkill,
	languageCommand[3],
	languageName[12],
	languageSpoken[12], // the same word after "на"
	languageLabel[9]
};

enum
{
	LANGUAGE_ITALIAN,
	LANGUAGE_SPANISH,
	LANGUAGE_JAPANESE,
	LANGUAGE_RUSSIAN,
	LANGUAGE_GERMAN
};

stock const LANGUAGES[][LanguageEnum] =
{
	{pItalian, "it", "Итальянский", "Итальянском", "Italian"},
	{pSpanish, "is", "Испанский", "Испанском", "Spanish"},
	{pJapanese, "ja", "Японский", "Японском", "Japanese"},
	{pRussian, "ru", "Русский", "Русском", "Russian"},
	{pGerman, "ne", "Немецкий", "Немецком", "German"}
};
