// компелировать ключем -O1 для оптимизации
// компелировать ключем -d3 для дебага

// Every tag mismatch with the open.mp natives is a warning.
#define STRONG_TAGS
#include <open.mp>

#if defined MAX_PLAYERS
	#undef MAX_PLAYERS
#endif
#define MAX_PLAYERS 500


#if defined MAX_VEHICLES
	#undef MAX_VEHICLES
#endif
#define MAX_VEHICLES 2000


#include <a_http>
#include <a_mysql>
#include <sscanf2>
#include <Pawn.CMD>
#include <streamer>
// Without this YSI turns every condition that starts with "if(new", like if(newstate == 1), into a loop.
#define YSI_NO_KEYWORD_if
#define YSI_NO_KEYWORD_switch
#include <YSI_Data\y_iterate>
#include <acuf>
#include <GPS>
#include <md5>
#include <samp_bcrypt>
#include <Pawn.RakNet>

// The checks can be switched off without a rebuild: scriptfiles/nex-ac_settings.cfg and nex-ac_nop_settings.cfg.
#define AC_USE_CONFIG_FILES true
#include <rakcheat>

#define MAX_PLAYER_BARS 8
#include <progress2>

#include "src/core/session.inc"
#include "src/core/timers.inc"
#include "src/db/connection.inc"
#include "src/db/cache.inc"


#define CASINO_HEIGHT -0.17,90.0,0.0,0.0,true

// ...........................................................

AntiDeAMX()
{
	new a[][] =
	{
		"Unarmed (Fist)",
		"Brass K"
	};
	#pragma unused a
}

// ...........................................................

#define CLIENT_VERSION_R 		"0.3.7"
#define RADIUS_TAG 20.0

#define ACCEL_RATE              0.03
#define CAMERA_MODE_NONE    	0
#define CAMERA_MODE_FLY     	1



// ...........................................................

#define COLOR_NEON_STAGE_1 	0x26931CAA//0xAFCC00FF  // зелёный
#define COLOR_NEON_STAGE_2 	0xDBB727AA//0xFFB900FF	// жёлтый
#define COLOR_NEON_STAGE_3 	0xB1413DAA//0xAB433CFF	// красный
#define COLOR_NEON_STAGE_4 	0x3B9FF3AA//0x00A9CCFF	// голубой


#define BOX_COLOR_GLOBAL			0x262626AA//0x1F1B18FF 		//Цвет Фона двух листов инвентаря
#define BOX_COLOR_GLOBAL_2			0x616161FF//0x3E3D3DFF 		//Цвет фона внутри инвентаря
#define BOX_COLOR_ON_OVER_GLOBAL	0xae433dAA//0xAB433CFF		//Цвет кнопок
#define SLOT_HIGHLIGHT 				0xcfcfcfAA//0xD8D8D8FF		//Наведении на слот
#define BOX_BACKGROUND_COLOR		0xcfcfcfAA//0x1A1613FF		//Не выбрал солот
#define PRESS_BUTTON				0x616161AA//0x403934FF  	//Нажал на кнопку
#define PRESS_SLOT					0x3f3f3fAA//0x403934FF  	//Выбрал слот

#define COLOR_WARNING 					0xAAC5E3AA
#define COLOR_PURPLE 					0xC2A2DAAA
#define COLOR_WHITE 					0xFFFFFFFF
#define COLOR_BLACK 					0x000000FF
#define COLOR_ORANGE 					0xFED17EC8



// team color
#define COLOR_CITY_HALL_LS					0x40808057// Морской
#define COLOR_CITY_HALL_SF					0x40808057// Морской
#define COLOR_CITY_HALL_LV					0x40808057// Морской
#define COLOR_POLICE_LS					0x0080FF57// светло синий
#define COLOR_POLICE_SF					0x0000FF57// синий
#define COLOR_POLICE_LV					0x0000A057// тёмно синий
#define COLOR_HOSPITAL_LS				0x00800057// древесно зелёный
#define COLOR_HOSPITAL_LV				0x00800057// древесно зелёный
#define COLOR_ARMY_SF					0x82D3E157// голубой
#define COLOR_ARMY_LV					0x70703857// тёмно коричневый
#define COLOR_FBI						0x82828257// серый
#define COLOR_GROVE						0x009700AA
#define COLOR_BALLAS					0xB00058AA
#define COLOR_AZTECAS						0x00EAEAAA
#define COLOR_VAGOS						0xFDCD2BAA
#define COLOR_RIFA						0x008080AA
#define COLOR_RM						0xD3AA2CAA
#define COLOR_LCN						0x914848AA
#define COLOR_YAKUZA					0xD7D700AA
#define COLOR_TRIAD					0xB50B0BAA
#define COLOR_BIKERS 					0xBF02C1AA
#define COLOR_BIKERS_2 					0xAA9800AA
#define COLOR_NEWS 						0xFFC5A8AA


// ...........................................................

// зп на шахте
#define ORE_PRICE			5		//общ.кол. добытый руды делёное на 2
#define ORE_PRICE_BRONZE			7		//бронз вип
#define ORE_PRICE_SILVER			8		//сильвер вип
#define ORE_PRICE_GOLD			10		//голд вип
#define WOOD_LOAD_PRICE		2		//цена 1 кг для дальнобойщика на лесопилке
#define ORE_LOAD_PRICE			2		//цена 1 кг для дальнобойщика на шахте


#define I_GOLF_CLUB            		1
#define I_NIGHTSTICK              	2
#define I_BASEBALL               	3
#define I_SHOVEL              		4
#define I_POOL              		5
#define I_KATANA					6
#define I_TAZER              		7
#define I_DEAGLE              		8
#define I_MP5              			9
#define I_SHOT              		10
#define I_AK              			11
#define I_MK              			12
#define ARMOUR						13
#define D_WHITE						14  //object(drug_white) (1)
#define D_ORANGE					15  //object(drug_orange) (1)
#define D_BLUE						16  //object(drug_blue) (1)
#define D_YELLOW					17  //object(drug_yellow) (1)
#define D_GREEN						18  //object(drug_green) (1)
#define D_RED						19  //object(drug_red) (1)
#define D_HEALTH					20
#define D_ADRENALINE				21
#define D_WOODEN					22 //- древесина - продажа лесопилка
#define D_ROCK						23 // - камень// - руда// - продажа шахта.
#define D_GUN_GRIP				24 // - рукоятка для оружия.
#define D_ARMOUR_PLATES				25 // - пластины для починки бронежилета.
#define D_GUN_PARTS_MP5				26 // - коробка с деталями для мп5.
#define D_GUN_PARTS_SHOT			27 // - коробка с деталями для шотгана.
#define D_GUN_PARTS_AK				28 // - коробка с деталями для ак// - 47.
#define D_GUN_PARTS_M4				29 // - коробка с деталями для Мк14.
#define D_GUN_PARTS_DEAG			30 // - коробка с деталями для дигла.
#define D_DRUG_FLORA_HARD			31 // - трава для тяжёлых нарко 809
#define D_DRUG_FLORA_LIGHT			32 // - трава для лёгких нарко 808
#define D_DRUG_SEED_HARD			33 // для тяжёлых наркотиков
#define D_DRUG_SEED_LIGHT			34 // стакан с семенам лёгких
#define D_PRODUCT					35 // - коробка с продуктами  продажа завод
#define D_PIZZA_BOX					36 // - пица в коробке
#define PAINT_CAN 				37 // - болон с краской
#define FUEL_CAN					201 // - болон с краской

// ...........................................................

#define FLOATER_IN_FREE				-45.0,10.0, 30.0, 0.9

#define I_GUN_FLOAT 				333,334,336,337,338,339,347,348,349,353,355,356
#define I_GUN_FLOAT_REAL 			0.0, -30.0, -30.0, 1.0

#define FLOATER_IN_GOD				-45.0, 10.0, 30.0, 1.1

#define FLOATER_IN_ARMOUR			0.0,0.0, -5.0, 0.8

#define OBJECT_FREE_SLOT 			19374
#define FREE_SLOT_POS				0.0, 0.0, 0.0, 1.0


/////////////////////
#define FRONT_BUMPERS 						1117, 1152, 1153, 1155, 1157, 1160, 1165, 1166, 1169, 1170, 1171..1175, 1179, 1181, 1182, 1185, 1188, 1189..1191
#define OBJECT_BUMPER_POS			-10.0, 0.0, 0.0, 1.0

#define REAR_BUMPERS 					1109, 1110, 1140, 1141, 1148, 1149, 1150, 1151, 1154, 1156, 1159, 1161, 1167, 1168, 1176, 1177, 1178, 1180, 1183, 1184, 1186, 1187, 1192, 1193
#define OBJECT_REAR_BUMPER_POS		-10.0, 0.0, 0.0, 1.0

#define SIDE_BUMPERS 					1007, 1017, 1026, 1027, 1030, 1031, 1036, 1039, 1040, 1041, 1042, 1047, 1048, 1051, 1052, 1056, 1057, 1062, 1063, 1069, 1070, 1071, 1072, 1090, 1093, 1094, 1095, 1099, 1101, 1102, 1106, 1107, 1108, 1118, 1119, 1120, 1122, 1124, 1133, 1134
#define OBJECT_SIDE_BUMPER_POS		0.0, 0.0, 90.0, 1.0

#define SPOILER 					1014, 1015, 1016, 1000, 1001, 1002, 1003, 1164, 1163, 1162, 1147, 1146, 1139, 1138, 1060, 1158, 1050, 1049, 1023
#define OBJECT_SPOILER_POS		-10.0, 0.0, 0.0, 1.0

#define ROOFS 						1006, 1032, 1033, 1038, 1053, 1054, 1055, 1061, 1067, 1068, 1088, 1091, 1103, 1128, 1130, 1131
#define OBJECT_ROOF_POS			-10.0, 0.0, 0.0, 1.0

#define WHEEL_MODELS 						1025, 1073, 1074, 1075, 1076, 1077, 1078, 1079, 1080, 1081, 1082, 1083, 1084, 1085, 1096, 1097, 1098
#define OBJECT_WHEELS_POS			0.0, 0.0, 90.0, 1.0

//======= [ ид фракционных Faction ] ==

#define CITY_HALL_CAR 	80
#define LSPD_CAR 	81
#define SFPD_CAR 	82
#define LVPD_CAR 	83

//======= [ Цвета ] ===================


//======= [Цена доната в доллорах ] ==============

new g_DonateRate = 500;

//======= [ Разное ] =============================

#define MAX_HOUSE 						736
#define MAX_BUSINESSES						139
#define MAX_GAS_STATIONS 					16
#define MAX_FACTIONS 						24

#define BE_MIN_HEALTH						0
#define BE_MAX_SPD_VAR 					66 // (60) Максимальная скорость при ограничитель
#define BE_MAX_SPD 						0.395999

#define BANK_DIALOG 						"- Снять со счёта\n- Положить на счёт\n- Получить деньги с аукциона\n- Перевести Рубли на Доллар\n- Пожертвование городу\n- Положить на счёт телефона\n- Положить на счёт дома\n- Положить на счёт бизнеса\n- Положить на счёт автозаправки\n- Забрать деньги за изъятый дом\n- Забрать деньги за изъятый бизнес\n- Забрать деньги за изъятую автозаправку\n- Информация"
#define ATM_DIALOG 					"- Снять со счёта\n- Положить на счёт\n- Получить деньги с аукциона\n- Перевести Рубли на Доллар\n- Пожертвование городу\n- Положить на счёт телефона\n- Информация\n- Отправить объявление"

// ...........................................................//

new g_DoropenTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_DrinkTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_WashroomTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_CarRepairTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_CarRefillTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_CarResprayTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_ReanimationTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_SearchcoopTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_ClearwantedTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_StolenTimer[MAX_PLAYERS] = {-1, ...},//-1
	g_StolenTimerFarm[MAX_PLAYERS] = {-1, ...},//-1
	g_DeathTimer[MAX_PLAYERS] = {-1, ...};//-1

// ...........................................................//
new g_FloodUseD[MAX_PLAYERS];
new g_Death[MAX_PLAYERS];//0
new g_CalledStudio[MAX_PLAYERS];
new g_Mobile[MAX_PLAYERS] = {INVALID_PLAYER_ID, ...};//-1
new g_RequestClass[MAX_PLAYERS];//0
new g_ChangeSkinRegStart[MAX_PLAYERS];//0
new g_ChangeSkinReg[MAX_PLAYERS];//0
new g_DeathCount[MAX_PLAYERS];//0
new g_DeathReason[MAX_PLAYERS];//0
new g_IsAnimating[MAX_PLAYERS];//0
new g_Gateway[MAX_PLAYERS];//0
new g_ChangeSkin[MAX_PLAYERS];//0
new g_BunnyHopTime[MAX_PLAYERS];//0
new g_SkipTicks[MAX_PLAYERS];//0


new g_FloodTickPASS[MAX_PLAYERS];//0
new g_FloodTickMYSQL[MAX_PLAYERS];//0
new g_FloodTd[MAX_PLAYERS][2];
new g_FloodDropPick[MAX_PLAYERS];
new g_FloodEnterExit[MAX_PLAYERS];




new g_LeftSlotId[MAX_PLAYERS];//0
new g_DialogSlot[MAX_PLAYERS];//0
new g_NumberOFSMS[MAX_PLAYERS];//0
new g_NumberList[MAX_PLAYERS];//0
new g_PumpNumber[MAX_PLAYERS];//0
new g_AtmId[MAX_PLAYERS];//0
new g_AdId[MAX_PLAYERS];//0
new g_FloodReport[MAX_PLAYERS];//0
new g_Rentid[MAX_PLAYERS];//0
new g_TheoryErrors[MAX_PLAYERS];//0
new g_FloodTick2[MAX_PLAYERS];
new g_FloodTick3[MAX_PLAYERS];
// new flood_tick45[MAX_PLAYERS];

//дальнобойщики
new g_LoadList[MAX_PLAYERS];
new g_LoadValue[MAX_PLAYERS];
new g_LoadIndex[MAX_PLAYERS];
new g_DealershipPage[MAX_PLAYERS];


new bool:g_ServerAccess = true;

new g_CarryAnim[MAX_PLAYERS];

new g_Targetplayer[MAX_PLAYERS] = {-1, ...}; // прицел на игрока

new g_TicksFlood[MAX_PLAYERS][7];
new g_Tmpweather = 1;
new g_Tmphour, g_Tmpminute, g_Tmpsecond, g_Tmpyear, g_Tmpmonth, g_Tmpday;
new g_Unix, g_UnixHour, g_UnixMin, g_UnixSec;


new g_ArmyZones[3];
new g_ActiveTime[MAX_PLAYERS] = {-1, ...};
new g_Tazer[MAX_PLAYERS];
new bool:g_UseEnter[MAX_PLAYERS];
new g_CallStudio;
new g_StudioOnAir;
new g_NewsMoney;

#define AD_SLOTS 12
const AD_MIN_LENGTH = 10;
const AD_MAX_LENGTH = 60;
enum AdEnum
{
	AdReal,
	Text[AD_MAX_LENGTH + 1],
	Sendername[MAX_PLAYER_NAME],
	SenderPhone
};

new g_Ad[AD_SLOTS][AdEnum];
//======= [ Define MAX_ ] ============

stock PreloadAnimLib(playerid, const animLib[])
{
	ApplyAnimation(playerid, animLib, "null", 0.0, false, false, false, false, 0, SYNC_ALL);
}

new g_PlayerTickCount[MAX_PLAYERS];
new g_AirbreakWait[MAX_PLAYERS]; // unix
//======= [ освобождение ячеек ] ======
new g_Kicktime[MAX_PLAYERS] = {-1, ...};



#include "src/casino/casino_data.inc"


new g_GiverTimers[MAX_PLAYERS] = {-1, ...};
new g_HideObjHands[MAX_PLAYERS] = {-1, ...};
#include "src/inventory/inventory_items.inc"
#include "src/inventory/shop_data.inc"


#include "src/vehicle/vehicle_data.inc"

new g_Shower[MAX_PLAYERS];
new g_Showerbuy[MAX_PLAYERS];

#include "src/player/skins.inc"
//============================ [ NEW] ===========================================

#include "src/faction/faction_data.inc"
#include "src/world/teleport_data.inc"
#include "src/faction/faction_skins.inc"
#include "src/gang/gang_data.inc"


//=[ Глобальные переменные [MAX_PLAYERS]=======
new g_WantedMission[MAX_PLAYERS] = {-1, ...};
new g_PhoneOff[MAX_PLAYERS];
new g_ArmyPass[MAX_PLAYERS][2];
new g_Spectate[MAX_PLAYERS];
new g_SpectateID[MAX_PLAYERS];

#include "src/nav/gps.inc"
#include "src/nav/road.inc"


#define ON_FOOT_DISTANCE 80.0
#define ON_DRIVER_DISTANCE 200.0
#define ON_PASSENGER_DISTANCE 200.0
#define ON_FREEZE_DISTANCE 10.0
#define ON_SURFING_DISTANCE 201.0
#define ON_TELEPORT_DISTANCE 85.0
#define ON_ANIMATION_DISTANCE 150.0
#define ON_FLY_DISTANCE 20000.0

new Float:g_LegalDistance[MAX_PLAYERS] = {Float:ON_FREEZE_DISTANCE, ...};
new Float:g_OldPos[MAX_PLAYERS][3];
new Menu:g_Reconmenu;
//////////////////////////телефон
///////////////////////////

new g_TimerMover = -1;
new g_TimersUnix = -1;
new g_TimerAnticheat = -1;
new g_TimerOnPlayer2[MAX_PLAYERS] = {-1, ...};

new g_ObjectsText[7];
//================лесоруб==============
	new g_JobAreaLumber;
	new g_JobAreaLs;


//================шахта============
	new g_MineInfoArea;
	new g_MineClothesArea;
	new Text3D: g_MetalLabel;

stock const Float:RANDOM_ROTATION[5] = {0.0,32.0,64.0,128.0,256.0};

//============================================================
#include "src/jobs/bus_routes.inc"
#include "src/jobs/jobs_data.inc"

new g_AmmoBargeArea; // зоны
/* enum tatoo_stats
{
	tTextyre[20],
	tInfo[100]
}

static const  tatoo[48][tatoo_stats] =
{
	{"LD_TATT:9rasta",""},
	{"LD_TATT:9homby",""},
	{"LD_TATT:9gun2",""},
	{"LD_TATT:9gun",""},
	{"LD_TATT:9crown",""},
	{"LD_TATT:9bullt",""},
	{"LD_TATT:8westsd",""},
	{"LD_TATT:8santos",""},
	{"LD_TATT:8sa3",""},
	{"LD_TATT:8sa2",""},
	{"LD_TATT:8sa",""},
	{"LD_TATT:8poker",""},
	{"LD_TATT:8gun",""},
	{"LD_TATT:7mary",""},
	{"LD_TATT:7cross3",""},
	{"LD_TATT:7cross2",""},
	{"LD_TATT:7cross",""},
	{"LD_TATT:6crown",""},
	{"LD_TATT:6clown",""},
	{"LD_TATT:6aztec",""},
	{"LD_TATT:6africa",""},
	{"LD_TATT:5gun",""},
	{"LD_TATT:5cross3",""},
	{"LD_TATT:5cross2",""},
	{"LD_TATT:5cross",""},
	{"LD_TATT:4weed",""},
	{"LD_TATT:4spider",""},
	{"LD_TATT:4rip",""},
	{"LD_TATT:12myfac",""},
	{"LD_TATT:12maybr",""},//30
	{"LD_TATT:12dager",""},
	{"LD_TATT:12cross",""},
	{"LD_TATT:12bndit",""},
	{"LD_TATT:12angel",""},
	{"LD_TATT:11jail",""},
	{"LD_TATT:11grove",""},
	{"LD_TATT:11grov3",""},
	{"LD_TATT:11grov2",""},
	{"LD_TATT:11ggift",""},
	{"LD_TATT:11dice2",""},
	{"LD_TATT:11dice",""},
	{"LD_TATT:10weed",""},
	{"LD_TATT:10og",""},
	{"LD_TATT:10ls5",""},
	{"LD_TATT:10ls4",""},
	{"LD_TATT:10ls3",""},
	{"LD_TATT:10ls2",""},
	{"LD_TATT:10ls",""}
}; */

//==============================================================================

// стример зон
#define MAX_AREAS				10000
new g_AreaType[MAX_AREAS];
new g_AreaId[MAX_AREAS];
new g_PlayerAreaID[MAX_PLAYERS]; // хранит ид зоны для подбора предмета

#define D_GUN_AREA_TYPE_1			1 // лежащие предметы
#define D_GUN_AREA_TYPE_2			2 // зоны складов
#define D_GUN_AREA_TYPE_3			3 // зоны пикапов
#define D_GUN_AREA_TYPE_4			4 // зоны заводов места погрузок и разгрузок
#define D_GUN_AREA_TYPE_5			5 // зоны казино
#define D_GUN_AREA_TYPE_6			6 // зоны азс

#define D_GUN_AREA_TYPE_7			7 // зоны входа домов
#define D_GUN_AREA_TYPE_8			8 // зоны вход в бизнес
#define D_GUN_AREA_TYPE_9			9 // зоны выход из бизнеса
#define D_GUN_AREA_TYPE_10			10 // зоны место выгрузки бизнес
#define D_GUN_AREA_TYPE_11			11 // зоны место воспроизведения музыки

#define D_GUN_AREA_TYPE_13			13 // полигоны ферм места посадки
#define D_GUN_AREA_TYPE_14			14 // Растения

#define D_GUN_AREA_TYPE_22			22 // зоны банкоматов
#define D_GUN_AREA_TYPE_23			23 // зоны кнопок ворот
#define D_GUN_AREA_TYPE_24			24 // зоны кнопок ворот АШ

#define D_GUN_AREA_TYPE_25			25 // зоны входа в гараж
#define D_GUN_AREA_TYPE_26			26 // зоны выхода из гаража

#define D_GUN_AREA_TYPE_27			27 // зоны выхода из дома
#define D_GUN_AREA_TYPE_28			28 // зоны банка

#define D_GUN_AREA_TYPE_29			29 // зона душа

#define D_GUN_AREA_TYPE_30			30 // зона выход в дом из гаража
#define D_GUN_AREA_TYPE_31			31 // зона НЕ ИСПОЛЬЗУЕТСЯ
#define D_GUN_AREA_TYPE_32			32 // зона дома

#define D_GUN_AREA_TYPE_33			33 // зона бизнеса
#define D_GUN_AREA_TYPE_34			34 // зона гаража в доме

#define D_GUN_AREA_TYPE_35			35 // Нефтезавод
#define D_GUN_AREA_TYPE_36			36 // Продуктовый завод
#define D_GUN_AREA_TYPE_37			37 // Склад древесины
#define D_GUN_AREA_TYPE_38			38 // Склад метала
#define D_GUN_AREA_TYPE_39			39 // Склад оружия
#define D_GUN_AREA_TYPE_40			40 // Шахта
#define D_GUN_AREA_TYPE_41			41 // Лесопилка
#define D_GUN_AREA_TYPE_42			42 // Доки СФ
#define D_GUN_AREA_TYPE_43			43 // Магазин оружия + +

#define D_GUN_AREA_TYPE_45			45 // Магазин транспорта лоурайдер 8 | V2
#define D_GUN_AREA_TYPE_44			44 // Магазин транспорта легковой 0 | V2
#define D_GUN_AREA_TYPE_46			46 // Магазин транспорта спортивное авто 3 | V3
#define D_GUN_AREA_TYPE_47			47 // Магазин транспорта байк 14 | V4
#define D_GUN_AREA_TYPE_53			53 // Магазин транспорта многоместный легковой транспорт 5 | V7
#define D_GUN_AREA_TYPE_54			54 // Магазин транспорта кабриолеты 12 | V6
#define D_GUN_AREA_TYPE_55			55 // Магазин транспорта внедорожник 1 | V5

#define D_GUN_AREA_TYPE_48			48 // Казино 14 15 16 + +
#define D_GUN_AREA_TYPE_49			49 // Бинко + +
#define D_GUN_AREA_TYPE_50			50 // Виктим +
#define D_GUN_AREA_TYPE_51			51 // Притон
#define D_GUN_AREA_TYPE_52			52 // Гос склад
#define D_GUN_AREA_TYPE_64			64 // Чр склад
#define D_GUN_AREA_TYPE_65			65 // зона загрузки тс на улице


#define D_GUN_AREA_TYPE_56			56 // undegraund
#define D_GUN_AREA_TYPE_57			57 // DS

#define D_GUN_AREA_TYPE_59			59 // зона аэропорта покупка ангара


#define D_GUN_AREA_TYPE_61			61 // зона доков ЛС
#define D_GUN_AREA_TYPE_62			62 // зона доков СФ
#define D_GUN_AREA_TYPE_63			63 // зона доков ЛВ



#define D_GUN_AREA_TYPE_58			58 // ls mini
#define D_GUN_AREA_TYPE_60			60 // ls big

#define D_GUN_AREA_TYPE_66			66 // sf mini
#define D_GUN_AREA_TYPE_67			67 // sf big

#define D_GUN_AREA_TYPE_68			68 // lv mini
#define D_GUN_AREA_TYPE_69			69 // lv big

#define D_GUN_AREA_TYPE_70			70 // ls heli
#define D_GUN_AREA_TYPE_71			71 // sf heli
#define D_GUN_AREA_TYPE_72			72 // lv heli

//==============================================================================

new Iterator:g_OnPlayersStream[MAX_PLAYERS]<MAX_PLAYERS>;

//==============================================================================

#define MAX_DGUNS               10000
new g_DGunCount = 0;

new g_DGunId[MAX_DGUNS];
new g_DGunOwnerId[MAX_DGUNS];// ид игрока если дропнул
new g_DGunNumberId[MAX_DGUNS];// номер телефона игрока
new g_DGunObjectId[MAX_DGUNS];
new g_DGunObjectId2[MAX_DGUNS];
new g_DGunItemId[MAX_DGUNS];
new g_DGunAmmo[MAX_DGUNS];
new g_DGunType[MAX_DGUNS];
new Float:g_DGunCoords[MAX_DGUNS][4];
//0 - обычные предметы
//1 - бумбокс не играет
//2 - растения с ростом
//3 - бумбокс играет
new g_DGunExpireTime[MAX_DGUNS];
//доп переменная для роста растения g_DGunType = 2
// new DGun_Station_Type[MAX_DGUNS];// название станции g_station
// new DGun_Station[MAX_DGUNS];//


//==============================================================================
new g_BoomboxID[MAX_PLAYERS]; // 0
new g_AudioStream[MAX_PLAYERS]; // 0
//==============================================================================

////////завод/////////////////////////
	new g_FactoryArea, g_ArmsFactoryArea;


/////////////////////////////////////

	
//======[ Пикапы ]=============================
	new g_ArmyMaterialPickup[9];
//=================================================

//152 текстдрава = {{1, 2, 3, 4, 5}, ...}; 
new Text:g_Textdrawsite;

new PlayerText:g_GuiInfobox[MAX_PLAYERS][3]; //инфобокс. 1
new PlayerText:g_GuiAdminmenu[MAX_PLAYERS]; // админ панель 1
new PlayerText:g_GuiLoadmenu[MAX_PLAYERS][12];//покупка продажа в АЗС загрузка выгрузка.

////////////////////////////////////
enum noclipenum
{
	cameramode,
	flyobject,
	oldLeftRight,
	oldUpDown,
	lastmove,
	Float:accelmul
}
new g_Noclipdata[MAX_PLAYERS][noclipenum];
new bool:g_IsCreating[MAX_PLAYERS] = {false, ...};
new bool:g_IsCamMoving[MAX_PLAYERS] = {false, ...};
new g_MoveSpeed[MAX_PLAYERS] = {100, ...};
////////////////////////////////////


///////////////////////////////////////
new bool:g_Ooc = false;

//======= [ переменные ( new ) ] ======
new bool:g_HasAccess[MAX_PLAYERS];

////////////////////////////////////////////////Скины///////////////////////////////////////////

new g_Levelexp = 4;
new g_Antidm[MAX_PLAYERS];

main()
{
	AntiDeAMX();
	
	g_Unix = gettime(g_Tmphour, g_Tmpminute, g_Tmpsecond);
	getdate(g_Tmpyear,g_Tmpmonth,g_Tmpday);
	
	print("\n----------------------------------");
	printf("  RAKNET by James_Braga 2012-%d\n",g_Tmpyear);
	printf("  RAC   by James_Braga 2013-%d\n",g_Tmpyear);
	print("----------------------------------\n");
	print("  Wake up, Neo..\n");
	
	#include "src/maps/raknet_map.inc"
	#include "src/maps/map_MagazinRN.inc"
	#include "src/maps/map_Airo.inc"
	#include "src/maps/map_Biker1RN.inc"
	#include "src/maps/map_Biker2RN.inc"

	
	return 1;
}

//======= [ Информация игрока ] =======
enum PlayerEnum
{
	pID,
	pName[MAX_PLAYER_NAME],
	pass_hash[33],
	pass_salt[6],
	pass_bcrypt[BCRYPT_HASH_LENGTH],
	pAdminLevel,
	pRace,
	pItalian,
	pSpanish,
	pJapanese,
	pRussian,
	pGerman,
	pCarLic,
	pPanelCode,
	pQuestStage,
	pEmail[64],
	pLevel,
	pExp,
	pGunShoot[6],
	pGunSkill[6],
	pReg,
	pSkin,
	pSkinWear,
	WEAPON:PlayerWeapon_R,
	PlayerWeaponAmmo_R,
	pWeaponWipe,
	pNewsChat,
	pFactionChat,
	pAdminChat,
	pOOCChat,
	pLeader,
	pMember,
	pRank,
	pJob,
	pJobCash,
	pHouse1,
	pBiz2,
	pSex,
	pRCash,
	pFDuty,
	pBank,
	pHygiene,
	pEat,
	pDrink,
	pOnline,
	pMuteTime,
	pDonateMoney,
	pDonate_Rank,
	pMobile,
	pPhoneNumber,
	Float:pHealth,
	Float:pArmour,
	pWarns,
	pBiz,
	pClock,
	pJailedTime,
	pWantedPoints,
	pJailPlace,
	pAntiAttack,
	pCuffed,
	pRope,
	pSellMessage[3],
	pWarnsNumeric,
	pAFK,
	pDrugUse,
	pWithdrawal,
	pHealthUse,
	pUnDrugUse,
	pPLAYER_CAR,
	pIP[16],
	pAttach[MAX_PLAYER_ATTACHED_OBJECTS],
	pAuthCode[11],
	pServerCode[11],
	pCode[11],
	pLast_IP[17],
	pClientV[10],
	pKicked,
	pInterior,
	pVirtualWorld,
	pLoginDate,
	pTotalDate,
	pHangar,
	pRefer[MAX_PLAYER_NAME],
	pRefer_ID,
	pLastLoginOnServer,
	pLogin_Level
	// 0 - дигл
	// 1 - мп5
	// 2 - шотган
	// 3 - м4-ак47 255,255,255,255
	// 4 - броня
	// 5 -  +7
	// 6 - броня
	// 7 - 18634 - кирка шахтёра / 341 - бензопила лесоруба
	// 8 - 19418 - наручники
	// 9 - 330 - телефон
};

new g_PlayerInfo[MAX_PLAYERS][PlayerEnum];
#include "src/chat/language_data.inc"
#include "src/house/house_data.inc"
#include "src/business/business_data.inc"


// Эти модули читают g_PlayerInfo и g_VehicleInfo, поэтому подключены после них.
#include "src/core/chat.inc"
#include "src/core/admin.inc"
#include "src/core/dialog.inc"
#include "src/core/callbacks.inc"
#include "src/core/kick.inc"
#include "src/player/auth.inc"
#include "src/admin/anticheat.inc"


/* static const GetCopFrac[24] = {
	
	0,
	0,//мерия лс
	0,//мерия сф
	0,//мерия лв
	1,//пд лс
	1,//пд сф
	1,//пд лв
	1,//больница лс
	1,//больница сф
	1,/ база Авианосец
	1,// база Зона 51
	1,//ФБР
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	0,
	1,//SA NEWS
}; */


stock const LEGAL_MODS[48][22] = {
	{400, 1024,1021,1020,1019,1018,1013,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{401, 1145,1144,1143,1142,1020,1019,1017,1013,1007,1006,1005,1004,1003,1001,0000,0000,0000,0000},
	{404, 1021,1020,1019,1017,1016,1013,1007,1002,1000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{405, 1023,1021,1020,1019,1018,1014,1001,1000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{410, 1024,1023,1021,1020,1019,1017,1013,1007,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000},
	{415, 1023,1019,1018,1017,1007,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{418, 1021,1020,1016,1006,1002,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{420, 1021,1019,1005,1004,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{421, 1023,1021,1020,1019,1018,1016,1014,1000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{422, 1021,1020,1019,1017,1013,1007,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{426, 1021,1019,1006,1005,1004,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{436, 1022,1021,1020,1019,1017,1013,1007,1006,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000},
	{439, 1145,1144,1143,1142,1023,1017,1013,1007,1003,1001,0000,0000,0000,0000,0000,0000,0000,0000},
	{477, 1021,1020,1019,1018,1017,1007,1006,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{478, 1024,1022,1021,1020,1013,1012,1005,1004,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{489, 1024,1020,1019,1018,1016,1013,1006,1005,1004,1002,1000,0000,0000,0000,0000,0000,0000,0000},
	{491, 1145,1144,1143,1142,1023,1021,1020,1019,1018,1017,1014,1007,1003,0000,0000,0000,0000,0000},
	{492, 1016,1006,1005,1004,1000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{496, 1143,1142,1023,1020,1019,1017,1011,1007,1006,1003,1002,1001,0000,0000,0000,0000,0000,0000},
	{500, 1024,1021,1020,1019,1013,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{516, 1021,1020,1019,1018,1017,1016,1015,1007,1004,1002,1000,0000,0000,0000,0000,0000,0000,0000},
	{517, 1145,1144,1143,1142,1023,1020,1019,1018,1017,1016,1007,1003,1002,0000,0000,0000,0000,0000},
	{518, 1145,1144,1143,1142,1023,1020,1018,1017,1013,1007,1006,1005,1003,1001,0000,0000,0000,0000},
	{527, 1021,1020,1018,1017,1015,1014,1007,1001,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{529, 1023,1020,1019,1018,1017,1012,1011,1007,1006,1003,1001,0000,0000,0000,0000,0000,0000,0000},
	{534, 1185,1180,1179,1178,1127,1126,1125,1124,1123,1122,1106,1101,1100,0000,0000,0000,0000,0000},
	{535, 1121,1120,1119,1118,1117,1116,1115,1114,1113,1110,1109,0000,0000,0000,0000,0000,0000,0000},
	{536, 1184,1183,1182,1181,1128,1108,1107,1105,1104,1103,0000,0000,0000,0000,0000,0000,0000,0000},
	{540, 1145,1144,1143,1142,1024,1023,1020,1019,1018,1017,1007,1006,1004,1001,0000,0000,0000,0000},
	{542, 1145,1144,1021,1020,1019,1018,1015,1014,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{546, 1145,1144,1143,1142,1024,1023,1019,1018,1017,1007,1006,1004,1002,1001,0000,0000,0000,0000},
	{547, 1143,1142,1021,1020,1019,1018,1016,1003,1000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{549, 1145,1144,1143,1142,1023,1020,1019,1018,1017,1012,1011,1007,1003,1001,0000,0000,0000,0000},
	{550, 1145,1144,1143,1142,1023,1020,1019,1018,1006,1005,1004,1003,1001,0000,0000,0000,0000,0000},
	{551, 1023,1021,1020,1019,1018,1016,1006,1005,1003,1002,0000,0000,0000,0000,0000,0000,0000,0000},
	{558, 1168,1167,1166,1165,1164,1163,1095,1094,1093,1092,1091,1090,1089,1088,0000,0000,0000,0000},
	{559, 1173,1162,1161,1160,1159,1158,1072,1071,1070,1069,1068,1067,1066,1065,0000,0000,0000,0000},
	{560, 1170,1169,1141,1140,1139,1138,1033,1032,1031,1030,1029,1028,1027,1026,0000,0000,0000,0000},
	{561, 1157,1156,1155,1154,1064,1063,1062,1061,1060,1059,1058,1057,1056,1055,1031,1030,1027,1026},
	{562, 1172,1171,1149,1148,1147,1146,1041,1040,1039,1038,1037,1036,1035,1034,0000,0000,0000,0000},
	{565, 1153,1152,1151,1150,1054,1053,1052,1051,1050,1049,1048,1047,1046,1045,0000,0000,0000,0000},
	{567, 1189,1188,1187,1186,1133,1132,1131,1130,1129,1102,0000,0000,0000,0000,0000,0000,0000,0000},
	{575, 1177,1176,1175,1174,1099,1044,1043,1042,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{576, 1193,1192,1191,1190,1137,1136,1135,1134,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{580, 1023,1020,1018,1017,1007,1006,1001,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{589, 1145,1144,1024,1020,1018,1017,1016,1013,1007,1006,1005,1004,1000,0000,0000,0000,0000,0000},
	{600, 1022,1020,1018,1017,1013,1007,1006,1005,1004,0000,0000,0000,0000,0000,0000,0000,0000,0000},
	{603, 1145,1144,1143,1142,1024,1023,1020,1019,1018,1017,1007,1006,1001,0000,0000,0000,0000,0000}
};

new g_RubberAmmo[MAX_PLAYERS];

new g_MessageTimer[MAX_PLAYERS] = {-1, ...};
new g_ChatAnim[MAX_PLAYERS] = {-1, ...};
new g_OldIndex[MAX_PLAYERS]; // индекс анимаций
new Menu:g_HomelessMenu;

/* ======================================= СТАТИКИ STATIC ======================================= */


//=====//=====//=====//=====//=====

new Float:g_ZonesPoints1[28] = {
	-591.0,
	-1287.0,
	-517.0,
	-1287.0,
	-465.0,
	-1287.0,
	-438.0,
	-1279.0,
	-341.0,
	-1262.0,
	-353.0,
	-1322.0,
	-370.0,
	-1381.0,
	-400.0,
	-1402.0,
	-503.0,
	-1413.0,
	-528.0,
	-1423.0,
	-553.0,
	-1441.0,
	-595.0,
	-1411.0,
	-594.0,
	-1338.0,
	-591.0,
	-1287.0
};

new Float:g_ZonesPoints2[22] = {
	-328.0,
	-1311.0,
	-210.0,
	-1307.0,
	-162.0,
	-1296.0,
	-164.0,
	-1330.0,
	-163.0,
	-1389.0,
	-158.0,
	-1417.0,
	-225.0,
	-1428.0,
	-306.0,
	-1435.0,
	-336.0,
	-1435.0,
	-326.0,
	-1345.0,
	-328.0,
	-1311.0
};

//=====//=====//=====//=====//=====



//=====//=====//=====//=====//=====

new Float:g_ZonesPoints3[22] = {
	736.0,
	-242.0,
	759.0,
	-222.0,
	855.0,
	-221.0,
	853.0,
	-257.0,
	900.0,
	-298.0,
	1001.0,
	-280.0,
	1003.0,
	-395.0,
	904.0,
	-368.0,
	777.0,
	-274.0,
	738.0,
	-264.0,
	736.0,
	-242.0
};

new Float:g_ZonesPoints4[12] = {
	774.0,
	-290.0,
	775.0,
	-443.0,
	1004.0,
	-445.0,
	1002.0,
	-410.0,
	906.0,
	-386.0,
	774.0,
	-290.0
};

//=====//=====//=====//=====//=====



//=====//=====//=====//=====//=====

new Float:g_ZonesPoints5[10] = {
	1915.0,
	247.0,
	2004.0,
	237.0,
	2001.0,
	169.0,
	1907.0,
	190.0,
	1915.0,
	247.0
};

//=====//=====//=====//=====//=====



//=====//=====//=====//=====//=====

new Float:g_ZonesPoints6[14] = {
	-203.0,
	179.0,
	-179.0,
	178.0,
	-99.0,
	152.0,
	-118.0,
	93.0,
	-191.0,
	120.0,
	-219.0,
	141.0,
	-203.0,
	179.0
};

new Float:g_ZonesPoints7[20] = {
	-230.0,
	105.0,
	-158.0,
	78.0,
	-123.0,
	61.0,
	-178.0,
	-84.0,
	-212.0,
	-87.0,
	-267.0,
	-67.0,
	-279.0,
	-51.0,
	-278.0,
	-32.0,
	-258.0,
	41.0,
	-230.0,
	105.0
};

//=====//=====//=====//=====//=====




//=====//=====//=====//=====//=====
new Float:g_ZonesPoints8[14] = {
	18.0,
	69.0,
	40.0,
	63.0,
	82.0,
	27.0,
	71.0,
	-49.0,
	21.0,
	9.0,
	5.0,
	38.0,
	18.0,
	69.0
};

new Float:g_ZonesPoints9[16] = {
	-12.0,
	6.0,
	32.0,
	-47.0,
	56.0,
	-95.0,
	44.0,
	-115.0,
	26.0,
	-121.0,
	-50.0,
	-109.0,
	-34.0,
	-49.0,
	-12.0,
	6.0
};
//=====//=====//=====//=====//=====



//=====//=====//=====//=====//=====
new Float:g_ZonesPoints10[12] = {
	-1198.0,
	-927.0,
	-1166.0,
	-909.0,
	-1004.0,
	-911.0,
	-1003.0,
	-1061.0,
	-1200.0,
	-1064.0,
	-1198.0,
	-927.0
};
//=====//=====//=====//=====//=====
stock const MONTH_NAMES[12][] =
{
	"January",
	"February",
	"March",
	"April",
	"May",
	"June",
	"July",
	"August",
	"September",
	"October",
	"November",
	"December"
};

/* ======================================= СТАТИКИ STATIC КОНЕЦ ======================================= */












/* ======================================= СТОКИ STOCK ======================================= */

stock validcode(const code[]) // работает
{
	new len = strlen(code);
	if(len < 5 || len > 11)return 0;
	return 1;
}

stock validbizname(const bizname[])
{
	new len = strlen(bizname);
	if(len < 5 || len > 20)return 0;
	for(new i; i < len;	i++)
	{
		if ((bizname[i] >= 0x30 && bizname[i] <= 0x39) 				// 0 - 9 
		|| (bizname[i] >= 0x41 && bizname[i] <= 0x5A)  				// A - Z
		|| (bizname[i] >= 0x61 && bizname[i] <= 0x7A)				// a - z
		|| (bizname[i] >= 0xc0 && bizname[i] <= 0xdf)  				// А - Я
		|| (bizname[i] >= 0xe0 && bizname[i] <= 0xff)) continue;	// а - я
		else return 0;
	}
	return 1;
}

stock validreason(const reason[])
{
	new len = strlen(reason);
	if(len < 1 || len >= 30)return 0;
	for(new i; i < len; i++)
	{
		if ((reason[i] >= 0x30 && reason[i] <= 0x39) 				// 0 - 9 
		|| (reason[i] >= 0x41 && reason[i] <= 0x5A)  				// A - Z
		|| (reason[i] >= 0x61 && reason[i] <= 0x7A)				// a - z
		|| (reason[i] >= 0xc0 && reason[i] <= 0xdf)  				// А - Я
		|| (reason[i] >= 0xe0 && reason[i] <= 0xff)) continue;	// а - я
		else return 0;
	}
	return 1;
}

stock validname(const name[])
{
	new len = strlen(name), p1, p2;
	if(len < 6 || len > 24)return 0;
	for(new i; i < len; i++)
	{
		if(name[i] >= 0x61 && name[i] <= 0x7A) continue;		// a - z
		else if(name[i] >= 0x41 && name[i] <= 0x5A) p1 ++;		// A - Z
		else if(name[i] == 0x5f) p2 ++;							// _
		else return 0;
	}
	if(p1 < 2 && p1 > 3) return 0;
	else if(p2 != 1) return 0;
	return 1;
}

stock validmail(const mail[]) 
{
	new len = strlen(mail), p1;
	if(len < 10 || len > 64)return 0;
	for(new i; i < len; i++)
	{
		if((mail[i] >= 0x30 && mail[i] <= 0x39) 				// 0 - 9
		|| (mail[i] >= 0x41 && mail[i] <= 0x5A)					// A - Z
		|| (mail[i] >= 0x61 && mail[i] <= 0x7A)) continue;		// a - z
		else if(mail[i] == 0x2e) continue;						// .
		else if(mail[i] == 0x2d) continue;						// -
		else if(mail[i] == 0x5f) continue;						// _
		else if(mail[i] == 0x40) p1++; 							// @
		else return 0;
	}
	if(p1 != 1) return 0;
	return 1;
}

// стамит виртуальный мир для игрока | set player virtual world

stock SetPlayerVirtualWorld_R(playerid,virtid)
{
	g_PlayerInfo[playerid][pVirtualWorld] = virtid;
	SetPlayerVirtualWorld(playerid,virtid);
}
// стамит интерьер для игрока | set player interior world

stock SetPlayerInterior_R(playerid,intid)
{
	g_PlayerInfo[playerid][pInterior] = intid;
	SetPlayerInterior(playerid,intid);
}

new g_MonthTimes[12][4] =
{
	{ 31, 31, 2678400, 2678400 },
	{ 28, 29, 2419200, 2505600 },
	{ 31, 31, 2678400, 2678400 },
	{ 30, 30, 2592000, 2592000 },
	{ 31, 31, 2678400, 2678400 },
	{ 30, 30, 2592000, 2592000 },
	{ 31, 31, 2678400, 2678400 },
	{ 31, 31, 2678400, 2678400 },
	{ 30, 30, 2592000, 2592000 },
	{ 31, 31, 2678400, 2678400 },
	{ 30, 30, 2592000, 2592000 },
	{ 31, 31, 2678400, 2678400 }
};

stock IsLeapYear(year)
{
	if(year % 4 == 0) return 1;
	else return 0;
}

stock DateToTimestamp(date_1,date_2,date_3)
{
	// datesd[0] = day           datesd[1] = month                 datesd[2] = year
	new total = 0, tmp = 0;
	total += date_1 * 86400;
	if(date_2 == 2 && date_1 < 29) tmp = ((date_3 - 1968) / 4 - 2);
	else tmp = ((date_3 - 1968) / 4 - 1);
	total += tmp * 31622400;
	total += (date_3 - 1970 - tmp) * 31536000;
	for(new i = 1; i < date_2; i ++) total += g_MonthTimes[i][0 + IsLeapYear(date_3)] * 86400;
	return total;
}

// "hh:mm dd/mm/yyyy" in Moscow time (UTC+3), the same as on the sites. The game year is 20 less.
stock timestamp_to_date(unix_timestamp = 0)
{
	unix_timestamp += 3 * 3600;

	new day = unix_timestamp / 86400, seconds = unix_timestamp % 86400, year = 1970, month;
	new monthDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	for (new yearDays = 365; day >= yearDays; yearDays = (year % 4 == 0) ? 366 : 365)
	{
		day -= yearDays;
		year++;
	}
	if (year % 4 == 0) monthDays[1] = 29;
	while (day >= monthDays[month]) day -= monthDays[month++];

	new string[50];
	format(string, sizeof(string), "%02d:%02d %02d/%02d/%i", seconds / 3600, seconds % 3600 / 60, day + 1, month + 1, year - 20);
	return string;
}

stock IsAAntidm(playerid)
{
    if(IsPlayerInRangeOfPoint(playerid, 50.0, 1742.3113, -1860.0815, 13.5792)||IsPlayerInRangeOfPoint(playerid, 50.0, 363.8544, 173.7916, 1008.3828)
    ||IsPlayerInRangeOfPoint(playerid, 50.0, -2046.4825, -99.3675, 35.1641)||IsPlayerInRangeOfPoint(playerid, 50.0, -2029.9064, -116.8924, 1035.1719)
    ||IsPlayerInRangeOfPoint(playerid, 50.0, 867.2978, -1221.7556, 16.9766)||IsPlayerInRangeOfPoint(playerid, 50.0, 648.6601, 851.5388, 2982.9866)
    ||IsPlayerInRangeOfPoint(playerid, 50.0, -513.7723, -124.6902, 67.4512)||IsPlayerInRangeOfPoint(playerid, 60.0, 1385.3551, -64.0203, 1617.5299)){return 1;}
    return 0;
}

// The place where the admin comes back after watching. /mark has its own one.
stock ApplyAnimation_R(playerid, const animlib[], const animname[], Float:fDelta, loop, lockx, locky, freeze, time, forcesync = 1)
{
	if(!IsPlayerInAnyVehicle(playerid) && (g_PlayerInfo[playerid][pCuffed] == 0 && g_PlayerInfo[playerid][pRope] == 0))
	{
		ApplyAnimation(playerid, animlib, animname, fDelta, bool:loop, bool:lockx, bool:locky, bool:freeze, time, FORCE_SYNC:forcesync);
	}
	return 1;
}

stock SetPlayerSpecialAction_R(playerid,SPECIAL_ACTION:actionid)
{
	if(actionid == SPECIAL_ACTION_NONE)SetPlayerSpecialAction(playerid,SPECIAL_ACTION_NONE);
	else if(actionid == SPECIAL_ACTION_STOPUSECELLPHONE)SetPlayerSpecialAction(playerid,actionid);
	else if(!IsPlayerInAnyVehicle(playerid))SetPlayerSpecialAction(playerid,actionid);
	return 1;
}

stock IsPlayerInSquare(playerid,Float:min_x,Float:min_y,Float:max_x,Float:max_y)
{
	if((g_OldPos[playerid][0] <= max_x && g_OldPos[playerid][0] >= min_x) && (g_OldPos[playerid][1] <= max_y && g_OldPos[playerid][1] >= min_y)) return 1;
 	return 0;
}

stock LoadMySQL()
{
	// ===== // ===== // ===== // ===== // ===== // =====	
	mysql_tquery(g_SQL, "DELETE FROM `inventar`", "", "");
	new string2[650];
	for(new s = 0; s < sizeof(ITEM_INFO); s++)
	{
		mysql_format(g_SQL, string2,sizeof(string2),"INSERT INTO `inventar` (`id`,`realobjekt`,`nameobjekt`,`descriptionobjekt`,`typeer`) VALUES (%i,%i,'%e','%e',%i)",
		ITEM_INFO[s][canUse],
		ITEM_INFO[s][Objectid],
		ITEM_NAMES[s][itemName],
		ITEM_NAMES[s][itemDescription],
		ITEM_INFO[s][type_used]);
		mysql_tquery(g_SQL,string2, "", "");
	}
	// ===== // ===== // ===== // ===== // ===== // =====
	
	print("===================[НАЧАЛАСЬ ЗАГРУЗКА С БАЗЫ ДАННЫХ]===================");
	mysql_tquery(g_SQL, "SELECT * FROM urban_structure", "LoadStructure","");

	mysql_tquery(g_SQL, "SELECT * FROM frac_info", "LoadFactions","");//

	mysql_tquery(g_SQL, "SELECT * FROM gangzone", "LoadGangZone","");//

	mysql_tquery(g_SQL, "SELECT * FROM vehicles", "LoadVeh","");//

	mysql_tquery(g_SQL, "SELECT * FROM vehicles_frac", "LoadVeh2","");//

	mysql_tquery(g_SQL, "UPDATE members SET Online=0", "", "");
	return 1;
}

stock SetPlayerSkills(playerid)
{
    SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, g_PlayerInfo[playerid][pGunSkill][0]*10);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, g_PlayerInfo[playerid][pGunSkill][1]*10);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, g_PlayerInfo[playerid][pGunSkill][2]*10);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, g_PlayerInfo[playerid][pGunSkill][3]*10);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, g_PlayerInfo[playerid][pGunSkill][4]*10);
    SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, g_PlayerInfo[playerid][pGunSkill][5]*10);
	
	SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 0);
	return 1;
}

stock NoKey(playerid)
{
	Animation_Stop(playerid);
	SetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);
	return 1;
}

stock AntiBunnyHop(playerid)
{
	if(g_BunnyHopTime[playerid] > g_Unix)return 1;
	else if(!IsPlayerInAnyVehicle(playerid))
	{
		ApplyAnimation_R(playerid,"PED","getup_front",4.0,0,0,0,0,0,1);
		g_BunnyHopTime[playerid] = g_Unix+1;
	}
	return 1;
}

stock BadFloat(Float:x)
{
    if(x >= 10.0 || x <= -10.0)return 1;
    return 0;
}

stock replaceString(const str[], const findText[], const replacestr[])
{
	new nameText[MAX_PLAYER_NAME];
	strmid(nameText, str, 0, strlen(str));
	new start = strfind(nameText, findText, true);
	while(start != -1)
	{
		new end = start + strlen(findText);
		strdel(nameText, start, end);
		strins(nameText, replacestr, start);
		start = strfind(nameText, findText, true);
	}
	return nameText;
}

stock tolowerR(const str[])
{
	new lowerText[32];
	for(new i = 0; i < strlen(str); i++) format(lowerText, sizeof(lowerText), "%s%c", lowerText, tolower(str[i]));
	return lowerText;
}

// Игрок targetid виден игроку playerid и находится не дальше radi метров от него.
stock ProxDetectorS( Float:radius,  playerid,  targetid)
{
	if(playerid == targetid) return 1;
	if(!IsPlayerStreamedIn(playerid,targetid)) return 0;

	new Float:x, Float:y, Float:z;
	GetPlayerPos(targetid, x, y, z);
	return IsPlayerInRangeOfPoint(playerid, radius, x, y, z);
}

stock GetPlayerID_NAME(const string[])
{
	foreach(new i: Player)
	{
		if(!strcmp(g_PlayerInfo[i][pName], string, false, MAX_PLAYER_NAME))return i;
	}
	return INVALID_PLAYER_ID;
}

stock GetPlayerID_MID(accountId)
{
	foreach(new i: Player)
	{
		if(g_PlayerInfo[i][pID] == accountId)return i;
	}
	return INVALID_PLAYER_ID;
}

stock IsPlayerInCubeArea(playerid, Float:minx, Float:maxx, Float:miny, Float:maxy, Float:minz, Float:maxz)
{
	if (g_OldPos[playerid][0] > minx && g_OldPos[playerid][0] < maxx && g_OldPos[playerid][1] > miny && g_OldPos[playerid][1] < maxy && g_OldPos[playerid][2] > minz && g_OldPos[playerid][2] < maxz) return 1;
	return 0;
}

stock SetPlayerAttachedObject_R(playerid, index, modelid, bone, Float:fOffsetX = 0.0, Float:fOffsetY = 0.0, Float:fOffsetZ = 0.0, Float:fRotX = 0.0, Float:fRotY = 0.0, Float:fRotZ = 0.0, Float:fScaleX = 1.0, Float:fScaleY = 1.0, Float:fScaleZ = 1.0, materialcolor1 = 0, materialcolor2 = 0)
{
	if(IsPlayerAttachedObjectSlotUsed(playerid, index))RemovePlayerAttachedObject(playerid, index);
	if(SetPlayerAttachedObject(playerid, index, modelid, bone, fOffsetX, fOffsetY, fOffsetZ, fRotX, fRotY, fRotZ, fScaleX, fScaleY, fScaleZ, materialcolor1, materialcolor2))
	{
		g_PlayerInfo[playerid][pAttach][index] = modelid;
	}
	return 1;
}

stock RemovePlayerAttachedObject_R(playerid, index)
{
	g_PlayerInfo[playerid][pAttach][index] = 0;
	if(IsPlayerAttachedObjectSlotUsed(playerid, index))RemovePlayerAttachedObject(playerid, index);
	return 1;
}

stock SetPlayerHealth_R(playerid, Float:H)//устанавливаем жизни
{
	g_PlayerInfo[playerid][pHealth] = H;
	if(g_PlayerInfo[playerid][pJobCash] <= 1000)
	{
		if(g_PlayerInfo[playerid][pHealth] > 100.0) g_PlayerInfo[playerid][pHealth] = 100.0;
	}
	else if(g_PlayerInfo[playerid][pJobCash] > 1000 && g_PlayerInfo[playerid][pJobCash] <= 2000)
	{
		if(g_PlayerInfo[playerid][pHealth] > 120.0) g_PlayerInfo[playerid][pHealth] = 120.0;
	}
	else if(g_PlayerInfo[playerid][pJobCash] > 2000 && g_PlayerInfo[playerid][pJobCash] <= 3000)
	{
		if(g_PlayerInfo[playerid][pHealth] > 140.0) g_PlayerInfo[playerid][pHealth] = 140.0;
	}
	else if(g_PlayerInfo[playerid][pJobCash] > 3000)
	{
		if(g_PlayerInfo[playerid][pHealth] > 160.0) g_PlayerInfo[playerid][pHealth] = 160.0;
	}
	SetPlayerHealth(playerid, g_PlayerInfo[playerid][pHealth]);
	return 1;
}

stock SetPlayerArmour_R(playerid, Float: A)//устанавливаем броню
{
	g_PlayerInfo[playerid][pArmour] = A;
	if(g_PlayerInfo[playerid][pArmour] > 100.0) g_PlayerInfo[playerid][pArmour] = 100.0;
	SetPlayerArmour(playerid, g_PlayerInfo[playerid][pArmour]);
	return 1;
}

// number: 0 - freeze, 1 - release, 2 - release after a teleport, 3 - freeze without the place for the anticheat
stock TogglePlayerControllable_R(playerid, number)
{
	switch(number)
	{
		case 0:
		{
			TogglePlayerControllable(playerid, false);
			GetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
			switch(GetPlayerState(playerid)) // out of the vehicle
			{
				case PLAYER_STATE_DRIVER, PLAYER_STATE_PASSENGER: SetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2] + 2);
			}
			g_LegalDistance[playerid] = ON_FREEZE_DISTANCE;
		}
		case 1:
		{
			GetPlayerPos(playerid, g_OldPos[playerid][0], g_OldPos[playerid][1], g_OldPos[playerid][2]);
			g_LegalDistance[playerid] = ON_FOOT_DISTANCE;
			TogglePlayerControllable(playerid, true);
		}
		case 2:
		{
			g_LegalDistance[playerid] = ON_TELEPORT_DISTANCE;
			TogglePlayerControllable(playerid, true);
		}
		case 3: TogglePlayerControllable(playerid, false);
	}
	return 1;
}

stock SetPlayerPos_R(playerid, Float:x, Float:y, Float:z)
{
	new const bool:frozen = (g_LegalDistance[playerid] == ON_FREEZE_DISTANCE);
	g_AirbreakWait[playerid] = g_Unix + 5;
	g_OldPos[playerid][0] = x;
	g_OldPos[playerid][1] = y;
	g_OldPos[playerid][2] = z;

	if(frozen) TogglePlayerControllable(playerid, true); // a frozen player is released for the teleport
	else g_LegalDistance[playerid] = ON_TELEPORT_DISTANCE;
	SetPlayerPos(playerid, x, y, z);
	if(frozen) TogglePlayerControllable(playerid, false);

	if(g_Shower[playerid] == 1) HidePlayerInventory(playerid);
	else if(g_Showerbuy[playerid] == 1) HidePlayerBuy(playerid);
	return 1;
}

// Animations that move the player quickly: a longer distance from the last known point is allowed.
static stock bool:IsFastMoveAnimation(anim)
{
	switch (anim)
	{
		case 958, 959, 961 .. 963, 965, 971, 976, 978, 1130, 1134: return true;
	}
	return false;
}

// Запоминает, где игроки были: по этой точке ставится камера при смерти и сохраняется место выхода.
// Читы ищет rakcheat, наказания в src/admin/anticheat.inc.
stock RAC()
{
	foreach(new i: Player)
	{
		if(!g_PlayerInfo[i][pOnline] || g_Kicktime[i] != -1 || g_Unix <= g_AirbreakWait[i]) continue;

		new anim = GetPlayerAnimationIndex(i);
		if(anim != g_OldIndex[i] && anim > 0)
		{
			if(IsFastMoveAnimation(anim)) g_LegalDistance[i] = ON_ANIMATION_DISTANCE;
			else if(g_LegalDistance[i] == ON_ANIMATION_DISTANCE) g_LegalDistance[i] = ON_FOOT_DISTANCE;
			g_OldIndex[i] = anim;
		}

		GetPlayerPos(i, g_OldPos[i][0], g_OldPos[i][1], g_OldPos[i][2]);
		if(GetPlayerState(i) == PLAYER_STATE_ONFOOT
		&& g_LegalDistance[i] != ON_ANIMATION_DISTANCE
		&& g_LegalDistance[i] != ON_FREEZE_DISTANCE
		&& g_LegalDistance[i] != ON_SURFING_DISTANCE) g_LegalDistance[i] = ON_FOOT_DISTANCE;
	}
	return 1;
}

stock IsNumberString( const string[])
{
	new length=strlen(string);
	if (length==0) return 0;
	for (new i = 0; i < length; i++)
	{
		if ((string[i] > '9' || string[i] < '0' && string[i]!='-' && string[i]!='+')
		|| (string[i]=='-' && i!=0)
		|| (string[i]=='+' && i!=0)) return 0;
	}
	if (length==1 && (string[0]=='-' || string[0]=='+')) return 0;
	return 1;
}

stock HexToInt(const string[])//DracoBlue
{
	if (string[0] == 0) return 0;
	new i, cur=1, res = 0;
	for (i=strlen(string);i>0;i--) 
	{
		if (string[i-1]<58) res=res+cur*(string[i-1]-48); 
		else res=res+cur*(string[i-1]-65+10);
		cur=cur*16;
	}
	return res;
}

stock Muted(playerid)
{
	new mutetext[85]; 
	format(mutetext,sizeof(mutetext),"[!] Ваш чат временно заблокирован, чат будет разблокирован через %i секунд",g_PlayerInfo[playerid][pMuteTime]);
	SendClientMessage(playerid, COLOR_WARNING, "%s", mutetext);
	SetPlayerChatBubble(playerid, "блокировка чата", COLOR_NEON_STAGE_3, RADIUS_TAG, 5000);
	return 1;
}

stock GagNotice(playerid)
{
	SendClientMessage(playerid, COLOR_WARNING,"[!] У вас кляп во рту, кляп может вытащить любой человек");
	SetPlayerChatBubble(playerid, "кляп во рту", COLOR_NEON_STAGE_3, RADIUS_TAG, 5000);
	return 1;
}

// The tool could have been changed for another thing while the work was going on, that one stays whole
stock brokeninstrument(playerid, item, const text[])
{
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY][1] != item) return;
	if(g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] > 1) g_LeftInventory[playerid][SLOT_LEFT_INVENTORY_VALUE][1] --;
	else ResetPlayerGun(playerid);
	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "%s",COLOR_PURPLE,RADIUS_TAG,10000, text);
}

stock Player_Try_Yes(playerid,const text[])
{
	new string[128];
	format(string, sizeof(string), "%s %s -{1CEF00} Удачно", g_PlayerInfo[playerid][pName], text);
	ProxDetector(5.0, playerid, string, COLOR_PURPLE);
	format(string,sizeof(string), "%s -{1CEF00} Удачно", text);
	SetPlayerChatBubble(playerid, "%s",COLOR_PURPLE,RADIUS_TAG,10000, string);
}

stock Player_Try_No(playerid,const text[])
{
	new string[128];
	format(string, sizeof(string), "%s %s -{ae433d} Неудачно", g_PlayerInfo[playerid][pName], text);
	ProxDetector(5.0, playerid, string, COLOR_PURPLE);
	format(string,sizeof(string), "%s -{ae433d} Неудачно", text);
	SetPlayerChatBubble(playerid, "%s",COLOR_PURPLE,RADIUS_TAG,10000, string);
}

// 0 - легковой +
// 1 - внедорожник +
// 2 - самолет
// 3 - спортивное авто +
// 4 - промышленные
// 5 - многоместный легковой транспорт +
// 6 - уникальный транспорт 
// 7 - государственная служба
// 8 - лоурайдер +
// 9 - верталет
// 10 - лодка
// 11 - трейлер
// 12 - кабриолеты +
// 13 - игрушка
// 14 - байк

/* ======================================= СТОКИ STOCK КОНЕЦ ======================================= */












/* ======================================= Функции сохранения MSQL_Function ======================================= */

#include "src/db/bans.inc"
#include "src/db/accounts.inc"
#include "src/db/rewards.inc"

/* ======================================= Функции сохранения MSQL_Function КОНЕЦ ======================================= */












/* ======================================= Функции автовызова | Вызов игроком playerid | ПАБЛИКИ PUBLIC ======================================= */
#include "src/ui/screen_ui.inc"
#include "src/inventory/inventory_ui.inc"
#include "src/player/needs.inc"
#include "src/inventory/inventory.inc"
#include "src/inventory/inventory_save.inc"
#include "src/inventory/inventory_ground.inc"
#include "src/inventory/inventory_use.inc"
#include "src/inventory/inventory_equip.inc"
#include "src/inventory/inventory_shop.inc"
#include "src/inventory/inventory_slots.inc"
#include "src/inventory/inventory_lists.inc"
#include "src/inventory/inventory_click.inc"
#include "src/vehicle/vehicle.inc"
#include "src/ui/target.inc"
#include "src/vehicle/vehicle_target.inc"
#include "src/vehicle/vehicle_db.inc"
#include "src/vehicle/vehicle_service.inc"
#include "src/vehicle/vehicle_shop.inc"
#include "src/vehicle/vehicle_events.inc"
#include "src/vehicle/vehicle_commands.inc"
#include "src/house/house.inc"
#include "src/house/house_db.inc"
#include "src/house/house_commands.inc"
#include "src/business/business.inc"
#include "src/business/business_db.inc"
#include "src/business/business_fuel.inc"
#include "src/business/business_trade.inc"
#include "src/business/business_commands.inc"
#include "src/business/cargo_menu.inc"
#include "src/faction/faction.inc"
#include "src/faction/faction_db.inc"
#include "src/faction/faction_commands.inc"
#include "src/police/police.inc"
#include "src/police/police_commands.inc"
#include "src/gang/gang.inc"
#include "src/gang/gang_commands.inc"
#include "src/chat/calls.inc"
#include "src/jobs/transport.inc"
#include "src/jobs/loader.inc"
#include "src/world/teleport.inc"
#include "src/jobs/driving_school.inc"
#include "src/jobs/farm.inc"
#include "src/casino/casino.inc"
#include "src/player/character_dialogs.inc"
#include "src/casino/casino_dialogs.inc"
#include "src/jobs/jobs_dialogs.inc"
#include "src/house/house_dialogs.inc"
#include "src/faction/faction_dialogs.inc"
#include "src/admin/admin_dialogs.inc"
#include "src/vehicle/vehicle_dialogs.inc"
#include "src/police/police_dialogs.inc"
#include "src/inventory/inventory_dialogs.inc"
#include "src/business/business_dialogs.inc"
#include "src/jobs/driving_school_dialogs.inc"
#include "src/ui/menu_dialogs.inc"
#include "src/ui/command_list.inc"
#include "src/nav/gps_dialogs.inc"
#include "src/chat/phone_dialogs.inc"
#include "src/economy/bank_dialogs.inc"
#include "src/faction/news_dialogs.inc"
#include "src/player/player_state.inc"
#include "src/world/gates.inc"
#include "src/player/player_keys.inc"
#include "src/world/areas.inc"
#include "src/player/spawn.inc"
#include "src/economy/money.inc"
#include "src/admin/spectate.inc"
#include "src/player/player_reset.inc"
#include "src/player/disconnect.inc"
#include "src/player/death.inc"
#include "src/player/damage.inc"
#include "src/chat/speech.inc"
#include "src/world/checkpoints.inc"
#include "src/vehicle/vehicle_entry.inc"
#include "src/world/removed_buildings.inc"
#include "src/player/connect.inc"
#include "src/ui/clicks.inc"
#include "src/player/wounded.inc"
#include "src/player/gestures.inc"
#include "src/admin/noclip.inc"
#include "src/core/restart.inc"
#include "src/chat/chat_commands.inc"
#include "src/player/player_commands.inc"
#include "src/economy/payday.inc"
#include "src/ui/statistics.inc"
#include "src/admin/admin_punish.inc"
#include "src/admin/admin_ranks.inc"
#include "src/admin/admin_move.inc"
#include "src/admin/admin_tools.inc"
#include "src/core/minute.inc"
#include "src/core/second.inc"
#include "src/world/world_data.inc"
#include "src/world/world.inc"
#include "src/core/startup.inc"
#include "src/core/clock.inc"


public OnGameModeInit()
{
	for(new i; i < MAX_PLAYERS; i++) Kick(i);

	Database_Connect();
	Streamer_SetTickRate(40);

	Startup_ResetOwners();
	VehicleShop_FillLists();
	Startup_FillSkinShops();
	LoadMySQL();

	Startup_SetServerRules();
	Startup_CreateMenus();
	Startup_CreateSiteTextdraw();

	Gang_Init();
	Teleport_CreateAll();
	World_CreateAll();
	World_CreateActors();
	Stock_Init();
	Casino_CreateTables();
	g_NewsMoney = 3;

	Startup_ResetPlayers();
	for(new i = 1; i < MAX_DGUNS; ++i) g_DGunId[i-1] = i; // free ids of dropped items

	SetWorldTime(19);
	AddPlayerClass(0, 2526.5283,464.6654,2635.8408, 0, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
	Startup_StartTimers();

	g_ServerAccess = true;
	print("Всё готово");
	return 1;
}

public OnGameModeExit()
{
	Timer_Stop(g_TimersUnix);
	Timer_Stop(g_TimerAnticheat);
	Timer_Stop(g_TimerMover);
	TextDrawDestroy(g_Textdrawsite);
	
	for(new i; i < MAX_PLAYERS; i++)
	{
		Player_Reset(i);
	}
	DestroyAllDynamicObjects();
	DestroyAllDynamicPickups();
	DestroyAllDynamicCPs();
	DestroyAllDynamicRaceCPs();
	DestroyAllDynamicMapIcons();
	DestroyAllDynamic3DTextLabels();
	DestroyAllDynamicAreas();
	
	print("OnGameModeExit");
	return 1;
}

/* ======================================= Функции автовызова | Игровым режимом | ПАБЛИКИ PUBLIC КОНЕЦ ======================================= */













/* ======================================= Искуственные функции | ПАБЛИКИ PUBLIC КОНЕЦ ======================================= */


/* ======================================= ПАБЛИКИ PUBLIC КОНЕЦ ======================================= */

// James_Braga 2012-2015 RAKNET.
