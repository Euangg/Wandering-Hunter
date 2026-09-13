#include"global.h"

namespace Special {
	double timer = 0;

	void create() {};
	void load() {};
	void init() {
		timer = 0;
	};
	void leave() {};
	void update(double dt) {
		dt *= 0.001;
		timer += dt;
		if (trackerKeyboard.pressed.E || trackerMouse.leftButton == 3) {
			isPassed = true;
			game_option.get_data();
			game_option.save();
			GamePhase::SwitchToPhase(&gp_theme, true);
		}
	};

	sI18nString i18nEnd{ L"THE                  END",L"¾ç                  ÖÕ" };
	sI18nString i18nThanksForPlay{ L"Thanks For Your Playing",L"¸ÐÐ»ÄúµÄÓÎÍæ" };
	RECTF wndRect = { 0,0,1279,720 };
	RECTF rectEnd = { 0,112,1279,250 };
	void render() {
		d2d_dc->Clear(Color(Color::Black));
		d2d_dc->DrawBitmap(xp_end, wndRect);
		ShowText(i18nEnd.wstr(), rectEnd, Color::Black, 55.9);
		ShowText(i18nEnd.wstr(), rectEnd, D2D1::ColorF(0xfaebd7, 1), 55);

		RECTF thankRect = wndRect;
		float alpha = 1;
		if (timer < 3) { alpha = timer / 3; }
		if (timer >= 6) { thankRect.bottom = 630; }
		else if (timer > 3) { thankRect.bottom -= (timer - 3) / 3 * 90; };
		RECTF thankRectBack = thankRect;
		thankRectBack.top += 2;
		thankRectBack.bottom += 2;
		ShowText(i18nThanksForPlay.wstr(), thankRectBack, D2D1::ColorF(0x000000, alpha), 40);
		ShowText(i18nThanksForPlay.wstr(), thankRect, D2D1::ColorF(0x483d8b, alpha), 40);

		if (timer >= 58) {
			float r = 1;
			float g = 0.8;
			float b = 0;
			if (timer < 58 + 2) {
				r = (timer - 58) / 2 * 1;
				g = (timer - 58) / 2 * 0.8;
				b = 1 - (timer - 58) / 2 * 1;
			}
			ShowText(i18nThanksForPlay.wstr(), thankRect, D2D1::ColorF(r, g, b, 1), 40);
		}
	};
}

GamePhase gp_special{ Special::create,Special::load,Special::init,Special::update,Special::render,Special::leave,[] {} };