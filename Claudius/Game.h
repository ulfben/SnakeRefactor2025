#pragma once
#include "Apple.h"
#include "Constants.hpp"
#include "Player.h"
#include "Renderer.hpp"
#include "SDL.h"
#include "SDLSystem.hpp"
#include "Window.hpp"
#include <SDL_events.h>
#include <SDL_keycode.h>
#include <SDL_render.h>
#include <SDL_timer.h>

class Game final {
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
		player.onKeyDown(key);
	}

	void update() noexcept{
		player.update();		
		if(player.isSelfColliding() ||
			!player.isInside({0, 0, SCREEN_WIDTH, SCREEN_HEIGHT})){
			player = {};
		}
		if(player.isCollidingWith(apple.position)){
			apple = {};
			player.grow();
		}		
	}

	void render() const noexcept{
		SDL_SetRenderDrawColor(renderer.get(), 0, 0, 0, 0);
		SDL_RenderClear(renderer.get());
		player.render(renderer);
		apple.render(renderer.get());
		SDL_RenderPresent(renderer.get());
	}

public:	
	void run() noexcept{
		running = true;		
		while(running){
			read_inputs();
			update();
			render();
			SDL_Delay(FRAME_DELAY);
		}
	}	
};