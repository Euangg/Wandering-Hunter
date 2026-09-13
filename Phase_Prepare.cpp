#include"global.h"
namespace Prepare {
	ID2D1Bitmap* xp_home;
	ID2D1Bitmap* xp_dog_ready;
	ID2D1Bitmap* xp_dog_sleep;
	ID2D1Bitmap* xp_father;
	ID2D1Bitmap* xp_river;
	ID2D1Bitmap* xp_mountain;
	ID2D1Bitmap* xp_map_day;
	ID2D1Bitmap* xp_map_night;
	ID2D1Bitmap* xp_market;
	ID2D1Bitmap* xp_boss;

	sI18nString i18nSaveSuccess{ L"Successfully saved",L"保存成功" };
	sI18nString i18nSaveFail{ L"Save Failed",L"保存失败" };
	sI18nString i18nSold1{ L"All cargos have been sold",L"所有货物已出售" };
	sI18nString i18nSold2{ L"Cargos like this are becoming more and more rare",L"像这样的货现在是越来越稀罕了" };
	sI18nString i18nShopClose{ L"The shop boss is gone",L"老板不在了" };
	sI18nString i18nShop{ L"Looking for something to buy?",L"买点什么？" };
	sI18nString i18nTradeTimeLate{ L"Now it's too late.",L"现在去来不及了" };
	sI18nString i18nCoyoteGroup1{ L"Coyote group1",L"小型郊狼群" };
	sI18nString i18nGreyWolfGroup1{ L"Grey wolf group1",L"小型灰狼群" };
	sI18nString i18nCoyoteGroup2{ L"Coyote group2",L"大型郊狼群" };
	sI18nString i18nGreyWolfGroup2{ L"Grey wolf group2",L"大型灰狼群" };
	sI18nString i18nPiranhaGroup1{ L"Piranha group",L"食人鱼群" };
	sI18nString i18nCrocodileGroup1{ L"Crocodile group",L"鳄鱼群" };
	sI18nString i18nEightBack{ L"Eight, back to the kennel",L"八，回到窝里" };
	sI18nString i18nEightOut{ L"Eight, come out!",L"八，出来！" };
	sI18nString i18nEightRefuseOut{ L"Eight refuse to come out",L"八 不肯出来" };
	sI18nString i18nEightNotHome1{ L"Eight is not at home",L"八 不在家" };
	sI18nString i18nEightNotHome2{ L"Eight went out with father",L"八 跟父亲出去了" };
	sI18nString i18nMakeADeal(L"Hi hi hi! Deal!", L"嗨嗨嗨！成交！");
	sI18nString i18nNoEnoughMoney(L"Can you afford it?", L"你是不是买不起？");

	sI18nString i18nGetShortBow{ L"Found a short bow by the river",L"在河边找到了短弓" };
	sI18nString i18nGetShotgun{ L"Found a shotgun in the cabin",L"在小木屋里找到了猎枪" };
	sI18nString i18nGiveIronBar{ L"Guy, take this\nObtained [Iron bar]",L"小伙儿，这个拿去\n获得[铁棒]" };
	sI18nString i18nGiveChopper{ L"This is for you, young man\nObtained [Chopper]",L"小伙儿，这个送给你\n获得[砍刀]" };
	sI18nString i18nSellSnip{
		L"Now that the government forces are no longer alive, I have got a ruthless guy in the army here, you should still be able to use it, it may be a little expensive, but I will give you the best price",
		L"现在的政府武装都没有活人了，我这里搞到了部队里的狠家伙，你们应该还能用的上，可能有些贵，但我会给你最优惠的价格" };
	sI18nString i18nNewFace{ L"New face, what's the matter?",L"新面孔，有什么事吗？" };
	sI18nString i18nMarket2{
		L"The rich will always be rich as long as they don't mess around, and the poor will always be poor if they don't mess around, right, boy? Do you bring anything good this time?",
	L"富人只要不乱来就一直是富人，穷人要是不乱来就一直是穷人，你说对吧，孩子？这次有带什么好东西来吗？" };
	sI18nString i18nMarket6{ L"How about recently?",L"最近怎么样？" };
	sI18nString i18nMarket7{ L"What's going on out there?!",L"外面发生了什么？！" };
	sI18nString i18nMarket8{ L"The town is in ruins",L"城镇已成废墟" };
	sI18nString i18nEncounter{ L"Encounter with the Beast!",L"遭遇野兽！" };
	sI18nString i18nEncounterFlyingMachine{ L"Something from the sky is flying here!",L"天上有东西冲这里飞了过来！" };
	
	int current_state;
	int out_next_state;
	bool show_map;
	bool show_equip;
	bool show_cargo;
	bool show_shop;

	Menu prepare{ {1,133,267,0},35 };
	Menu go_place{};
	Menu hunt{};
	Menu home{};
	Menu weapon{};
	Menu buy{};

	Option op_goto{ {L"Goto",L"前往"},[] {prepare.inactivate(); go_place.activate(); } };
	Option op_hunt{ {L"Hunt",L"狩猎"},[] {prepare.inactivate(); hunt.activate(); } };
	Option op_rest{ {L"Rest",L"休息"},[] {out_next_state = e_rest; } };
	Option op_home{ {L"Home",L"家"},[] {prepare.inactivate(); home.activate(); } };
	Option op_save{ {L"Save",L"保存"},[] {
		game_save.get_data();
		bool success = game_save.save();
		if (success) nDialog::PushInfo(i18nSaveSuccess);
		else nDialog::PushInfo(i18nSaveFail);
	} };
	Option op_quit{ {L"Quit",L"退出"},[]() {GamePhase::SwitchToPhase(&gp_theme,true); } };
	Option op_sell{ {L"Sell",L"出售"},[] {
				if (marketTime <= 6) {
					money += CalCargoMoney();
					ClearCargo();
					if (chance(0.5)) { nDialog::PushInfo(i18nSold1); }
					else { nDialog::PushInfo(i18nSold2, xp_blackhand); }

				}
				else {
					nDialog::PushInfo(i18nShopClose);
				}
			} };
	Option op_buy{ {L"Buy",L"购买"},[] {
		if (marketTime <= 6) { 
			prepare.inactivate(); 
			buy.activate(); 
			nDialog::PushInfo(i18nShop, xp_blackhand); 
		}
		else nDialog::PushInfo(i18nShopClose); }  };

	void go_to(int t) {
		target_pos = t;
		targetDistance = dict_place[current_pos].pos.distance_to(dict_place[target_pos].pos);
		currentDistance = 0;
		walkDistance = 0;
		forward = true;
		show_map = false;
		out_next_state = e_goto;
		moveSpeed = 7 + 0.5 * level_ack;
		if (target_pos == e_market || current_pos == e_market) {
			if (isFatherAlive && isFatherHome) {
				if (moveSpeed < 20)moveSpeed = 20;//开车
			}
		}
	}
	Option op_go_place_back{ {L"Back",L"返回"},[] {go_place.inactivate(); prepare.activate(); } };
	Option op_plain{ dict_place[e_plain].name ,[]() {go_to(e_plain); } };
	Option op_river{ dict_place[e_river].name ,[]() {go_to(e_river); } };
	Option op_mountain{ dict_place[e_mountain].name ,[]() {go_to(e_mountain); } };
	Option op_market{ dict_place[e_market].name ,[]() {
		if(canGotoMarket)go_to(e_market);
		else nDialog::PushInfo(i18nTradeTimeLate);
	} };

	void meet_enemy(int place, int id, int num) {
		fight_pos = place;
		SetArkAndEight();
		entityEnemy.clear();
		AddEnemy(id, num);
		isEventFight = false;
		GamePhase::SwitchToPhase(&gp_fight, true);
	}
	Option op_hunt_back{ {L"Back",L"返回"},[] {hunt.inactivate(); prepare.activate(); } };

	Option op_weasel{ dict_entity.at(e_weasel).name,[] {meet_enemy(e_plain,e_weasel,1); } };
	Option op_coyote{ dict_entity.at(e_coyote).name,[] {meet_enemy(e_plain,e_coyote,1); } };
	Option op_grey_wolf{ dict_entity.at(e_grey_wolf).name,[] {meet_enemy(e_plain,e_grey_wolf,1); } };
	Option op_boar{ dict_entity.at(e_boar).name,[] {meet_enemy(e_plain,e_boar,1); } };
	Option op_coyote_group{ i18nCoyoteGroup1,[] {meet_enemy(e_plain,e_coyote,randi_range(2, 3)); } };
	Option op_grey_wolf_group{ i18nGreyWolfGroup1,[] {meet_enemy(e_plain,e_grey_wolf,randi_range(2, 3)); } };
	Option op_coyote_group_2{ i18nCoyoteGroup2,[] {meet_enemy(e_plain,e_coyote,randi_range(4, 5)); } };
	Option op_grey_wolf_group_2{ i18nGreyWolfGroup2,[] {meet_enemy(e_plain,e_grey_wolf,randi_range(4, 5)); } };

	Option op_piranha{ dict_entity.at(e_piranha).name,[] {meet_enemy(e_river,e_piranha,1); } };
	Option op_anaconda{ dict_entity.at(e_anaconda).name,[] {meet_enemy(e_river,e_anaconda,1); } };
	Option op_crocodile{ dict_entity.at(e_crocodile).name,[] {meet_enemy(e_river,e_crocodile,1); } };
	Option op_piranha_group{ i18nPiranhaGroup1,[] {meet_enemy(e_river,e_piranha,randi_range(2, 3)); } };
	Option op_crocodile_group{ i18nCrocodileGroup1,[] {meet_enemy(e_river,e_crocodile,randi_range(2, 3)); } };

	Option op_tiger{ dict_entity.at(e_tiger).name,[] {meet_enemy(e_mountain,e_tiger,1); } };
	Option op_bear{ dict_entity.at(e_bear).name,[] {meet_enemy(e_mountain,e_bear,1); } };

	Option op_home_back{ {L"Back",L"返回"},[] {home.inactivate(); prepare.activate(); } };
	Option op_dog{ {L"Hound",L"猎犬"},[]() {
			if (isEightIn) {
				isEightIn = false;
				nDialog::PushInfo(i18nEightBack);
			}
			else {
				if (isEightHome) {
					if (hour >= 8 && hour <= 18) {
						isEightIn = true;
						nDialog::PushInfo(i18nEightOut);
					}
					else {
						nDialog::PushInfo(i18nEightRefuseOut);
					}
				}
				else {
					if (isFatherHome) {
						nDialog::PushInfo(i18nEightNotHome1);
					}
					else {
						nDialog::PushInfo(i18nEightNotHome2);
					}
				}
			}
			}
	};
	Option op_weapon{ {L"Weapon",L"武器"},[] {home.inactivate(); weapon.activate(); } };
	Option op_cargo{ {L"Cargo",L"货物"},[] {show_equip = false; show_cargo = true; } };

	Option op_weapon_back{ {L"Back",L"返回"},[] {home.activate(); weapon.inactivate(); } };
	Option op_buy_back{ {L"Back",L"返回"},[] {prepare.activate(); buy.inactivate(); } };

	void activate_prepare() {
		switch (current_pos) {
		case e_plain:
			prepare.option = { op_goto ,op_hunt,op_rest,op_home ,op_save ,op_quit };
			break;
		case e_river:
		case e_mountain:
			prepare.option = { op_goto ,op_hunt,op_rest ,op_save ,op_quit };
			break;
		case e_market:
			prepare.option = { op_goto ,op_sell ,op_buy,op_rest ,op_save ,op_quit };
			break;
		}

		show_map = false;
		show_equip = false;
		show_cargo = false;
		show_shop = false;
	}
	void activate_go_place() {
		switch (current_pos) {
		case e_plain:
			go_place.option = { op_go_place_back,op_river ,op_mountain };
			if (canGotoMarket) go_place.option.push_back(op_market);
			break;
		case e_river:
			go_place.option = { op_go_place_back,op_plain ,op_mountain };
			break;
		case e_mountain:
			go_place.option = { op_go_place_back,op_plain ,op_river };
			break;
		case e_market:
			go_place.option = { op_go_place_back,op_plain ,op_river,op_mountain };
		}
		show_map = true;
	}
	void activate_hunt() {
		switch (current_pos) {
		case e_plain:
			hunt.option = { op_hunt_back, op_weasel };
			if (level_ack >= 2)hunt.option.push_back(op_coyote);
			if (level_ack >= 3)hunt.option.push_back(op_grey_wolf);
			if (level_ack >= 4)hunt.option.push_back(op_boar);
			if (level_ack >= 5)hunt.option.push_back(op_coyote_group);
			if (level_ack >= 6)hunt.option.push_back(op_grey_wolf_group);
			if (level_ack >= 7)hunt.option.push_back(op_coyote_group_2);
			if (level_ack >= 8)hunt.option.push_back(op_grey_wolf_group_2);
			break;
		case e_river:
			hunt.option = { op_hunt_back, op_piranha };
			if (level_ack >= 9)hunt.option.push_back(op_anaconda);
			if (level_ack >= 10)hunt.option.push_back(op_crocodile);
			if (level_ack >= 11)hunt.option.push_back(op_piranha_group);
			if (level_ack >= 12)hunt.option.push_back(op_crocodile_group);
			break;
		case e_mountain:
			hunt.option = { op_hunt_back,op_tiger };
			if (level_ack >= 13)hunt.option.push_back(op_bear);
			break;
		}
	}
	void activate_home() {
		home.option = { op_home_back ,op_dog ,op_weapon ,op_cargo };
		show_equip = false;
		show_cargo = false;
	}
	void activate_weapon() {
		weapon.option = { op_weapon_back };
		for (int id = e_wooden_stick; id <= e_sniper_rifle; ++id) {
			if (dict_atk[id].home) {
				weapon.option.push_back({ dict_atk[id].name,[=] {dict_atk[id].equip = !dict_atk[id].equip; } });
			}
		}

		show_equip = true;
		show_cargo = false;
	}
	void activate_buy() {
		buy.option = { op_buy_back };
		for (int id = e_wooden_stick; id <= e_sniper_rifle; ++id) {
			if (dict_atk[id].shop) {
				buy.option.push_back({ dict_atk[id].name ,[=] {
						if (money >= dict_atk[id].price) {
							money -= dict_atk[id].price;
							dict_atk[id].home = true;
							dict_atk[id].shop = false;
							dict_atk[id].equip = true;
							if (id == e_sniper_rifle)SetSteamAch("obtain_sniper_rifle");
							nDialog::PushInfo(i18nMakeADeal, xp_blackhand);
							activate_buy();
						}
						else nDialog::PushInfo(i18nNoEnoughMoney, xp_blackhand);
					} });
			}
		}
		show_shop = true;
	}
	void inactivate_buy() { show_shop = false; }
	
	void reach_pos_event(int pos) {
		switch (pos) {
		case e_plain:
			SetBgm(bgm_home);
			break;
		case e_river:
			SetBgm(bgm_river);
			if (!have2River) {
				have2River = true;
				nDialog::PushInfo(i18nGetShortBow);
				dict_atk[e_short_bow].home = true;
				dict_atk[e_short_bow].equip = true;
				
			}
			break;
		case e_mountain:
			SetBgm(bgm_forest);
			if (!have2Mountain) {
				have2Mountain = true;
				nDialog::PushInfo(i18nGetShotgun);
				dict_atk[e_shotgun].home = true;
				dict_atk[e_shotgun].equip = true;
			}
			break;
		case e_market:
			SetBgm(bgm_market);
			switch (marketTime) {
			case 1:
				nDialog::PushInfo(i18nNewFace, xp_blackhand);
				break;
			case 2:
				nDialog::PushInfo(i18nMarket2, xp_blackhand);
				break;
			case 3:
				nDialog::PushInfo(i18nGiveIronBar, xp_blackhand);
				dict_atk[e_iron_bar].home = true;
				dict_atk[e_iron_bar].equip = true;
				break;
			case 4:
				nDialog::PushInfo(i18nGiveChopper, xp_blackhand);
				dict_atk[e_chopper].home = true;
				dict_atk[e_chopper].equip = true;
				break;
			case 5:
				if (!dict_atk[e_sniper_rifle].home) {
					nDialog::PushInfo(i18nSellSnip, xp_blackhand);
					dict_atk[e_sniper_rifle].shop = true;
				}
				break;
			case 6:
				nDialog::PushInfo(i18nMarket6, xp_blackhand);
				break;
			case 7:
				//遭遇飞行机器
				out_next_state = e_pause;
				pauseEvent = Event_FlyingMachineMarket;
				nDialog::PushInfo(i18nMarket7);
				break;
			case 8:
				nDialog::PushInfo(i18nMarket8);
				break;
			}
			break;
		}
	}
		

	void hour_event_trade() {
		if (canGotoMarket) {
			if (hour == 5) {
				if (current_state == e_goto && target_pos == e_market) {}
				else if (isFatherAlive) {//父亲去黑市
					if (marketTime < 7) {
						canGotoMarket = false;
						if (current_pos == e_plain)nDialog::PushInfo(i18nFatherOut);
						isFatherHome = false;
						isEightHome = false;
						fatherMoney = CalCargoMoney();
						ClearCargo();
					}
					else if (marketTime == 7) {
						canGotoMarket = false;
						if (current_pos == e_plain)nDialog::PushInfo(i18nFatherOut);
						isFatherHome = false;
						isEightHome = false;
						fatherMoney = CalCargoMoney();
						ClearCargo();
						isFatherAlive = false;
					}
				}
			}
			if (hour >= 5) canGotoMarket = false;
		}
		else {
			if (marketTime < 8) {
				if (weekday == 2 || weekday == 5) {
					if (hour == 4) {
						canGotoMarket = true;
						marketTime++;
						if (current_pos == e_market && isBlackHandAlive) {
							out_next_state = e_pause;
							pauseEvent = Event_BlackHand;
							nDialog::PushInfo(i18nFuck, xp_blackhand);
						}
						else {
							if (isFatherHome) { nDialog::PushInfo(i18nGoMarket); restTimeSpeed = restTimeSpeedMin; }
							else { nDialog::PushInfo(i18nFatherNoBack); restTimeSpeed = restTimeSpeedMin; }
						}
					}
				}
			}
		}

		//父亲回家
		if (isFatherAlive) {
			if (isFatherHome) {}
			else {
				if (hour == 22) {
					isFatherHome = true;
					isEightHome = true;
					money += fatherMoney;
					fatherMoney = 0;
					if (current_pos == e_plain)nDialog::PushInfo(i18nFatherBack);
				}
			}
		}
	}
	void hour_event_eight_off() {
		if (isEightIn && hour >= 18) {
			isEightIn = false;
			nDialog::PushInfo({ L"Eight went back to the den on its own",L"八，自己回窝里去了" });
		}
	}

	void TimeRecoverAck(long double dt) {
		if (entityAck.hp >= dict_entity.at(e_ack).hp_max)recoverProcessAck = 300000;
		else {
			long double recovery = 100 * dict_entity.at(e_ack).recover * entityAck.hp / dict_entity.at(e_ack).hp_max;
			if (dt * recovery >= recoverProcessAck) {
				entityAck.hp++;
				if (entityAck.hp == dict_entity.at(e_ack).hp_max)restTimeSpeed = restTimeSpeedMin;
				dt -= recoverProcessAck / recovery;
				recoverProcessAck = 300000;
				TimeRecoverAck(dt);
			}
			else {
				recoverProcessAck -= dt * recovery;
			}
		}
	};
	void TimeRecoverEight(long double dt) {
		if (entityEight.hp >= dict_entity.at(e_eight).hp_max)recoverProcessEight = 300000;
		else {
			long double recovery = 100 * dict_entity.at(e_eight).recover * entityEight.hp / dict_entity.at(e_eight).hp_max;
			if (dt * recovery >= recoverProcessEight) {
				entityEight.hp++;
				dt -= recoverProcessEight / recovery;
				recoverProcessEight = 300000;
				TimeRecoverEight(dt);
			}
			else {
				recoverProcessEight -= dt * recovery;
			}
		}
	}

	int GetWalkPos() {
		int pos = current_pos;
		if (currentDistance >= 0.5 * targetDistance)pos = target_pos;
		return pos;
	}

	void create() {
		load_file_as_d2dbitmap(L"res/prepare/home.png", &xp_home);
		load_file_as_d2dbitmap(L"res/prepare/home_eight_ready.png", &xp_dog_ready);
		load_file_as_d2dbitmap(L"res/prepare/home_eight_sleep.png", &xp_dog_sleep);
		load_file_as_d2dbitmap(L"res/prepare/home_father.png", &xp_father);
		load_file_as_d2dbitmap(L"res/prepare/river.png", &xp_river);
		load_file_as_d2dbitmap(L"res/prepare/mountain.png", &xp_mountain);
		load_file_as_d2dbitmap(L"res/prepare/market.png", &xp_market);
		load_file_as_d2dbitmap(L"res/prepare/boss.png", &xp_boss);
		load_file_as_d2dbitmap(L"res/prepare/map_day.png", &xp_map_day);
		load_file_as_d2dbitmap(L"res/prepare/map_night.png", &xp_map_night);
		

		vec_sig_hour_event.push_back(hour_event_trade);
		vec_sig_hour_event.push_back(hour_event_eight_off);

		prepare.sig_activate = activate_prepare;

		go_place.rect = prepare.rect;
		go_place.sig_activate = activate_go_place;

		hunt.rect = prepare.rect;
		hunt.sig_activate = activate_hunt;

		home.rect = prepare.rect;
		home.sig_activate = activate_home;

		weapon.rect = prepare.rect;
		weapon.sig_activate = activate_weapon;

		buy.rect = prepare.rect;
		buy.sig_activate = activate_buy;
		buy.sig_inactivate = inactivate_buy;
	};
	void load() {
		switch (current_pos){
		case e_plain:SetBgm(bgm_home); break;
		case e_river:SetBgm(bgm_river); break;
		case e_mountain:SetBgm(bgm_forest); break;
		case e_market:SetBgm(bgm_market); break;
		}
	};
	void init() {
		prepare.activate();
		go_place.inactivate();
		hunt.inactivate();
		home.inactivate();
		buy.inactivate();

		restTimeSpeed = 60;
	};
	void leave() {};
	void update(double dt) {
		dt *= 0.001;
		if (trackerKeyboard.pressed.P) {
			//GamePhase::SwitchToPhase(&gp_special, true);
			dict_entity[e_ack].exp += 500;
			money += 100000;
			nDialog::PushInfo({L"fuck, you cheat!",L"操、你开挂！"}, xp_blackhand);
		}


		int next_state = current_state;
		//1.判断下一状态
		switch (current_state){
		case e_null:next_state = e_free; break;
			break;
		}
		if (out_next_state) {
			next_state = out_next_state;
			out_next_state = e_null;
		}

		//2.切换状态
		if(current_state==next_state){}
		else {
			cout << current_state << "->" << next_state << endl;
			switch (current_state) {
			default:
				break;
			}
			switch (next_state) {
			case e_free:
				prepare.activate();
				go_place.inactivate();
				hunt.inactivate();
				home.inactivate();
				buy.inactivate();
				break;
			case e_goto:
				break;
			}
			current_state = next_state;
		}

		//3.运行状态
		switch (current_state) {
		case e_free:
			prepare.update(dt);
			go_place.update(dt);
			hunt.update(dt);
			home.update(dt);
			weapon.update(dt);
			buy.update(dt);

			TimeFlow(dt);
			TimeRecoverAck(dt);
			TimeRecoverEight(dt);
			break;
		case e_goto:
			if (Input.is_action_just_pressed(Input.MOUSE_RIGHT) || trackerKeyboard.IsKeyPressed(DirectX::Keyboard::Escape))forward = !forward;
			if (forward) {
				currentDistance += moveSpeed * dt;
				if (currentDistance >= targetDistance) {
					current_pos = target_pos;
					out_next_state = e_free;
					reach_pos_event(current_pos);
				}
			}
			else {
				currentDistance -= moveSpeed * dt;
				if (currentDistance <= 0) {
					out_next_state = e_free;
				}
			}
			walkDistance += moveSpeed * dt;
			if (target_pos == e_market) {
				if (marketTime == 8) {
					if (currentDistance - moveSpeed * dt < 0.7 * targetDistance && currentDistance >= 0.7 * targetDistance) {
						//遭遇飞行机器
						out_next_state = e_pause;
						pauseEvent = Event_FlyingMachineMarketWay;
						nDialog::PushInfo(i18nEncounterFlyingMachine);
					}
				}
			}
			else {
				if (current_pos != e_market) {//黑市路程不会遭遇敌人
					if (dayTime) {
						double checkDis = 1 + level_ack * 0.05;
						if (walkDistance >= checkDis) {
							walkDistance -= checkDis;
							if (chance(0.01)) {
								//遭遇敌人
								out_next_state = e_pause;
								pauseEvent = Event_CommonEncounter;
								nDialog::PushInfo(i18nEncounter);
							}
						}
					}
					else {
						double checkDis = 0.8 + level_ack * 0.04;
						if (walkDistance >= checkDis) {
							walkDistance -= checkDis;
							if (chance(0.011)) {
								//遭遇敌人
								out_next_state = e_pause;
								pauseEvent = Event_CommonEncounter;
								nDialog::PushInfo(i18nEncounter);
							}
						}
					}
				}
			}
			TimeFlow(dt * 1800);
			if (!isEightIn)TimeRecoverEight(dt * 1800);
			break;
		case e_rest: {
			if (trackerKeyboard.pressed.E || trackerMouse.leftButton == 3 ||
				trackerKeyboard.pressed.Q || trackerMouse.rightButton == 3)out_next_state = e_free;

			if (keyboard.A) {
				restTimeSpeed -= 300 * dt;
				if (restTimeSpeed < restTimeSpeedMin)restTimeSpeed = restTimeSpeedMin;
			}
			if (keyboard.D) {
				restTimeSpeed += 300 * dt;
				if (restTimeSpeed > restTimeSpeedMax)restTimeSpeed = restTimeSpeedMax;
			}

			if (keyboard.J) {
				TimeFlow(dt * restTimeSpeed * 10);
				TimeRecoverAck(dt * restTimeSpeed * 10);
				TimeRecoverEight(dt * restTimeSpeed * 10);
			}
			else {
				TimeFlow(dt * restTimeSpeed);
				TimeRecoverAck(dt * restTimeSpeed);
				TimeRecoverEight(dt * restTimeSpeed);
			}
		}
							  break;
		case e_pause:
		Tag_Pause:
			if (trackerKeyboard.pressed.E || trackerMouse.leftButton == 3 ||
				trackerKeyboard.pressed.Q || trackerMouse.rightButton == 3) {
				switch (pauseEvent) {
				case Event_CommonEncounter: {
					fight_pos = GetWalkPos();
					SetArkAndEight(); entityEnemy.clear();
					if (fight_pos == e_plain) {
						if (isFlyingMachineHaunt) {
							pauseEvent = Event_FlyingMachineSpy;
							goto Tag_Pause;
							break;
						}
						if (isFireHoundHaunt) {
							pauseEvent = Event_FireHound;
							goto Tag_Pause;
							break;
						}
						if (dayTime) {//白天
							if (chance(0.15)) {//鼬
								AddEnemy(e_weasel, randi_range(1, 8));
							}
							else if (chance(0.45)) {//郊狼
								AddEnemy(e_coyote, randi_range(1, 7));
							}
							else if (chance(0.45)) {//灰狼
								AddEnemy(e_grey_wolf, randi_range(1, 6));
							}
							else if (chance(0.40)) {//野猪
								AddEnemy(e_boar, randi_range(1, 5));
							}
							else {//混合
								AddEnemy(e_weasel, randi_range(0, 3));
								AddEnemy(e_coyote, randi_range(0, 3));
								AddEnemy(e_grey_wolf, randi_range(0, 3));
								AddEnemy(e_boar, randi_range(0, 3));
								if (entityEnemy.empty()) {
									AddEnemy(randi_range(e_weasel, e_boar), 1);
								}
							}
						}
						else {//夜晚
							if (chance(0.10)) {//鼬
								AddEnemy(e_weasel, randi_range(1, 10));
							}
							else if (chance(0.50)) {//郊狼
								AddEnemy(e_coyote, randi_range(1, 9));
							}
							else if (chance(0.50)) {//灰狼
								AddEnemy(e_grey_wolf, randi_range(1, 8));
							}
							else if (chance(0.35)) {//野猪
								AddEnemy(e_boar, randi_range(1, 7));
							}
							else {//混合
								AddEnemy(e_weasel, randi_range(0, 4));
								AddEnemy(e_coyote, randi_range(0, 4));
								AddEnemy(e_grey_wolf, randi_range(0, 4));
								AddEnemy(e_boar, randi_range(0, 4));
								if (entityEnemy.empty()) {
									AddEnemy(randi_range(e_weasel, e_boar), 1);
								}
							}
						}
					}
					else if (fight_pos == e_river) {
						if (dayTime) {
							AddEnemy(e_anaconda, randi_range(1, 3));
						}
						else {//夜晚
							if (chance(0.50)) {//水蚺
								AddEnemy(e_anaconda, randi_range(1, 4));
							}
							else if (chance(0.50)) {//鳄鱼
								AddEnemy(e_crocodile, randi_range(1, 4));
							}
							else {//混合
								AddEnemy(e_anaconda, randi_range(1, 3));
								AddEnemy(e_crocodile, randi_range(1, 3));
							}
						}
					}
					else if (fight_pos == e_mountain) {
						if (isMountainGhostHaunt) {
							pauseEvent = Event_MountainMonster;
							goto Tag_Pause;
							break;
						}
						if (isFireWolfHaunt) {
							pauseEvent = Event_FireWolf;
							goto Tag_Pause;
							break;
						}
						if (dayTime) {
							if (chance(0.40)) {//虎
								AddEnemy(e_tiger, randi_range(1, 2));
							}
							else if (chance(0.40)) {//熊
								AddEnemy(e_bear, randi_range(1, 2));
							}
							else {//混合
								AddEnemy(e_tiger, randi_range(1, 2));
								AddEnemy(e_bear, randi_range(1, 2));
							}

						}
						else {//夜晚
							if (chance(0.35)) {//虎
								AddEnemy(e_tiger, randi_range(1, 3));
							}
							else if (chance(0.40)) {//熊
								AddEnemy(e_bear, randi_range(1, 3));
							}
							else {//混合
								AddEnemy(e_tiger, randi_range(2, 4));
								AddEnemy(e_bear, randi_range(2, 4));
							}
						}
					}
					isEventFight = false;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
				}
										  break;
				case Event_BlackHand:
					fight_pos = e_plain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_black_hand, 1);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
					break;
				case Event_FireHound:
					fight_pos = e_plain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_fire_hound, 1);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
					break;
				case Event_FlyingMachineMarket: {
					fight_pos = e_plain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_flying_machine, 1);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
				}
											  break;
				case Event_FlyingMachineMarketWay: {
					fight_pos = e_plain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_flying_machine, 2);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
				}
												 break;
				case Event_FlyingMachineSpy: {
					fight_pos = e_plain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_flying_machine, randi_range(3, 5));
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
				}
										   break;
				case Event_MountainMonster:
					fight_pos = e_mountain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_mountain_monster, 1);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
					break;
				case Event_FireWolf:
					fight_pos = e_mountain;
					SetArkAndEight(); entityEnemy.clear();
					AddEnemy(e_fire_wolf, 1);
					isEventFight = true;
					GamePhase::SwitchToPhase(&gp_fight, true);
					out_next_state = e_goto;
					break;
				}
			}
			break;
		}

		nDialog::Update(dt);


		next_state = current_state;
	};

	RECTF information1 = { 1,1,1278,131 };
	RECTF info_pos = { 3,3,113,43 };
	RECTF info_time = { 3,43,113,129 };
	RECTF info_ack_name = { 115,3,213,43 };
	RECTF info_ack_lvexp = { 213,3,450,43 };
	RECTF info_ack_other = { 115,43,450,129 };
	constexpr int info_eight_offset = 452 - 115;
	//381-115

	RECTF interact = { 1,133,268,718 };
	RECTF message = { 270,133,1278,293 };
	RECTF special = { 270,296,1278,718 };

	sI18nString strforward(L"On the way...", L"正在前往...");
	sI18nString strback(L"pull back...", L"正在折返...");
	sI18nString strLvel(L"Lv.", L"等级:");
	sI18nString strExp(L"exp.", L"经验:");
	sI18nString strHp(L"HP:\t", L"生命:");
	sI18nString strStamina(L"Stamina: ", L"耐力:");
	sI18nString strStrength(L"Strength:", L"力量:");

	sI18nString strRest(L"rest...", L"休息中...");
	sI18nString strTimeTip(L"[A][D]Adjust the time flow rate\n[J]10 times the time flow rate", L"[A][D]调整时间流速\n[J]10倍时间流速");
	RECTF rectTimeflow = { 375,566,1152,610 };
	RECTF rectTimeSpeed = { 677,619,850,649 };
	RECTF rectTextRest = { 270,300,1278,350 };
	RECTF rectTextTimeTip = { 450,400,1278,470 };
	Color cTimeFill = D2D1::ColorF(0xb399ff, 1);
	Color cTimeDraw = D2D1::ColorF(0x00bfff, 1);
	Color cTimeLine = D2D1::ColorF(0x0000cd, 1);

	RECTF rectIntro = { 272,298,450,332 };
	sI18nString strEquip{ L"Equipped:",L"装备中:" };
	sI18nString strCargo{ L"Cargo:",L"货物:" };
	constexpr int unitW = 200;
	constexpr int unitH = 40;

	sI18nString strMoney{ L"Money:",L"钱:" };
	Color cDay = D2D1::ColorF(0x639bff, 1);
	Color cNight = D2D1::ColorF(0x222034, 1);
	Color cCoverBlack = D2D1::ColorF(0x222222, 0.2);



	void render() {
		d2d_dc->Clear(Color(Color::Black));
		//绘制边框
		DrawRect(information1, Color::GhostWhite, 1);
		DrawRect(info_pos, Color::GhostWhite, 1);
		if (dayTime) { FillRect(info_time, cDay); }
		else { FillRect(info_time, cNight); }
		DrawRect(info_time, Color::GhostWhite, 1);
		DrawRect(info_ack_name, Color::GhostWhite, 1);
		DrawRect(info_ack_lvexp, Color::GhostWhite, 1);
		DrawRect(info_ack_other, Color::GhostWhite, 1);
		ShowText(dict_entity.at(e_ack).name.wstr(), info_ack_name, Color::White, 15);
		std::wstring wstrArkLv = strLvel.wstr() + std::to_wstring(level_ack) + L" " +
			strExp.wstr() + std::to_wstring(dict_entity.at(e_ack).exp) + L"/" + std::to_wstring(NextLevelExpAck());
		ShowText(dict_entity.at(e_ack).name.wstr(), info_ack_name, Color::White, 15);
		ShowText(wstrArkLv, info_ack_lvexp, Color::White, 15);
		std::wstring wstrAckOther = strHp.wstr() + std::to_wstring(entityAck.hp) + L"/" + std::to_wstring(dict_entity.at(e_ack).hp_max) + L"\n" +
			strStamina.wstr() + std::to_wstring(dict_entity.at(e_ack).ep_max) + L"(" + std::to_wstring(dict_entity.at(e_ack).recover) + L")\n" +
			strStrength.wstr() + std::to_wstring(dict_entity.at(e_ack).str);
		ShowTextLT(wstrAckOther, info_ack_other, Color::White, 15);
		
		if (isEightIn) {
			RECTF r = info_ack_name;
			r.left += info_eight_offset;
			r.right += info_eight_offset;
			DrawRect(r, Color::GhostWhite, 1);
			ShowText(dict_entity.at(e_eight).name.wstr(), r, Color::White, 15);

			r = info_ack_lvexp;
			r.left += info_eight_offset;
			r.right += info_eight_offset;
			DrawRect(r, Color::GhostWhite, 1);
			std::wstring wstrEightLv = strLvel.wstr() + std::to_wstring(level_eight) + L" " +
				strExp.wstr() + std::to_wstring(dict_entity.at(e_eight).exp) + L"/" + std::to_wstring(NextLevelExpEight());
			ShowText(wstrEightLv, r, Color::White, 15);

			r = info_ack_other;
			r.left += info_eight_offset;
			r.right += info_eight_offset;
			DrawRect(r, Color::GhostWhite, 1);
			std::wstring wstrEightOther = strHp.wstr() + std::to_wstring(entityEight.hp) + L"/" + std::to_wstring(dict_entity.at(e_eight).hp_max) + L"\n" +
				strStamina.wstr() + std::to_wstring(dict_entity.at(e_eight).ep_max) + L"(" + std::to_wstring(dict_entity.at(e_eight).recover) + L")\n" +
				strStrength.wstr() + std::to_wstring(dict_entity.at(e_eight).str);
			ShowTextLT(wstrEightOther, r, Color::White, 15);
		}
		DrawRect(interact, Color::GhostWhite, 1);
		DrawRect(message, Color::GhostWhite, 1);

		//绘制特殊背景
		switch (current_pos){
		case e_plain:
			d2d_dc->DrawBitmap(xp_home, special);
			if (isEightHome) {
				if (isEightIn) d2d_dc->DrawBitmap(xp_dog_ready, special);
				else d2d_dc->DrawBitmap(xp_dog_sleep, special);
			}
			if (isFatherHome) d2d_dc->DrawBitmap(xp_father, special);
			break;
		case e_river:
			d2d_dc->DrawBitmap(xp_river, special);
			break;
		case e_mountain:
			d2d_dc->DrawBitmap(xp_mountain, special);
			break;
		case e_market:
			d2d_dc->DrawBitmap(xp_market, special);
			if(isBlackHandAlive)d2d_dc->DrawBitmap(xp_boss, special);
			break;
		}

		FillRect(special, cCoverBlack);
		DrawRect(special, Color::GhostWhite, 1);

		//绘制信息
		//地点
		ShowText(dict_place[current_pos].name.wstr(), info_pos, Color::White, 15);
		//时间
		std::wstring strhour = std::to_wstring(hour);
		if (hour < 10)strhour = L"0" + std::to_wstring(hour);
		std::wstring strminute = std::to_wstring(minute);
		if (minute < 10)strminute = L"0" + std::to_wstring(minute);
		std::wstring strsecond = std::to_wstring(static_cast<int>(second));
		if (strsecond.size() < 2)strsecond = L"0" + strsecond;
		std::wstring time = std::to_wstring(year) + L"/" + std::to_wstring(month) + L"/" + std::to_wstring(day) + L"\n" +
			weekDayStr[weekday].wstr() + L"\n" +
			strhour + L":" + strminute + L":" + strsecond;
		ShowText(time, info_time, Color::White, 15);

		//绘制选项
		prepare.render();
		go_place.render();
		hunt.render();
		home.render();
		weapon.render();
		buy.render();

		//绘制地图
		if (show_map) {
			ID2D1Bitmap* map = dayTime ? xp_map_day : xp_map_night;
			d2d_dc->DrawBitmap(map, special,1,D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
			RECTF pushpinrect = { special.left + dict_place[current_pos].pos.x * 1 - 10,
				special.top + dict_place[current_pos].pos.y * 1 - 10,
				special.left + dict_place[current_pos].pos.x * 1 + 10,
				special.top + dict_place[current_pos].pos.y * 1 + 10 };
			d2d_dc->DrawBitmap(xp_pushpin, pushpinrect);
		}
		//绘制装备情况
		if (show_equip) {
			ShowTextLT(strEquip.wstr(), rectIntro, Color::White, 25);
			for (int i = e_wooden_stick; i <= e_sniper_rifle; i++) {
				if (dict_atk[i].equip) {
					RECTF rect = { 337 + (unitW + 12) * ((i - e_wooden_stick) % 4),363 + (unitH + 5) * ((i - e_wooden_stick) / 4),0,0 };
					rect.right = rect.left + unitW;
					rect.bottom = rect.top + unitH;
					ShowTextLT(dict_atk[i].name.wstr(), rect, Color::White, 20);
				}
			}
			RECTF rectHand = { 337 + (unitW + 12) * ((e_hand+11 - e_wooden_stick) % 4),363 + (unitH + 5) * ((e_hand+11 - e_wooden_stick) / 4),0,0 };
			rectHand.right = rectHand.left + unitW;
			rectHand.bottom = rectHand.top + unitH;
			ShowTextLT(dict_atk[e_hand].name.wstr(), rectHand, Color::White, 20);
		}
		//商店
		if (show_shop) {
			int top = 363;
			for (int i = e_wooden_stick; i <= e_sniper_rifle; i++) {
				if (dict_atk[i].shop) {
					RECTF rect = { 337 ,top,1190,0 };
					rect.bottom = rect.top + unitH;
					ShowTextLT(dict_atk[i].name.wstr(), rect, Color::White, 20);
					std::wstring strPrice = std::to_wstring(dict_atk[i].price);
					ShowTextRT(strPrice, rect, Color::White, 20);
					top += unitH + 5;
				}
			}
			RECTF rectMoney = { 337 ,363 + 5 * (unitH + 5),1190,0 };
			rectMoney.bottom = rectMoney.top + unitH;
			ShowTextLT(strMoney.wstr(), rectMoney, Color::White, 20);
			std::wstring strmoney = std::to_wstring(money) + L"￥";
			ShowTextRT(strmoney, rectMoney, Color::White, 20);
		}
		//家中货物
		if (show_cargo) {
			ShowTextLT(strCargo.wstr(), rectIntro, Color::White, 25);
			int order = 0;
			for (auto& c:dict_cargo) {
				if (c.second.num > 0) {
					RECTF rect = { 337 + (unitW + 200) * (order % 2),363 + (unitH + 5) * (order / 2),0,0 };
					rect.right = rect.left + unitW;
					rect.bottom = rect.top + unitH;
					ShowTextLT(c.second.name.wstr(), rect, Color::White, 20);
					ShowTextRT(std::to_wstring(c.second.num), rect, Color::White, 20);
				}
				order++;
			}
			RECTF rectMoney = { 337 + (unitW + 200) * (order % 2),363 + (unitH + 5) * (order / 2),0,0 };
			rectMoney.right = rectMoney.left + unitW;
			rectMoney.bottom = rectMoney.top + unitH;
			ShowTextLT(strMoney.wstr(), rectMoney, Color::White, 20);
			std::wstring strmoney = std::to_wstring(money) + L"￥";
			ShowTextRT(strmoney, rectMoney, Color::White, 20);
		}

		switch (current_state) {
		case e_goto: {
			RECTF back = { 271,470,1277,510 };
			int dx = back.right - back.left;
			RECTF front = { 271,470,271 + currentDistance / targetDistance * dx,510 };
			FillRect(back, Color::White);

			RECTF textRect = { 270,350,1278,400 };
			if (forward) {
				FillRect(front, Color::LawnGreen);
				std::wstring str = strforward.wstr() + std::to_wstring(int(currentDistance / 2)) + L"km\n" +
					std::to_wstring(int(moveSpeed)) + L"km/h";
				ShowText(str, textRect, Color::White, 35);
			}
			else {
				FillRect(front, Color::Orange);
				std::wstring str = strback.wstr() + std::to_wstring(int(currentDistance / 2)) + L"km\n" +
					std::to_wstring(int(moveSpeed)) + L"km/h";;
				ShowText(str, textRect, Color::Orange, 35);
			}
		}
							  break;
		case e_rest: {
			ShowTextCT(strRest.wstr(), rectTextRest, Color::White, 35);
			ShowTextLT(strTimeTip.wstr(), rectTextTimeTip, Color::White, 20);

			//时间控制条
			FillRect(rectTimeflow, cTimeFill);
			DrawRect(rectTimeflow, cTimeDraw, 1);
			double l = (restTimeSpeed - restTimeSpeedMin) / (restTimeSpeedMax - restTimeSpeedMin) * (rectTimeflow.right - rectTimeflow.left) + rectTimeflow.left;
			DrawLine({ (float)l,rectTimeflow.top }, { (float)l,rectTimeflow.bottom }, cTimeLine, 3);

			std::wstring times = std::to_wstring(static_cast<int>(restTimeSpeed)) + L"x";
			ShowText(times, rectTimeSpeed, Color::White, 35);

		}
							  break;
		}

		nDialog::Render();
	};
}

GamePhase gp_prepare{ Prepare::create,Prepare::load,Prepare::init,Prepare::update,Prepare::render,Prepare::leave,[] {} };