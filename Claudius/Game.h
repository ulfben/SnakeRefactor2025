#pragma once
#include "SDL.h"
#include "SDLSystem.hpp"
#include "Window.hpp"
#include "Renderer.hpp"
#include <string>
#include <vector>
#include "Apple.h"
#include "Player.h"



class Game
{
	SDLSystem sdlSystem{SDL_INIT_EVERYTHING};
	Window w{"Refactored Snake", SCREEN_WIDTH, SCREEN_HEIGHT};
	Renderer renderer{w};
	Player player;
	Apple apple{100,500};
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
		player.onKeyDown(key);
	}

	void update(double dt){
		player.update(dt);
		
		

		if(player.trans.position == apple.position){
			player.player_score++;
			apple = Apple{(rand() % 125) * 10, (rand() % 70) * 10};
		}
	}

	void render() const noexcept{
		SDL_SetRenderDrawColor(renderer.get(), 0, 0, 0, 0);
		SDL_RenderClear(renderer.get());
		player.render(renderer.get());
		apple.render(renderer.get());
		SDL_RenderPresent(renderer.get());
	}
public:	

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