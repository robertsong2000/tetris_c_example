#include "tetromino.h"
#include <stdlib.h>

// 七种方块的形状定义（4种旋转状态）
static const int tetromino_shapes[7][4][4][4] = {
    // I型方块
    {
        {{0,0,0,0}, {1,1,1,1}, {0,0,0,0}, {0,0,0,0}},
        {{0,0,1,0}, {0,0,1,0}, {0,0,1,0}, {0,0,1,0}},
        {{0,0,0,0}, {0,0,0,0}, {1,1,1,1}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,1,0,0}}
    },
    // O型方块
    {
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}}
    },
    // T型方块
    {
        {{0,1,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    },
    // S型方块
    {
        {{0,1,1,0}, {1,1,0,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,1,0}, {0,0,1,0}, {0,0,0,0}},
        {{0,0,0,0}, {0,1,1,0}, {1,1,0,0}, {0,0,0,0}},
        {{1,0,0,0}, {1,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    },
    // Z型方块
    {
        {{1,1,0,0}, {0,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,0,1,0}, {0,1,1,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,0,0}, {0,1,1,0}, {0,0,0,0}},
        {{0,1,0,0}, {1,1,0,0}, {1,0,0,0}, {0,0,0,0}}
    },
    // J型方块
    {
        {{1,0,0,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,1,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {0,0,1,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {1,1,0,0}, {0,0,0,0}}
    },
    // L型方块
    {
        {{0,0,1,0}, {1,1,1,0}, {0,0,0,0}, {0,0,0,0}},
        {{0,1,0,0}, {0,1,0,0}, {0,1,1,0}, {0,0,0,0}},
        {{0,0,0,0}, {1,1,1,0}, {1,0,0,0}, {0,0,0,0}},
        {{1,1,0,0}, {0,1,0,0}, {0,1,0,0}, {0,0,0,0}}
    }
};

// 初始化方块
void init_tetromino(Tetromino* tetromino, int type) {
    if (type < 1 || type > 7) {
        type = 1; // 默认为I型方块
    }
    
    tetromino->type = type;
    tetromino->rotation = 0;
    tetromino->x = BOARD_WIDTH / 2 - 2; // 居中放置
    tetromino->y = 0;
    
    // 复制方块形状
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tetromino->shape[i][j] = tetromino_shapes[type - 1][0][i][j];
        }
    }
    
    // 设置颜色
    tetromino->color.r = get_tetromino_color_r(type);
    tetromino->color.g = get_tetromino_color_g(type);
    tetromino->color.b = get_tetromino_color_b(type);
    tetromino->color.a = 255;
}

// 旋转方块
void rotate_tetromino(Tetromino* tetromino) {
    int new_rotation = (tetromino->rotation + 1) % 4;
    
    // 复制新的旋转状态
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            tetromino->shape[i][j] = tetromino_shapes[tetromino->type - 1][new_rotation][i][j];
        }
    }
    
    tetromino->rotation = new_rotation;
}

// 复制方块
void copy_tetromino(Tetromino* dest, const Tetromino* src) {
    dest->type = src->type;
    dest->rotation = src->rotation;
    dest->x = src->x;
    dest->y = src->y;
    dest->color = src->color;
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            dest->shape[i][j] = src->shape[i][j];
        }
    }
}

// 获取方块颜色R分量
int get_tetromino_color_r(int type) {
    switch (type) {
        case I_PIECE: return COLOR_I_R;
        case O_PIECE: return COLOR_O_R;
        case T_PIECE: return COLOR_T_R;
        case S_PIECE: return COLOR_S_R;
        case Z_PIECE: return COLOR_Z_R;
        case J_PIECE: return COLOR_J_R;
        case L_PIECE: return COLOR_L_R;
        default: return 255;
    }
}

// 获取方块颜色G分量
int get_tetromino_color_g(int type) {
    switch (type) {
        case I_PIECE: return COLOR_I_G;
        case O_PIECE: return COLOR_O_G;
        case T_PIECE: return COLOR_T_G;
        case S_PIECE: return COLOR_S_G;
        case Z_PIECE: return COLOR_Z_G;
        case J_PIECE: return COLOR_J_G;
        case L_PIECE: return COLOR_L_G;
        default: return 255;
    }
}

// 获取方块颜色B分量
int get_tetromino_color_b(int type) {
    switch (type) {
        case I_PIECE: return COLOR_I_B;
        case O_PIECE: return COLOR_O_B;
        case T_PIECE: return COLOR_T_B;
        case S_PIECE: return COLOR_S_B;
        case Z_PIECE: return COLOR_Z_B;
        case J_PIECE: return COLOR_J_B;
        case L_PIECE: return COLOR_L_B;
        default: return 255;
    }
}