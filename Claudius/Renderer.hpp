#pragma once
#include "SDL.h"
#include "Window.hpp"
#include <stdexcept>

struct Renderer{
	Renderer(const Window& w, Uint32 flags = SDL_RendererFlags::SDL_RENDERER_ACCELERATED){
		r = SDL_CreateRenderer(w.get(), -1, flags);
		if(r == nullptr){
			throw std::runtime_error(SDL_GetError());
		}
	}
	~Renderer() noexcept{
		SDL_DestroyRenderer(r);
	}
	[[nodiscard]] SDL_Renderer* get() const noexcept{
		return r;
	}

	Renderer(const Renderer&) = delete;
	Renderer(Renderer&&) = delete;
	Renderer& operator=(const Renderer&) = delete;
	Renderer& operator=(Renderer&&) = delete;
private:
	SDL_Renderer* r = nullptr;
};