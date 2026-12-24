#if defined _jobs_jobs_data_included
	#endinput
#endif
#define _jobs_jobs_data_included

// State of the jobs: bus, taxi, mechanic, driving school, work on foot.

// ======== автобусы ========
new g_bus_point[MAX_PLAYERS];
new bool:g_at_bus_stop[MAX_PLAYERS];
new g_transport_duty[MAX_PLAYERS];
new g_bus_route_number[MAX_PLAYERS];
new g_transport_fare[MAX_PLAYERS];
new g_taxi_fare = 6;
new g_payday_value[MAX_PLAYERS];
new g_bus_stop_time[MAX_PLAYERS];
new g_bus_stop[MAX_PLAYERS];

new g_last_bus[MAX_PLAYERS]; // ид последнего автобуса
new g_taxi_cash[MAX_PLAYERS]; // 0
// ======== Такси ========

new g_transport_driver[MAX_PLAYERS];
new Float:g_drive_distance[MAX_PLAYERS];
new Float:g_taxi_pos[MAX_PLAYERS][MAX_COORDS]; // where the way of this passenger was last counted

// ======== Механник ========
new g_job_duty[MAX_PLAYERS];
////////////////////////////////////
new g_player_exit_count[MAX_PLAYERS];

// ================автошкола============
new g_practice[MAX_PLAYERS];
new g_practice_check_point[MAX_PLAYERS];
new g_tut_state[MAX_PLAYERS];
new g_traffic_rules_area;

// ======== Работа пешком: лесопилка, шахта, завод, баржа, КАСС ========
new g_player_enter_check[MAX_PLAYERS]; // 0
new g_player_job_key[MAX_PLAYERS]; // 0
new g_player_job_count[MAX_PLAYERS]; // 0
enum // jobs on foot
{
	FOOT_JOB_SAWMILL,
	FOOT_JOB_MINE,
	FOOT_JOB_FACTORY,
	FOOT_JOB_BARGE,
	FOOT_JOB_ARMS,
	MAX_FOOT_JOBS
}
new bool:g_player_unofficial_job[MAX_PLAYERS][MAX_FOOT_JOBS];

enum // warehouses in g_loading_stock
{
	STOCK_FOOD,
	STOCK_BARGE_WEAPONS,
	STOCK_WEAPON_PARTS,
	STOCK_WOOD,
	STOCK_ORE,
	MAX_STOCKS
}
new g_loading_stock[MAX_STOCKS]; // changed only by StockChange
// 0 - Продуктовый завод
// 1 - Баржа
// 2 - КАСС
// 3 - Лесопилка
// 4 - Шахта

stock const Float:JOB_SAWMILL_POINTS[][MAX_COORDS] =
{
	{-563.0367, -106.5677, 65.4439},
	{-573.2440, -106.2083, 66.2621},
	{-572.6823, -101.9395, 65.4923},
	{-579.4630, -97.6084, 65.1747},
	{-568.9230, -97.2410, 64.3722},
	{-559.4387, -96.8236, 63.8189},
	{-572.1262, -68.9813, 64.5350},
	{-565.3219, -68.6399, 64.2583},
	{-496.7630, -109.4719, 63.9005},
	{-489.6275, -110.2554, 63.7075},
	{-480.1865, -111.5341, 63.5065},
	{-487.5770, -118.9215, 65.0457},
	{-479.7275, -119.8894, 64.9593},
	{-469.6080, -121.3439, 64.9010},
	{-528.3785, -152.9892, 76.6940},
	{-535.8656, -152.5305, 76.9218},
	{-543.3917, -152.0632, 77.1496}
};

stock const Float:JOB_MINE_POINTS[][MAX_COORDS] =
{
	{561.9516, 839.4853, 2985.3904},
	{565.8905, 836.6746, 2985.4827},
	{572.4395, 836.5192, 2985.4534},
	{580.1362, 837.4330, 2985.4336},
	{591.3818, 830.8329, 2988.1611},
	{586.6104, 830.9431, 2988.6919},
	{580.7445, 831.9059, 2987.7769},
	{569.9788, 825.0233, 2988.8296},
	{572.2498, 827.1823, 2988.4705},
	{565.8920, 829.3283, 2988.8018}
};

stock const Float:JOB_FACTORY_POINTS[][MAX_COORDS] =
{
	{2558.5881, -1295.8517, 1044.1250},
	{2556.1011, -1295.8510, 1044.1250},
	{2553.7939, -1295.8531, 1044.1250},
	{2544.3843, -1295.8563, 1044.1250},
	{2541.9963, -1295.8523, 1044.1250},
	{2542.2380, -1290.9963, 1044.1250},
	{2544.4521, -1290.9703, 1044.1250},
	{2553.8679, -1291.0043, 1044.1250},
	{2556.1863, -1291.0042, 1044.1250},
	{2558.4622, -1290.9938, 1044.1250}
};

stock const Float:JOB_BARGE_POINTS[][MAX_COORDS] =
{
	{-1394.3784, 1497.6191, 1.8735}, // место зоны 22
	{-1406.1553, 1497.8530, 1.8672}, // место зоны 22
	{-1417.5345, 1497.8535, 1.8672}, // место зоны 22
	{-1407.7125, 1481.8424, 1.8672}, // место зоны 22
	{-1394.4941, 1480.8812, 1.8672} // место зоны 22
};
