#include"global.h"

void LoadAssets() {
	load_file_as_d2dbitmap(L"res/chop.png", &xp_chop);
	load_file_as_d2dbitmap(L"res/theme2.png", &xp_theme);
	load_file_as_d2dbitmap(L"res/end.png", &xp_end);
	load_file_as_d2dbitmap(L"res/pushpin.png", &xp_pushpin);
	load_file_as_d2dbitmap(L"res/black.png", &xp_blackhand);
	load_file_as_d2dbitmap(L"res/mountain1.png", &xp_mountain1);
	load_file_as_d2dbitmap(L"res/mountain2.png", &xp_mountain2);

	xs_ui1 = new SoundEffect(_audioEngine, L"res/sound/UI1.wav");
	xs_ui2 = new SoundEffect(_audioEngine, L"res/sound/UI2.wav");
	xs_hu = new SoundEffect(_audioEngine, L"res/sound/hu.wav");
	xs_bow = new SoundEffect(_audioEngine, L"res/sound/bow.wav");
	xs_chop = new SoundEffect(_audioEngine, L"res/sound/chop.wav");
	xs_pistol = new SoundEffect(_audioEngine, L"res/sound/pistol.wav");
	xs_rifle = new SoundEffect(_audioEngine, L"res/sound/rifle.wav");
	xs_shotgun = new SoundEffect(_audioEngine, L"res/sound/shotgun.wav");
	xs_snip = new SoundEffect(_audioEngine, L"res/sound/snip.wav");
	bgm_theme = new SoundEffect(_audioEngine, L"res/sound/bgm/main.wav");
	bgm_home = new SoundEffect(_audioEngine, L"res/sound/bgm/home.wav");
	bgm_river = new SoundEffect(_audioEngine, L"res/sound/bgm/river.wav");
	bgm_forest = new SoundEffect(_audioEngine, L"res/sound/bgm/forest.wav");
	bgm_market = new SoundEffect(_audioEngine, L"res/sound/bgm/market.wav");
	bgm_fight = new SoundEffect(_audioEngine, L"res/sound/bgm/fight.wav");


	LoadEntityPic(L"res/eAck.png", e_ack);
	LoadEntityPic(L"res/eEight.png", e_eight);
	LoadEntityPic(L"res/eWeasel.png", e_weasel);
	LoadEntityPic(L"res/eCoyote.png", e_coyote);
	LoadEntityPic(L"res/eGreyWolf.png", e_grey_wolf);
	LoadEntityPic(L"res/eBoar.png", e_boar);
	LoadEntityPic(L"res/eAnaconda.png", e_anaconda);
	LoadEntityPic(L"res/ePiranha.png", e_piranha);
	LoadEntityPic(L"res/eCrocodile.png", e_crocodile);
	LoadEntityPic(L"res/eTiger.png", e_tiger);
	LoadEntityPic(L"res/eBear.png", e_bear);
	LoadEntityPic(L"res/eFireHound.png", e_fire_hound);
	LoadEntityPic(L"res/eFlyingMachine.png", e_flying_machine);
	LoadEntityPic(L"res/eMountainMonster.png", e_mountain_monster);
	LoadEntityPic(L"res/eFireWolf.png", e_fire_wolf);
	LoadEntityPic(L"res/eBlackHand.png", e_black_hand);

	dict_atk[e_hand].sfx = xs_hu;
	dict_atk[e_wooden_stick].sfx = xs_hu;
	dict_atk[e_iron_bar].sfx = xs_hu;
	dict_atk[e_bowie_knife].sfx = xs_chop;
	dict_atk[e_chopper].sfx = xs_chop;
	dict_atk[e_short_bow].sfx = xs_bow;
	dict_atk[e_compound_bow].sfx = xs_bow;
	dict_atk[e_pistol].sfx = xs_pistol;
	dict_atk[e_shotgun].sfx = xs_shotgun;
	dict_atk[e_hunting_rifle].sfx = xs_rifle;
	dict_atk[e_sniper_rifle].sfx = xs_snip;
}
void ClientInit() {
	wchar_t* path_appdata_roaming;
	SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, NULL, &path_appdata_roaming);
	path_data = path_appdata_roaming;
	path_data = path_data / L"XYY" / L"WH";
	fs::create_directories(path_data);

	LoadAssets();
	gp_theme.create();
	gp_prepare.create();
	gp_fight.create();
	gp_special.create();

	//º”‘ÿ…Ë÷√
	game_option.read();
	game_option.send_data();
	if (is_fullscreen)FullScreen();

	GamePhase::StartFromPhase(&gp_theme);
}
void GlobalUpdate(double dt) {
	if (trackerKeyboard.pressed.F5) NormalFullScreen();
}
DWORD __stdcall FuncSteamInit(LPVOID) {
	if (SteamAPI_Init()) {
		steam_user_stats = SteamUserStats();
	}
	return 0;
}
void my_main() {
	CreateThread(0, 0, FuncSteamInit, nullptr, 0, nullptr);
	EnginePreset::resolution = { 1280,720 };
	EnginePreset::clientSize = { 1280,720 };
	EngineRun(L"Wandering Hunter");
}
int __stdcall WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {my_main();}
int main(){ my_main(); }