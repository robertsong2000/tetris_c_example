#include <stdio.h>
#include <stdlib.h>
#include "game.h"

int main(int argc, char* argv[]) {
    printf("俄罗斯方块游戏启动...\n");
    printf("控制说明：\n");
    printf("← → 移动方块\n");
    printf("↑ 旋转方块\n");
    printf("↓ 软降（加速下落）\n");
    printf("空格 硬降（瞬间到底）\n");
    printf("P 暂停/继续\n");
    printf("Q 退出游戏\n");
    printf("R 重新开始（游戏结束后）\n");
    printf("\n");
    
    GameState game;
    
    // 初始化游戏
    if (!init_game(&game)) {
        printf("游戏初始化失败！\n");
        return 1;
    }
    
    printf("游戏初始化成功！\n");
    printf("开始游戏...\n\n");
    
    // 运行游戏主循环
    game_loop(&game);
    
    printf("游戏结束！\n");
    printf("最终分数: %d\n", game.board.score);
    printf("最高等级: %d\n", game.board.level);
    printf("消除行数: %d\n", game.board.lines);
    
    // 清理资源
    cleanup_game(&game);
    
    return 0;
}