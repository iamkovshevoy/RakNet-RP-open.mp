#if defined _nav_gps_dialogs_included
	#endinput
#endif
#define _nav_gps_dialogs_included

// The navigator: a tree of menus, at the ends of it are places on the map. A new place is one row of GPS_ROWS.

const LEN_GPS_TEXT = 64;

const Float:GPS_PLACE_RADIUS = 20.0;
const Float:GPS_PROPERTY_RADIUS = 8.0;
const Float:GPS_STOP_DISTANCE = 300.0;

static enum // what a row does; not negative - opens this menu
{
	GPS_NONE = -20,
	GPS_POINT,
	GPS_MY_PROPERTY,
	GPS_FIND_BUSINESS,
	GPS_FIND_STATION,
	GPS_FIND_HOUSE,
	GPS_NEAREST_STOP,
	GPS_SWITCH_OFF
}


static enum
{
	GPS_MENU_MAIN = 0,
	GPS_MENU_HIRING,
	GPS_MENU_WORK,
	GPS_MENU_MINER,
	GPS_MENU_LUMBER,
	GPS_MENU_PACKER,
	GPS_MENU_FARMER,
	GPS_MENU_TAXI,
	GPS_MENU_MECHANIC,
	GPS_MENU_BUS,
	GPS_MENU_TRUCKER,
	GPS_MENU_FACTIONS,
	GPS_MENU_CITY,
	GPS_MENU_LAW,
	GPS_MENU_HEALTH,
	GPS_MENU_ARMY,
	GPS_MENU_NEWS,
	GPS_MENU_GANGS,
	GPS_MENU_MAFIA,
	GPS_MENU_BIKERS,
	GPS_MENU_PLACES,
	GPS_MENU_RENT,
	GPS_MENU_GUNS,
	GPS_MENU_RANGES,
	GPS_MENU_FUN,
	GPS_MENU_CLOTHES,
	GPS_MENU_CASINO,
	GPS_MENU_CAR_SHOPS,
	GPS_MENU_SEARCH,
	MAX_GPS_MENUS
}

static enum E_GPS_MENU
{
	gm_parent,
	gm_title[LEN_GPS_TEXT]
}

static const GPS_MENUS[MAX_GPS_MENUS][E_GPS_MENU] =
{
	{GPS_NONE, "GPS-навигатор: Главное меню"},
	{GPS_MENU_MAIN, "GPS-навигатор: Трудоустройство"},
	{GPS_MENU_MAIN, "GPS-навигатор: По работе"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Шахтер"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Лесоруб"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Упаковщик продуктов"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Фермер"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Таксист"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Механик"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Водитель автобуса"},
	{GPS_MENU_WORK, "GPS-навигатор: По работе, Дальнобойщик"},
	{GPS_MENU_MAIN, "GPS-навигатор: Базы организаций"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Городская администрация"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Правоохранительные органы"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Министерство здравоохранения"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Министерство обороны"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, СМИ"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Уличные группировки"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Преступные синдикаты"},
	{GPS_MENU_FACTIONS, "GPS-навигатор: Базы организаций, Мотоклубы"},
	{GPS_MENU_MAIN, "GPS-навигатор: Общественные места"},
	{GPS_MENU_PLACES, "GPS-навигатор: Общественные места, Аренды транспорта"},
	{GPS_MENU_PLACES, "GPS-навигатор: Общественные места, Магазины оружия"},
	{GPS_MENU_PLACES, "GPS-навигатор: Общественные места, Полигоны"},
	{GPS_MENU_MAIN, "GPS-навигатор: Развлекательные центры"},
	{GPS_MENU_FUN, "GPS-навигатор: Развлекательные центры, Магазины одежды"},
	{GPS_MENU_FUN, "GPS-навигатор: Развлекательные центры, Казино"},
	{GPS_MENU_MAIN, "GPS-навигатор: Авто и Мото салоны"},
	{GPS_MENU_MAIN, "Поиск недвижимости"}
};

static enum E_GPS_ROW
{
	gr_menu,
	gr_text[LEN_GPS_TEXT],
	gr_action,
	Float:gr_x,
	Float:gr_y,
	Float:gr_z
}

static const GPS_ROWS[][E_GPS_ROW] =
{
	{GPS_MENU_MAIN, "Автошкола", GPS_POINT, -2026.6387, -101.9918, 35.1641},
	{GPS_MENU_MAIN, "Трудоустройство", GPS_MENU_HIRING},
	{GPS_MENU_MAIN, "По работе", GPS_MENU_WORK},
	{GPS_MENU_MAIN, "Базы организаций", GPS_MENU_FACTIONS},
	{GPS_MENU_MAIN, "Общественные места", GPS_MENU_PLACES},
	{GPS_MENU_MAIN, "Развлекательные центры", GPS_MENU_FUN},
	{GPS_MENU_MAIN, "Авто и Мото салоны", GPS_MENU_CAR_SHOPS},
	{GPS_MENU_MAIN, "Поиск недвижимости", GPS_MENU_SEARCH},
	{GPS_MENU_MAIN, "Моя недвижимость", GPS_MY_PROPERTY},
	{GPS_MENU_MAIN, "Поиск ближайшей остановки", GPS_NEAREST_STOP},
	{GPS_MENU_MAIN, "Отключить GPS-навигатор", GPS_SWITCH_OFF},
	{GPS_MENU_HIRING, "Шахта\t\t\t\t\t[1 уровень]", GPS_POINT, 588.2342, 869.7275, -42.4973},
	{GPS_MENU_HIRING, "Лесопилка\t\t\t\t\t[1 уровень]", GPS_POINT, -491.6603, -188.9370, 78.3401},
	{GPS_MENU_HIRING, "Продуктовый завод\t\t\t[1 уровень]", GPS_POINT, -95.6248, -312.1440, 1.4297},
	{GPS_MENU_HIRING, "Ферма №50\t\t\t\t[1 уровень]", GPS_POINT, 1051.7400, -346.0770, 73.9922},
	{GPS_MENU_HIRING, "Ферма №72\t\t\t\t[1 уровень]", GPS_POINT, -1060.7734, -1205.4852, 129.3005},
	{GPS_MENU_HIRING, "Ферма №73\t\t\t\t[1 уровень]", GPS_POINT, -13.0378, 47.9345, 3.1172},
	{GPS_MENU_HIRING, "Ферма №74\t\t\t\t[1 уровень]", GPS_POINT, -103.9783, 9.2447, 3.1172},
	{GPS_MENU_HIRING, "Ферма №75\t\t\t\t[1 уровень]", GPS_POINT, 1945.6498, 162.9189, 37.2205},
	{GPS_MENU_HIRING, "Ферма №79\t\t\t\t[1 уровень]", GPS_POINT, -382.6167, -1438.8872, 26.0221},
	{GPS_MENU_HIRING, "Бюро вакансий г. Лос-Сантос\t\t[2+ уровень]", GPS_POINT, 1797.3448, -1284.6470, 13.6152},
	{GPS_MENU_HIRING, "Бюро вакансий г. Сан-Фиерро\t\t[2+ уровень]", GPS_POINT, -1885.2505, 827.1946, 35.1742},
	{GPS_MENU_HIRING, "Бюро вакансий г. Лас-Вентурас\t\t[2+ уровень]", GPS_POINT, 2581.6572, 1064.5710, 10.8203},
	{GPS_MENU_WORK, "Шахтер", GPS_MENU_MINER},
	{GPS_MENU_WORK, "Лесоруб", GPS_MENU_LUMBER},
	{GPS_MENU_WORK, "Упаковщик продуктов", GPS_MENU_PACKER},
	{GPS_MENU_WORK, "Фермер", GPS_MENU_FARMER},
	{GPS_MENU_WORK, "Таксист", GPS_MENU_TAXI},
	{GPS_MENU_WORK, "Механик", GPS_MENU_MECHANIC},
	{GPS_MENU_WORK, "Водитель автобуса", GPS_MENU_BUS},
	{GPS_MENU_WORK, "Дальнобойщик", GPS_MENU_TRUCKER},
	{GPS_MENU_MINER, "Место продажи руды", GPS_POINT, 581.3172, 865.0305, -43.4942},
	{GPS_MENU_LUMBER, "Место продажи древесины", GPS_POINT, -440.9192, -60.0286, 59.0379},
	{GPS_MENU_PACKER, "Место продажи продуктов", GPS_POINT, -123.7823, -313.1118, 2.7646},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №50", GPS_POINT, 1051.7400, -346.0770, 73.9922},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №72", GPS_POINT, -1060.7734, -1205.4852, 129.3005},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №73", GPS_POINT, -13.0378, 47.9345, 3.1172},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №74", GPS_POINT, -103.9783, 9.2447, 3.1172},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №75", GPS_POINT, 1945.6498, 162.9189, 37.2205},
	{GPS_MENU_FARMER, "Место продажи урожая ферма №79", GPS_POINT, -382.6167, -1438.8872, 26.0221},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №50", GPS_POINT, 1059.5210, -345.8997, 73.9922},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №72", GPS_POINT, -1061.6105, -1195.4381, 129.8281},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №73", GPS_POINT, -10.3708, 55.0661, 3.1172},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №74", GPS_POINT, -101.2183, 16.6269, 3.1172},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №75", GPS_POINT, 1938.3496, 165.5065, 37.2813},
	{GPS_MENU_FARMER, "Загрузка товаров на экспорт ферма №79", GPS_POINT, -382.9778, -1426.2318, 26.3193},
	{GPS_MENU_FARMER, "Продажа товаров на экспорт", GPS_POINT, -1671.9772, -44.2212, 3.5743},
	{GPS_MENU_TAXI, "Автопарк г. Лос-Сантос", GPS_POINT, 925.8234, -1221.7650, 16.9755},
	{GPS_MENU_TAXI, "Автопарк г. Сан-Фиерро", GPS_POINT, -1912.9785, -858.9160, 32.0234},
	{GPS_MENU_TAXI, "Автопарк г. Лас-Вентурас", GPS_POINT, 2797.7944, 1313.2975, 10.7500},
	{GPS_MENU_MECHANIC, "Стоянка механиков г. Лос-Сантос", GPS_POINT, 1637.8805, -1151.5593, 23.9063},
	{GPS_MENU_BUS, "Автопарк г. Лос-Сантос", GPS_POINT, 925.8234, -1221.7650, 16.9755},
	{GPS_MENU_BUS, "Автопарк г. Сан-Фиерро", GPS_POINT, -1912.9785, -858.9160, 32.0234},
	{GPS_MENU_BUS, "Автопарк г. Лас-Вентурас", GPS_POINT, 2797.7944, 1313.2975, 10.7500},
	{GPS_MENU_TRUCKER, "Аренда грузовиков г. Лос-Сантос", GPS_POINT, 2234.2913, -2214.8408, 13.5469},
	{GPS_MENU_TRUCKER, "Аренда грузовиков г. Сан-Фиерро", GPS_POINT, -1754.0349, -116.3645, 3.5547},
	{GPS_MENU_TRUCKER, "Нефтезавод\t\t\t\t[Покупка: Бензин]", GPS_POINT, 263.4598, 1410.9805, 10.5931},
	{GPS_MENU_TRUCKER, "Продуктовый завод\t\t\t[Покупка: Продукты]", GPS_POINT, -159.2197, -289.7220, 3.9053},
	{GPS_MENU_TRUCKER, "Лесопилка\t\t\t\t\t[Покупка: Древесина]", GPS_POINT, -466.0717, -50.4263, 59.9630},
	{GPS_MENU_TRUCKER, "Шахта\t\t\t\t\t[Покупка: Руда]", GPS_POINT, 361.8387, 859.8331, 20.4063},
	{GPS_MENU_TRUCKER, "Завод по переработке руды\t\t[Покупка: Детали оружия]", GPS_POINT, -1056.0856, -607.2484, 32.0078},
	{GPS_MENU_TRUCKER, "Склад древесины\t\t\t\t[Продажа: Древесина]", GPS_POINT, -1967.9910, -2441.0476, 30.6250},
	{GPS_MENU_TRUCKER, "Завод по переработке руды\t\t[Продажа: Руда]", GPS_POINT, -1056.0856, -607.2484, 32.0078},
	{GPS_MENU_TRUCKER, "Завод \"КАСС\"\t\t\t\t[Продажа: Детали оружия]", GPS_POINT, 2519.8621, 2821.7026, 10.8203},
	{GPS_MENU_FACTIONS, "Городская администрация", GPS_MENU_CITY},
	{GPS_MENU_FACTIONS, "Правоохранительные органы", GPS_MENU_LAW},
	{GPS_MENU_FACTIONS, "Министерство здравоохранения", GPS_MENU_HEALTH},
	{GPS_MENU_FACTIONS, "Министерство обороны", GPS_MENU_ARMY},
	{GPS_MENU_FACTIONS, "Средства массовой информации", GPS_MENU_NEWS},
	{GPS_MENU_FACTIONS, "Уличные группировки", GPS_MENU_GANGS},
	{GPS_MENU_FACTIONS, "Преступные синдикаты", GPS_MENU_MAFIA},
	{GPS_MENU_FACTIONS, "Мотоклубы", GPS_MENU_BIKERS},
	{GPS_MENU_CITY, "Мэрия г. Лос-Сантос", GPS_POINT, 1481.1493, -1765.4012, 18.7958},
	{GPS_MENU_CITY, "Мэрия г. Сан-Фиерро", GPS_POINT, -2763.7742, 375.7408, 6.1737},
	{GPS_MENU_CITY, "Мэрия г. Лас-Вентурас", GPS_POINT, 2575.4783, 1322.6144, 10.8203},
	{GPS_MENU_LAW, "The Federal Bureau of Investigation", GPS_POINT, 1042.7075, 1017.7610, 11.0000},
	{GPS_MENU_LAW, "Полицейский Департамент г. Лос-Сантос", GPS_POINT, 1552.5372, -1675.5155, 16.1953},
	{GPS_MENU_LAW, "Полицейский Департамент г. Cан-Фиерро", GPS_POINT, -1605.6377, 712.7253, 13.8714},
	{GPS_MENU_LAW, "Полицейский Департамент г. Лас Вентурас", GPS_POINT, 2337.1958, 2456.1357, 14.9688},
	{GPS_MENU_HEALTH, "Центральная больница г. Лос-Сантос", GPS_POINT, 1173.7797, -1325.3245, 15.1953},
	{GPS_MENU_HEALTH, "Центральная больница г. Сан-Фиерро", GPS_POINT, -2654.8350, 637.2375, 14.4531},
	{GPS_MENU_ARMY, "Военная база \"Авианосец\"", GPS_POINT, -1529.8926, 484.4297, 7.1875},
	{GPS_MENU_ARMY, "Военная база \"Зона 51\"", GPS_POINT, 349.2007, 1795.0662, 18.1927},
	{GPS_MENU_NEWS, "San Andreas News", GPS_POINT, -1737.1368, 788.1534, 24.8906},
	{GPS_MENU_GANGS, "Varios Los Aztecas Gang", GPS_POINT, 1684.6879, -2100.8372, 13.8343},
	{GPS_MENU_GANGS, "Los Santos Vagos Gang", GPS_POINT, 2261.0872, -1020.6373, 59.2800},
	{GPS_MENU_GANGS, "Grove Street Gang", GPS_POINT, 2495.2256, -1689.6194, 14.5443},
	{GPS_MENU_GANGS, "The Ballas Gang", GPS_POINT, 2147.2773, -1484.9131, 26.4924},
	{GPS_MENU_GANGS, "The Rifa Gang", GPS_POINT, 2785.0940, -1952.4043, 13.5469},
	{GPS_MENU_MAFIA, "La Cosa Nostra", GPS_POINT, 1126.1981, -2036.9462, 69.8837},
	{GPS_MENU_MAFIA, "Русская мафия", GPS_POINT, -2722.6372, -318.9535, 7.8438},
	{GPS_MENU_MAFIA, "Yakuza", GPS_POINT, 1458.5039, 2773.4233, 10.8203},
	{GPS_MENU_MAFIA, "Triada", GPS_POINT, 2804.7915, 985.4571, 10.7500},
	{GPS_MENU_BIKERS, "Free Souls MC", GPS_POINT, -316.7644, 1772.5778, 43.6406},
	{GPS_MENU_BIKERS, "Hells Angels MC", GPS_POINT, 681.6821, -475.3782, 16.3359},
	{GPS_MENU_PLACES, "Аренды транспорта", GPS_MENU_RENT},
	{GPS_MENU_PLACES, "Магазины оружия", GPS_MENU_GUNS},
	{GPS_MENU_PLACES, "Полигоны", GPS_MENU_RANGES},
	{GPS_MENU_PLACES, "Банк г. Лос-Сантос", GPS_POINT, 1421.9346, -1623.7734, 13.5469},
	{GPS_MENU_PLACES, "Банк г. Сан-Фиерро", GPS_POINT, -2226.1982, 251.9896, 35.3203},
	{GPS_MENU_PLACES, "Банк г. Лас-Вентурас", GPS_POINT, 2447.6887, 2376.2761, 12.1635},
	{GPS_MENU_PLACES, "Центральный склад", GPS_POINT, -2452.8201, 503.9266, 30.0814},
	{GPS_MENU_RENT, "Авто-Мото аренда г. Лос-Сантос, ЖД Вокзал", GPS_POINT, 1789.2001, -1912.9999, 13.3961},
	{GPS_MENU_RENT, "Авто-Мото аренда г. Лос-Сантос, Автосалон", GPS_POINT, 1105.3169, -1741.1211, 13.4357},
	{GPS_MENU_RENT, "Яхты-Катера аренда г. Лос-Сантос", GPS_POINT, 153.7363, -1805.1371, 3.7343},
	{GPS_MENU_RENT, "Авто-Мото аренда г. Сан-Фиерро", GPS_POINT, 1975.9969, 275.3957, 35.1719},
	{GPS_MENU_RENT, "Авто-Мото аренда г. Лас-Вентурас", GPS_POINT, 2107.5471, 1385.5404, 10.8203},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Лос-Сантос", GPS_POINT, 1364.5555, -1279.9104, 13.5469},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Лос-Сантос, Блуберри", GPS_POINT, 239.9796, -178.4072, 1.5781},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Лос-Сантос, Паломино-Крик", GPS_POINT, 2336.7932, 61.8149, 26.4807},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Сан-Фиерро", GPS_POINT, -2626.6372, 212.0828, 4.5984},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Сан-Фиерро, Энджел Пайн", GPS_POINT, -2091.6313, -2461.9246, 30.6250},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" №1 г. Лас-Вентурас", GPS_POINT, 2156.2537, 943.0444, 10.8203},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" №2 г. Лас-Вентурас", GPS_POINT, 2535.8938, 2083.6775, 10.8203},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Лас-Вентурас, Пустынный округ", GPS_POINT, 780.7937, 1871.4159, 4.8842},
	{GPS_MENU_GUNS, "Магазин \"Ammu-Nation\" г. Лас-Вентурас, Форт Карсон", GPS_POINT, -312.5414, 829.8497, 14.2422},
	{GPS_MENU_RANGES, "Полигон №1 г. Лас-Вентурас, Пустынный округ", GPS_POINT, 802.9106, 1683.2520, 5.2813},
	{GPS_MENU_RANGES, "Полигон №2 г. Лас-Вентурас, Форт Карсон", GPS_POINT, -324.0204, 821.1875, 14.2890},
	{GPS_MENU_FUN, "Магазины одежды", GPS_MENU_CLOTHES},
	{GPS_MENU_FUN, "Казино", GPS_MENU_CASINO},
	{GPS_MENU_FUN, "Рынок г. Лос-Сантос", GPS_POINT, 1032.3378, -1901.6360, 13.0170},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Binco\" г. Лос-Сантос", GPS_POINT, 2244.3452, -1665.4791, 15.4766},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Urban\" г. Лос-Сантос", GPS_POINT, 2112.8474, -1211.4552, 23.9629},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Victim\" г. Лос-Сантос", GPS_POINT, 461.7090, -1500.8304, 31.0449},
	{GPS_MENU_CLOTHES, "Магазин одежды \"DS\" г. Лос-Сантос", GPS_POINT, 454.2022, -1477.9883, 30.8141},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Binco\" г. Сан-Фиерро", GPS_POINT, -2373.7747, 910.2440, 45.4453},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Urban\" г. Сан-Фиерро", GPS_POINT, -2489.8647, -29.0940, 25.6172},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Victim\" г. Сан-Фиерро", GPS_POINT, -1694.1735, 951.2235, 24.8906},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Binco\" г. Лас-Вентурас", GPS_POINT, 2101.8928, 2257.4624, 11.0234},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Binco\" г. Лас-Вентурас", GPS_POINT, 1657.0371, 1733.3583, 10.8281},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Urban\" г. Лас-Вентурас", GPS_POINT, 2779.7532, 2453.8955, 11.0625},
	{GPS_MENU_CLOTHES, "Магазин одежды \"Victim\" г. Лас-Вентурас", GPS_POINT, 2802.9058, 2430.7441, 11.0625},
	{GPS_MENU_CASINO, "Казино \"4 Драконка\"", GPS_POINT, 2022.1818, 1007.8424, 10.8203},
	{GPS_MENU_CASINO, "Казино \"Калигула\"", GPS_POINT, 2194.2966, 1677.2876, 12.3672},
	{GPS_MENU_CASINO, "Казино \"Клоунс Покет\"", GPS_POINT, 2224.4739, 1837.2283, 10.8203},
	{GPS_MENU_CAR_SHOPS, "Черный рынок\t\t\t\t[Лоурайдеры]", GPS_POINT, -2111.8074, -2414.9524, 31.2588},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Лос-Сантос\t\t\t[Легковые]", GPS_POINT, 1154.0300, -1772.6777, 16.5992},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Лос-Сантос\t\t\t[Вагончики]", GPS_POINT, 2131.8584, -1151.3237, 24.0606},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Сан-Фиерро\t\t\t[Кабриолеты]", GPS_POINT, -1988.2273, 1039.0101, 55.7266},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Сан-Фиерро\t\t\t[Мотоциклы]", GPS_POINT, -2717.8606, 195.2175, 4.3418},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Лас-Вентурас\t\t\t[Внедорожники]", GPS_POINT, 2474.5857, 1024.2528, 10.8203},
	{GPS_MENU_CAR_SHOPS, "Автосалон г. Лас-Вентурас\t\t\t[Спортивные]", GPS_POINT, 2200.7959, 1394.8063, 11.0625},
	{GPS_MENU_SEARCH, "Поиск предприятий", GPS_FIND_BUSINESS},
	{GPS_MENU_SEARCH, "Поиск заправочных станций", GPS_FIND_STATION},
	{GPS_MENU_SEARCH, "Поиск дома", GPS_FIND_HOUSE}
};

static g_gps_menu[MAX_PLAYERS]; // the opened menu
static g_gps_search[MAX_PLAYERS]; // GPS_FIND_*

static stock GpsShow(playerid, menu)
{
	new
		body[700],
		count;

	for(new i = 0; i < sizeof GPS_ROWS; i++)
	{
		if(GPS_ROWS[i][gr_menu] != menu)
			continue;


		count++;

		if(count > 1)
			strcat(body, "\n");


		if(GPS_ROWS[i][gr_action] != GPS_SWITCH_OFF)
			format(body, sizeof body, "%s%i. » ", body, count);


		strcat(body, GPS_ROWS[i][gr_text]);
	}


	g_gps_menu[playerid] = menu;


	return Dialog_Open(playerid, Dialog:GpsMenu, DIALOG_STYLE_LIST, GPS_MENUS[menu][gm_title], body, "Выбрать", menu == GPS_MENU_MAIN ? "Выход" : "Назад");
}


stock GpsOpenMenu(playerid)
{
	return GpsShow(playerid, GPS_MENU_MAIN);
}


CMD:gps(playerid)
{
	new model = g_vehicle_info[GetPlayerVehicleID(playerid)][vi_model];

	if(g_player_info[playerid][pi_interior] != 0)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Нет сигнала со спутником, выйдите на улицу");


	if(g_transport_duty[playerid] != 0 && g_transport_duty[playerid] != 4)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда временно вам не доступна");


	if(g_practice[playerid] == 1 || model == 548 || model == 433)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] Эта команда временно вам не доступна*");


	if(g_wanted_mission[playerid] != -1)
		return SendClientMessage(playerid, COLOR_WARNING, "[!] У вас включен бортовой компьютер");


	GpsOpenMenu(playerid);


	return 1;
}


static stock GpsFindStop(playerid)
{
	new
		Float:best = GPS_STOP_DISTANCE,
		nearest = -1;

	for(new i = 0; i < sizeof BUS_STOP; i++)
	{
		new const Float:distance = GetPlayerDistanceFromPoint(playerid, BUS_STOP[i][0], BUS_STOP[i][1], BUS_STOP[i][2]);

		if(distance >= best)
			continue;


		best = distance;
		nearest = i;
	}


	if(nearest == -1)
		return SendClientMessage(playerid, COLOR_DANGER, "В радиусе 300 метров нет ближайших остановок");


	GpsStart(playerid, 1, BUS_STOP[nearest][0], BUS_STOP[nearest][1], BUS_STOP[nearest][2], 0.0, 0.0, 0.0, GPS_PROPERTY_RADIUS);


	return SendClientMessage(playerid, COLOR_DANGER, "Вы находитесь в %0.0f метрах от ближайшей остановки", best);
}


static stock GpsAskNumber(playerid, search)
{
	new text[32] = "Введите номер бизнеса";

	if(search == GPS_FIND_STATION)
		text = "Введите номер азс";

	else if(search == GPS_FIND_HOUSE)
		text = "Введите номер дома";


	g_gps_search[playerid] = search;


	return Dialog_Open(playerid, Dialog:GpsFindNumber, DIALOG_STYLE_INPUT, "Поиск недвижимости", text, "Поиск", "Назад");
}


static stock GpsDoRow(playerid, row)
{
	new const action = GPS_ROWS[row][gr_action];

	switch(action)
	{
		case GPS_POINT:
			GpsStart(playerid, 1, GPS_ROWS[row][gr_x], GPS_ROWS[row][gr_y], GPS_ROWS[row][gr_z], 0.0, 0.0, 0.0, GPS_PLACE_RADIUS);

		case GPS_MY_PROPERTY:
			Dialog_Open(playerid, Dialog:MyProperty, DIALOG_STYLE_LIST, "Мои владения", "1. » Дом\n2. » Бизнес\n3. » Заправка", "Выбрать", "Назад");

		case GPS_FIND_BUSINESS, GPS_FIND_STATION, GPS_FIND_HOUSE:
			GpsAskNumber(playerid, action);

		case GPS_NEAREST_STOP:
			GpsFindStop(playerid);

		case GPS_SWITCH_OFF:
		{
			GpsStop(playerid);
			g_wanted_mission[playerid] = -1;
			SendClientMessage(playerid, COLOR_DANGER, "GPS отключен");
		}

		default:
			GpsShow(playerid, action);
	}

	return 1;
}


DialogResponse:GpsMenu(playerid, response, listitem, inputtext[])
{
	new const menu = g_gps_menu[playerid];

	if(!response)
		return menu == GPS_MENU_MAIN ? 1 : GpsShow(playerid, GPS_MENUS[menu][gm_parent]);


	new left = listitem;

	for(new i = 0; i < sizeof GPS_ROWS; i++)
	{
		if(GPS_ROWS[i][gr_menu] == menu && left-- == 0)
			return GpsDoRow(playerid, i);
	}


	return 1;
}


// false - there is no property with this number
static stock bool:GpsFindProperty(search, id, &Float:x, &Float:y, &Float:z)
{
	if(id <= 0)
		return false;


	switch(search)
	{
		case GPS_FIND_BUSINESS:
		{
			if(id >= MAX_BUSINESSES)
				return false;


			x = g_business_info[id][bi_entrance_x], y = g_business_info[id][bi_entrance_y], z = g_business_info[id][bi_entrance_z];
		}

		case GPS_FIND_STATION:
		{
			if(id >= MAX_GAS_STATIONS)
				return false;


			x = g_gas_station_info[id][gs_fill_x], y = g_gas_station_info[id][gs_fill_y], z = g_gas_station_info[id][gs_fill_z];
		}

		case GPS_FIND_HOUSE:
		{
			if(id >= MAX_HOUSE)
				return false;


			x = g_house_info[id][hi_entrancex], y = g_house_info[id][hi_entrancey], z = g_house_info[id][hi_entrancez];
		}
	}


	return x != 0.0 || y != 0.0;
}


DialogResponse:GpsFindNumber(playerid, response, listitem, inputtext[])
{
	if(!response)
		return GpsShow(playerid, GPS_MENU_SEARCH);


	new const search = g_gps_search[playerid];
	new
		id,
		Float:x,
		Float:y,
		Float:z;

	if(sscanf(inputtext, "i", id))
		return GpsAskNumber(playerid, search);


	if(!GpsFindProperty(search, id, x, y, z))
	{
		SendClientMessage(playerid, COLOR_WARNING, "По этому адресу ничего нет");

		return GpsAskNumber(playerid, search);
	}


	return GpsStart(playerid, 1, x, y, z, 0.0, 0.0, 0.0, GPS_PROPERTY_RADIUS);
}
