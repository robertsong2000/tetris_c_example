#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <SDL2/SDL.h>
#include "board.h"

// 输入状态结构
typedef struct {
    bool left_pressed;
    bool right_pressed;
    bool down_pressed;
    bool up_pressed;
    bool space_pressed;
    bool p_pressed;
    bool q_pressed;
    bool r_pressed;
} InputState;

// 函数声明
void init_input_state(InputState* input);
void handle_input(InputState* input, GameBoard* board, bool* running);
void handle_key_down(InputState* input, SDL_Keycode key, GameBoard* board);
void handle_key_up(InputState* input, SDL_Keycode key);
void process_game_input(InputState* input, GameBoard* board);

#endif // INPUT_H