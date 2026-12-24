#if defined _house_house_data_included
	#endinput
#endif
#define _house_house_data_included

// City, garage and class names, the state of every house.

stock const CITY_NAMES[MAX_CITIES][] =
{
	"Los Santos",
	"San Fierro",
	"Las Venturas"
};

stock const HOUSE_GARAGE[][] =
{
	"Отсутствует",
	"Есть"
};

stock const HOUSE_CLASS[MAX_HOUSE_CLASSES][] =
{
	"Эконом",
	"Эконом(+)",
	"Средний",
	"Люкс",
	"Де Люкс"
};

enum E_HOUSE_INFO
{
	hi_id, // ид дома
	hi_owned, // ник владельца
	hi_value, // цена дома
	hi_interior, // id интерьера
	hi_lock, // статус закрыт\открыт
	hi_takings, // налоги дома
	hi_class, // класс дома
	hi_rooms,
	hi_floors,
	hi_pickup,
	hi_icon,
	Text3D:hi_garage_label,
	// ========================
	Float:hi_entrancex, // вход Х
	Float:hi_entrancey, // вход Y
	Float:hi_entrancez, // вход Z
	Float:hi_exitx, // выход X
	Float:hi_exity, // выход Y
	Float:hi_exitz, // выход Z
	// ===транспорт возле дома===
	hi_city,
	hi_garage,
	Float:hi_car_pos[MAX_COORDS_ANGLE],
	Float:hi_garage_enter[MAX_COORDS],
	Float:hi_garage_exit[MAX_COORDS_ANGLE],
	Float:hi_garage_car_pos[MAX_COORDS_ANGLE],
	// плата по неделям	дням
	hi_cash,
	hi_items[INV_CELLS],
	hi_amounts[INV_CELLS],
	hi_inv_slots,
	hi_owner_slots

}

new g_house_info[MAX_HOUSE][E_HOUSE_INFO]; // сколько домов на сервере

// What a player was offered to buy: the house and its price.
new g_house_sell_id[MAX_PLAYERS];
new g_house_sell_price[MAX_PLAYERS];
