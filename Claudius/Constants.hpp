#pragma once
#include <SDL_config.h>
#include <SDL_pixels.h>

static constexpr auto TICK_RATE = 15; // ticks per second
static constexpr auto FRAME_DELAY = 1000 / TICK_RATE;
static constexpr int TILE_SIZE = 10;
static constexpr int SCREEN_WIDTH = 128 * TILE_SIZE;
static constexpr int SCREEN_HEIGHT = 72 * TILE_SIZE;
constexpr int COLUMNS = SCREEN_WIDTH / TILE_SIZE;
constexpr int ROWS = SCREEN_HEIGHT / TILE_SIZE;
static constexpr unsigned ALPHA_OPAQUE = 255;
static constexpr uint8_t ALPHA_TRANSPARENT = 0;

static constexpr SDL_Color APPLE_COLOR = {255, 0, 0, ALPHA_OPAQUE};
static constexpr SDL_Color SNAKE_COLOR = {0, 255, 0, ALPHA_OPAQUE};
static constexpr int SPEED = TILE_SIZE;