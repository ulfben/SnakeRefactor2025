#pragma once
#include "SDL.h"
#include "SDLSystem.hpp"
#include "Window.hpp"
#include "Renderer.hpp"
#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"

static constexpr int SCREEN_WIDTH = 1280;
static constexpr int SCREEN_HEIGHT = 720;

class Game
{
	SDLSystem sdlSystem{SDL_INIT_EVERYTHING};
	Window w{"Refactored Snake", SCREEN_WIDTH, SCREEN_HEIGHT};
	Renderer renderer{w};
	Player player;
	Apple apple;	
	bool running = false;

	void read_inputs() noexcept{
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			switch(e.type){
			case SDL_QUIT: running = false; break;
			case SDL_KEYDOWN: onKeyDown(e.key.keysym.sym); break;
			}
		}
	}

	void onKeyDown(SDL_Keycode key) noexcept{
		if(key == SDLK_ESCAPE || key == SDLK_q){
			running = false;
			return;
		}
		player.OnKeyDown(key);
	}

	void update(double dt){
		player.Update(dt);
		
		for(int i = 0; i < player.player_score; i++){
			if(player.trans.position == player.parts[i].trans.position){
				player.ResetPlayer();
			}
		}
		
		if(player.trans.GetX() > SCREEN_WIDTH || player.trans.GetX() < 0){
			player.ResetPlayer();
		}
		
		if(player.trans.GetY() > SCREEN_HEIGHT || player.trans.GetY() < 0){
			player.ResetPlayer();
		}

		if(player.trans.position == apple.trans.position){
			player.player_score++;
			apple.trans.SetPosition((rand() % 125) * 10, (rand() % 70) * 10);
		}
	}

	void render() const noexcept{
		SDL_SetRenderDrawColor(renderer.get(), 0, 0, 0, 0);
		SDL_RenderClear(renderer.get());
		player.Render(renderer.get());
		apple.Render(renderer.get());
		SDL_RenderPresent(renderer.get());
	}
public:
	Game(){	
		player.Initialize();
		apple.Initialize(10, 10);
	}	

	void run(){
		running = true;
		constexpr float dt = 1.0f / 60.0f;
		while(running){
			read_inputs();
			update(dt);
			render();
			SDL_Delay(1000 / 20); //<- "Framerate".
		}
	}	
};