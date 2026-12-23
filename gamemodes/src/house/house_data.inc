#if defined _house_house_data_included
	#endinput
#endif
#define _house_house_data_included

// City, garage and class names, the state of every house.

stock const CITY_NAMES[3][] = 
{
	"Los Santos",
	"San Fiero",
	"Las Venturas"
};

stock const HOUSE_GARAGE[2][] = 
{
	"Отсутствует",
	"Есть"
};

stock const HOUSE_CLASS[5][] = 
{
	"Эконом",
	"Эконом(+)",
	"Средний",
	"Люкс",
	"Де Люкс"
};

enum HouseEnum
{
	hID,//ид дома
	hOwned,//ник владельца
	hValue,//цена дома
	hInt,//id интерьера
	hLock,//статус закрыт\открыт
	hTakings,//налоги дома
	hClass,//класс дома
	hRooms,
	hFloors,
	hPickup,
	hIcon,
	Text3D:hGarageLabel,
	//========================
	Float:hEntrancex,//вход Х
	Float:hEntrancey,//вход Y
	Float:hEntrancez,//вход Z
	Float:hExitx,//выход X
	Float:hExity,//выход Y
	Float:hExitz,//выход Z
	//===транспорт возле дома===
	hCity,
	hGarage,
	Float:hCarPos[4],
	Float:hGarageEnter[3],
	Float:hGarageExit[4],
	Float:hGarageCarPos[4],
	//плата по неделям	дням
	hCash,
	hInventory[48],
	hInventory_Value[48],
	hInv_Slots,
	hOwner_Slots
	
};

new g_HouseInfo[MAX_HOUSE][HouseEnum];//сколько домов на сервере

// What a player was offered to buy: the house and its price.
new g_HouseSellId[MAX_PLAYERS];
new g_HouseSellPrice[MAX_PLAYERS];
