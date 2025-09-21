#ifndef RENDERER_H
#define RENDERER_H

#include <SDL2/SDL.h>
#include <SDL_ttf.h>
#include "board.h"

// 渲染器结构
typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    TTF_Font* font;
} Renderer;

// 函数声明
bool init_renderer(Renderer* renderer);
void cleanup_renderer(Renderer* renderer);
void render_game(const Renderer* renderer, const GameBoard* board);
void render_board(const Renderer* renderer, const GameBoard* board);
void render_tetromino(const Renderer* renderer, const Tetromino* tetromino);
void render_ui(const Renderer* renderer, const GameBoard* board);
void render_next_piece(const Renderer* renderer, const Tetromino* next);
void render_game_over(const Renderer* renderer, const GameBoard* board);
void render_pause(const Renderer* renderer);
void clear_screen(const Renderer* renderer);
void present_frame(const Renderer* renderer);

#endif // RENDERER_H