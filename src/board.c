#include "board.h"
#include <stdlib.h>
#include <string.h>

// 初始化游戏板
void init_board(GameBoard* board) {
    memset(board->cells, 0, sizeof(board->cells));
    board->score = 0;
    board->level = 1;
    board->lines = 0;
    board->game_over = false;
    board->paused = false;
    
    // 生成第一个方块
    int first_type = (rand() % 7) + 1;
    init_tetromino(&board->current, first_type);
    
    // 生成下一个方块
    int next_type = (rand() % 7) + 1;
    init_tetromino(&board->next, next_type);
}

// 检查方块是否可以移动到指定位置
bool can_move_tetromino(const GameBoard* board, const Tetromino* tetromino, int delta_x, int delta_y) {
    int new_x = tetromino->x + delta_x;
    int new_y = tetromino->y + delta_y;
    
    // 检查每个方块单元格
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetromino->shape[i][j]) {
                int board_x = new_x + j;
                int board_y = new_y + i;
                
                // 检查边界
                if (board_x < 0 || board_x >= BOARD_WIDTH || 
                    board_y < 0 || board_y >= BOARD_HEIGHT) {
                    return false;
                }
                
                // 检查是否与其他方块碰撞
                if (board->cells[board_y][board_x] != EMPTY) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

// 检查方块是否可以旋转
bool can_rotate_tetromino(const GameBoard* board, Tetromino* tetromino) {
    // 创建临时方块进行旋转测试
    Tetromino temp;
    copy_tetromino(&temp, tetromino);
    rotate_tetromino(&temp);
    
    // 检查旋转后的位置是否有效
    return can_move_tetromino(board, &temp, 0, 0);
}

// 将方块放置到游戏板上
void place_tetromino(GameBoard* board) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (board->current.shape[i][j]) {
                int board_x = board->current.x + j;
                int board_y = board->current.y + i;
                
                if (board_x >= 0 && board_x < BOARD_WIDTH && 
                    board_y >= 0 && board_y < BOARD_HEIGHT) {
                    board->cells[board_y][board_x] = board->current.type;
                }
            }
        }
    }
}

// 生成新的方块
void spawn_new_tetromino(GameBoard* board) {
    // 当前方块变为下一个方块
    copy_tetromino(&board->current, &board->next);
    board->current.x = BOARD_WIDTH / 2 - 2;
    board->current.y = 0;
    
    // 生成新的下一个方块
    int next_type = (rand() % 7) + 1;
    init_tetromino(&board->next, next_type);
    
    // 检查游戏是否结束
    if (!can_move_tetromino(board, &board->current, 0, 0)) {
        board->game_over = true;
    }
}

// 检查游戏是否结束
bool is_game_over(const GameBoard* board) {
    return board->game_over;
}

// 检查并清除完整的行
int check_and_clear_lines(GameBoard* board) {
    int lines_cleared = 0;
    int lines_to_clear[BOARD_HEIGHT];
    int clear_count = 0;
    
    // 找出所有需要清除的行
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        bool line_full = true;
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board->cells[y][x] == EMPTY) {
                line_full = false;
                break;
            }
        }
        
        if (line_full) {
            lines_to_clear[clear_count++] = y;
        }
    }
    
    // 清除行并让上面的行下落
    for (int i = 0; i < clear_count; i++) {
        int line_to_clear = lines_to_clear[i] - i; // 考虑之前已清除的行
        
        // 将该行上面的所有行下移
        for (int y = line_to_clear; y > 0; y--) {
            for (int x = 0; x < BOARD_WIDTH; x++) {
                board->cells[y][x] = board->cells[y - 1][x];
            }
        }
        
        // 清空最上面一行
        for (int x = 0; x < BOARD_WIDTH; x++) {
            board->cells[0][x] = EMPTY;
        }
    }
    
    lines_cleared = clear_count;
    
    // 更新统计信息
    if (lines_cleared > 0) {
        board->lines += lines_cleared;
        update_score(board, lines_cleared);
    }
    
    return lines_cleared;
}

// 更新分数
void update_score(GameBoard* board, int lines_cleared) {
    int score_add = 0;
    
    switch (lines_cleared) {
        case 1:
            score_add = SINGLE_LINE_SCORE * board->level;
            break;
        case 2:
            score_add = DOUBLE_LINE_SCORE * board->level;
            break;
        case 3:
            score_add = TRIPLE_LINE_SCORE * board->level;
            break;
        case 4:
            score_add = TETRIS_SCORE * board->level;
            break;
    }
    
    board->score += score_add;
    
    // 检查是否需要升级
    int new_level = (board->lines / LINES_PER_LEVEL) + 1;
    if (new_level > board->level) {
        board->level = new_level;
    }
}

// 重置游戏板
void reset_board(GameBoard* board) {
    init_board(board);
}