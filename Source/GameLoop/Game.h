#pragma once
#include <SDL.h>
#include <memory>

#include "UI.h"
#include "Window.h"
#include "Camera.h"

#include "Animator.h"

struct Object {
	MT::Rect rect{};
	MT::Texture* tex = nullptr;
};

class Game {
private:
	MT::Window window{};
	std::unique_ptr<MT::Renderer> ren = nullptr;
	SDL_Event event = {};
	std::unique_ptr<UI> ui = nullptr;

	std::vector<Object> objects;

	unsigned long long time1 = 0ull;
	unsigned long long time2 = 0ull;


	Animation anim{};

public:
	void Start();

	void LogicUpdate();

	void FrameUpdate();

	void Input();

	void Exit();

	void Render();

	~Game();

};
