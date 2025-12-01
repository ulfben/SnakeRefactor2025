#pragma once
#include "SDL.h"
#include <stdexcept>

struct SDLSystem{
	SDLSystem(Uint32 flags = SDL_INIT_EVERYTHING){
		auto result = SDL_Init(flags);
		if(result != 0){			
			throw std::runtime_error(SDL_GetError());
		}
	}
	~SDLSystem() noexcept{
		SDL_Quit();
	}

	SDLSystem(const SDLSystem&) = delete;
	SDLSystem(SDLSystem&&) = delete;
	SDLSystem& operator=(const SDLSystem&) = delete;
	SDLSystem& operator=(SDLSystem&&) = delete;
};