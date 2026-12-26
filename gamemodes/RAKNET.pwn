// James_Braga 2012-2015 RAKNET.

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

// sizes that several modules share
const MAX_COORDS = 3; // x, y, z
const MAX_COORDS_ANGLE = 4; // x, y, z, angle
const PAIR_SIZE = 2; // a row of a table of pairs: an item and its amount, a model and its price
const INV_CELLS = 48; // cells of an inventory, of a shop and of a list of skins
const MAX_LEFT_CELLS = 5; // cells at the left of the inventory window: hands, ammo, armour and the parts of a craft
const MAX_CITIES = 3; // LS, SF, LV
const MAX_SEXES = 2;
const MAX_MONTHS = 12;
const MAX_PUMPS = 6; // of a gas station
const MAX_HOUSE_CLASSES = 5;
const MAX_FACTION_RANKS = 22;
const MAX_NEEDS = 4; // food, water, hygiene, withdrawal
const MAX_FLOOD_TICKS = 7;
const MAX_ARMY_PICKUPS = 9;
const MAX_GUN_SKILLS = 6;
const MAX_SELL_MESSAGES = 3; // payouts for the seized property: a house, a business, a gas station
const MAX_INFOBOX_TD = 3;
const MAX_LOADMENU_TD = 12;
const MAX_SPEEDOMETER_TD = 15;

const LEN_MD5_HASH = 33;
const LEN_PASS_SALT = 6;
const LEN_EMAIL = 64;
const LEN_CODE = 11; // the codes of the account
const LEN_LANGUAGE_NAME = 12;
const LEN_JOB_NAME = 19;
const LEN_DATE = 20; // hh:mm dd/mm/yyyy
#define LEN_PLAYER_NAME 25 // MAX_PLAYER_NAME and the end of the string; a macro for the formats of sscanf
const LEN_MESSAGE = 144; // the longest line of the chat
const LEN_LONG_MESSAGE = 180; // SendNearbyMessage and the others divide it into lines
const LEN_TITLE = 50;
const LEN_LABEL = 160;
const LEN_STATION_LABEL = 82;
const LEN_STATION_INFO = 400;
const LEN_CLASS_TEXT = 13;
const LEN_LOCK_TEXT = 7;
const LEN_MAFIA_TEXT = 26;
const LEN_OFFER = 450;
const LEN_HOUSE_TEXT = 200;
const LEN_HOUSE_PRICE = 24;
const LEN_HOUSE_PRICE_LINE = 48;
const LEN_TARGET_NAME = 30;
const LEN_STATISTICS = 1024;
const LEN_MYSQL_STATS = 150;
#define LEN_REASON 127 // is glued into the formats of sscanf
#define LEN_REASON_SHORT 30
#define LEN_REPORT 128

// tables of the database, they are glued into the queries
#define TBL_MEMBERS "members"
#define TBL_SMEMBER_LOG "smember_log"
#define TBL_BANLOG "banlog"
#define TBL_BANIPLOG "baniplog"
#define TBL_UNBANLOG "unbanlog"
#define TBL_POLICE "police"
#define TBL_CASH_LOG "cash_log"
#define TBL_CASH_BACK "cash_back"
#define TBL_HOUSE "house"
#define TBL_BIZZES "bizzes"
#define TBL_BIZZES_ZAPRAVKI "bizzes_zapravki"
#define TBL_VEHICLES "vehicles"
#define TBL_VEHICLES_FRAC "vehicles_frac"
#define TBL_VEHICLES_PLAYER "vehicles_player"
#define TBL_FRAC_INFO "frac_info"
#define TBL_GANGZONE "gangzone"
#define TBL_URBAN_STRUCTURE "urban_structure"
#define TBL_INVENTAR "inventar"

const MAX_ARMY_ZONES = 3;
const MAX_ARMY_PASSES = 2;
const LEN_IP = 16;
const LEN_LAST_IP = 17;
const LEN_CLIENT_VERSION = 10;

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

AntiDeAmx()
{
	new a[][] =
	{
		"Unarmed (Fist)",
		"Brass K"
	};
	#pragma unused a
}


#define CLIENT_VERSION_R "0.3.7"
const Float:RADIUS_TAG = 20.0;

const CAMERA_MODE_NONE = 0;
const CAMERA_MODE_FLY = 1;

const COLOR_SUCCESS = 0x26931CAA; // зелёный
const COLOR_NOTICE = 0xDBB727AA; // жёлтый
const COLOR_DANGER = 0xB1413DAA; // красный
const COLOR_INFO = 0x3B9FF3AA; // голубой

const BOX_COLOR_GLOBAL = 0x262626AA; // Цвет Фона двух листов инвентаря
const BOX_COLOR_GLOBAL_2 = 0x616161FF; // Цвет фона внутри инвентаря
const BOX_COLOR_ON_OVER_GLOBAL = 0xae433dAA; // Цвет кнопок
const SLOT_HIGHLIGHT = 0xcfcfcfAA; // Наведении на слот
const BOX_BACKGROUND_COLOR = 0xcfcfcfAA; // Не выбрал солот
const PRESS_BUTTON = 0x2E7D32FF; // Нажал на кнопку
const PRESS_SLOT = 0xDBB727FF; // Выбрал слот

const COLOR_WARNING = 0xAAC5E3AA;
const COLOR_PURPLE = 0xC2A2DAAA;
const COLOR_WHITE = 0xFFFFFFFF;
const COLOR_BLACK = 0x000000FF;
const COLOR_ORANGE = 0xFED17EC8;

// team color
const COLOR_ARMY_SF = 0x82D3E157; // голубой
const COLOR_ARMY_LV = 0x70703857; // тёмно коричневый
const COLOR_GROVE = 0x009700AA;
const COLOR_BALLAS = 0xB00058AA;
const COLOR_AZTECAS = 0x00EAEAAA;
const COLOR_VAGOS = 0xFDCD2BAA;
const COLOR_RIFA = 0x008080AA;
const COLOR_RM = 0xD3AA2CAA;
const COLOR_LCN = 0x914848AA;
const COLOR_YAKUZA = 0xD7D700AA;
const COLOR_TRIAD = 0xB50B0BAA;
const COLOR_NEWS = 0xFFC5A8AA;

// зп на шахте
const ORE_PRICE = 5; // общ.кол. добытый руды делёное на 2

const ITEM_ARMOUR_VEST = 13;
const ITEM_WHITE = 14; // object(drug_white) (1)
const ITEM_ORANGE = 15; // object(drug_orange) (1)
const ITEM_BLUE = 16; // object(drug_blue) (1)
const ITEM_YELLOW = 17; // object(drug_yellow) (1)
const ITEM_GREEN = 18; // object(drug_green) (1)
const ITEM_RED = 19; // object(drug_red) (1)
const ITEM_HEALTH = 20;
const ITEM_ADRENALINE = 21;
const ITEM_WOODEN = 22; // - древесина - продажа лесопилка
const ITEM_ROCK = 23; // - камень// - руда// - продажа шахта.
const ITEM_ARMOUR_PLATES = 25; // - пластины для починки бронежилета.
const ITEM_DRUG_FLORA_HARD = 31; // - трава для тяжёлых нарко 809
const ITEM_DRUG_FLORA_LIGHT = 32; // - трава для лёгких нарко 808
const PAINT_CAN = 37; // - болон с краской

#define FLOATER_IN_FREE -45.0,10.0, 30.0, 0.9

#define ITEM_GUN_FLOAT_REAL 0.0, -30.0, -30.0, 1.0

#define FLOATER_IN_GOD -45.0, 10.0, 30.0, 1.1

#define FLOATER_IN_ARMOUR 0.0,0.0, -5.0, 0.8

const OBJECT_FREE_SLOT = 19374;
#define FREE_SLOT_POS 0.0, 0.0, 0.0, 1.0

#define OBJECT_BUMPER_POS -10.0, 0.0, 0.0, 1.0

#define OBJECT_REAR_BUMPER_POS -10.0, 0.0, 0.0, 1.0

#define OBJECT_SIDE_BUMPER_POS 0.0, 0.0, 90.0, 1.0

#define SPOILER 1014, 1015, 1016, 1000, 1001, 1002, 1003, 1164, 1163, 1162, 1147, 1146, 1139, 1138, 1060, 1158, 1050, 1049, 1023
#define OBJECT_SPOILER_POS -10.0, 0.0, 0.0, 1.0

#define OBJECT_ROOF_POS -10.0, 0.0, 0.0, 1.0

#define OBJECT_WHEELS_POS 0.0, 0.0, 90.0, 1.0


const MAX_HOUSE = 736;
const MAX_BUSINESSES = 139;
const MAX_GAS_STATIONS = 16;
const MAX_FACTIONS = 24;


#define BANK_DIALOG "- Снять со счёта\n- Положить на счёт\n- Получить деньги с аукциона\n- Перевести рубли в доллары\n- Пожертвование городу\n- Положить на счёт телефона\n- Положить на счёт дома\n- Положить на счёт бизнеса\n- Положить на счёт автозаправки\n- Забрать деньги за изъятый дом\n- Забрать деньги за изъятый бизнес\n- Забрать деньги за изъятую автозаправку\n- Информация"
#define ATM_DIALOG "- Снять со счёта\n- Положить на счёт\n- Получить деньги с аукциона\n- Перевести рубли в доллары\n- Пожертвование городу\n- Положить на счёт телефона\n- Информация\n- Отправить объявление"

new g_door_open_timer[MAX_PLAYERS] = {-1, ...};
new g_drink_timer[MAX_PLAYERS] = {-1, ...};
new g_washroom_timer[MAX_PLAYERS] = {-1, ...};
new g_car_repair_timer[MAX_PLAYERS] = {-1, ...};
new g_car_refill_timer[MAX_PLAYERS] = {-1, ...};
new g_car_respray_timer[MAX_PLAYERS] = {-1, ...};
new g_reanimation_timer[MAX_PLAYERS] = {-1, ...};
new g_evidence_study_timer[MAX_PLAYERS] = {-1, ...};
new g_evidence_clean_timer[MAX_PLAYERS] = {-1, ...};
new g_steal_timer[MAX_PLAYERS] = {-1, ...};
new g_steal_harvest_timer[MAX_PLAYERS] = {-1, ...};
new g_death_timer[MAX_PLAYERS] = {-1, ...};

new g_death[MAX_PLAYERS];
new g_called_studio[MAX_PLAYERS];
new g_mobile[MAX_PLAYERS] = {INVALID_PLAYER_ID, ...};
new g_request_class[MAX_PLAYERS];
new g_change_skin_reg_start[MAX_PLAYERS];
new g_change_skin_reg[MAX_PLAYERS];
new g_death_count[MAX_PLAYERS];
new g_death_reason[MAX_PLAYERS];
new g_is_animating[MAX_PLAYERS];
new g_gateway[MAX_PLAYERS];
new g_change_skin[MAX_PLAYERS];
new g_bunny_hop_time[MAX_PLAYERS];
new g_skip_ticks[MAX_PLAYERS];

new g_flood_tick_pass[MAX_PLAYERS];
new g_flood_tick_mysql[MAX_PLAYERS];
new g_flood_drop_pick[MAX_PLAYERS];
new g_flood_enter_exit[MAX_PLAYERS];

new g_left_slot_id[MAX_PLAYERS];
new g_dialog_slot[MAX_PLAYERS];
new g_number_of_sms[MAX_PLAYERS];
new g_number_list[MAX_PLAYERS];
new g_pump_number[MAX_PLAYERS];
new g_atm_id[MAX_PLAYERS];
new g_ad_id[MAX_PLAYERS];
new g_flood_report[MAX_PLAYERS];
new g_rent_vehicle[MAX_PLAYERS];
new g_theory_errors[MAX_PLAYERS];
new g_flood_tick2[MAX_PLAYERS];
new g_flood_tick3[MAX_PLAYERS];

// дальнобойщики
new g_load_list[MAX_PLAYERS];
new g_load_value[MAX_PLAYERS];
new g_load_index[MAX_PLAYERS];
new g_dealership_page[MAX_PLAYERS];

new bool:g_server_access = true;

new g_carry_anim[MAX_PLAYERS];

new g_target_player[MAX_PLAYERS] = {-1, ...}; // прицел на игрока

new g_ticks_flood[MAX_PLAYERS][MAX_FLOOD_TICKS];
new g_weather = 1;
new g_hour;
new g_minute;
new g_second;
new g_year;
new g_month;
new g_day;
new g_unix;
new g_unix_hour;
new g_unix_min;
new g_unix_sec;

new g_army_zones[MAX_ARMY_ZONES];
new g_active_time[MAX_PLAYERS] = {-1, ...};
new g_tazer[MAX_PLAYERS];
new bool:g_use_enter[MAX_PLAYERS];
new g_call_studio;
new g_news_money;


stock PreloadAnimLib(playerid, const anim_lib[])
{
	ApplyAnimation(playerid, anim_lib, "null", 0.0, false, false, false, false, 0, SYNC_ALL);
}


new g_player_tick_count[MAX_PLAYERS];
new g_airbreak_wait[MAX_PLAYERS]; // unix
new g_kick_timer[MAX_PLAYERS] = {-1, ...};

#include "src/casino/casino_data.inc"

new g_giver_timers[MAX_PLAYERS] = {-1, ...};
new g_hide_obj_hands[MAX_PLAYERS] = {-1, ...};
#include "src/inventory/inventory_items.inc"
#include "src/inventory/shop_data.inc"

#include "src/vehicle/vehicle_data.inc"

new g_inventory_open[MAX_PLAYERS];
new g_shop_open[MAX_PLAYERS];

#include "src/player/skins.inc"

#include "src/faction/faction_data.inc"
#include "src/world/teleport_data.inc"
#include "src/faction/faction_skins.inc"
#include "src/gang/gang_data.inc"

new g_wanted_mission[MAX_PLAYERS] = {-1, ...};
new g_phone_off[MAX_PLAYERS];
new g_army_pass[MAX_PLAYERS][MAX_ARMY_PASSES];
new g_spectate[MAX_PLAYERS];
new g_spectate_id[MAX_PLAYERS];

#include "src/nav/gps.inc"
#include "src/nav/road.inc"

const Float:ON_FOOT_DISTANCE = 80.0;
const Float:ON_FREEZE_DISTANCE = 10.0;
const Float:ON_SURFING_DISTANCE = 201.0;
const Float:ON_TELEPORT_DISTANCE = 85.0;
const Float:ON_ANIMATION_DISTANCE = 150.0;
const Float:ON_FLY_DISTANCE = 20000.0;

new Float:g_legal_distance[MAX_PLAYERS] = {Float:ON_FREEZE_DISTANCE, ...};
new Float:g_old_pos[MAX_PLAYERS][MAX_COORDS];
new Menu:g_recon_menu;

new g_timer_mover = -1;
new g_timers_unix = -1;
new g_timer_anticheat = -1;
new g_player_timer[MAX_PLAYERS] = {-1, ...};

// Лесоруб
new g_job_area_lumber;
new g_job_area_ls;

// Шахта
new g_mine_info_area;
new g_mine_clothes_area;


#include "src/jobs/bus_routes.inc"
#include "src/jobs/jobs_data.inc"

new g_ammo_barge_area; // зоны

// стример зон
const MAX_AREAS = 10000;
new g_area_type[MAX_AREAS];
new g_area_id[MAX_AREAS];
new g_player_area_id[MAX_PLAYERS]; // хранит ид зоны для подбора предмета

const AREA_TYPE_ITEM = 1; // лежащие предметы
const AREA_TYPE_FACTION_DEPOT = 2; // зоны складов
const AREA_TYPE_MARKER = 3; // зоны пикапов
const AREA_TYPE_CASINO_TABLE = 5; // зоны казино
const AREA_TYPE_GAS_STATION = 6; // зоны азс

const AREA_TYPE_HOUSE_ENTRANCE = 7; // зоны входа домов
const AREA_TYPE_BUSINESS_ENTRANCE = 8; // зоны вход в бизнес
const AREA_TYPE_BUSINESS_EXIT = 9; // зоны выход из бизнеса
const AREA_TYPE_BUSINESS_UNLOAD = 10; // зоны место выгрузки бизнес

const AREA_TYPE_FARM_FIELD = 13; // полигоны ферм места посадки
const AREA_TYPE_PLANT = 14; // Растения

const AREA_TYPE_CASH_MACHINE = 22; // зоны банкоматов
const AREA_TYPE_GATE_BUTTON = 23; // зоны кнопок ворот
const AREA_TYPE_GATE_BUTTON_SCHOOL = 24; // зоны кнопок ворот АШ

const AREA_TYPE_GARAGE_ENTRANCE = 25; // зоны входа в гараж
const AREA_TYPE_GARAGE_EXIT = 26; // зоны выхода из гаража

const AREA_TYPE_HOUSE_EXIT = 27; // зоны выхода из дома
const AREA_TYPE_BANK = 28; // зоны банка

const AREA_TYPE_WASHROOM = 29; // зона душа

const AREA_TYPE_GARAGE_TO_HOUSE = 30; // зона выход в дом из гаража
const AREA_TYPE_HOUSE = 32; // зона дома

const AREA_TYPE_BUSINESS = 33; // зона бизнеса
const AREA_TYPE_HOUSE_GARAGE = 34; // зона гаража в доме

const AREA_TYPE_OIL_REFINERY = 35; // Нефтезавод
const AREA_TYPE_FOOD_FACTORY = 36; // Продуктовый завод
const AREA_TYPE_WOOD_STOCK = 37; // Склад древесины
const AREA_TYPE_METAL_STOCK = 38; // Склад метала
const AREA_TYPE_WEAPON_STOCK = 39; // Склад оружия
const AREA_TYPE_MINE = 40; // Шахта
const AREA_TYPE_SAWMILL = 41; // Лесопилка
const AREA_TYPE_DOCKS = 42; // Доки СФ
const AREA_TYPE_SHOP_GUNS = 43; // Магазин оружия + +

const AREA_TYPE_DEALER_LOWRIDERS = 45; // Магазин транспорта лоурайдер 8 | V2
const AREA_TYPE_DEALER_CARS = 44; // Магазин транспорта легковой 0 | V2
const AREA_TYPE_DEALER_SPORT = 46; // Магазин транспорта спортивное авто 3 | V3
const AREA_TYPE_DEALER_BIKES = 47; // Магазин транспорта байк 14 | V4
const AREA_TYPE_DEALER_VANS = 53; // Магазин транспорта многоместный легковой транспорт 5 | V7
const AREA_TYPE_DEALER_CABRIOLETS = 54; // Магазин транспорта кабриолеты 12 | V6
const AREA_TYPE_DEALER_OFFROAD = 55; // Магазин транспорта внедорожник 1 | V5

const AREA_TYPE_SHOP_CASINO = 48; // Казино 14 15 16 + +
const AREA_TYPE_SHOP_BINCO = 49; // Бинко + +
const AREA_TYPE_SHOP_VICTIM = 50; // Виктим +
const AREA_TYPE_DRUG_DEN = 51; // Притон
const AREA_TYPE_STATE_WAREHOUSE = 52; // Гос склад
const AREA_TYPE_GANG_WAREHOUSE = 64; // Чр склад
const AREA_TYPE_VEHICLE_LOAD = 65; // зона загрузки тс на улице

const AREA_TYPE_SHOP_UNDERGROUND = 56; // undegraund
const AREA_TYPE_SHOP_DS = 57; // DS

const AREA_TYPE_AIRPORT_HANGAR = 59; // зона аэропорта покупка ангара

const AREA_TYPE_AIRPORT_LS_SMALL = 58; // ls mini
const AREA_TYPE_AIRPORT_LS_BIG = 60; // ls big

const AREA_TYPE_AIRPORT_SF_SMALL = 66; // sf mini
const AREA_TYPE_AIRPORT_SF_BIG = 67; // sf big

const AREA_TYPE_AIRPORT_LV_SMALL = 68; // lv mini
const AREA_TYPE_AIRPORT_LV_BIG = 69; // lv big

const AREA_TYPE_AIRPORT_LS_HELI = 70; // ls heli
const AREA_TYPE_AIRPORT_SF_HELI = 71; // sf heli
const AREA_TYPE_AIRPORT_LV_HELI = 72; // lv heli

new Iterator:g_streamed_players[MAX_PLAYERS]<MAX_PLAYERS>;

const MAX_GROUND_ITEMS = 10000;
new g_ground_item_count = 0;

new g_ground_item_id[MAX_GROUND_ITEMS];
new g_ground_item_owner_id[MAX_GROUND_ITEMS]; // ид игрока если дропнул
new g_ground_item_number_id[MAX_GROUND_ITEMS]; // номер телефона игрока
new g_ground_item_object_id[MAX_GROUND_ITEMS];
new g_ground_item_item_id[MAX_GROUND_ITEMS];
new g_ground_item_ammo[MAX_GROUND_ITEMS];
// 0 - обычные предметы, 1 - бумбокс не играет, 2 - растения с ростом, 3 - бумбокс играет
new g_ground_item_type[MAX_GROUND_ITEMS];
new g_ground_item_expire_time[MAX_GROUND_ITEMS]; // для растений (g_ground_item_type = 2) ещё и рост

// Завод
new g_factory_area;
new g_arms_factory_area;

// Пикапы
new g_army_material_pickup[MAX_ARMY_PICKUPS];

new Text:g_site_textdraw;

new PlayerText:g_gui_infobox[MAX_PLAYERS][MAX_INFOBOX_TD]; // инфобокс. 1
new PlayerText:g_gui_admin_menu[MAX_PLAYERS]; // админ панель 1
new PlayerText:g_gui_loadmenu[MAX_PLAYERS][MAX_LOADMENU_TD]; // покупка продажа в АЗС загрузка выгрузка.

enum E_NOCLIP
{
	nc_cameramode,
	nc_flyobject,
	nc_old_left_right,
	nc_old_up_down,
	nc_lastmove,
	Float:nc_accelmul
}

new g_noclip_data[MAX_PLAYERS][E_NOCLIP];
new bool:g_is_cam_moving[MAX_PLAYERS] = {false, ...};
new g_move_speed[MAX_PLAYERS] = {100, ...};

new bool:g_ooc = false;

new bool:g_has_access[MAX_PLAYERS];

new g_green_zone_warns[MAX_PLAYERS];

// what lives only until the player leaves
enum E_PLAYER_TEMP
{
	Float:pt_mark_pos[MAX_COORDS], // /mark
	pt_mark_world,
	pt_mark_interior,
	bool:pt_mark_set,
	Float:pt_spectate_pos[MAX_COORDS], // the place to come back after spectating
	pt_spectate_world,
	pt_spectate_interior,
	bool:pt_flying,
	pt_area_id, // the last area of the streamer the player has come into
	pt_bank_city, // chosen in the dialogs
	pt_city_tax,
	pt_sell_price,
	pt_enter_price, // shown in Dialog:BizEnter
	pt_shop_model,
	pt_shop_colour,
	pt_deliver_id,
	pt_deliver_model,
	pt_offer_item, // what the player has been offered, see Dialog:ItemOffer
	pt_offer_amount,
	bool:pt_store_changed, // the player has changed a store since it was saved, see InventoryStoreSave
	bool:pt_items_changed, // the same about the cells and the hands of the player
	bool:pt_wounded, // lies and waits for the medics
	bool:pt_preloaded, // the animations
	bool:pt_has_inventory, // the textdraws are created
	bool:pt_has_screen,
	bool:pt_buildings_removed
}

new g_player_temp[MAX_PLAYERS][E_PLAYER_TEMP];

main()
{
	AntiDeAmx();

	g_unix = gettime(g_hour, g_minute, g_second);
	getdate(g_year,g_month,g_day);

	print("\n----------------------------------");
	printf("  RAKNET by James_Braga 2012-%i\n",g_year);
	printf("  RAC   by James_Braga 2013-%i\n",g_year);
	print("----------------------------------\n");
	print("  Wake up, Neo..\n");

	#include "src/maps/raknet_map.inc"
	#include "src/maps/map_MagazinRN.inc"
	#include "src/maps/map_Airo.inc"
	#include "src/maps/map_Biker1RN.inc"
	#include "src/maps/map_Biker2RN.inc"

	return 1;
}


// Информация игрока
enum E_PLAYER_INFO
{
	pi_id,
	pi_name[LEN_PLAYER_NAME],
	pi_pass_hash[LEN_MD5_HASH],
	pi_pass_salt[LEN_PASS_SALT],
	pi_pass_bcrypt[BCRYPT_HASH_LENGTH],
	pi_admin_level,
	pi_race,
	pi_italian,
	pi_spanish,
	pi_japanese,
	pi_russian,
	pi_german,
	pi_car_lic,
	pi_panel_code,
	pi_quest_stage,
	pi_email[LEN_EMAIL],
	pi_level,
	pi_exp,
	pi_gun_shoot[MAX_GUN_SKILLS],
	pi_gun_skill[MAX_GUN_SKILLS],
	pi_registered,
	pi_skin,
	pi_skin_wear,
	WEAPON:pi_weapon,
	pi_weapon_ammo,
	pi_weapon_wipe,
	pi_news_chat,
	pi_faction_chat,
	pi_admin_chat,
	pi_ooc_chat,
	pi_leader,
	pi_member,
	pi_rank,
	pi_job,
	pi_job_cash,
	pi_house,
	pi_gas_station,
	pi_sex,
	pi_cash,
	pi_faction_duty,
	pi_bank,
	pi_hygiene,
	pi_eat,
	pi_drink,
	pi_online,
	pi_mute_time,
	pi_donate_money,
	pi_donate_rank,
	pi_mobile,
	pi_phone_number,
	Float:pi_health,
	Float:pi_armour,
	pi_warns,
	pi_business,
	pi_clock,
	pi_jailed_time,
	pi_wanted_points,
	pi_jail_place,
	pi_anti_attack,
	pi_cuffed,
	pi_rope,
	pi_sell_message[MAX_SELL_MESSAGES],
	pi_warns_numeric,
	pi_afk,
	pi_drug_use,
	pi_withdrawal,
	pi_health_use,
	pi_un_drug_use,
	pi_vehicleid,
	pi_ip[LEN_IP],
	pi_auth_code[LEN_CODE],
	pi_server_code[LEN_CODE],
	pi_code[LEN_CODE],
	pi_last_ip[LEN_LAST_IP],
	pi_client_v[LEN_CLIENT_VERSION],
	pi_kicked,
	pi_interior,
	pi_virtual_world,
	pi_login_date,
	pi_total_date,
	pi_hangar,
	pi_waiting_gift, // for the level, the item that did not fit into the inventory
	pi_refer[LEN_PLAYER_NAME],
	pi_refer_id,
	pi_last_login_on_server,
	pi_login_level
};

new g_player_info[MAX_PLAYERS][E_PLAYER_INFO];
#include "src/chat/language_data.inc"
#include "src/house/house_data.inc"
#include "src/business/business_data.inc"

// Эти модули читают g_player_info и g_vehicle_info, поэтому подключены после них.
#include "src/core/chat.inc"
#include "src/core/admin.inc"
#include "src/core/dialog.inc"
#include "src/core/callbacks.inc"
#include "src/core/kick.inc"
#include "src/player/auth.inc"
#include "src/admin/anticheat.inc"


new g_rubber_ammo[MAX_PLAYERS];

new g_message_timer[MAX_PLAYERS] = {-1, ...};
new g_chat_anim[MAX_PLAYERS] = {-1, ...};
new g_old_index[MAX_PLAYERS]; // индекс анимаций
new Menu:g_homeless_menu;


stock IsValidCode(const code[])
{
	new len = strlen(code);

	if(len < 5 || len > 11)
		return 0;

	return 1;
}


stock IsValidBusinessName(const bizname[])
{
	new len = strlen(bizname);

	if(len < 5 || len > 20)
		return 0;


	for(new i = 0; i < len; i++)
	{
		if((bizname[i] >= 0x30 && bizname[i] <= 0x39) 				// 0 - 9
		|| (bizname[i] >= 0x41 && bizname[i] <= 0x5A)  				// A - Z
		|| (bizname[i] >= 0x61 && bizname[i] <= 0x7A)				// a - z
		|| (bizname[i] >= 0xc0 && bizname[i] <= 0xdf)  				// А - Я
		|| (bizname[i] >= 0xe0 && bizname[i] <= 0xff))
			continue; // а - я
		else
			return 0;
	}


	return 1;
}


stock IsValidReason(const reason[])
{
	new len = strlen(reason);

	if(len < 1 || len >= 30)
		return 0;


	for(new i = 0; i < len; i++)
	{
		if((reason[i] >= 0x30 && reason[i] <= 0x39) 				// 0 - 9
		|| (reason[i] >= 0x41 && reason[i] <= 0x5A)  				// A - Z
		|| (reason[i] >= 0x61 && reason[i] <= 0x7A)				// a - z
		|| (reason[i] >= 0xc0 && reason[i] <= 0xdf)  				// А - Я
		|| (reason[i] >= 0xe0 && reason[i] <= 0xff))
			continue; // а - я
		else
			return 0;
	}


	return 1;
}


stock IsValidName(const name[])
{
	new
		len = strlen(name),
		p2;

	if(len < 6 || len > MAX_PLAYER_NAME)
		return 0;


	for(new i = 0; i < len; i++)
	{
		if(name[i] >= 0x61 && name[i] <= 0x7A)
			continue; // a - z

		else if(name[i] >= 0x41 && name[i] <= 0x5A)
			continue; // A - Z

		else if(name[i] == 0x5f)
			p2 ++; // _

		else
			return 0;
	}


	return p2 == 1;
}


// Only for new accounts: the owner of an old one must be able to enter with any capitals
stock IsNewNameAllowed(const name[])
{
	new capitals;

	for(new i = 0; name[i] != EOS; i++)
	{
		if('A' <= name[i] <= 'Z')
			capitals++;
	}


	return 2 <= capitals <= 3;
}


stock IsValidMail(const mail[])
{
	new
		len = strlen(mail),
		p1;

	if(len < 10 || len > 64)
		return 0;


	for(new i = 0; i < len; i++)
	{
		if((mail[i] >= 0x30 && mail[i] <= 0x39) 				// 0 - 9
		|| (mail[i] >= 0x41 && mail[i] <= 0x5A)					// A - Z
		|| (mail[i] >= 0x61 && mail[i] <= 0x7A))
			continue; // a - z

		else if(mail[i] == 0x2e)
			continue; // .

		else if(mail[i] == 0x2d)
			continue; // -

		else if(mail[i] == 0x5f)
			continue; // _

		else if(mail[i] == 0x40)
			p1++; // @

		else
			return 0;
	}


	if(p1 != 1)
		return 0;


	return 1;
}


// Sets the virtual world and remembers it.

stock SetPlayerVirtualWorldEx(playerid, virtid)
{
	g_player_info[playerid][pi_virtual_world] = virtid;
	SetPlayerVirtualWorld(playerid, virtid);
}


// Sets the interior and remembers it.

stock SetPlayerInteriorEx(playerid, intid)
{
	g_player_info[playerid][pi_interior] = intid;
	SetPlayerInterior(playerid, intid);
}


// "hh:mm dd/mm/yyyy" in Moscow time (UTC+3), the same as on the sites. The game year is 20 less.
stock FormatDate(unix_timestamp, output[], size = sizeof output)
{
	unix_timestamp += 3 * 3600;

	new
		day = unix_timestamp / 86400,
		seconds = unix_timestamp % 86400,
		year = 1970,
		month;
	new month_days[MAX_MONTHS] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

	for(new year_days = 365; day >= year_days; year_days = (year % 4 == 0) ? 366 : 365)
	{
		day -= year_days;
		year++;
	}


	if(year % 4 == 0)
		month_days[1] = 29;


	while(day >= month_days[month])
		day -= month_days[month++];


	format(output, size, "%02d:%02d %02d/%02d/%i", seconds / 3600, seconds % 3600 / 60, day + 1, month + 1, year - 20);
}


static enum E_PEACE_PLACE
{
	Float:pp_x,
	Float:pp_y,
	Float:pp_z,
	Float:pp_radius
}

static const PEACE_PLACES[][E_PEACE_PLACE] =
{
	{1742.3113, -1860.0815, 13.5792, 50.0},
	{363.8544, 173.7916, 1008.3828, 50.0},
	{-2046.4825, -99.3675, 35.1641, 50.0},
	{-2029.9064, -116.8924, 1035.1719, 50.0},
	{867.2978, -1221.7556, 16.9766, 50.0},
	{648.6601, 851.5388, 2982.9866, 50.0},
	{-513.7723, -124.6902, 67.4512, 50.0},
	{1385.3551, -64.0203, 1617.5299, 60.0}
};

// The places where the players may not fight
stock IsAAntidm(playerid)
{
	for(new i = 0; i < sizeof PEACE_PLACES; i++)
	{
		if(IsPlayerInRangeOfPoint(playerid, PEACE_PLACES[i][pp_radius], PEACE_PLACES[i][pp_x], PEACE_PLACES[i][pp_y], PEACE_PLACES[i][pp_z]))
			return 1;
	}

	return 0;
}


stock ApplyAnimationEx(playerid, const animlib[], const animname[], Float:f_delta, loop, lockx, locky, freeze, time, forcesync = 1)
{
	if(!IsPlayerInAnyVehicle(playerid) && (g_player_info[playerid][pi_cuffed] == 0 && g_player_info[playerid][pi_rope] == 0))
		ApplyAnimation(playerid, animlib, animname, f_delta, bool:loop, bool:lockx, bool:locky, bool:freeze, time, FORCE_SYNC:forcesync);

	return 1;
}


stock SetPlayerSpecialActionEx(playerid, SPECIAL_ACTION:actionid)
{
	if(actionid == SPECIAL_ACTION_NONE)
		SetPlayerSpecialAction(playerid, SPECIAL_ACTION_NONE);

	else if(actionid == SPECIAL_ACTION_STOPUSECELLPHONE)
		SetPlayerSpecialAction(playerid, actionid);

	else if(!IsPlayerInAnyVehicle(playerid))
		SetPlayerSpecialAction(playerid, actionid);

	return 1;
}


stock IsPlayerInSquare(playerid, Float:min_x, Float:min_y, Float:max_x, Float:max_y)
{
	if((g_old_pos[playerid][0] <= max_x && g_old_pos[playerid][0] >= min_x) && (g_old_pos[playerid][1] <= max_y && g_old_pos[playerid][1] >= min_y))
		return 1;

	return 0;
}


stock DatabaseLoadWorld()
{
	mysql_tquery(g_sql, "DELETE FROM `"TBL_INVENTAR"`", "", "");

	new string2[664];

	for(new s = 0; s < sizeof ITEM_INFO; s++)
	{
		mysql_format(g_sql, string2, sizeof string2, "INSERT INTO `"TBL_INVENTAR"` (`id`, `realobjekt`, `nameobjekt`, `descriptionobjekt`, `typeer`) \
			VALUES ('%i', '%i', '%e', '%e', '%i')",
			ITEM_INFO[s][ii_can_use],
			ITEM_INFO[s][ii_objectid],
			ITEM_NAMES[s][in_name],
			ITEM_NAMES[s][in_description],
			ITEM_INFO[s][ii_type_used]);
		mysql_tquery(g_sql, string2, "", "");
	}


	print("===================[НАЧАЛАСЬ ЗАГРУЗКА ИЗ БАЗЫ ДАННЫХ]===================");
	mysql_tquery(g_sql, "SELECT * FROM `"TBL_URBAN_STRUCTURE"`", "OnCityStructureLoaded", "");

	mysql_tquery(g_sql, "SELECT * FROM `"TBL_FRAC_INFO"`", "OnFactionsLoaded", "");

	mysql_tquery(g_sql, "SELECT * FROM `"TBL_GANGZONE"`", "OnGangZonesLoaded", "");

	mysql_tquery(g_sql, "SELECT * FROM `"TBL_VEHICLES"`", "OnVehiclesLoaded", "");

	mysql_tquery(g_sql, "SELECT * FROM `"TBL_VEHICLES_FRAC"`", "OnFactionVehiclesLoaded", "");

	mysql_tquery(g_sql, "UPDATE `"TBL_MEMBERS"` SET `Online` = '0'", "", "");


	return 1;
}


stock SetPlayerSkills(playerid)
{
	SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL_SILENCED, g_player_info[playerid][pi_gun_skill][0] * 10);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_DESERT_EAGLE, g_player_info[playerid][pi_gun_skill][1] * 10);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SHOTGUN, g_player_info[playerid][pi_gun_skill][2] * 10);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_MP5, g_player_info[playerid][pi_gun_skill][3] * 10);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_AK47, g_player_info[playerid][pi_gun_skill][4] * 10);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_M4, g_player_info[playerid][pi_gun_skill][5] * 10);

	SetPlayerSkillLevel(playerid, WEAPONSKILL_PISTOL, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SAWNOFF_SHOTGUN, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SPAS12_SHOTGUN, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_MICRO_UZI, 0);
	SetPlayerSkillLevel(playerid, WEAPONSKILL_SNIPERRIFLE, 0);

	return 1;
}


stock SendNoKeyNotice(playerid)
{
	AnimationStop(playerid);
	SetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
	PlayerPlaySound(playerid, 1145, 0.0, 0.0, 0.0);

	return 1;
}


stock AntiBunnyHop(playerid)
{
	if(g_bunny_hop_time[playerid] > g_unix)
		return 1;

	else if(!IsPlayerInAnyVehicle(playerid))
	{
		ApplyAnimationEx(playerid, "PED", "getup_front", 4.0, 0, 0, 0, 0, 0, 1);
		g_bunny_hop_time[playerid] = g_unix + 1;
	}

	return 1;
}


stock BadFloat(Float:x)
{
	if(x >= 10.0 || x <= -10.0)
		return 1;

	return 0;
}


stock StringReplaceChar(text[], from, to)
{
	for(new i = 0; text[i] != EOS; i++)
	{
		if(text[i] == from)
			text[i] = to;
	}
}


stock StringToLower(text[])
{
	for(new i = 0; text[i] != EOS; i++)
		text[i] = tolower(text[i]);
}


// Игрок targetid виден игроку playerid и находится не дальше radi метров от него.
stock IsPlayerNearPlayer(Float:radius,  playerid,  targetid)
{
	if(playerid == targetid)
		return 1;


	if(!IsPlayerStreamedIn(playerid, targetid))
		return 0;


	new
		Float:x,
		Float:y,
		Float:z;

	GetPlayerPos(targetid, x, y, z);


	return IsPlayerInRangeOfPoint(playerid, radius, x, y, z);
}


stock FindPlayerByName(const string[])
{
	foreach(new i: Player)
	{
		if(!strcmp(g_player_info[i][pi_name], string, false, MAX_PLAYER_NAME))
			return i;
	}

	return INVALID_PLAYER_ID;
}


stock FindPlayerByAccount(account_id)
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_id] == account_id)
			return i;
	}

	return INVALID_PLAYER_ID;
}


stock IsPlayerInCubeArea(playerid, Float:minx, Float:maxx, Float:miny, Float:maxy, Float:minz, Float:maxz)
{
	if(g_old_pos[playerid][0] > minx && g_old_pos[playerid][0] < maxx && g_old_pos[playerid][1] > miny && g_old_pos[playerid][1] < maxy && g_old_pos[playerid][2] > minz && g_old_pos[playerid][2] < maxz)
		return 1;

	return 0;
}


// Занятые слоты index:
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
stock SetPlayerAttachedObjectEx(playerid, index, modelid, bone, Float:fOffsetX = 0.0, Float:fOffsetY = 0.0, Float:fOffsetZ = 0.0, Float:fRotX = 0.0, Float:fRotY = 0.0, Float:fRotZ = 0.0, Float:fScaleX = 1.0, Float:fScaleY = 1.0, Float:fScaleZ = 1.0, materialcolor1 = 0, materialcolor2 = 0)
{
	if(IsPlayerAttachedObjectSlotUsed(playerid, index))
		RemovePlayerAttachedObject(playerid, index);


	SetPlayerAttachedObject(
		playerid,
		index,
		modelid,
		bone,
		fOffsetX,
		fOffsetY,
		fOffsetZ,
		fRotX,
		fRotY,
		fRotZ,
		fScaleX,
		fScaleY,
		fScaleZ,
		materialcolor1,
		materialcolor2
	);


	return 1;
}


stock RemovePlayerAttachedObjectEx(playerid, index)
{
	if(IsPlayerAttachedObjectSlotUsed(playerid, index))
		RemovePlayerAttachedObject(playerid, index);

	return 1;
}


stock SetPlayerHealthEx(playerid, Float:H) // устанавливаем жизни
{
	g_player_info[playerid][pi_health] = H;

	if(g_player_info[playerid][pi_job_cash] <= 1000)
	{
		if(g_player_info[playerid][pi_health] > 100.0)
			g_player_info[playerid][pi_health] = 100.0;
	}

	else if(g_player_info[playerid][pi_job_cash] > 1000 && g_player_info[playerid][pi_job_cash] <= 2000)
	{
		if(g_player_info[playerid][pi_health] > 120.0)
			g_player_info[playerid][pi_health] = 120.0;
	}

	else if(g_player_info[playerid][pi_job_cash] > 2000 && g_player_info[playerid][pi_job_cash] <= 3000)
	{
		if(g_player_info[playerid][pi_health] > 140.0)
			g_player_info[playerid][pi_health] = 140.0;
	}

	else if(g_player_info[playerid][pi_job_cash] > 3000)
	{
		if(g_player_info[playerid][pi_health] > 160.0)
			g_player_info[playerid][pi_health] = 160.0;
	}


	SetPlayerHealth(playerid, g_player_info[playerid][pi_health]);


	return 1;
}


stock SetPlayerArmourEx(playerid, Float:A) // устанавливаем броню
{
	g_player_info[playerid][pi_armour] = A;

	if(g_player_info[playerid][pi_armour] > 100.0)
		g_player_info[playerid][pi_armour] = 100.0;


	SetPlayerArmour(playerid, g_player_info[playerid][pi_armour]);


	return 1;
}


// number: 0 - freeze, 1 - release, 2 - release after a teleport, 3 - freeze without the place for the anticheat
stock TogglePlayerControllableEx(playerid, number)
{
	switch(number)
	{
		case 0:
		{
			TogglePlayerControllable(playerid, false);
			GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);

			switch(GetPlayerState(playerid)) // out of the vehicle
			{
				case PLAYER_STATE_DRIVER, PLAYER_STATE_PASSENGER:
					SetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2] + 2);
			}


			g_legal_distance[playerid] = ON_FREEZE_DISTANCE;
		}

		case 1:
		{
			GetPlayerPos(playerid, g_old_pos[playerid][0], g_old_pos[playerid][1], g_old_pos[playerid][2]);
			g_legal_distance[playerid] = ON_FOOT_DISTANCE;
			TogglePlayerControllable(playerid, true);
		}

		case 2:
		{
			g_legal_distance[playerid] = ON_TELEPORT_DISTANCE;
			TogglePlayerControllable(playerid, true);
		}

		case 3:
			TogglePlayerControllable(playerid, false);
	}

	return 1;
}


stock SetPlayerPosEx(playerid, Float:x, Float:y, Float:z)
{
	new const bool:frozen = (g_legal_distance[playerid] == ON_FREEZE_DISTANCE);

	g_airbreak_wait[playerid] = g_unix + 5;
	g_old_pos[playerid][0] = x;
	g_old_pos[playerid][1] = y;
	g_old_pos[playerid][2] = z;

	if(frozen)
		TogglePlayerControllable(playerid, true); // a frozen player is released for the teleport
	else
		g_legal_distance[playerid] = ON_TELEPORT_DISTANCE;


	SetPlayerPos(playerid, x, y, z);

	if(frozen)
		TogglePlayerControllable(playerid, false);


	if(g_inventory_open[playerid] == 1)
		HidePlayerInventory(playerid);

	else if(g_shop_open[playerid] == 1)
		HidePlayerBuy(playerid);


	return 1;
}


// Animations that move the player quickly: a longer distance from the last known point is allowed.
static stock bool:IsFastMoveAnimation(anim)
{
	switch(anim)
	{
		case 958, 959, 961..963, 965, 971, 976, 978, 1130, 1134:
			return true;
	}

	return false;
}


// Запоминает, где игроки были: по этой точке ставится камера при смерти и сохраняется место выхода.
// Читы ищет rakcheat, наказания в src/admin/anticheat.inc.
stock TrackPlayerPositions()
{
	foreach(new i: Player)
	{
		if(g_player_info[i][pi_online] == 0)
			continue;


		if(g_kick_timer[i] != -1)
			continue;


		if(g_unix <= g_airbreak_wait[i])
			continue;


		new anim = GetPlayerAnimationIndex(i);

		if(anim != g_old_index[i] && anim > 0)
		{
			if(IsFastMoveAnimation(anim))
				g_legal_distance[i] = ON_ANIMATION_DISTANCE;

			else if(g_legal_distance[i] == ON_ANIMATION_DISTANCE)
				g_legal_distance[i] = ON_FOOT_DISTANCE;


			g_old_index[i] = anim;
		}


		GetPlayerPos(i, g_old_pos[i][0], g_old_pos[i][1], g_old_pos[i][2]);

		if(GetPlayerState(i) == PLAYER_STATE_ONFOOT
		&& g_legal_distance[i] != ON_ANIMATION_DISTANCE
		&& g_legal_distance[i] != ON_FREEZE_DISTANCE
		&& g_legal_distance[i] != ON_SURFING_DISTANCE)
			g_legal_distance[i] = ON_FOOT_DISTANCE;
	}

	return 1;
}


stock IsNumberString(const string[])
{
	new first; // the first digit

	if(string[0] == '-' || string[0] == '+')
		first = 1;


	if(string[first] == EOS)
		return 0;


	for(new i = first; string[i] != EOS; i++)
	{
		if(!('0' <= string[i] <= '9'))
			return 0;
	}


	return 1;
}


stock HexToInt(const string[]) // DracoBlue
{
	if(string[0] == 0)
		return 0;


	new
		i,
		cur = 1,
		res = 0;

	for(i = strlen(string); i > 0; i--)
	{
		if(string[i - 1] < 58)
			res = res + cur * (string[i - 1] - 48);
		else
			res = res + cur * (string[i - 1] - 65 + 10);


		cur = cur * 16;
	}


	return res;
}


stock SendMuteNotice(playerid)
{
	new mutetext[85];

	format(mutetext, sizeof mutetext, "[!] Ваш чат временно заблокирован, чат будет разблокирован через %i секунд", g_player_info[playerid][pi_mute_time]);
	SendClientMessage(playerid, COLOR_WARNING, "%s", mutetext);
	SetPlayerChatBubble(playerid, "блокировка чата", COLOR_DANGER, RADIUS_TAG, 5000);

	return 1;
}


stock SendGagNotice(playerid)
{
	SendClientMessage(playerid, COLOR_WARNING, "[!] У вас кляп во рту, кляп может вытащить любой человек");
	SetPlayerChatBubble(playerid, "кляп во рту", COLOR_DANGER, RADIUS_TAG, 5000);

	return 1;
}


// The tool could have been changed for another thing while the work was going on, that one stays whole
stock ToolBreak(playerid, item, const text[])
{
	if(g_left_inventory[playerid][li_item][1] != item)
		return;


	if(g_left_inventory[playerid][li_amount][1] > 1)
		g_left_inventory[playerid][li_amount][1] --;
	else
		ResetPlayerGun(playerid);


	PlayerPlaySound(playerid, 17807, 0.0, 0.0, 0.0);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, text);
}


stock PlayerTryYes(playerid, const text[])
{
	new string[128];

	format(string, sizeof string, "%s %s -{1CEF00} Удачно", g_player_info[playerid][pi_name], text);
	SendNearbyMessage(5.0, playerid, string, COLOR_PURPLE);
	format(string, sizeof string, "%s -{1CEF00} Удачно", text);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, string);
}


stock PlayerTryNo(playerid, const text[])
{
	new string[128];

	format(string, sizeof string, "%s %s -{ae433d} Неудачно", g_player_info[playerid][pi_name], text);
	SendNearbyMessage(5.0, playerid, string, COLOR_PURPLE);
	format(string, sizeof string, "%s -{ae433d} Неудачно", text);
	SetPlayerChatBubble(playerid, "%s", COLOR_PURPLE, RADIUS_TAG, 10000, string);
}


#include "src/db/bans.inc"
#include "src/db/accounts.inc"
#include "src/db/rewards.inc"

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
	for(new i = 0; i < MAX_PLAYERS; i++)
		Kick(i);


	DatabaseConnect();
	Streamer_SetTickRate(40);

	StartupResetOwners();
	VehicleShopFillLists();
	StartupFillSkinShops();
	DatabaseLoadWorld();

	StartupSetServerRules();
	StartupCreateMenus();
	StartupCreateSiteTextdraw();

	GangInit();
	TeleportCreateAll();
	WorldCreateAll();
	WorldCreateActors();
	StockInit();
	CasinoCreateTables();
	g_news_money = 3;

	StartupResetPlayers();

	for(new i = 1; i < MAX_GROUND_ITEMS; ++i) // free ids of dropped items
		g_ground_item_id[i - 1] = i;


	SetWorldTime(19);
	AddPlayerClass(0, 2526.5283, 464.6654, 2635.8408, 0, WEAPON_FIST, 0, WEAPON_FIST, 0, WEAPON_FIST, 0);
	StartupStartTimers();

	g_server_access = true;
	print("Всё готово");


	return 1;
}


public OnGameModeExit()
{
	TimerStop(g_timers_unix);
	TimerStop(g_timer_anticheat);
	TimerStop(g_timer_mover);
	TextDrawDestroy(g_site_textdraw);

	for(new i = 0; i < MAX_PLAYERS; i++)
		PlayerReset(i);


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
