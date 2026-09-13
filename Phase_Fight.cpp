#include"global.h"

namespace Fight {
	inline ID2D1Bitmap* xp_maptile[6];

	bool showSelectBox;
	bool showMoveRange;
	bool showAtkRange;

	Menu menu{ {0,0,250,0},36 };
	Menu weapon{};

	Option op_move{ {L"Move",L"移动"},[] {menu.inactivate(); showSelectBox = true; showMoveRange = true; } };
	Option op_attack{ {L"Attack",L"攻击"},[] {menu.inactivate(); weapon.activate(); } };
	Option op_round_over{ {L"Round Over[F]",L"回合结束[F]"},[] {menu.inactivate(); showSelectBox = false; showMoveRange = false; showAtkRange = false;  fightState = FightState_Dog; } };
	Option op_give_up{ {L"Give up[ESC]",L"放弃[ESC]"},[] {} };
	void activate_menu() { showSelectBox = false;  showMoveRange = false; showAtkRange = false;}
	void esc_menu(){ menu.inactivate(); showSelectBox = true; }

	void esc_weapon() { menu.activate(); weapon.inactivate(); }
	Option op_back_weapon({ L"Back",L"返回" }, esc_weapon);

	void activate_weapon() {
		weapon.option = { op_back_weapon };
		for (int id = e_hand; id <= e_sniper_rifle; ++id) {
			if (dict_atk[id].equip) {
				weapon.option.push_back({ dict_atk[id].name,[=] {weapon.inactivate(); showSelectBox = true; showAtkRange = true; _currentAttackMean = &dict_atk[id]; } });
			}
		}
	}

	bool showTalentMenu;
	int talentPointToUse;
	int talentPointToStrength;
	int talentPointToRecovery;

	struct sECamera {
		float x_;
		float y_;
		float w_;
		float h_;

		int castx_ = 0;
		int casty_ = 0;
		float castw_;
		float casth_;

		void move_cx_to(float cx) { x_ = cx - w_ / 2; };
		void move_cy_to(double cy) { y_ = cy - h_ / 2; };

		double CX() const { return x_ + w_ / 2; }
		double CY() const { return y_ + h_ / 2; }
		double ScaleH() { return castw_ / w_; };
		double ScaleV() { return casth_ / h_; };
		double CastX(double x) { return castx_ + (x - CX()) * ScaleH() + castw_ / 2; }
		double CastY(double y) { return casty_ + (y - CY()) * ScaleV() + casth_ / 2; }
	};
	void FillXPng10(ID2D1Bitmap* rxpng, RECTF& rect, sECamera& camera) {
		RECTF drect = rect;
		int scaledW = static_cast<int>(((drect.right) - (drect.left)) * camera.ScaleH());
		int scaledH = static_cast<int>(((drect.bottom) - (drect.top)) * camera.ScaleV());
		drect.left = (int)camera.CastX(drect.left);
		drect.top = (int)camera.CastY(drect.top);
		drect.right = drect.left + scaledW;
		drect.bottom = drect.top + scaledH;

		d2d_dc->DrawBitmap(rxpng, drect,1,D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
	}
	void FillXPng10(ID2D1Bitmap* rxpng, RECTF& srcrect, RECTF& destrect, sECamera& camera) {
		RECTF drect = destrect;

		/*drect.left = (int)camera.CastX(drect.left);
		drect.right = (int)camera.CastX(drect.right);
		drect.top = (int)camera.CastY(drect.top);
		drect.bottom = (int)camera.CastY(drect.bottom);*/

		double scaledW = static_cast<double>(((drect.right) - (drect.left)) * camera.ScaleH());
		double scaledH = static_cast<double>(((drect.bottom) - (drect.top)) * camera.ScaleV());
		drect.left = (int)camera.CastX(drect.left);
		drect.top = (int)camera.CastY(drect.top);
		drect.right = drect.left + scaledW;
		drect.bottom = drect.top + scaledH;

		/*drect.left = (int)drect.left;
		drect.top = (int)drect.top;
		drect.right = (int)drect.right;
		drect.bottom = (int)drect.bottom;*/

		d2d_dc->DrawBitmap(rxpng, drect, 1, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR, srcrect);
	}

	int pcost;
	Vector2 selectBox;//选择框
	Vector2 view;//相机焦点
	sECamera camera;
	int tileWidth = 64;
	double totalTime;

	int enemyActOrder = 0;

	//布娃娃过程
	bool isProcessOver;
	eFightState stateBeforeProcess;
	sEntity* _moveEntity;
	sEntity* _otherEntity;
	Vector2 doll;
	Vector2 dolltarget;
	double dollSpeedy;
	int dollAtkStrength;
	double dollAtkTimer;
	SoundEffect* atk_sound;
	sI18nString atk_name;

	int eatkR = 3;

	bool showDbg = false;
	wstring wstr_ztj;

	double giveUpTimer = 0;

	//回合结束
	bool roundRecovered;
	bool isEnemyFullJ;
	bool isEscape;
	bool showFightResult;
	bool isAccounted;
	int getExp;
	unordered_map<int, int> dict_obtain_cargo;
	Vector2 playerStartPos;
	double finishTimer;

	void ResetActTime() {
		entityAck.act_time = 0;
		entityEight.act_time = 0;
		for (auto& e : entityEnemy)e.act_time = 0;
	}

	double cameraSpeed = 10;
	Vector2 lastMousePoint{ 0,0 };
	Vector2 lastView{ 0,0 };


	struct sMoveInfo {
		int cost_;
		eFightState backState_;
	};
	enum {
		DOLL_MOVE,
		DOLL_ATK,
	}dollmode;
	void Move(sEntity& mover, sMoveInfo minfo, Vector2 target) {
		doll.x = mover.pos.x;
		doll.y = mover.pos.y;
		//mover.lasPos_ = mover.pos_;
		mover.pos = target;
		dolltarget.x = target.x;
		dolltarget.y = target.y;
		_moveEntity = &mover;

		mover.ep -= minfo.cost_;
		mover.act_time++;

		dollmode = DOLL_MOVE;
		stateBeforeProcess = minfo.backState_;
		isProcessOver = false;
		fightState = FightState_ShowProcess;
	}

	sEntity* isPointEnemy(const Vector2& p) {
		for (auto& e : entityEnemy) if (e.hp > 0 && p == e.pos)return &e;
		return nullptr;
	};
	sEntity* isPointEntity(const Vector2& p) {
		if (p == entityAck.pos)return &entityAck;
		if (isEightIn && entityEight.hp > 0 && p == entityEight.pos)return &entityEight;
		for (auto& e : entityEnemy) if (e.hp > 0 && p == e.pos)return &e;
		return nullptr;
	};
	struct sAttackInfo {
		sI18nString name;
		SoundEffect* sound;

		int cost_;
		int str_;
		eFightState backState_;
	};
	void Attack(sEntity& attacker, sAttackInfo atkinfo, sEntity& defender) {
		attacker.ep -= atkinfo.cost_;
		attacker.act_time++;

		doll.x = attacker.pos.x;
		doll.y = attacker.pos.y;
		dolltarget.x = defender.pos.x;
		dolltarget.y = defender.pos.y;
		dollAtkStrength = atkinfo.str_;
		dollSpeedy = -sqrt(dollAtkStrength);
		_moveEntity = &attacker;
		_otherEntity = &defender;

		atk_name = atkinfo.name;
		atk_sound = atkinfo.sound;


		dollmode = DOLL_ATK;
		stateBeforeProcess = atkinfo.backState_;
		isProcessOver = false;
		fightState = FightState_ShowProcess;
	}
	struct sEPD {
		sEntity* _e_;
		Vector2 p_;
		float d_;
	};

	//求出到一个目标的最短距离和点
	sEPD DistanceToTarget(sEntity& start, sEntity& target) {
		float distance = 999999;
		Vector2 point = { 9999,9999 };
		Vector2 testPoint = { target.pos.x - 1,target.pos.y };
		if (isPointEntity(testPoint) == &start)return { &target,testPoint,start.pos.axis_distance_to(testPoint) };
		else if (isPointEmpty(testPoint)) {
			int d = start.pos.axis_distance_to(testPoint);
			if (d < distance) { distance = d; point = testPoint; };
		}
		testPoint = { target.pos.x,target.pos.y - 1 };
		if (isPointEntity(testPoint) == &start)return { &target,testPoint,start.pos.axis_distance_to(testPoint) };
		else if (isPointEmpty(testPoint)) {
			int d = start.pos.axis_distance_to(testPoint);
			if (d < distance) { distance = d; point = testPoint; };
		}
		testPoint = { target.pos.x + 1,target.pos.y };
		if (isPointEntity(testPoint) == &start)return { &target,testPoint,start.pos.axis_distance_to(testPoint) };
		else if (isPointEmpty(testPoint)) {
			int d = start.pos.axis_distance_to(testPoint);
			if (d < distance) { distance = d; point = testPoint; };
		}
		testPoint = { target.pos.x,target.pos.y + 1 };
		if (isPointEntity(testPoint) == &start)return { &target,testPoint,start.pos.axis_distance_to(testPoint) };
		else if (isPointEmpty(testPoint)) {
			int d = start.pos.axis_distance_to(testPoint);
			if (d < distance) { distance = d; point = testPoint; };
		}

		return { &target,point,distance };

	}
	//就近原则
	sEntity* AiTargetEight() {
		int mindistance = 99999;
		sEntity* target = nullptr;
		for (auto& e : entityEnemy) {
			int distance = e.pos.axis_distance_to(entityEight.pos);
			if (distance < mindistance) { mindistance = distance; target = &e; }
		}
		return target;
	}

	int GetExpAck(int exp) {
		dict_entity.at(e_ack).exp += exp;
		int uplevel = 0;
		while (dict_entity.at(e_ack).exp >= NextLevelExpAck()) {
			dict_entity.at(e_ack).exp -= NextLevelExpAck();
			level_ack++;
			int hpExteraBase = pow(level_ack, 1.1) / 5;
			dict_entity.at(e_ack).hp_max += 3 + hpExteraBase;
			uplevel++;
		}
		return uplevel;
	};
	void GetExpEight(int exp) {
		dict_entity.at(e_eight).exp += exp;
		while (dict_entity.at(e_eight).exp >= NextLevelExpEight()) {
			dict_entity.at(e_eight).exp -= NextLevelExpEight();
			level_eight++;
			dict_entity.at(e_eight).hp_max += 5;
			dict_entity.at(e_eight).str += 1;
			dict_entity.at(e_eight).recover += 1;
		}
	}
	constexpr int movespeed = 6;
	bool Process_Move(double dt) {
		//先动x轴
		Vector2& p = dolltarget;
		if (doll.x < p.x) {
			doll.x += dt * movespeed;
			if (doll.x > p.x)doll.x = p.x;
		}
		else if (doll.x > p.x) {
			doll.x -= dt * movespeed;
			if (doll.x < p.x)doll.x = p.x;
		}
		else if (doll.y < p.y) {
			doll.y += dt * movespeed;
			if (doll.y > p.y)doll.y = p.y;
		}
		else if (doll.y > p.y) {
			doll.y -= dt * movespeed;
			if (doll.y < p.y)doll.y = p.y;
		}

		if (doll.x == p.x && doll.y == p.y)return true;
		return false;
	}

	bool Process_Attack(double dt) {
		if (dollSpeedy) {
			//速度效果
			doll.y += dollSpeedy * dt;
			int preSpeed = dollSpeedy;
			dollSpeedy += 50 * dt;
			if (preSpeed * dollSpeedy <= 0) {
				dollSpeedy += sqrt(dollAtkStrength);//反向冲刺
				if (atk_sound)atk_sound->Play();
			}

			if (dollSpeedy >= 0)
				if (doll.y >= _moveEntity->pos.y) {
					doll.y = _moveEntity->pos.y;
					dollSpeedy = 0;
				}
		}
		else {
			dollAtkTimer += dt;
			if (dollAtkTimer >= 1) {
				//0.15攻击特效结束
				//0.6数值上浮结束
				//1数值显示结束

				dollAtkTimer = 0;
				return true;
			}
		}

		return false;
	}

	namespace nMenu2 {//无返菜单
		std::vector<sOption2> option_;
		int cur_;//焦点

		//操作相关
		void Next() { int size = option_.size(); if (++cur_ >= size)cur_ -= size; };;
		void Last() { int size = option_.size(); if (--cur_ < 0)cur_ += size; };;
		void Firm() { if (cur_ < option_.size()) { if (option_[cur_].f_) { option_[cur_].f_(); xs_ui1->Play(); } } };
		void Back() {
			if (cur_ < option_.size()) {
				if (option_[cur_].b_) {
					option_[cur_].b_(); (xs_ui1->Play());
				}
			}
		};;
		//构造相关
		sI18nString i18nStrength{ L"Strength:",L"力量:" };
		sI18nString i18nRecovery{ L"Recovery:",L"恢复:" };
		sI18nString i18nConfirm{ L"Confirm",L"确定" };
		void Construct_Fight_Talent() {
			option_.clear();

			sOption2 o1{ i18nStrength,
				[] {if ((talentPointToStrength + talentPointToRecovery) < talentPointToUse)talentPointToStrength++; },
				[] {if (talentPointToStrength > 0)talentPointToStrength--; } };
			option_.push_back(o1);

			sOption2 o2{ i18nRecovery,
				[] {if ((talentPointToStrength + talentPointToRecovery) < talentPointToUse)talentPointToRecovery++; },
				[] {if (talentPointToRecovery > 0)talentPointToRecovery--; } };
			option_.push_back(o2);

			sOption2 o3{ i18nConfirm,
				[] {if ((talentPointToStrength + talentPointToRecovery) == talentPointToUse) {
				dict_entity.at(e_ack).str += talentPointToStrength;
				dict_entity.at(e_ack).recover += talentPointToRecovery;
				talentPointToStrength = 0;
				talentPointToRecovery = 0;
				talentPointToUse = 0;
				showTalentMenu = false;
		}},
[] {talentPointToStrength = 0; talentPointToRecovery = 0; } };
			option_.push_back(o3);

			cur_ = { 0 };
		};

		//刷新相关
		void Cursor_Fight_Talent() {
			if (Input.is_action_pressed(Input.MOUSE_MOVE)) {
				if (mouse_position.x >= 392 && mouse_position.x <= 887) {
					cur_ = (mouse_position.y - 360) / 40;
					cur_ %= option_.size();
				}
			}
		};

		//绘制相关
		sI18nString i18nLeftPoint{ L"Point to be allocated:",L"待分配的点数:" };
		void Render_Fight_Talent() {
			RECTF rect = { 392,360,887,694 };

			RECTF rectLeft = rect;
			rectLeft.top -= 40;
			rectLeft.bottom -= 40;
			FillRect(rectLeft, Color::Black);
			ShowTextLT(i18nLeftPoint.wstr(), rectLeft, Color::White, 25);
			std::wstring straddddd = std::to_wstring(talentPointToUse - talentPointToRecovery - talentPointToStrength);
			ShowTextRT(straddddd, rectLeft, Color::White, 25);

			int t = 0;
			for (auto i = option_.begin(); i != option_.end(); ++i) {
				Color c = Color::White;
				if (t == cur_)c = Color::Gold;
				FillRect(rect, Color::Black);
				ShowTextLT(i->str_.wstr(), rect, c, 25);
				switch (t) {
				case 0: {
					std::wstring addstr = std::to_wstring(dict_entity.at(e_ack).str);
					if (talentPointToStrength > 0)addstr += L"+" + std::to_wstring(talentPointToStrength)
						+ L"(" + std::to_wstring(dict_entity.at(e_ack).str + talentPointToStrength) + L")";
					ShowTextRT(addstr, rect, c, 25);
				}
					  break;
				case 1: {
					std::wstring addstr = std::to_wstring(dict_entity.at(e_ack).recover);
					if (talentPointToRecovery > 0)addstr += L"+" + std::to_wstring(talentPointToRecovery)
						+ L"(" + std::to_wstring(dict_entity.at(e_ack).recover + talentPointToRecovery) + L")";
					ShowTextRT(addstr, rect, c, 25);
				}
					  break;
				}
				DrawLine({ 392,rect.top }, { 887,rect.top }, Color::White, 1);
				t++;
				rect.top += 40;
				rect.bottom += 40;
			}
			DrawLine({ 392,rect.top }, { 887,rect.top }, Color::White, 1);
		};
	};

	sI18nString i18nGetSnip{ L"Got a sniper rifle from the black hand",L"从老板那里获得了狙击枪" };
	sI18nString i18nRun1{ L"What's going on, there's explosions and screams all over the city. I have to get out of here",L"什么情况，城市里到处都是爆炸声和惨叫，我得赶紧走了" };
	sI18nString i18nRun2{ L"Something seems to be happening here, I'd better hurry home",L"这里不太对劲，我最好赶紧回家" };
	sI18nString i18nKillEight{ L"Oh my god, it's eight. I killed it, why didn't it recognize me, what the hell was going on?",L"这鬼样子，是八。我打死了它，它怎么不认得我了，这究竟是怎么一回事？" };
	sI18nString i18nFlyingMachine{ L"Are scientists crazy to make this kind of thing to kill people, what happened, war?",L"科学家疯了吗，居然造这种东西来用来杀人，发生了什么，战争了吗？" };
	sI18nString i18nMountainGhost{ L"What is this, an alien monster?",L"这是什么东西，外星怪物吗？" };

	void create() {
		load_file_as_d2dbitmap(L"res/fight/L0.png", &xp_maptile[0 * 2 + 0]);
		load_file_as_d2dbitmap(L"res/fight/L0.png", &xp_maptile[0 * 2 + 1]);
		load_file_as_d2dbitmap(L"res/fight/tile_water_day.png", &xp_maptile[1 * 2 + 0]);
		load_file_as_d2dbitmap(L"res/fight/tile_water_night.png", &xp_maptile[1 * 2 + 1]);
		load_file_as_d2dbitmap(L"res/fight/L2.png", &xp_maptile[2 * 2 + 0]);
		load_file_as_d2dbitmap(L"res/fight/L2.png", &xp_maptile[2 * 2 + 1]);

		menu.draw_line = true;
		menu.back_color.a = 1;
		menu.option = { op_move ,op_attack,op_round_over ,op_give_up };
		menu.sig_activate = activate_menu;
		menu.sig_esc = esc_menu;
		
		weapon.back_color.a = 1;
		weapon.draw_line = true;
		weapon.rect = menu.rect;
		weapon.sig_activate = activate_weapon;
		weapon.sig_esc = esc_weapon;
	};
	void load() {
		SetBgm(bgm_fight);
	};
	void init() {
		camera.w_ = EnginePreset::resolution.x;
		camera.h_ = EnginePreset::resolution.y;
		camera.castw_ = EnginePreset::resolution.x;
		camera.casth_ = EnginePreset::resolution.y;

		menu.inactivate();
		weapon.inactivate();
		showMoveRange = false;
		showAtkRange = false;
		showSelectBox = true;
		isEnemyFullJ = false;
		isEscape = false;

		//进战状态布置，后续放入进入阶段
		entityAck.ep = dict_entity.at(e_ack).ep_max;
		if (isEightIn)entityEight.ep = dict_entity.at(e_eight).ep_max;

		ResetActTime();

		//聚焦玩家
		view = { float(entityAck.pos.x + 0.5) ,float(entityAck.pos.y + 0.5) };
		selectBox = { float(entityAck.pos.x) ,float(entityAck.pos.y) };

		enemyActOrder = 0;
		showFightResult = false;
		isAccounted = false;
		dict_obtain_cargo.clear();
		getExp = 0;
		showTalentMenu = false;
		talentPointToUse = 0;
		talentPointToStrength = 0;
		talentPointToRecovery = 0;

		totalTime = 0;
		finishTimer = 0;

		fightState = FightState_Player;

		playerStartPos = entityAck.pos;

		giveUpTimer = 0;
	};
	void leave() {
		bgm->Stop();
	};
	void update(double dt) {
		dt *= 0.001;
		totalTime += dt;
		//开发者
		if (trackerKeyboard.pressed.P) {
			//nWH_Client::SwitchPhase(SPhasePrepare::GetSingleton(),true);
			//nWH_Client::SwitchPhase(SPhaseSpecial::GetSingleton(),true);
		}

		//放弃
		if (fightState != FightState_FightOver) {
			if (keyboard.Escape) {
				giveUpTimer += dt;
				if (giveUpTimer >= 2) {
					fightState = FightState_FightOver;
					giveUpTimer = 0;
					entityAck.hp = 0;
				}
			}
			else if (giveUpTimer > 0) {
				giveUpTimer -= dt;
				if (giveUpTimer < 0)giveUpTimer = 0;
			}
		}
		//镜头
		if (Input.is_action_just_pressed(Input.MOUSE_WHEEL_DOWN))if (--tileWidth <= 16)tileWidth = 17;
		if (Input.is_action_just_pressed(Input.MOUSE_WHEEL_UP))++tileWidth;
		if (keyboard.Up)view.y -= dt * cameraSpeed;
		if (keyboard.Down)view.y += dt * cameraSpeed;
		if (keyboard.Left)view.x -= dt * cameraSpeed;
		if (keyboard.Right)view.x += dt * cameraSpeed;
		//鼠标操作
		if (Input.is_action_just_pressed(Input.MOUSE_MIDDLE)) {
			lastMousePoint = mouse_position;
			lastView = view;
		}
		if (Input.is_action_pressed(Input.MOUSE_MIDDLE)) {
			Vector2 nowMousePoint = mouse_position;
			double dx = (nowMousePoint.x - lastMousePoint.x) / tileWidth;
			double dy = (nowMousePoint.y - lastMousePoint.y) / tileWidth;
			view.x = lastView.x - dx;
			view.y = lastView.y - dy;
		}
		//聚焦到玩家
		if (trackerKeyboard.pressed.Escape) {
			view = { float(entityAck.pos.x + 0.5) ,float(entityAck.pos.y + 0.5) };
			selectBox = { float(entityAck.pos.x) ,float(entityAck.pos.y) };
		}

		switch (fightState) {
		case FightState_Player:
			menu.update(dt);
			weapon.update(dt);
			if (showSelectBox) {
				if (trackerKeyboard.pressed.W)--selectBox.y;
				if (trackerKeyboard.pressed.S)++selectBox.y;
				if (trackerKeyboard.pressed.A)--selectBox.x;
				if (trackerKeyboard.pressed.D)++selectBox.x;
				//鼠标操作焦点框
				if ((!Input.is_action_pressed(Input.MOUSE_MIDDLE)) && Input.is_action_just_pressed(Input.MOUSE_MOVE)) {
					int scenex = mouse_position.x + camera.x_;
					int sceney = mouse_position.y + camera.y_;
					int x = scenex < 0 ? (scenex - tileWidth + 1) / tileWidth : scenex / tileWidth;
					int y = sceney < 0 ? (sceney - tileWidth + 1) / tileWidth : sceney / tileWidth;
					selectBox = { float(x) ,float(y) };
				}
			}
			if (menu.disabled &&weapon.disabled&& !showMoveRange && !showAtkRange) {
				if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT)) { if (selectBox == entityAck.pos) menu.activate(); }
			}
			if (showMoveRange) {
				int distance = entityAck.pos.axis_distance_to(selectBox);
				int cost = entityAck.GetCost(distance * 2);
				pcost = cost;
				if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT)) {
					if (distance > dict_entity.at(e_ack).move_range || cost > entityAck.ep || !isPointEmpty(selectBox)) {}
					else {
						sMoveInfo minfo = { cost,FightState_Player };
						Move(entityAck, minfo, selectBox);

						menu.activate();
						showMoveRange = false;
						showSelectBox = false;
						showAtkRange = false;
					}
				}
				if (Input.is_action_just_pressed_then_block(Input.ESC)) {
					menu.activate();
					showSelectBox = false;
					showMoveRange = false;
				}
			}
			else if (showAtkRange) {
				int cost = entityAck.GetCost(_currentAttackMean->consume);
				pcost = cost;
				if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT)) {
					int distance = entityAck.pos.axis_distance_to(selectBox);
					if (cost <= entityAck.ep && distance <= _currentAttackMean->range) {
						sEntity* _e = isPointEnemy(selectBox);
						if (_e) {
							//int impact = entityAck.lasPos_.axis_distance_to(_e->lasPos_) - entityAck.pos_.axis_distance_to(_e->pos_);
							int atkDis = entityAck.pos.axis_distance_to(_e->pos) - 1;
							int str = _currentAttackMean->base
								+ dict_entity.at(e_ack).str * _currentAttackMean->gain_str - atkDis * _currentAttackMean->weak_dis;
							if (str < 0)str = 0;
							sAttackInfo ainfo = { _currentAttackMean->name,_currentAttackMean->sfx,cost,str,FightState_Player };
							Attack(entityAck, ainfo, *_e);
						}
					}
				}
				if (Input.is_action_just_pressed_then_block(Input.ESC)) {
					menu.activate();
					showSelectBox = false;
					showAtkRange = false;
				}
			}

			//快捷操作
			if (trackerKeyboard.pressed.F) {
				menu.inactivate();
				weapon.inactivate();
				showSelectBox = false;
				showMoveRange = false; showAtkRange = false;
				fightState = FightState_Dog;
			}
			break;
		case FightState_Dog: {
			if (isEightIn && entityEight.hp > 0) {
				{
					sEPD epd = { nullptr,{99999,99999},999999 };
					for (auto& e : entityEnemy) {
						if (e.hp <= 0)continue;
						sEPD tempEpd = DistanceToTarget(entityEight, e);
						if (tempEpd.d_ < epd.d_) { epd = tempEpd; }
					}
					if (epd._e_) {
						if (epd.d_ == 0) {//攻击
							//选择手段
							int attackWillCost = entityEight.GetCost(10);
							if (entityEight.ep >= attackWillCost) {
								if ((entityEight.act_time == 0 && entityEight.ep + 3 >= dict_entity.at(e_eight).ep_max) || entityEight.AfterCostRecoverOffset(attackWillCost) >= -4) {
									//int impact = entityEight.lasPos_.axis_distance_to(epd._e_->lasPos_) - entityEight.pos_.axis_distance_to(epd._e_->pos_);
									int atkDis = entityEight.pos.axis_distance_to(epd._e_->pos) - 1;
									int str = 5
										+ dict_entity.at(e_eight).str * 1 - atkDis * 0;
									if (str < 0)str = 0;			
									sAttackInfo ainfo = { {L"bite",L"咬"},xs_hu,attackWillCost,str,FightState_Dog, };
									Attack(entityEight, ainfo, *(epd._e_)); break;
								}
							}
						}
						else {//靠近
							Vector2 targetP = entityEight.pos;
							int minDis2Target = 99999;
							int moveDis = 99999;
							for (int y = entityEight.pos.y - dict_entity.at(e_eight).move_range; y <= entityEight.pos.y + dict_entity.at(e_eight).move_range; y++)
								for (int x = entityEight.pos.x - dict_entity.at(e_eight).move_range; x <= entityEight.pos.x + dict_entity.at(e_eight).move_range; x++) {
									int distance = entityEight.pos.axis_distance_to({ float(x),float(y) });
									if (distance > dict_entity.at(e_eight).move_range) continue;
									if (!isPointEmpty({ (float)x,(float)y }))continue;
									int tempDis2Target = epd._e_->pos.axis_distance_to({ (float)x,(float)y });
									if ((tempDis2Target < minDis2Target) ||
										(tempDis2Target == minDis2Target && distance < moveDis)) {
										minDis2Target = tempDis2Target;
										targetP = { (float)x,(float)y };
										moveDis = distance;
										//逻辑短路——最小区
										if (moveDis == dict_entity.at(e_eight).move_range || moveDis == epd.d_) {
											int l = entityEight.pos.x, r = epd._e_->pos.x;
											if (l > r) { l = r; r = entityEight.pos.x; };
											int t = entityEight.pos.y, b = epd._e_->pos.y;
											if (t > b) { t = b; b = entityEight.pos.y; };
											if (x >= l && x <= r && y >= t && y <= b)goto tag_DOGMOVE;
										}
									}
								}
						tag_DOGMOVE:
							if (moveDis > 0) {
								int willMoveCost = entityEight.GetCost(moveDis * 2);
								if (entityEight.ep >= willMoveCost) {
									if (entityEight.AfterCostRecoverOffset(willMoveCost) >= -4) {
										sMoveInfo minfo = { willMoveCost,FightState_Dog };
										Move(entityEight, minfo, targetP); break;
									}
								}
							}
						}
					}
					fightState = FightState_Enemy; break;//找到目标没做事||没找到目标
				}
			}
			else {
				fightState = FightState_Enemy; break;
			}
		}
						   break;
		case FightState_Enemy:
			if (enemyActOrder < entityEnemy.size()) {
				sEntity& e = entityEnemy[enemyActOrder];
				if (e.hp <= 0) { enemyActOrder++; break; }
				/*****************AI*******************/
				{
					sEPD epd = { nullptr,{99999,99999},999999 };
					if (entityAck.hp > 0) {
						sEPD tempEpd = DistanceToTarget(e, entityAck);
						if (tempEpd.d_ < epd.d_) { epd = tempEpd; }
					}
					if (isEightIn && entityEight.hp > 0) {
						sEPD tempEpd = DistanceToTarget(e, entityEight);
						if (tempEpd.d_ < epd.d_) { epd = tempEpd; }
						else if (tempEpd.d_ == epd.d_ && chance((15 + level_eight)) * 0.01) { epd = tempEpd; }
					}
					if (epd._e_) {
						//攻击
						if (epd.d_ == 0) {
							int attackWillCost = e.GetCost(10);
							if (e.ep >= attackWillCost) {//可以执行
								if (e.AfterCostRecoverOffset(attackWillCost) >= -2) {
									//int impact = e.lasPos_.axis_distance_to(epd._e_->lasPos_) - e.pos_.axis_distance_to(epd._e_->pos_);
									int atkDis = e.pos.axis_distance_to(epd._e_->pos) - 1;
									int str = dict_entity.at(e.id).str;
									if (str < 0)str = 0;
									sAttackInfo ainfo = { {L"attack",L"攻击"},xs_hu,attackWillCost,str,FightState_Enemy };
									Attack(e, ainfo, *(epd._e_)); break;
								}
							}
						}
						else if (epd.d_ <= 25) {//靠近
							Vector2 targetP = e.pos;
							int minDis2Target = 999999;
							int moveDis = 99999;
							for (int y = e.pos.y - dict_entity.at(e.id).move_range; y <= e.pos.y + dict_entity.at(e.id).move_range; y++)
								for (int x = e.pos.x - dict_entity.at(e.id).move_range; x <= e.pos.x + dict_entity.at(e.id).move_range; x++) {
									int distance = e.pos.axis_distance_to({ (float)x,(float)y });
									if (distance > dict_entity.at(e.id).move_range) continue;
									if (!isPointEmpty({ (float)x,(float)y }))continue;
									int tempDis2Target = epd._e_->pos.axis_distance_to({ (float)x,(float)y });
									if ((tempDis2Target < minDis2Target) ||
										(tempDis2Target == minDis2Target && distance < moveDis)) {
										minDis2Target = tempDis2Target;
										targetP = { (float)x,(float)y };
										moveDis = distance;

										//逻辑短路——最小区1
										if (moveDis == dict_entity.at(e.id).move_range || moveDis == epd.d_) {
											int l = e.pos.x, r = epd._e_->pos.x;
											if (l > r) { l = r; r = e.pos.x; };
											int t = e.pos.y, b = epd._e_->pos.y;
											if (t > b) { t = b; b = e.pos.y; };
											if (x >= l && x <= r && y >= t && y <= b)goto tag_ENEMYMOVE;
										}
									}
								}
						tag_ENEMYMOVE:
							if (moveDis > 0) {
								int willMoveCost = e.GetCost(moveDis * 2);
								if (e.ep >= willMoveCost) {
									if (e.AfterCostRecoverOffset(willMoveCost) >= -2) {
										sMoveInfo minfo = { willMoveCost,FightState_Enemy };
										Move(e, minfo, targetP); break;
									}
								}
							}
						}
					}
					enemyActOrder++; break;
				}
				/**************************************/

			}
			else {
				roundRecovered = false;
				enemyActOrder = 0;
				fightState = FightState_RoundOver;
			}
			break;
		case FightState_RoundOver:
			if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT)) {
				if (roundRecovered) {
					isEscape = true;
					for (auto& e : entityEnemy) {
						if (e.hp > 0) {
							int currentDis = e.pos.axis_distance_to(entityAck.pos);
							if (currentDis <= 25) { isEscape = false; break; }
						}
					}
					if (isEscape) { fightState = FightState_FightOver; break; }
					else {
						fightState = FightState_Player;
						showSelectBox = true;
					}
				}
				else {
					ResetActTime();
					entityAck.Recover(dict_entity[e_ack].recover);
					if (isEightIn) {
						entityEight.Recover(dict_entity[e_eight].recover);
					}
					for (auto& e : entityEnemy) {
						e.Recover(dict_entity[e.id].recover);
					}
					TimeFlow(30);//一回合时间流30s
					roundRecovered = true;
				}
			}
			break;
		case FightState_ShowProcess:
			if (isProcessOver) {
				fightState = stateBeforeProcess;
			}
			else {
				switch (dollmode) {
				case DOLL_MOVE:
					isProcessOver = Process_Move(dt);
					break;
				case DOLL_ATK:
					isProcessOver = Process_Attack(dt);
					if (isProcessOver) {
						_otherEntity->hp -= dollAtkStrength;
						if (_moveEntity == &entityAck && dollAtkStrength > 100)SetSteamAch("deal_100_damage_one_hit");
						//特殊检测
						if (entityEight.hp <= 0) { isEightIn = false; entityEight.hp = 1; }
						//结束检测
						if (entityAck.hp <= 0) { fightState = FightState_FightOver; break; }
						isEnemyFullJ = true;
						for (auto& e : entityEnemy) { if (e.hp > 0) { isEnemyFullJ = false; break; } }
						if (isEnemyFullJ) { fightState = FightState_FightOver; break; }
					}
					break;
				}
			}
			break;
		case FightState_FightOver:
			finishTimer += dt;
			if (showTalentMenu) {
				nMenu2::Cursor_Fight_Talent();
				if (trackerKeyboard.pressed.W)nMenu2::Last();
				if (trackerKeyboard.pressed.S)nMenu2::Next();
				if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT))nMenu2::Firm();
				if (Input.is_action_just_pressed_then_block(Input.ESC))nMenu2::Back();
			}
			else if (Input.is_action_just_pressed_then_block(Input.MOUSE_LEFT)) {
				if (finishTimer < 1) { finishTimer = 1.5; }
				else {
					if (isEnemyFullJ || isEscape) {
						if (showFightResult) {
							if (isAccounted) {
								if (isEventFight) {
									isEventFight = false;
									TimeFlow(30);//一回合时间流30s
									GamePhase::SwitchToPhase(&gp_prepare, true);
									switch (pauseEvent) {
									case Event_CommonEncounter:
										break;
									case Event_BlackHand:
										nDialog::PushInfo(i18nGetSnip);
										dict_atk[e_sniper_rifle].shop = false;
										dict_atk[e_sniper_rifle].equip = true;
										dict_atk[e_sniper_rifle].home = true;
										isBlackHandAlive = false;
										SetSteamAch("obtain_sniper_rifle");
										break;
									case Event_FireHound:
										isFireHoundHaunt = false;
										nDialog::PushInfo(i18nKillEight);
										break;
									case Event_FlyingMachineMarket:
										nDialog::PushInfo(i18nRun1);
										break;
									case Event_FlyingMachineMarketWay:
										nDialog::PushInfo(i18nRun2);
										break;
									case Event_FlyingMachineSpy:
										isFlyingMachineHaunt = false;
										nDialog::PushInfo(i18nFlyingMachine);
										break;
									case Event_MountainMonster:
										isMountainGhostHaunt = false;
										nDialog::PushInfo(i18nMountainGhost);
										break;
									case Event_FireWolf:
										isFireWolfHaunt = false;
										GamePhase::SwitchToPhase(&gp_special, true);
										break;
									default:
										break;
									}
								}
								else {
									TimeFlow(30);//一回合时间流30s
									GamePhase::SwitchToPhase(&gp_prepare, true);
								}

							}
							else {
								for (auto& c : dict_obtain_cargo)dict_cargo.at(c.first).num += c.second;
								int getExpAck = getExp;
								if (isEightIn && entityEight.hp > 0) {
									int getExpEight = getExp / 2;
									GetExpEight(getExpEight);
									getExpAck = getExp - getExpEight;
								}
								talentPointToUse = GetExpAck(getExpAck);
								if (talentPointToUse > 0) {
									showTalentMenu = true;
									nMenu2::Construct_Fight_Talent();
								}
								isAccounted = true;
							}
						}
						else {
							int liveNum = 0;
							int deadNum = 0;
							for (auto& e : entityEnemy) {
								if (e.hp <= 0) {
									getExp += dict_entity.at(e.id).exp;
									if (dict_cargo.contains(e.id)) {
										if (dict_obtain_cargo.contains(e.id))dict_obtain_cargo[e.id]++;
										else dict_obtain_cargo[e.id] = 1;
									}
									deadNum++;
									//getExp *= 2;
									//击杀成就
									switch (e.id) {
									case e_coyote:SetSteamAch("kill_coyote"); break;
									case e_grey_wolf:break;
									case e_piranha:break;
									case e_crocodile:SetSteamAch("kill_crocodile"); break;
									case e_tiger:SetSteamAch("kill_tiger"); break;
									case e_bear:SetSteamAch("kill_bear"); break;
									case e_fire_hound:SetSteamAch("kill_fire_hound"); break;
									case e_flying_machine:SetSteamAch("kill_flying_machine"); break;
									case e_mountain_monster:SetSteamAch("kill_mountain_monster"); break;
									case e_fire_wolf:SetSteamAch("kill_fire_wolf"); break;
									case e_black_hand:SetSteamAch("kill_black_hand"); break;
									}
								}
								else {
									liveNum++;
								}
							}
							getExp *= pow(1.05, deadNum - 1);
							if (isEscape) {
								int runDis = entityAck.pos.axis_distance_to(playerStartPos);
								getExp += runDis * pow(liveNum, 1.4) * 0.1;
							}
							showFightResult = true;
						}
					}
					else {
						GamePhase::SwitchToPhase(&gp_theme, true);
					}
				};
			}
			break;
		}

		//相机追踪
		camera.move_cx_to(view.x * tileWidth);//追踪到中心点
		camera.move_cy_to(view.y * tileWidth);
	};

	sI18nString i18nHuntOver{ L"Hunt Finished",L"狩猎结束" };
	sI18nString i18nDie{ L"Die",L"战死" };
	sI18nString i18nEscape{ L"Escaped",L"遁走" };
	sI18nString i18nExp{ L"Exp:",L"经验:" };
	sI18nString i18nMove{ L"move",L"移动" };
	static RECTF rectBottomInfo{ 0,680,1280,720 };
	sI18nString i18nWillConsume{ L"Will consume stamina:",L"需消耗耐力:" };
	void RenderCost() {
		std::wstring str = i18nWillConsume.wstr() + std::to_wstring(pcost);
		FillRect(rectBottomInfo, Color::Black);
		ShowTextCT(str, rectBottomInfo, Color::White, 15);
	}
	static RECTF infoRect = { 1100,0,1280,720 };
	sI18nString i18Hp{ L"HP:",L"生命:" };
	sI18nString i18St{ L"Stamina:",L"耐力:" };
	sI18nString i18Re{ L"Recovery:",L"恢复力:" };
	sI18nString i18Ac{ L"Act time:",L"行动次数:" };
	void RenderInfo() {
		sEntity* _e = isPointEntity(selectBox);
		if (_e) {
			std::wstring str = dict_entity.at(_e->id).name.wstr() + L"\n" +
				i18Hp.wstr() + std::to_wstring(_e->hp) + L"/" + std::to_wstring(dict_entity.at(_e->id).hp_max) + L"\n" +
				i18St.wstr() + std::to_wstring(_e->ep) + L"/" + std::to_wstring(dict_entity.at(_e->id).ep_max) + L"\n" +
				i18Re.wstr() + std::to_wstring(dict_entity.at(_e->id).recover) + L"\n" +
				i18Ac.wstr() + std::to_wstring(_e->act_time);

			FillRect(infoRect, Color::Black);
			ShowTextLT(str, infoRect, Color::White, 15);
		}
	}
	void render() {
		d2d_dc->Clear(Color(Color::Black));
		//绘制场景
		//范围
		int cameraAreadx = camera.w_ / tileWidth;
		int cameraAready = camera.h_ / tileWidth;
		int xs = view.x - (cameraAreadx + 5) / 2;
		int xf = view.x + (cameraAreadx + 3) / 2;
		int ys = view.y - (cameraAready + 5) / 2;
		int yf = view.y + (cameraAready + 3) / 2;
		for (int y = ys; y <= yf; y++) {
			for (int x = xs; x <= xf; x++) {
				RECTF destrect = { x * tileWidth,y * tileWidth,(x + 1) * tileWidth,(y + 1) * tileWidth };
				ID2D1Bitmap* _png = nullptr;
				int day = dayTime ? 0 : 1;
				_png = xp_maptile[fight_pos * 2 + day];
				FillXPng10(_png, destrect, camera);
			}
		}
		//绘制选择框
		if (showSelectBox) {
			RECTF destrect = { selectBox.x * tileWidth,selectBox.y * tileWidth,(selectBox.x + 1) * tileWidth,(selectBox.y + 1) * tileWidth };
			destrect.left = camera.CastX(destrect.left);
			destrect.right = camera.CastX(destrect.right);
			destrect.top = camera.CastY(destrect.top);
			destrect.bottom = camera.CastY(destrect.bottom);
			DrawRect(destrect, Color::White, 4);
		}

		if (fightState == FightState_ShowProcess) {
			//绘制怪物
			for (auto& e : entityEnemy) {
				if (e.hp <= 0)continue;
				if (_moveEntity == &e)continue;
				RECTF destrect = { e.pos.x * tileWidth,e.pos.y * tileWidth,(e.pos.x + 1) * tileWidth,(e.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e.id].pic, destrect, camera);
			}
			//绘制八
			if (isEightIn && entityEight.hp > 0 && _moveEntity != &entityEight) {
				RECTF destrect = { entityEight.pos.x * tileWidth,entityEight.pos.y * tileWidth,(entityEight.pos.x + 1) * tileWidth,(entityEight.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e_eight].pic, destrect, camera);
			}
			//绘制玩家
			if (_moveEntity != &entityAck) {
				RECTF destrect = { entityAck.pos.x * tileWidth,entityAck.pos.y * tileWidth,(entityAck.pos.x + 1) * tileWidth,(entityAck.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e_ack].pic, destrect, camera);
			}
			//绘制玩偶
			{
				RECTF destrect = { doll.x * tileWidth,doll.y * tileWidth,(doll.x + 1) * tileWidth,(doll.y + 1) * tileWidth };
				FillXPng10(dict_entity[_moveEntity->id].pic, destrect, camera);
			}
			if (dollmode == DOLL_ATK) {//绘制攻击特效
				if (dollAtkTimer < 0.15) {
					int tick = dollAtkTimer / 0.15 * 8;
					RECTF srcrect = { tick * 32,0,(tick + 1) * 32,32 };
					int offset = (sqrt(dollAtkStrength) / 16 - 0.5) * tileWidth;
					RECTF destrect = { dolltarget.x * tileWidth - offset,
						dolltarget.y * tileWidth - offset,
						(dolltarget.x + 1) * tileWidth + offset,
						(dolltarget.y + 1) * tileWidth + offset };
					FillXPng10(xp_chop, srcrect, destrect, camera);
				}
				else {
					RECTF destrect = { dolltarget.x * tileWidth,
						dolltarget.y * tileWidth,
						(dolltarget.x + 1) * tileWidth,
						(dolltarget.y + 1) * tileWidth };
					destrect.top -= 0.2 * tileWidth;
					if (dollAtkTimer <= 0.6) {
						double offsety = (0.6 - dollAtkTimer) / 0.45 * 0.5;
						destrect.top += offsety * tileWidth;
					}
					destrect.left = camera.CastX(destrect.left);
					destrect.right = camera.CastX(destrect.right);
					destrect.top = camera.CastY(destrect.top);
					destrect.bottom = camera.CastY(destrect.bottom);
					double fontsize = pow(dollAtkStrength, 0.1) * tileWidth * 0.18;
					std::wstring str = L"-" + std::to_wstring(dollAtkStrength);
					ShowTextCT(str, destrect, Color::Red, fontsize);
				}
				//信息
				std::wstring strAtk = dict_entity[_moveEntity->id].name.wstr() + L" " + atk_name.wstr() +
					L"(" + std::to_wstring(_moveEntity->act_time) + L")";
				FillRect(rectBottomInfo, Color::Black);
				ShowTextCT(strAtk, rectBottomInfo, Color::White, 15);
			}
			if (dollmode == DOLL_MOVE) {
				//信息
				std::wstring str = dict_entity[_moveEntity->id].name.wstr() + L" " + i18nMove.wstr() +
					L"(" + std::to_wstring(_moveEntity->act_time) + L")";
				FillRect(rectBottomInfo, Color::Black);
				ShowTextCT(str, rectBottomInfo, Color::White, 15);
			}
		}
		else {
			for (auto& e : entityEnemy) {
				if (e.hp <= 0)continue;
				RECTF destrect = { e.pos.x * tileWidth,e.pos.y * tileWidth,(e.pos.x + 1) * tileWidth,(e.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e.id].pic, destrect, camera);
			}
			//绘制八
			if (isEightIn && entityEight.hp > 0) {
				RECTF destrect = { entityEight.pos.x * tileWidth,entityEight.pos.y * tileWidth,(entityEight.pos.x + 1) * tileWidth,(entityEight.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e_eight].pic, destrect, camera);
			}
			//绘制玩家
			if (entityAck.hp > 0) {
				RECTF destrect = { entityAck.pos.x * tileWidth,entityAck.pos.y * tileWidth,(entityAck.pos.x + 1) * tileWidth,(entityAck.pos.y + 1) * tileWidth };
				FillXPng10(dict_entity[e_ack].pic, destrect, camera);
			}
		}

		//特有绘制
		switch (fightState) {
		case FightState_Player:
			menu.render();
			weapon.render();
			if (showMoveRange) {
				for (int y = entityAck.pos.y - dict_entity[e_ack].move_range; y <= entityAck.pos.y + dict_entity[e_ack].move_range; y++)
					for (int x = entityAck.pos.x - dict_entity[e_ack].move_range; x <= entityAck.pos.x + dict_entity[e_ack].move_range; x++) {
						int distance = entityAck.pos.axis_distance_to({ (float)x,(float)y });
						if (distance > dict_entity[e_ack].move_range) continue;
						if (!isPointEmpty({ (float)x,(float)y }))continue;
						{
							RECTF destrect = { x * tileWidth,y * tileWidth,(x + 1) * tileWidth,(y + 1) * tileWidth };
							int gap = (0.05 + 0.05 * sin(totalTime * 5)) * tileWidth;
							destrect.left += gap; destrect.top += gap;
							destrect.right -= gap; destrect.bottom -= gap;
							destrect.left = camera.CastX(destrect.left);
							destrect.right = camera.CastX(destrect.right);
							destrect.top = camera.CastY(destrect.top);
							destrect.bottom = camera.CastY(destrect.bottom);
							Color c = Color::LawnGreen; c.a = 0.55 + 0.15 * sin(totalTime * 2.5);
							FillRect(destrect, c);
						}
						RenderCost();
					}
			}
			if (showAtkRange) {
				for (int y = entityAck.pos.y - _currentAttackMean->range; y <= entityAck.pos.y + _currentAttackMean->range; y++)
					for (int x = entityAck.pos.x - _currentAttackMean->range; x <= entityAck.pos.x + _currentAttackMean->range; x++) {
						Vector2 p = { x,y };
						int distance = entityAck.pos.axis_distance_to(p);
						if (p == entityAck.pos)continue;
						if (isEightIn && entityEight.hp > 0 && p == entityEight.pos)continue;
						if (distance > _currentAttackMean->range) continue;
						{
							RECTF destrect = { x * tileWidth,y * tileWidth,(x + 1) * tileWidth,(y + 1) * tileWidth };
							Color c = Color::Coral;
							sEntity* _e = isPointEnemy(p);
							if (_e) {
								destrect.left = camera.CastX(destrect.left);
								destrect.right = camera.CastX(destrect.right);
								destrect.top = camera.CastY(destrect.top);
								destrect.bottom = camera.CastY(destrect.bottom);
								c = Color::Red; c.a = 0.6 + 0.15 * sin(totalTime * 5);

								//绘实体
								RECTF destrect = { _e->pos.x * tileWidth,_e->pos.y * tileWidth,(_e->pos.x + 1) * tileWidth,(_e->pos.y + 1) * tileWidth };
								FillXPng10(dict_entity[_e->id].pic, destrect, camera);
								//std::wstring str = std::to_wstring(impact) + L"\n" + std::to_wstring(r)+L"\n"+ std::to_wstring(l);
								//nEngine::ShowText(str, destrect, cGreen, tileWidth / 4.);
							}
							else {
								int gap = (0.05 + 0.05 * sin(totalTime * 5)) * tileWidth;
								destrect.left += gap; destrect.top += gap;
								destrect.right -= gap; destrect.bottom -= gap;
								destrect.left = camera.CastX(destrect.left);
								destrect.right = camera.CastX(destrect.right);
								destrect.top = camera.CastY(destrect.top);
								destrect.bottom = camera.CastY(destrect.bottom);
								c.a = 0.55 + 0.15 * sin(totalTime * 2.5);
							}
							FillRect(destrect, c);
						}
						RenderCost();
					}
			}
			break;
		case FightState_RoundOver: {
			if (roundRecovered) {
				double fontsize = 0.25 * tileWidth;
				{//玩家恢复
					RECTF destrect = { entityAck.pos.x * tileWidth,entityAck.pos.y * tileWidth,(entityAck.pos.x + 1) * tileWidth,(entityAck.pos.y + 1) * tileWidth };
					destrect.left = camera.CastX(destrect.left);
					destrect.right = camera.CastX(destrect.right);
					destrect.top = camera.CastY(destrect.top);
					destrect.bottom = camera.CastY(destrect.bottom);
					std::wstring str = L"+" + std::to_wstring(entityAck.recoverd);
					ShowTextCT(str, destrect, Color::Orange, fontsize);
				}
				//八恢复
				if (isEightIn && entityEight.hp > 0) {
					RECTF destrect = { entityEight.pos.x * tileWidth,entityEight.pos.y * tileWidth,(entityEight.pos.x + 1) * tileWidth,(entityEight.pos.y + 1) * tileWidth };
					destrect.left = camera.CastX(destrect.left);
					destrect.right = camera.CastX(destrect.right);
					destrect.top = camera.CastY(destrect.top);
					destrect.bottom = camera.CastY(destrect.bottom);
					std::wstring str = L"+" + std::to_wstring(entityEight.recoverd);
					ShowTextCT(str, destrect, Color::Orange, fontsize);
				}
				//敌人恢复
				for (auto& e : entityEnemy) {
					if (e.hp <= 0)continue;
					RECTF destrect = { e.pos.x * tileWidth,e.pos.y * tileWidth,(e.pos.x + 1) * tileWidth,(e.pos.y + 1) * tileWidth };
					destrect.left = camera.CastX(destrect.left);
					destrect.right = camera.CastX(destrect.right);
					destrect.top = camera.CastY(destrect.top);
					destrect.bottom = camera.CastY(destrect.bottom);
					std::wstring str = L"+" + std::to_wstring(e.recoverd);
					ShowTextCT(str, destrect, Color::Orange, fontsize);
				}
			}
		}
								 break;
		case FightState_FightOver: {
			std::wstring str = i18nHuntOver.wstr();
			Color c = Color::Gold;
			if (isEnemyFullJ) {

			}
			else if (isEscape) {
				str = i18nEscape.wstr();
				c = Color::Black;
			}
			else {
				str = i18nDie.wstr();
				c = Color::Red;
			}
			RECTF rect = { 0,0,EnginePreset::resolution.x,EnginePreset::resolution.y / 2 };
			double a = finishTimer / 1.5;
			c.a = a;
			ShowText(str, rect, c, 60);

			if (showFightResult) {
				int unitH = 25;
				RECTF rectRes = { 480,EnginePreset::resolution.y / 2,799, 0 };
				rectRes.bottom = rectRes.top + unitH;
				std::wstring strFightExp = i18nExp.wstr() + L"\t" + std::to_wstring(getExp);
				FillRect(rectRes, Color::Black);
				ShowTextLT(strFightExp, rectRes, Color::White, 15);
				rectRes.top += unitH;
				rectRes.bottom += unitH;
				for (auto& c:dict_obtain_cargo) {
					if (c.second > 0) {
						std::wstring strCargo = dict_cargo.at(c.first).name.wstr() + L"\t" + std::to_wstring(c.second);
						FillRect(rectRes, Color::Black);
						ShowTextLT(strCargo, rectRes, Color::White, 15);
						rectRes.top += unitH;
						rectRes.bottom += unitH;
					}
				}
			}
		}
								 break;
		}

		RenderInfo();

		if (showTalentMenu)nMenu2::Render_Fight_Talent();

		if (showDbg) {
			wstr_ztj = L"sMove:" + std::to_wstring(static_cast<int>(showMoveRange));
			RECTF dbgRect = { 0,0,1280,720 };
			ShowTextRT(wstr_ztj, dbgRect, Color::White, 15);
		}

		//放弃
		if (giveUpTimer > 0) {
			RECTF rectFill = { 0,720,1280,720 };
			rectFill.top -= giveUpTimer / 2 * 720;
			Color c = Color::Red;
			float a = giveUpTimer / 2;
			c.a = a;
			FillRect(rectFill, c);
		}
	};
}

GamePhase gp_fight{ Fight::create,Fight::load,Fight::init,Fight::update,Fight::render,Fight::leave,[] {} };