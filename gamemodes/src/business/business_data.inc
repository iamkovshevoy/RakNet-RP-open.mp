#if defined _business_business_data_included
	#endinput
#endif
#define _business_business_data_included

// The state of every business and fuel station.

const LEN_BUSINESS_MESSAGE = 64;
const LEN_STATION_MESSAGE = 24;
const LEN_PUMP_NAME = 12;

enum E_BUSINESS_INFO
{
	bi_id,
	bi_owned,
	bi_message[LEN_BUSINESS_MESSAGE],
	bi_enter_prod_price,
	Float:bi_entrance_x,
	Float:bi_entrance_y,
	Float:bi_entrance_z,
	Float:bi_exit_x,
	Float:bi_exit_y,
	Float:bi_exit_z,
	bi_buy_price,
	bi_entrance_cost,
	bi_cash, // общак денег бизнеса
	bi_locked,
	bi_interior,
	bi_products,
	bi_max_products,
	bi_max_products2,
	bi_price_prod,
	bi_class,
	// 0 - бургершоты
	// 1 - пицерии
	// 2 - закусочные
	// 3 - магазины
	// 4 - Клубы бары рестораны
	// 5 - 10 Фермы

	bi_takings, // налоги
	bi_virtual,
	bi_icon,
	bi_pickup,
	Text3D:bi_label,
	Float:bi_bar_x,
	Float:bi_bar_y,
	Float:bi_bar_z,
	bi_mafia,
	bi_farm_stock,
	bi_city
	// bCasino_Table[9]
}

new g_business_info[MAX_BUSINESSES][E_BUSINESS_INFO]; // сколько домов на сервере
// ============================бензоправки====================

enum E_GAS_STATION
{
	gs_id,
	gs_owned, // ник владельца
	gs_message[LEN_STATION_MESSAGE],
	gs_lock, // проверка открыт\закрыт
	Float:gs_fill_x,
	Float:gs_fill_y,
	Float:gs_fill_z,
	gs_cash,
	gs_price, // цена бизнеса
	gs_fuel_price, // цена топлива
	gs_pump[MAX_PUMPS],
	Float:gs_pump_x[MAX_PUMPS],
	Float:gs_pump_y[MAX_PUMPS],
	Float:gs_pump_z[MAX_PUMPS],
	Float:gs_pump_rot[MAX_PUMPS],
	Text3D:gs_label[MAX_PUMPS + 1],
	gs_object[MAX_PUMPS],
	gs_purchase_price,
	gs_class,
	gs_takings,
	gs_fuel_amount,
	gs_max_fuel,
	gs_mafia,
	gs_city,
	gs_icon
}

new g_gas_station_info[MAX_GAS_STATIONS][E_GAS_STATION];

enum E_PUMP_CLASS
{
	pc_model, // a pump is kept as the model of its object
	pc_price,
	pc_name[LEN_PUMP_NAME]
}

stock const PUMP_CLASSES[][E_PUMP_CLASS] =
{
	{1244, 5000, "Мини"}, // the oldest one
	{3465, 10000, "Стандарт"},
	{1676, 15000, "Люкс"} // with 3 nozzles
};

// per player: 1 - business, 2 - fuel station; the price offered
enum // what is offered by /sellbiz
{
	OFFER_NONE,
	OFFER_BUSINESS,
	OFFER_STATION
}
new g_number_biz[MAX_PLAYERS];
new g_sell_price[MAX_PLAYERS]; // 0

new g_flood_tick_business[MAX_PLAYERS];
new g_flood_unload_items[MAX_PLAYERS];
