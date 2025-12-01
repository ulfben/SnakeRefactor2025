#pragma once
#include "Window.hpp"
#include <SDL_error.h>
#include <SDL_render.h>
#include <SDL_stdinc.h>
#include <stdexcept>

class Renderer final{
	SDL_Renderer* r = nullptr;
public: 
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
};