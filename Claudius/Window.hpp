#pragma once
#include "SDL.h"
#include <stdexcept>

class Window final{
	SDL_Window* window = nullptr;
public:
	Window(std::string_view title, unsigned width, unsigned height, Uint32 flags = 0){
		window = SDL_CreateWindow(title.data(), 
			SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, flags);
		if(window == nullptr){
			throw std::runtime_error(SDL_GetError());
		}	
	}
	~Window() noexcept{
		SDL_DestroyWindow(window);
	}
	[[nodiscard]] SDL_Window* get() const noexcept {
		return window;
	}

	Window(const Window&) = delete;
	Window(Window&&) = delete;
	Window& operator=(const Window&) = delete;
	Window& operator=(Window&&) = delete;	
};