#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

bool init_game(GameState* game) {
    if (!game) return false;
    
    // 初始化随机数种子
    srand(time(NULL));
    
    printf("正在初始化游戏板...\n");
    // 初始化游戏板
    init_board(&game->board);
    printf("游戏板初始化成功！\n");
    
    printf("正在初始化渲染器...\n");
    // 初始化渲染器
    if (!init_renderer(&game->renderer)) {
        printf("渲染器初始化失败\n");
        return false;
    }
    printf("渲染器初始化成功！\n");
    
    printf("正在初始化输入系统...\n");
    // 初始化输入系统
    init_input_state(&game->input);
    printf("输入系统初始化成功！\n");
    
    // 初始化游戏状态
    game->drop_timer = 0;
    game->drop_interval = INITIAL_DROP_INTERVAL;
    game->running = true;
    
    printf("游戏初始化完成！\n");
    return true;
}

// 清理游戏资源
void cleanup_game(GameState* game) {
    printf("正在清理游戏资源...\n");
    cleanup_renderer(&game->renderer);
    printf("游戏资源清理完成！\n");
}

// 处理方块下落
void handle_falling_piece(GameState* game) {
    if (game->board.game_over || game->board.paused) {
        return;
    }
    
    // 根据等级调整下落速度
    game->drop_interval = INITIAL_DROP_INTERVAL - (game->board.level - 1) * LEVEL_UP_INTERVAL;
    if (game->drop_interval < MIN_DROP_INTERVAL) {
        game->drop_interval = MIN_DROP_INTERVAL;
    }
    
    // 更新下落计时器
    game->drop_timer += 16; // 假设60FPS，约16ms每帧
    
    if (game->drop_timer >= game->drop_interval) {
        game->drop_timer = 0;
        
        // 尝试下落方块
        if (can_move_tetromino(&game->board, &game->board.current, 0, 1)) {
            game->board.current.y++;
        } else {
            // 方块无法下落，放置方块
            place_tetromino(&game->board);
            
            // 检查并清除完整的行
            int lines_cleared = check_and_clear_lines(&game->board);
            if (lines_cleared > 0) {
                printf("清除了 %d 行！\n", lines_cleared);
            }
            
            // 生成新方块
            spawn_new_tetromino(&game->board);
        }
    }
}

// 更新游戏逻辑
void update_game(GameState* game) {
    // 处理输入
    handle_input(&game->input, &game->board, &game->running);
    
    if (!game->running) {
        return;
    }
    
    // 处理游戏输入
    process_game_input(&game->input, &game->board);
    
    // 处理方块下落
    handle_falling_piece(game);
    
    // 检查游戏结束
    if (game->board.game_over) {
        printf("游戏结束！得分: %d\n", game->board.score);
    }
}

// 游戏主循环
void game_loop(GameState* game) {
    const int FPS = 60;
    const int FRAME_DELAY = 1000 / FPS;
    
    Uint32 frame_start;
    int frame_time;
    
    while (game->running) {
        frame_start = SDL_GetTicks();
        
        // 更新游戏逻辑
        update_game(game);
        
        // 渲染游戏
        render_game(&game->renderer, &game->board);
        
        // 控制帧率
    frame_time = SDL_GetTicks() - frame_start;
    if (FRAME_DELAY > frame_time) {
        SDL_Delay(FRAME_DELAY - frame_time);
    }
    }
}