#include"global.h"

namespace Theme {
	sI18nString i18nStart{ L"Father:Boy, my leg is injured, and it's up to you to hunt during this time. Take our family hound with you when you go hunting. I left my shotgun in the hut on the mountain, but it's too dangerous to go up the mountain, don't go up until you have some experience and powerful weapons. Let's see if there have any weapons at home, so just hunt some small animals around our home.",
L"父亲：我的腿伤了，这段时间要靠你狩猎了孩子。外出狩猎时把家里的猎犬带上。我把猎枪留在了山上的小屋里，但是上山太危险了，在你没有一定的能力和武器前千万不要上山。看看家里还有没有能用的武器，先在家附近狩猎些小动物吧。" };
	Menu main{ {0,360,500,0},40 };
	Menu option{ {0,360,500,0},40 };
	Menu staff{ {0,360,500,0},40 };
	
	Option op_continue{ { L"Continue Game",L"继续游戏" }, [] {
				init_game_data();
				game_save.read();
				game_save.send_data();
				nDialog::Reset();
				GamePhase::SwitchToPhase(&gp_prepare, true); } };
	Option op_start{ {L"Start Game", L"开始游戏"}, []() {
			init_game_data();
			GamePhase::SwitchToPhase(&gp_prepare, true);
			nDialog::Reset();
			nDialog::PushInfo(i18nStart);
		} };
	Option op_option{ {L"Options",L"设置"},[]() {main.inactivate(); option.activate(); } };
	Option op_staff{ {L"Production Team",L"制作组"} ,[] {main.inactivate(); staff.activate(); } };
	Option op_quit{ {L"Quit",L"退出"},[]() {game_option.get_data(); game_option.save(); PostQuitMessage(0);  } };

	Option op_back_option{ {L"Back",L"返回"} ,[]() {main.activate(); option.inactivate(); } };
	Option op_language{ {L"Language:English",L"语言：中文"},[]() {sI18nString::ChangeLanguageNext(); } };
	Option op_fullscreen{ { L"Full Screen",L"全屏" },[]() {NormalFullScreen(); } };;
	
	Option op_back_staff{ {L"Back",L"返回"},[] {main.activate(); staff.inactivate(); } };
	Option op_design{ {L"Design:Lucas",L"设计：Lucas"},[] {} };
	Option op_program{ {L"Program:Lucas",L"程序：Lucas"},[] {} };
	Option op_art1{ {L"Art:Enbvhir",L"美术：Enbvhir"},[] {} };
	Option op_art2{ {L"Art:QZZ",L"美术：QZZ"},[] {} };
	Option op_music{ {L"Music:Yinochi",L"音乐：Yinochi"} ,[] {} };

	void create() {
		main.rect.move_cx_to(EnginePreset::resolution.x / 2);
		main.draw_line = true;
		
		option.rect.move_cx_to(EnginePreset::resolution.x / 2);
		option.draw_line = true;
		option.option = { op_back_option,op_language,op_fullscreen };

		staff.rect.move_cx_to(EnginePreset::resolution.x / 2);
		staff.draw_line = true;
		staff.option = { op_back_staff ,op_design ,op_program ,op_art1 ,op_art2,op_music };
	};
	void load() {
		SetBgm(bgm_theme);

		main.option.clear();
		if (game_save.exist()) main.option.push_back(op_continue);
		main.option.push_back(op_start);
		main.option.push_back(op_option);
		main.option.push_back(op_staff);
		main.option.push_back(op_quit);
	};
	void init() {
		main.activate();
		option.inactivate();
		staff.inactivate();
	};
	void leave() {};
	void update(double dt) {
		main.update(dt);
		option.update(dt);
		staff.update(dt);
	};
	RECTF rectVersion = { 0,701,79,719 };
	RECTF rectWindow = { 0,0,1280,720 };
	wstring wstr_version = L"v1.11";
	void render() {
		d2d_dc->DrawBitmap(xp_theme, rectWindow, 1, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
		main.render();
		option.render();
		staff.render();
		ShowTextLB(wstr_version, rectWindow, Color::White, 15);
	};
}

GamePhase gp_theme{ Theme::create,Theme::load,Theme::init,Theme::update,Theme::render,Theme::leave,[] {} };