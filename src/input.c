#include "input.h"
#include <stdbool.h>

// 初始化输入状态
void init_input_state(InputState* input) {
    input->left_pressed = false;
    input->right_pressed = false;
    input->down_pressed = false;
    input->up_pressed = false;
    input->space_pressed = false;
    input->p_pressed = false;
    input->q_pressed = false;
    input->r_pressed = false;
}

// 处理键盘按下事件
void handle_key_down(InputState* input, SDL_Keycode key, GameBoard* board) {
    (void)board; // 避免未使用参数的警告
    switch (key) {
        case SDLK_LEFT:
            input->left_pressed = true;
            break;
        case SDLK_RIGHT:
            input->right_pressed = true;
            break;
        case SDLK_DOWN:
            input->down_pressed = true;
            break;
        case SDLK_UP:
            input->up_pressed = true;
            break;
        case SDLK_SPACE:
            input->space_pressed = true;
            break;
        case SDLK_p:
            input->p_pressed = true;
            break;
        case SDLK_q:
            input->q_pressed = true;
            break;
        case SDLK_r:
            input->r_pressed = true;
            break;
    }
}

// 处理键盘释放事件
void handle_key_up(InputState* input, SDL_Keycode key) {
    switch (key) {
        case SDLK_LEFT:
            input->left_pressed = false;
            break;
        case SDLK_RIGHT:
            input->right_pressed = false;
            break;
        case SDLK_DOWN:
            input->down_pressed = false;
            break;
        case SDLK_UP:
            input->up_pressed = false;
            break;
        case SDLK_SPACE:
            input->space_pressed = false;
            break;
        case SDLK_p:
            input->p_pressed = false;
            break;
        case SDLK_q:
            input->q_pressed = false;
            break;
        case SDLK_r:
            input->r_pressed = false;
            break;
    }
}

// 处理输入事件
void handle_input(InputState* input, GameBoard* board, bool* running) {
    SDL_Event event;
    
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT:
                *running = false;
                break;
                
            case SDL_KEYDOWN:
                handle_key_down(input, event.key.keysym.sym, board);
                
                // 处理即时按键事件
                if (event.key.keysym.sym == SDLK_q) {
                    *running = false;
                }
                
                if (event.key.keysym.sym == SDLK_p) {
                    if (!board->game_over) {
                        board->paused = !board->paused;
                    }
                }
                
                if (event.key.keysym.sym == SDLK_r) {
                    if (board->game_over) {
                        reset_board(board);
                    }
                }
                break;
                
            case SDL_KEYUP:
                handle_key_up(input, event.key.keysym.sym);
                break;
        }
    }
}

// 处理游戏输入逻辑
void process_game_input(InputState* input, GameBoard* board) {
    if (board->game_over || board->paused) {
        return;
    }
    
    // 左右移动
    if (input->left_pressed) {
        if (can_move_tetromino(board, &board->current, -1, 0)) {
            board->current.x--;
        }
        input->left_pressed = false; // 防止连续移动过快
    }
    
    if (input->right_pressed) {
        if (can_move_tetromino(board, &board->current, 1, 0)) {
            board->current.x++;
        }
        input->right_pressed = false;
    }
    
    // 旋转
    if (input->up_pressed) {
        if (can_rotate_tetromino(board, &board->current)) {
            rotate_tetromino(&board->current);
        }
        input->up_pressed = false;
    }
    
    // 软降（加速下落）
    if (input->down_pressed) {
        if (can_move_tetromino(board, &board->current, 0, 1)) {
            board->current.y++;
            board->score += SOFT_DROP_SCORE; // 软降加分
        }
        input->down_pressed = false;
    }
    
    // 硬降（瞬间到底）
    if (input->space_pressed) {
        int drop_distance = 0;
        while (can_move_tetromino(board, &board->current, 0, drop_distance + 1)) {
            drop_distance++;
        }
        
        if (drop_distance > 0) {
            board->current.y += drop_distance;
            board->score += drop_distance * HARD_DROP_SCORE; // 硬降加分
        }
        input->space_pressed = false;
    }
}