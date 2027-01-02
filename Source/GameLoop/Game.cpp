#include "Game.h"

#include <SDL.h>
#include <print>

#include "GlobalVariables.h"
#include "TextureManager.h"
#include "SoundManager.h"
#include "SceneManager.h"
#include "Addons.h"
#include "Files.h"
#include "Logger.h"

#include "PathMaker.h"


void Game::Start() {
	Logger::SetUp("", LogOutput::Console, LogOutput::Console);
	MethaneVersion();
	MT::SetSeed(static_cast<unsigned int>(std::time(0)));

	SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

	Global::windowWidth = 1280;
	Global::windowHeight = 720;

	window.Init("Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, Global::windowWidth, Global::windowHeight, SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);

	ren = std::make_unique<MT::Renderer>(window);


	TexMan::Start(ren.get());
	TexMan::DeepLoad("Textures");

	SoundMan::Init();
	SoundMan::DeepLoad("Sounds");

	ui = std::make_unique<UI>(ren.get());

	ui->CrateTempFontFromTTF("Fonts/arial.ttf", 12, "arial12");
	ui->CrateTempFontFromTTF("Fonts/arial.ttf", 20, "arial20");
	ui->CrateTempFontFromTTF("Fonts/arial.ttf", 40, "arial40");

	ren->FlatDrawSetUp();

	for (size_t i = 0; i < 10'000; i++) {
		int random = RandInt(0, 6);
		if (random == 0) {
			objects.emplace_back(MT::Rect{ 10,300,50,50 }, TexMan::GetTex("tree1"));
		}
		else if (random == 1) {
			objects.emplace_back(MT::Rect{ 110,300,50,50 }, TexMan::GetTex("tree2"));
		}
		else if (random == 2) {
			objects.emplace_back(MT::Rect{ 210,300,50,50 }, TexMan::GetTex("tree3"));
		}
		else if (random == 3) {
			objects.emplace_back(MT::Rect{ 310,300,50,50 }, TexMan::GetTex("granite"));
		}
		else if (random == 4) {
			objects.emplace_back(MT::Rect{ 410,300,50,50 }, TexMan::GetTex("grass"));
		}
		else if (random == 5) {
			objects.emplace_back(MT::Rect{ 510,300,50,50 }, TexMan::GetTex("water"));
		}
		else if (random == 6) {
			objects.emplace_back(MT::Rect{ 610,300,50,50 }, TexMan::GetTex("maskTex"));
		}
	}

}

void Game::LogicUpdate() {
	Global::logicCount++;
	const Uint8* state = SDL_GetKeyboardState(nullptr);
}

void Game::FrameUpdate() {
	Global::frameCount++;

	Input();
	ui->FrameUpdate();
	Render();
}

void Game::Input() {
	while (SDL_PollEvent(&event)) {
		ui->ManageInput(event);
		Exit();
	}
}

void Game::Render() {
	ren->ClearFrame(255, 255, 255);
	MT::Texture* tex1 = TexMan::GetTex("tree1");
	MT::Texture* tex2 = TexMan::GetTex("tree2");
	MT::Texture* tex3 = TexMan::GetTex("tree3");
	MT::Texture* tex4 = TexMan::GetTex("water");
	//// WarmUp
	//for (size_t i = 0; i < 1'000; i++) {
	//	ren->DrawSprite({ 0,0,100,100 }, tex1);
	//}


	//// 1 Texture
	//MT::Timer::Tic();
	//for (size_t i = 0; i < 10'000; i++) {
	//	ren->DrawSprite({ 0,0,100,100 }, tex1);
	//}
	//time1 += MT::Timer::Tac<std::chrono::microseconds>();

	//// 1 Texture
	//MT::Timer::Tic();
	//for (auto &ob : objects) {
	//	ren->DrawSprite(ob.rect, ob.tex);
	//}
	//time2 += MT::Timer::Tac<std::chrono::microseconds>();

	for (size_t i = 0; i < 100; i++) {
		ren->DrawSprite({10,10,50,50}, tex1);
		ren->DrawSpritePart({ 110,10,50,50 }, MT::Rect{ 0,0, tex1->w, tex1->h / 2 }, tex2);
		ren->DrawSpriteEX({ 220,10,50,50 }, MT::Rect{ 0,0, tex1->w/2, tex1->h }, tex3, Global::frameCount, false);
		ren->DrawCircleSprite({ 330,10,50,50 }, tex1);
		ren->DrawRoundedSprite({ 440,10,50,50 }, tex4, 8);
		ren->DrawFilteredSprite({ 550,10,50,50 }, tex1, {120,120,120});
		ren->DrawMaskedOverlay({ 660,10,50,50 }, {0,0,tex1->w, tex1->h}, tex4 ,tex1);
	}

	if (Global::frameCount % 200 == 0) {
		std::println("Time1: {}us Time2: {}us\n\n", time1/200, time2/200);
		time1 = 0;
		time2 = 0;
	}

	ui->Render();
	ren->Present();
}


void Game::Exit() {
	if (event.type == SDL_QUIT) {
		Global::running = false; 
	}
	else if (event.type == SDL_KEYUP && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) {
		Global::running = false;
	}
}

Game::~Game() {
	TexMan::Clear();
	SoundMan::Clear();
	SceneMan::Clear();
	Logger::Close();
	ui->ClearAll();
	SDL_Quit();
}
