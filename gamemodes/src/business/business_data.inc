#if defined _business_business_data_included
	#endinput
#endif
#define _business_business_data_included

// The state of every business and fuel station.

enum BusinessEnum
{
	bID,
	bOwned,
	bMessage[64],
	bEnterProdPrice,
	Float:bEntranceX,
	Float:bEntranceY,
	Float:bEntranceZ,
	Float:bExitX,
	Float:bExitY,
	Float:bExitZ,
	bBuyPrice,
	bEntranceCost,
	bCash,// общак денег бизнеса
	bLocked,
	bInterior,
	bProducts,
	bMaxProducts,
	bMaxProducts2,
	bPriceProd,
	bClass,
	//0 - бургершоты
	//1 - пицерии
	//2 - закусочные
	//3 - магазины
	//4 - Клубы бары рестораны
	//5 - 10 Фермы
	
	bTakings,// налоги
	bVirtual,
	bIcon,
	bPickup,
	Text3D:b3Dtext,
	Float:bBarX,
	Float:bBarY,
	Float:bBarZ,
	bMafia,
	bFarmStock,
	bCity
	// bCasino_Table[9]
};
new g_BusinessInfo[MAX_BUSINESSES][BusinessEnum];//сколько домов на сервере
//============================бензоправки====================

enum GasStationEnum
{
	b2id,
	b2Owned,//ник владельца
	b2Message[24],
	b2Lock,//проверка открыт\закрыт
	Float: b2Fill_X,
	Float: b2Fill_Y,
	Float: b2Fill_Z,
	b2Cash,
	b2Price,//цена бизнеса
	b2FuelPrice,//цена топлива
	b2Pump[6],
	Float: b2PumpX[6],
	Float: b2PumpY[6],
	Float: b2PumpZ[6],
	Float: b2PumpRot[6],
	Text3D:b2Label[7],
	b2Object[6],
	b2PurchasePrice,
	b2Class,
	b2Takings,
	b2FuelAmount,
	b2MaxFuel,
	b2Mafia,
	b2City,
	b2Icon
};
new g_GasStationInfo[MAX_GAS_STATIONS][GasStationEnum];

enum PumpClassEnum
{
	pcModel, // a pump is kept as the model of its object
	pcPrice,
	pcName[12]
};

stock const PUMP_CLASSES[][PumpClassEnum] =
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
};
new g_NumberBiz[MAX_PLAYERS];
new g_SellPrice[MAX_PLAYERS];//0

new g_FloodTickBIZS[MAX_PLAYERS];
new g_FloodUnloadItems[MAX_PLAYERS];
