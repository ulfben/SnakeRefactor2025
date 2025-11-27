#include "SDLSystem.hpp"
#include "Window.hpp"
#include "Game.h"
#include "Transform.h"
#undef main

int main(){
	SDLSystem sdlSystem(SDL_INIT_EVERYTHING);
	Window w("Refactored Snake", 1280, 720);	
	SDL_Renderer* renderer = SDL_CreateRenderer(w.get(), -1, SDL_RendererFlags::SDL_RENDERER_ACCELERATED);
	if(renderer == nullptr){
		const char* error = SDL_GetError();
		return 0;
	}	
	Game game = Game(500, 500);		
	bool running = true;
	constexpr float dt = 1.0f / 60.0f;
	while(running){
		SDL_Event e;
		while(SDL_PollEvent(&e)){
			switch(e.type){
			case SDL_QUIT: running = false; break;
			case SDL_KEYDOWN: game.OnKeyDown(e.key.keysym.sym); break;			
			}
		}

		game.Update(dt);

		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
		SDL_RenderClear(renderer);	
		game.Render(renderer);			
		SDL_RenderPresent(renderer);
		
		SDL_Delay(1000 / 20); //<- "Framerate".
	}

	SDL_DestroyRenderer(renderer);

	return 0;
}
