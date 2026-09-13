#pragma once
#include"../XEngine/XEngine.h"
#include<set>
#include<vector>
#include<ShlObj.h>
#include<fstream>
#include<filesystem>
namespace fs = std::filesystem;

#ifdef _DEBUG
#pragma comment(lib,"../Debug/XEngine.lib")
#else
#pragma comment(lib,"../Release/XEngine.lib")
#endif

#include"../public/steam/steam_api.h"
#pragma comment(lib,"../redistributable_bin/steam_api.lib")

enum {
	e_null=0,

	e_ack,
	e_eight,
	e_weasel,
	e_coyote,//
	e_grey_wolf,//
	e_boar,
	e_anaconda,
	e_piranha,
	e_crocodile,//
	e_tiger,//
	e_bear,//
	e_fire_hound,
	e_flying_machine,
	e_mountain_monster,
	e_fire_wolf,
	e_black_hand,

	e_hand=0,
	e_wooden_stick,
	e_iron_bar,
	e_bowie_knife,
	e_chopper,
	e_short_bow,
	e_compound_bow,
	e_pistol,
	e_shotgun,
	e_hunting_rifle,
	e_sniper_rifle,

	e_plain=0,
	e_river,
	e_mountain,
	e_market,

	e_free=1,
	e_goto,
	e_rest,
	e_pause,
};

inline ID2D1Bitmap* xp_theme;
inline ID2D1Bitmap* xp_blackhand;
inline ID2D1Bitmap* xp_mountain1;
inline ID2D1Bitmap* xp_mountain2;
inline ID2D1Bitmap* xp_end;
inline ID2D1Bitmap* xp_pushpin;
inline ID2D1Bitmap* xp_chop;
inline SoundEffect* xs_ui1;
inline SoundEffect* xs_ui2;
inline SoundEffect* xs_hu;
inline SoundEffect* xs_bow;
inline SoundEffect* xs_chop;
inline SoundEffect* xs_pistol;
inline SoundEffect* xs_rifle;
inline SoundEffect* xs_shotgun;
inline SoundEffect* xs_snip;
inline SoundEffect* bgm_theme;
inline SoundEffect* bgm_river;
inline SoundEffect* bgm_forest;
inline SoundEffect* bgm_home;
inline SoundEffect* bgm_market;
inline SoundEffect* bgm_fight;

namespace nDialog {
	void PushInfo(sI18nString i18nstr, ID2D1Bitmap* ppng = nullptr);
	void Reset();
}

inline struct sAttackMean {
	sI18nString name;

	int base;
	int range;

	int gain_str;
	int weak_dis;

	int consume;

	SoundEffect* sfx;


	int price;

	bool home;
	bool equip;
	bool shop;

	void set_state(bool ho, bool eq, bool sh) { home = ho, equip = eq, shop = sh; }
}*_currentAttackMean;
inline unordered_map<int, sAttackMean>dict_atk{
	{e_hand, { {L"Hand",L"徒手"},5,1,2,0,8,nullptr }},
	{e_wooden_stick , { {L"Wooden stick",L"木棍"},6,1,3,0,9,nullptr } },
	{e_iron_bar , { {L"Iron bar",L"铁棒"},15,1,5,0,9,nullptr }},
	{ e_bowie_knife , { {L"Bowie knife",L"猎刀"},20,1,2,0,9,nullptr,2000 } },
	{ e_chopper , { {L"Chopper",L"砍刀"},36,1,4,0,9,nullptr } },
	{ e_short_bow , { {L"Short bow",L"短弓"},15,4,2,1,8,nullptr } },
	{ e_compound_bow , { {L"Compound bow",L"复合弓"},30,5,3,1,8,nullptr,5000 } },
	{ e_pistol , { {L"Pistol",L"手枪"},35,5,0,3,5,nullptr ,8000} },
	{ e_shotgun , { {L"Shotgun",L"猎枪"},75,3,0,25,7,nullptr } },
	{ e_hunting_rifle , { {L"Hunting rifle",L"步枪"},55,6,0,4,6,nullptr,14000 } },
	{ e_sniper_rifle , { {L"Sniper rifle", L"狙击枪"}, 100, 8, 0, 5, 11, nullptr,150000 } },
};

struct DataEntity {
	sI18nString name;

	int hp_max;
	int ep_max;
	int recover;
	int move_range;
	int str;

	int exp;

	ID2D1Bitmap* pic{ nullptr };
};
inline unordered_map<int, DataEntity>dict_entity{
	{e_ack,{{ L"Ack", L"阿克" },0,0,0,5,0,0}},
	{e_eight,{{ L"Eight", L"八" },0,0,0,6,0,0}},

	{e_weasel,{{ L"Weasel", L"鼬" }, 40, 50, 15,2,4,5}},
	{e_coyote,{{ L"Coyote", L"郊狼" },90, 80, 20,3,5,15}},
	{e_grey_wolf,{{ L"Grey Wolf", L"灰狼" },120, 80, 25, 4, 8, 25}},
	{e_boar,{{ L"Boar", L"野猪" },140, 65, 30,5, 10, 30}},
	{e_anaconda,{{ L"Anaconda", L"水蚺" },160, 80, 30,3, 12, 35}},
	{e_piranha,{{ L"Piranha", L"食人鱼" },100, 70, 35,4, 9, 30}},
	{e_crocodile,{{ L"Crocodile", L"鳄鱼" },200, 80, 40,2, 15, 40}},
	{e_tiger,{{ L"Tiger", L"老虎" },250, 80, 45,5, 18, 60}},
	{e_bear,{{ L"Bear", L"熊" },400, 85, 50,4, 20, 80}},
	{e_fire_hound,{{ L"Fire Hound", L"火猎犬" },450, 100, 50,4, 22, 140}},
	{e_flying_machine,{{ L"Flying Machine", L"飞行器" }, 450, 70, 70,7, 15, 200}},
	{e_mountain_monster,{{ L"Mountain Monster", L"山鬼" },  1000, 100, 70, 5, 40, 500}},
	{e_fire_wolf,{{ L"Fire Wolf", L"火狼" },  900, 100, 75, 7,45, 0}},
	{e_black_hand,{{ L"Black hand", L"黑手" },   1000, 85, 110,6,50, 350}},
};
inline void LoadEntityPic(const wchar_t* path, int id) {load_file_as_d2dbitmap(path, &dict_entity.at(id).pic);}

inline struct sEntity {
	int id;
	Vector2 pos;

	int hp;
	int ep;

	int act_time{ 0 };//行动次数
	int recoverd{ 0 };//上次恢复量

	void Recover(int n) {
		int last_ep = ep;
		ep += n;
		if (ep > dict_entity.at(id).ep_max)ep = dict_entity.at(id).ep_max;
		recoverd = ep - last_ep;
	}
	int GetCost(int base) {
		return base * pow(1.5, act_time);
	}
	void Full() {
		hp = dict_entity.at(id).hp_max;
		ep = dict_entity.at(id).ep_max;
	}
	int AfterCostRecoverOffset(int cost) {
		int afterCostStaminaC = ep - cost;
		double recoverPercent = static_cast<double>(afterCostStaminaC) / dict_entity.at(id).ep_max;
		int rec = dict_entity.at(id).recover * recoverPercent;
		if (rec <= 0)rec = 1;
		int afterRecoverStaminaC = afterCostStaminaC + rec;
		clamp(afterCostStaminaC, 0, dict_entity.at(id).ep_max);
		return afterRecoverStaminaC - ep;
	}
}entityAck{ e_ack }, entityEight{ e_eight };
inline std::vector<sEntity> entityEnemy;
inline bool isEightIn;
inline bool isPointEmpty(const Vector2& p) {
	if (p == entityAck.pos)return false;
	if (isEightIn && entityEight.hp > 0 && p == entityEight.pos)return false;
	for (auto& e : entityEnemy) if (e.hp > 0 && p == e.pos)return false;
	return true;
};
inline void AddEnemy(int id, int num) {
	for (int i = 0; i < num; i++) {
		sEntity e{ id };
		//选点
		Vector2 p{ 0,0 };
		while (1) {
			p = { float(randi_range(int(entityAck.pos.x - 10),int(entityAck.pos.x + 10))),float(randi_range(int(entityAck.pos.y) - 10,int(entityAck.pos.y) + 10)) };
			if (isPointEmpty(p))break;
		}
		e.pos = p;
		e.Full();
		//插元素
		entityEnemy.push_back(e);
	}
}
inline int level_ack;
inline int level_eight;
inline int NextLevelExpAck() {
	int cal_level = level_ack;
	if (cal_level > 40)cal_level = 40;
	return 9 + (1 + cal_level) * cal_level / 2;
}
inline int NextLevelExpEight() {
	return 1 + (1 + level_eight) * level_eight / 2;
}
inline void SetArkAndEight() {
	entityAck.pos = { float(randi_range(-10,10)),float(randi_range(-10,10)) };
	if (isEightIn) {
		Vector2 p{ 0,0 };
		while (1) {
			p = { float(randi_range(entityAck.pos.x - 2,entityAck.pos.x + 2)),float(randi_range(entityAck.pos.y - 2,entityAck.pos.y + 2)) };
			if (!(p == entityAck.pos))break;
		}
		entityEight.pos = p;
	}
};
inline bool isFlyingMachineHaunt;
inline bool isFireHoundHaunt;
inline bool isMountainGhostHaunt;
inline bool isFireWolfHaunt;
inline bool isEventFight;
inline long double recoverProcessAck;
inline long double recoverProcessEight;
inline double restTimeSpeed;
constexpr double restTimeSpeedMax = 1200;
constexpr double restTimeSpeedMin = 2;

struct Place {
	sI18nString name;
	Vector2 pos;
};
inline unordered_map<int, Place>dict_place{
	{e_plain, {{L"Prairie hut",L"草原棚屋"}, {126,126}}},
	{e_river, {{ L"River beach",L"河流石滩" }, { 85,136 }}},
	{e_mountain, {{ L"Lodge",L"山林小屋" }, { 116,67 }}},
	{e_market, {{ L"Black market",L"黑市" }, { 196,126 }}},
};

inline int current_pos;
inline int target_pos;
inline int fight_pos;
inline int targetDistance;
inline double currentDistance;
inline bool forward;
inline double moveSpeed;
inline double walkDistance;
inline bool have2River;
inline bool have2Mountain;

inline enum eFightState {
	FightState_Player,
	FightState_Dog,
	FightState_Enemy,
	FightState_ShowProcess,
	FightState_RoundOver,
	FightState_FightOver,
}fightState;

enum eEvent {
	Event_CommonEncounter,

	Event_BlackHand,
	Event_FireHound,
	Event_FlyingMachineMarket,
	Event_FlyingMachineMarketWay,
	Event_FlyingMachineSpy,
	Event_MountainMonster,
	Event_FireWolf,
};
inline eEvent pauseEvent;

inline int money;
struct sCargo {
	sI18nString name;
	int price;
	int num;
};
inline unordered_map<int, sCargo>dict_cargo{
	{e_coyote,{{L"Coyote hide",L"郊狼皮"},500,0}},
	{e_grey_wolf,{{L"Grey wolf hide",L"灰狼皮"},900 ,0}},
	{e_crocodile,{ {L"Crocodile skin",L"鳄鱼皮"},2000,0}},
	{e_tiger,{{L"Tiger skin",L"虎皮"},5000,0}},
	{e_bear,{{L"Bear skin",L"熊皮"},5500,0}},
};
inline void ClearCargo() { for (auto& c : dict_cargo)c.second.num = 0; }
inline int CalCargoMoney() {
	int nowMoney = 0;
	for (auto& c : dict_cargo)  nowMoney += c.second.price * c.second.num;
	return nowMoney;
}

inline bool dayTime;
inline int year;
inline int month;
inline int day;
inline int weekday;
inline int hour;
inline int minute;
inline double second;

inline bool canGotoMarket;
inline bool isFatherAlive;
inline bool isFatherHome;
inline bool isEightHome;
inline int marketTime;
inline int fatherMoney;
inline bool isBlackHandAlive;
inline bool isMountainFire;
inline sI18nString i18nFatherOut{
		L"Father drove off with the cargos to trade on the black market",
		L"父亲带着货物开车出发去黑市交易了" };

inline sI18nString i18nFuck{ L"F*U*C*K! What are you doing here all the time?! You're pretending, I'm going to kill you!",L"操！一直杵在这里干嘛？！装逼我让你飞起来！" };
inline sI18nString i18nGoMarket{
L"Today is the trading day and now I can head to the black market. If I want to trade, I need to set out in this hour.",
L"今天是交易日，现在可以前往黑市，如果需要交易，我要在这一个小时内准备好并出发。" };
inline sI18nString i18nFatherBack{ L"Father is back",L"父亲回来了" };
inline sI18nString i18nMountainFire{ L"The mountain is on fire",L"山上着火了" };
inline sI18nString i18nMountainGhostEmerge{ L"There was an eerie sound in the mountains",L"山中传来诡异的声响" };
inline sI18nString i18nFireWolfEmerge{ L"There was a terrible roar from the mountains",L"山中传来可怕的咆哮" };
inline sI18nString i18nFatherNoBack{ L"Something must have happened to my father on the black market",L"父亲在黑市一定是出事了" };


inline void DayEvent() {
	switch (month) {
	case 5:
		switch (day) {
		case 31:
			if (isFatherAlive == false)isFireHoundHaunt = true;
			break;
		}
		break;
	case 6:
		switch (day) {
		case 1:
			if (isFatherAlive == false)isFlyingMachineHaunt = true;
			break;
		case 2:
			if (isFatherAlive == false) {
				isMountainGhostHaunt = true;
				if (current_pos != e_market)nDialog::PushInfo(i18nMountainGhostEmerge);
			}
			break;
		case 3:
			if (isFatherAlive == false) {
				if (current_pos != e_market)nDialog::PushInfo(i18nMountainFire);
				isMountainFire = true;
				isFireWolfHaunt = true;
			}
			else {
				isFlyingMachineHaunt = true;
			}
			break;
		case 5:
			if (isFatherAlive)isMountainGhostHaunt = true;
			break;
		case 6:
			if (isFatherAlive) {
				isFireWolfHaunt = true;
				if (current_pos != e_market)nDialog::PushInfo(i18nFireWolfEmerge);
			}
			break;
		case 7:
			if (isFatherAlive) {
				isMountainFire = true;
				if (current_pos != e_market)nDialog::PushInfo(i18nMountainFire);
			}
			break;
		}
		break;
	}
}
inline int GetMonthDay() {
	switch (month) {
	case 1:return 31;
	case 2:if (year % 4 == 0)return 29; return 28;
	case 3:return 31;
	case 4:return 30;
	case 5:return 31;
	case 6:return 30;
	case 7:return 31;
	case 8:return 31;
	case 9:return 30;
	case 10:return 31;
	case 11:return 30;
	case 12:return 31;
	}
}

inline std::vector<function<void()>>vec_sig_hour_event;
inline void TimeFlow(double dsec) {
	second += dsec;
	if (second >= 60) {//minute
		int dmin = second / 60;
		second -= 60 * dmin;
		minute += dmin;
		if (minute >= 60) {//hour
			int dhour = minute / 60;
			minute %= 60;
			if (hour < 20 && hour + dhour >= 20)dayTime = false;
			if (hour < 5 && hour + dhour >= 5)dayTime = true;
			hour += dhour;
			for (auto& f : vec_sig_hour_event)f();
			if (hour >= 24) {//day
				hour -= 24;
				weekday += 1;
				if (weekday > 7)weekday = 1;
				day += 1;
				DayEvent();
				int monthday = GetMonthDay();
				if (day > monthday) {//mounth
					day -= monthday;
					month += 1;
					if (month > 12) {
						month -= 12;
						year++;
					}
				}
			}
		}
	}
}
inline sI18nString weekDayStr[8]{ {},{ L"Monday", L"星期一" },{ L"Tuesday", L"星期二" },{ L"Wednesday", L"星期三" },
	{ L"Thursday", L"星期四" },{ L"Friday", L"星期五" },{ L"Saturday", L"星期六" },{ L"Sunday", L"星期七" } };


inline bool isPassed;

inline bool soundOn_;
inline bool musicOn_;

extern GamePhase gp_theme;
extern GamePhase gp_prepare;
extern GamePhase gp_fight;
extern GamePhase gp_special;

inline ISteamUserStats* steam_user_stats{nullptr};
inline void SetSteamAch(const char* api_name) {
	if (steam_user_stats) {
		steam_user_stats->SetAchievement(api_name);
		steam_user_stats->StoreStats();
	}
};

inline void init_game_data() {
	current_pos = e_plain;
	year = 2034; month = 5; day = 4; weekday = 4;
	hour = 12; minute = 30; second = 1;
	dayTime = true;
	canGotoMarket = false;
	marketTime = 0;
	have2River = false;
	have2Mountain = false;

	dict_entity.at(e_ack).hp_max = 100;
	dict_entity.at(e_ack).ep_max = 50;
	dict_entity.at(e_ack).recover = 10;
	dict_entity.at(e_ack).str = 1;
	dict_entity.at(e_ack).exp = 0;
	entityAck.Full();
	recoverProcessAck = 300000;
	level_ack = 1;

	dict_entity.at(e_eight).hp_max = 60;
	dict_entity.at(e_eight).ep_max = 85;
	dict_entity.at(e_eight).recover = 2;
	dict_entity.at(e_eight).str = 5;
	dict_entity.at(e_eight).exp = 0;
	entityEight.Full();
	recoverProcessEight = 300000;
	level_eight = 1;

	isFatherAlive = true;
	isFatherHome = true;
	isEightHome = true;
	isEightIn = false;

	dict_atk[e_hand].set_state(true, true, false);
	dict_atk[e_wooden_stick].set_state(true, false, false);
	dict_atk[e_iron_bar].set_state(false, false, false);
	dict_atk[e_bowie_knife].set_state(false, false, true);
	dict_atk[e_chopper].set_state(false, false, false);
	dict_atk[e_short_bow].set_state(false, false, false);
	dict_atk[e_compound_bow].set_state(false, false, true);
	dict_atk[e_pistol].set_state(false, false, true);
	dict_atk[e_shotgun].set_state(false, false, false);
	dict_atk[e_hunting_rifle].set_state(false, false, true);
	dict_atk[e_sniper_rifle].set_state(false, false, false);

	ClearCargo();
	money = 1500;
	fatherMoney = 0;

	isFlyingMachineHaunt = false;
	isFireHoundHaunt = false;
	isMountainGhostHaunt = false;
	isFireWolfHaunt = false;
	isMountainFire = false;
	isBlackHandAlive = true;
};
inline fs::path path_data;
inline struct GameSave {
	struct Weapon{
		bool home;
		bool equip;
		bool shop;
		int price;
		void get(int id) {
			home = dict_atk.at(id).home;
			equip = dict_atk.at(id).equip;
			shop = dict_atk.at(id).shop;
			price = dict_atk.at(id).price;
		}
		void set(int id) {
			dict_atk.at(id).home = home;
			dict_atk.at(id).equip = equip;
			dict_atk.at(id).shop = shop;
			dict_atk.at(id).price = price;
		}
	};

	int current_pos;

	int year;
	int month;
	int day;
	int weekday;
	int hour;
	int minute;
	double second;

	bool dayTime;
	bool canGotoMarket;
	int marketTime;
	bool have2River;
	bool have2Mountain;

	int ack_hp;
	int ack_ep;
	int ack_str;
	int ack_hp_max;
	int ack_ep_max;
	int ack_recover;
	long double ack_process;
	int ack_level;
	int ack_exp;

	int eight_hp;
	int eight_ep;
	int eight_str;
	int eight_hp_max;
	int eight_ep_max;
	int eight_recover;
	long double eight_process;
	int eight_level;
	int eight_exp;

	bool isFatherAlive;
	bool isFatherHome;
	bool isEightHome;
	bool isEightIn;

	Weapon weapon_hand;
	Weapon weapon_wooden_stick;
	Weapon weapon_iron_bar;
	Weapon weapon_bowie_knife;
	Weapon weapon_chopper;
	Weapon weapon_short_bow;
	Weapon weapon_compound_bow;
	Weapon weapon_pistol;
	Weapon weapon_shotgun;
	Weapon weapon_hunting_rifle;
	Weapon weapon_sniper_rifle;

	int cargo_coyote;
	int cargo_grey_wolf;
	int cargo_crocodile;
	int cargo_tiger;
	int cargo_bear;

	int money;
	int father_money;
	bool isFlyingMachineHaunt;
	bool isFireHoundHaunt;
	bool isMountainGhostHaunt;
	bool isFireWolfHaunt;
	bool isMountainFire;
	bool isBlackHandAlive;


	bool exist() { return fs::exists(path_data / L"save.xf"); }
	void get_data() {
		current_pos = ::current_pos;

		year = ::year;
		month = ::month;
		day = ::day;
		weekday = ::weekday;
		hour = ::hour;
		minute = ::minute;
		second = ::second;

		dayTime = ::dayTime;
		canGotoMarket = ::canGotoMarket;
		marketTime = ::marketTime;
		have2River = ::have2River;
		have2Mountain = ::have2Mountain;

		ack_hp = entityAck.hp;
		ack_ep = entityAck.ep;
		ack_str = dict_entity[e_ack].str;
		ack_hp_max = dict_entity[e_ack].hp_max;
		ack_ep_max = dict_entity[e_ack].ep_max;
		ack_recover = dict_entity[e_ack].recover;
		ack_process = ::recoverProcessAck;
		ack_level = ::level_ack;
		ack_exp = dict_entity[e_ack].exp;

		eight_hp = entityEight.hp;;
		eight_ep = entityEight.ep;;
		eight_str = dict_entity[e_eight].str;
		eight_hp_max = dict_entity[e_eight].hp_max;
		eight_ep_max = dict_entity[e_eight].ep_max;
		eight_recover = dict_entity[e_eight].recover;
		eight_process = ::recoverProcessEight;
		eight_level = ::level_eight;
		eight_exp = dict_entity[e_eight].exp;

		isFatherAlive = ::isFatherAlive;
		isFatherHome = ::isFatherHome;
		isEightHome = ::isEightHome;
		isEightIn = ::isEightIn;

		weapon_hand.get(e_hand);
		weapon_wooden_stick.get(e_wooden_stick);
		weapon_iron_bar.get(e_iron_bar);
		weapon_bowie_knife.get(e_bowie_knife);
		weapon_chopper.get(e_chopper);
		weapon_short_bow.get(e_short_bow);
		weapon_compound_bow.get(e_compound_bow);
		weapon_pistol.get(e_pistol);
		weapon_shotgun.get(e_shotgun);
		weapon_hunting_rifle.get(e_hunting_rifle);
		weapon_sniper_rifle.get(e_sniper_rifle);

		cargo_coyote = dict_cargo[e_coyote].num;
		cargo_grey_wolf = dict_cargo[e_grey_wolf].num;;
		cargo_crocodile = dict_cargo[e_crocodile].num;;
		cargo_tiger = dict_cargo[e_tiger].num;;
		cargo_bear = dict_cargo[e_bear].num;;

		money = ::money;
		father_money = ::fatherMoney;
		isFlyingMachineHaunt = ::isFlyingMachineHaunt;
		isFireHoundHaunt = ::isFireHoundHaunt;
		isMountainGhostHaunt = ::isMountainGhostHaunt;
		isFireWolfHaunt = ::isFireWolfHaunt;
		isMountainFire = ::isMountainFire;
		isBlackHandAlive = ::isBlackHandAlive;
	}
	void send_data(){
		::current_pos = current_pos;

		::year = year;
		::month= month;
		::day= day;
		::weekday= weekday;
		::hour= hour;
		::minute= minute;
		::second= second;

		::dayTime= dayTime;
		::canGotoMarket= canGotoMarket;
		::marketTime= marketTime;
		::have2River= have2River;
		::have2Mountain= have2Mountain;

		entityAck.hp= ack_hp;
		entityAck.ep= ack_ep;
		dict_entity[e_ack].str= ack_str;
		dict_entity[e_ack].hp_max= ack_hp_max;
		dict_entity[e_ack].ep_max= ack_ep_max;
		dict_entity[e_ack].recover= ack_recover;
		::recoverProcessAck= ack_process;
		::level_ack= ack_level;
		dict_entity[e_ack].exp= ack_exp;

		entityEight.hp= eight_hp;
		entityEight.ep= eight_ep;
		dict_entity[e_eight].str= eight_str;
		dict_entity[e_eight].hp_max= eight_hp_max;
		dict_entity[e_eight].ep_max= eight_ep_max;
		dict_entity[e_eight].recover= eight_recover;
		::recoverProcessEight= eight_process;
		::level_eight= eight_level;
		dict_entity[e_eight].exp= eight_exp;

		::isFatherAlive= isFatherAlive;
		::isFatherHome= isFatherHome;
		::isEightHome= isEightHome;
		::isEightIn= isEightIn;

		weapon_hand.set(e_hand);
		weapon_wooden_stick.set(e_wooden_stick);
		weapon_iron_bar.set(e_iron_bar);
		weapon_bowie_knife.set(e_bowie_knife);
		weapon_chopper.set(e_chopper);
		weapon_short_bow.set(e_short_bow);
		weapon_compound_bow.set(e_compound_bow);
		weapon_pistol.set(e_pistol);
		weapon_shotgun.set(e_shotgun);
		weapon_hunting_rifle.set(e_hunting_rifle);
		weapon_sniper_rifle.set(e_sniper_rifle);

		dict_cargo[e_coyote].num= cargo_coyote;
		dict_cargo[e_grey_wolf].num= cargo_grey_wolf;
		dict_cargo[e_crocodile].num= cargo_crocodile;
		dict_cargo[e_tiger].num= cargo_tiger;
		dict_cargo[e_bear].num= cargo_bear;

		::money = money;
		::fatherMoney = father_money;
		::isFlyingMachineHaunt = isFlyingMachineHaunt;
		::isFireHoundHaunt = isFireHoundHaunt;
		::isMountainGhostHaunt = isMountainGhostHaunt;
		::isFireWolfHaunt = isFireWolfHaunt;
		::isMountainFire = isMountainFire;
		::isBlackHandAlive = isBlackHandAlive;
	}
	bool save(){
		std::ofstream ofile(path_data / L"save.xf", std::ios_base::out | std::ios_base::binary);
		if (ofile.is_open() == false) return false;
		ofile.write((char*)this, sizeof(GameSave));
		ofile.close();
		return true;
	}
	void read(){
		std::ifstream ifile(path_data / L"save.xf", std::ios_base::in | std::ios_base::binary);
		if (ifile.is_open() == false)return;
		ifile.read((char*)this, sizeof(GameSave));
		ifile.close();
	}
}game_save;

inline struct GameOption {
	int language{ sI18nString::LAN_EN };
	bool full_screen{false};
	bool show_developer{ false };
	bool sfx{ true };
	bool bgm{ true };

	void get_data() {
		language = sI18nString::eLan_;
		full_screen = is_fullscreen;
		show_developer = isPassed;
		sfx = soundOn_;
		bgm = musicOn_;
	};
	void send_data() {
		sI18nString::eLan_ = (sI18nString::eLan)language;
		is_fullscreen = full_screen;
		isPassed = show_developer;
		soundOn_ = sfx;
		musicOn_ = bgm;
	}

	void save() {
		std::ofstream ofile(path_data / L"option.xf", std::ios_base::out | std::ios_base::binary);
		if (ofile.is_open() == false) return;
		ofile.write((char*)this, sizeof(GameOption));
		ofile.close();
	};
	void read() {
		std::ifstream ifile(path_data / L"option.xf", std::ios_base::in | std::ios_base::binary);
		if (ifile.is_open() == false) return;
		ifile.read((char*)this, sizeof(GameOption));
		ifile.close();
	};
}game_option;
struct sOption2 {//双向选项
	sI18nString str_;//多语言文本
	function<void()>f_{ nullptr };//功能+
	function<void()> b_{ nullptr };//功能-
	sOption2(sI18nString i18nstr, function<void()> f = nullptr, function<void()> b = nullptr) :str_{ i18nstr }, f_(f), b_(b){};
};

using Option = std::pair<sI18nString, function<void()>>;
struct Menu {
	Rect rect;
	float unit_height{ 40 };
	float seperation{ 0 };

	std::vector<Option>option;

	bool disabled{ false };
	int cursor = -1;

	bool draw_line{ false };
	Color back_color{ 0,0,0,0 };

	function<void()>sig_activate;
	function<void()>sig_inactivate;
	function<void()>sig_esc;

	void activate() {
		disabled = false;
		if (sig_activate)sig_activate();
	}
	void inactivate() {
		disabled = true;
		if (sig_inactivate)sig_inactivate();
	}

	void update(double dt) {
		if (disabled)return;

		if (mouse_position.x >= rect.left() && mouse_position.x <= rect.right()) {
			cursor = (mouse_position.y - rect.top()) / (unit_height + seperation);
			if (Input.is_action_just_pressed(Input.MOUSE_LEFT)) {
				if (cursor >= 0 && cursor < option.size()) {
					option[cursor].second();
					xs_ui1->Play();
					Input.block_action_just_pressed(Input.MOUSE_LEFT);
				}
			}
		}
		if (Input.is_action_just_pressed(Input.ESC) && sig_esc) sig_esc();
	}

	void render() {
		if (disabled)return;
		Rect rt_unit = { rect.x,rect.y,rect.w,unit_height };
		int order = 0;
		for (auto& o : option) {
			FillRect(rt_unit, back_color);
			Color c = Color::White;
			if (order == cursor)c = Color::Gold;
			ShowText(o.first.wstr(), rt_unit, c, 25);
			if(draw_line)DrawLine({ rt_unit.left(),rt_unit.top() }, { rt_unit.right(),rt_unit.top() }, Color::White, 1);
			order++;
			rt_unit.move_top_to(rt_unit.bottom() + seperation);
		}
		if (draw_line)DrawLine({ rt_unit.left(),rt_unit.top() }, { rt_unit.right(),rt_unit.top() }, Color::White, 1);

	}
};

namespace nDialog {
	inline sI18nString strShow_;
	inline sI18nString strBuf_;
	inline ID2D1Bitmap* _pic_;
	inline double speed_;
	inline int readCur_;
	inline double readTimer_;
	inline double picTimer_;
	inline bool isFinished_[2];
	inline bool showPic_;

	inline void Reset() {
		strShow_ = { L"", L"" };
		strBuf_ = { L"", L"" };
		_pic_ = nullptr;
		speed_ = 0.07;
		readCur_ = 0;
		readTimer_ = 0;
		picTimer_ = 0;
		isFinished_[0] = true;
		isFinished_[1] = true;
		showPic_ = false;
	};
	inline void PushInfo(sI18nString i18nstr, ID2D1Bitmap* ppng) {
		Reset();
		strBuf_ = i18nstr;
		isFinished_[sI18nString::eLan_] = false;
		if (ppng) {
			_pic_ = ppng;
			showPic_ = true;
		}
	};

	inline void Update(double dt) {
		if (!isFinished_[sI18nString::eLan_]) {
			readTimer_ += dt;
			picTimer_ += dt;
			double realspeed = speed_;
			if (sI18nString::eLan_ == sI18nString::LAN_EN)realspeed = speed_ / 2;
			if (readTimer_ >= realspeed) {
				readTimer_ -= realspeed;
				isFinished_[sI18nString::eLan_] = true;
				if (readCur_ < strBuf_.wstr_[sI18nString::eLan_].size()) {
					isFinished_[sI18nString::eLan_] = false;
					strShow_.wstr_[sI18nString::eLan_].push_back(strBuf_.wstr_[sI18nString::eLan_][readCur_]);
				}
				readCur_++;
			}
		}
	};
	//绘制
	inline RECTF rectPic = { 272,135,428,291 };
	inline RECTF rectPicText = { 430,133,1278,293 };
	inline RECTF rectText = { 270,133,1278,293 };
	inline void Render() {
		if (showPic_) {
			if (isFinished_[sI18nString::eLan_]) {//静
				RECTF src = { 0,0,64,64 };
				d2d_dc->DrawBitmap(_pic_, rectPic, 1, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, src);
			}
			else {//动
				RECTF src = { (static_cast<int>(picTimer_ * 10) % 2) * 64,0,0,64 };
				src.right = src.left + 64;
				d2d_dc->DrawBitmap(_pic_, rectPic, 1, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, src);
			}
			ShowTextLT(strShow_.wstr(), rectPicText, Color::White, 15);
		}
		else {
			ShowTextLT(strShow_.wstr(), rectText, Color::White, 15);
		}
	}
}