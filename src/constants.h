#ifndef CONSTANTS_H
#define CONSTANTS_H

// 窗口尺寸
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 700
#define WINDOW_TITLE "俄罗斯方块"

// 游戏区域
#define BOARD_WIDTH 10
#define BOARD_HEIGHT 20
#define CELL_SIZE 30

// 游戏区域位置
#define BOARD_OFFSET_X 250
#define BOARD_OFFSET_Y 50

// UI区域
#define SCORE_AREA_X 50
#define SCORE_AREA_Y 50
#define NEXT_PIECE_X 550
#define NEXT_PIECE_Y 50

// 游戏速度（毫秒）
#define INITIAL_DROP_INTERVAL 1000
#define MIN_DROP_INTERVAL 100
#define LEVEL_UP_INTERVAL 100

// 分数
#define SINGLE_LINE_SCORE 100
#define DOUBLE_LINE_SCORE 300
#define TRIPLE_LINE_SCORE 500
#define TETRIS_SCORE 800
#define SOFT_DROP_SCORE 1
#define HARD_DROP_SCORE 2

// 等级
#define LINES_PER_LEVEL 10

// 方块类型
#define EMPTY 0
#define I_PIECE 1
#define O_PIECE 2
#define T_PIECE 3
#define S_PIECE 4
#define Z_PIECE 5
#define J_PIECE 6
#define L_PIECE 7

// 颜色定义
#define COLOR_I_R 0
#define COLOR_I_G 255
#define COLOR_I_B 255

#define COLOR_O_R 255
#define COLOR_O_G 255
#define COLOR_O_B 0

#define COLOR_T_R 128
#define COLOR_T_G 0
#define COLOR_T_B 128

#define COLOR_S_R 0
#define COLOR_S_G 255
#define COLOR_S_B 0

#define COLOR_Z_R 255
#define COLOR_Z_G 0
#define COLOR_Z_B 0

#define COLOR_J_R 0
#define COLOR_J_G 0
#define COLOR_J_B 255

#define COLOR_L_R 255
#define COLOR_L_G 165
#define COLOR_L_B 0

#define COLOR_BACKGROUND_R 40
#define COLOR_BACKGROUND_G 40
#define COLOR_BACKGROUND_B 40

#define COLOR_GRID_R 60
#define COLOR_GRID_G 60
#define COLOR_GRID_B 60

#define COLOR_TEXT_R 255
#define COLOR_TEXT_G 255
#define COLOR_TEXT_B 255

#endif // CONSTANTS_H