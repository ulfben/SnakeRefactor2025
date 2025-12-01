#pragma once
#include "SDL.h"

static constexpr int SCREEN_WIDTH = 1280;
static constexpr int SCREEN_HEIGHT = 720;
static constexpr unsigned ALPHA_OPAQUE = 255;
static constexpr int TILE_SIZE = 10;
static constexpr SDL_Color APPLE_COLOR = {255, 0, 0, ALPHA_OPAQUE};
static constexpr SDL_Color SNAKE_COLOR = {0, 255, 0, ALPHA_OPAQUE};