#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include "tetromino.h"

// 游戏板结构
typedef struct {
    int cells[BOARD_HEIGHT][BOARD_WIDTH];  // 游戏板状态
    int score;                              // 当前分数
    int level;                              // 当前等级
    int lines;                              // 消除行数
    bool game_over;                         // 游戏结束标志
    bool paused;                            // 暂停标志
    Tetromino current;                      // 当前方块
    Tetromino next;                         // 下一个方块
} GameBoard;

// 函数声明
void init_board(GameBoard* board);
void clear_lines(GameBoard* board);
bool can_move_tetromino(const GameBoard* board, const Tetromino* tetromino, int delta_x, int delta_y);
bool can_rotate_tetromino(const GameBoard* board, Tetromino* tetromino);
void place_tetromino(GameBoard* board);
void spawn_new_tetromino(GameBoard* board);
bool is_game_over(const GameBoard* board);
int check_and_clear_lines(GameBoard* board);
void update_score(GameBoard* board, int lines_cleared);
void reset_board(GameBoard* board);

#endif // BOARD_H