 #ifndef GAME_H
#define GAME_H

#include "renderer.h"
#include "board.h"
#include "input.h"

// 游戏状态结构
typedef struct {
    GameBoard board;
    Renderer renderer;
    InputState input;
    int drop_timer;
    int drop_interval;
    bool running;
} GameState;

// 函数声明
bool init_game(GameState* game);
void cleanup_game(GameState* game);
void game_loop(GameState* game);
void update_game(GameState* game);
void handle_falling_piece(GameState* game);

#endif // GAME_H