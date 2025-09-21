#ifndef TETROMINO_H
#define TETROMINO_H

#include <SDL2/SDL.h>
#include "constants.h"

// 方块结构
typedef struct {
    int shape[4][4];     // 方块形状矩阵
    int x, y;           // 方块位置
    int type;           // 方块类型
    int rotation;       // 旋转状态（0-3）
    SDL_Color color;    // 方块颜色
} Tetromino;

// 函数声明
void init_tetromino(Tetromino* tetromino, int type);
void rotate_tetromino(Tetromino* tetromino);
void copy_tetromino(Tetromino* dest, const Tetromino* src);
int get_tetromino_color_r(int type);
int get_tetromino_color_g(int type);
int get_tetromino_color_b(int type);

#endif // TETROMINO_H