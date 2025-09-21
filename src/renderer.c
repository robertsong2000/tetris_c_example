#include "renderer.h"
#include <stdio.h>
#include <string.h>

// 初始化渲染器
bool init_renderer(Renderer* renderer) {
    // 初始化SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL初始化失败: %s\n", SDL_GetError());
        return false;
    }
    
    // 创建窗口
    renderer->window = SDL_CreateWindow(
        WINDOW_TITLE,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    
    if (!renderer->window) {
        printf("窗口创建失败: %s\n", SDL_GetError());
        return false;
    }
    printf("窗口创建成功！\n");
    
    // 创建渲染器
    renderer->renderer = SDL_CreateRenderer(
        renderer->window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    
    if (!renderer->renderer) {
        printf("渲染器创建失败: %s\n", SDL_GetError());
        return false;
    }
    printf("渲染器创建成功！\n");
    
    // 初始化SDL_ttf
    if (TTF_Init() < 0) {
        printf("SDL_ttf初始化失败: %s\n", TTF_GetError());
        return false;
    }
    printf("SDL_ttf初始化成功！\n");
    
    // 加载字体（优先使用支持中文的字体）
    printf("正在加载字体...\n");
    
    // 尝试macOS的经典中文字体 - 华文黑体
    renderer->font = TTF_OpenFont("/System/Library/Fonts/STHeiti Medium.ttc", 24);
    if (renderer->font) {
        printf("成功加载华文黑体字体！\n");
    } else {
        printf("华文黑体加载失败: %s\n", TTF_GetError());
        
        // 尝试华文黑体轻量版
        renderer->font = TTF_OpenFont("/System/Library/Fonts/STHeiti Light.ttc", 24);
        if (renderer->font) {
            printf("成功加载华文黑体轻量版字体！\n");
        } else {
            printf("华文黑体轻量版加载失败: %s\n", TTF_GetError());
            
            // 尝试CJK符号备用字体
            renderer->font = TTF_OpenFont("/System/Library/Fonts/CJKSymbolsFallback.ttc", 24);
            if (renderer->font) {
                printf("成功加载CJK符号备用字体！\n");
            } else {
                printf("CJK符号备用字体加载失败: %s\n", TTF_GetError());
                
                // 尝试系统英文字体作为最后备选
                renderer->font = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttc", 24);
                if (!renderer->font) {
                    renderer->font = TTF_OpenFont("/System/Library/Fonts/Arial.ttf", 24);
                    if (!renderer->font) {
                        renderer->font = TTF_OpenFont("/System/Library/Fonts/Helvetica.ttf", 24);
                        if (!renderer->font) {
                            printf("所有字体加载失败: %s\n", TTF_GetError());
                            printf("将继续运行，但UI文本可能无法显示\n");
                        }
                    }
                }
                if (renderer->font) {
                    printf("成功加载英文字体作为备选！\n");
                }
            }
        }
    }
    
    return true;
}

// 清理渲染器
void cleanup_renderer(Renderer* renderer) {
    if (renderer->font) {
        TTF_CloseFont(renderer->font);
    }
    
    if (renderer->renderer) {
        SDL_DestroyRenderer(renderer->renderer);
    }
    
    if (renderer->window) {
        SDL_DestroyWindow(renderer->window);
    }
    
    TTF_Quit();
    SDL_Quit();
}

// 清空屏幕
void clear_screen(const Renderer* renderer) {
    SDL_SetRenderDrawColor(renderer->renderer, COLOR_BACKGROUND_R, COLOR_BACKGROUND_G, COLOR_BACKGROUND_B, 255);
    SDL_RenderClear(renderer->renderer);
}

// 显示帧
void present_frame(const Renderer* renderer) {
    SDL_RenderPresent(renderer->renderer);
}

// 绘制方块
void render_tetromino(const Renderer* renderer, const Tetromino* tetromino) {
    SDL_SetRenderDrawColor(renderer->renderer, tetromino->color.r, tetromino->color.g, tetromino->color.b, 255);
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (tetromino->shape[i][j]) {
                SDL_Rect rect = {
                    BOARD_OFFSET_X + (tetromino->x + j) * CELL_SIZE,
                    BOARD_OFFSET_Y + (tetromino->y + i) * CELL_SIZE,
                    CELL_SIZE - 2, // 留2像素边框
                    CELL_SIZE - 2
                };
                SDL_RenderFillRect(renderer->renderer, &rect);
                
                // 绘制边框
                SDL_SetRenderDrawColor(renderer->renderer, 255, 255, 255, 100);
                SDL_RenderDrawRect(renderer->renderer, &rect);
                SDL_SetRenderDrawColor(renderer->renderer, tetromino->color.r, tetromino->color.g, tetromino->color.b, 255);
            }
        }
    }
}

// 绘制游戏板
void render_board(const Renderer* renderer, const GameBoard* board) {
    // 绘制游戏区域边框
    SDL_Rect board_rect = {
        BOARD_OFFSET_X - 2,
        BOARD_OFFSET_Y - 2,
        BOARD_WIDTH * CELL_SIZE + 4,
        BOARD_HEIGHT * CELL_SIZE + 4
    };
    SDL_SetRenderDrawColor(renderer->renderer, COLOR_GRID_R, COLOR_GRID_G, COLOR_GRID_B, 255);
    SDL_RenderDrawRect(renderer->renderer, &board_rect);
    
    // 绘制网格线
    SDL_SetRenderDrawColor(renderer->renderer, COLOR_GRID_R, COLOR_GRID_G, COLOR_GRID_B, 100);
    for (int x = 0; x <= BOARD_WIDTH; x++) {
        SDL_RenderDrawLine(
            renderer->renderer,
            BOARD_OFFSET_X + x * CELL_SIZE,
            BOARD_OFFSET_Y,
            BOARD_OFFSET_X + x * CELL_SIZE,
            BOARD_OFFSET_Y + BOARD_HEIGHT * CELL_SIZE
        );
    }
    
    for (int y = 0; y <= BOARD_HEIGHT; y++) {
        SDL_RenderDrawLine(
            renderer->renderer,
            BOARD_OFFSET_X,
            BOARD_OFFSET_Y + y * CELL_SIZE,
            BOARD_OFFSET_X + BOARD_WIDTH * CELL_SIZE,
            BOARD_OFFSET_Y + y * CELL_SIZE
        );
    }
    
    // 绘制已放置的方块
    for (int y = 0; y < BOARD_HEIGHT; y++) {
        for (int x = 0; x < BOARD_WIDTH; x++) {
            if (board->cells[y][x] != EMPTY) {
                SDL_Rect cell_rect = {
                    BOARD_OFFSET_X + x * CELL_SIZE + 1,
                    BOARD_OFFSET_Y + y * CELL_SIZE + 1,
                    CELL_SIZE - 2,
                    CELL_SIZE - 2
                };
                
                // 设置颜色
                SDL_Color color;
                color.r = get_tetromino_color_r(board->cells[y][x]);
                color.g = get_tetromino_color_g(board->cells[y][x]);
                color.b = get_tetromino_color_b(board->cells[y][x]);
                color.a = 255;
                
                SDL_SetRenderDrawColor(renderer->renderer, color.r, color.g, color.b, 255);
                SDL_RenderFillRect(renderer->renderer, &cell_rect);
                
                // 绘制边框
                SDL_SetRenderDrawColor(renderer->renderer, 255, 255, 255, 100);
                SDL_RenderDrawRect(renderer->renderer, &cell_rect);
            }
        }
    }
    
    // 绘制当前方块
    render_tetromino(renderer, &board->current);
}

// 渲染UI信息
void render_ui(const Renderer* renderer, const GameBoard* board) {
    if (!renderer->font) return;
    
    char text[100];
    SDL_Surface* surface;
    SDL_Texture* texture;
    SDL_Rect rect;
    SDL_Color text_color = {COLOR_TEXT_R, COLOR_TEXT_G, COLOR_TEXT_B, 255};
    
    // 分数
    snprintf(text, sizeof(text), "分数: %d", board->score);
    surface = TTF_RenderUTF8_Solid(renderer->font, text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = SCORE_AREA_X;
        rect.y = SCORE_AREA_Y;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
    
    // 等级
    snprintf(text, sizeof(text), "等级: %d", board->level);
    surface = TTF_RenderUTF8_Solid(renderer->font, text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = SCORE_AREA_X;
        rect.y = SCORE_AREA_Y + 40;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
    
    // 消除行数
    snprintf(text, sizeof(text), "行数: %d", board->lines);
    surface = TTF_RenderUTF8_Solid(renderer->font, text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = SCORE_AREA_X;
        rect.y = SCORE_AREA_Y + 80;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
    
    // 下一个方块标题
    snprintf(text, sizeof(text), "下一个:");
    surface = TTF_RenderUTF8_Solid(renderer->font, text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = NEXT_PIECE_X;
        rect.y = NEXT_PIECE_Y - 40;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
}

// 渲染下一个方块预览
void render_next_piece(const Renderer* renderer, const Tetromino* next) {
    int preview_size = 20; // 预览方块大小
    int preview_offset_x = NEXT_PIECE_X + 20;
    int preview_offset_y = NEXT_PIECE_Y + 20;
    
    SDL_SetRenderDrawColor(renderer->renderer, next->color.r, next->color.g, next->color.b, 255);
    
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (next->shape[i][j]) {
                SDL_Rect rect = {
                    preview_offset_x + j * preview_size,
                    preview_offset_y + i * preview_size,
                    preview_size - 1,
                    preview_size - 1
                };
                SDL_RenderFillRect(renderer->renderer, &rect);
            }
        }
    }
}

// 渲染游戏结束信息
void render_game_over(const Renderer* renderer, const GameBoard* board) {
    if (!renderer->font) return;
    
    SDL_Surface* surface;
    SDL_Texture* texture;
    SDL_Rect rect;
    SDL_Color text_color = {255, 0, 0, 255}; // 红色
    
    // 游戏结束文字
    const char* game_over_text = "游戏结束!";
    surface = TTF_RenderUTF8_Solid(renderer->font, game_over_text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = WINDOW_WIDTH / 2 - surface->w / 2;
        rect.y = WINDOW_HEIGHT / 2 - surface->h / 2;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
    
    // 重新开始提示
    text_color.r = 255;
    text_color.g = 255;
    text_color.b = 255;
    const char* restart_text = "按R键重新开始";
    surface = TTF_RenderUTF8_Solid(renderer->font, restart_text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = WINDOW_WIDTH / 2 - surface->w / 2;
        rect.y = WINDOW_HEIGHT / 2 + 40;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
}

// 渲染暂停信息
void render_pause(const Renderer* renderer) {
    if (!renderer->font) return;
    
    SDL_Surface* surface;
    SDL_Texture* texture;
    SDL_Rect rect;
    SDL_Color text_color = {255, 255, 255, 255};
    
    const char* pause_text = "暂停";
    surface = TTF_RenderUTF8_Solid(renderer->font, pause_text, text_color);
    if (surface) {
        texture = SDL_CreateTextureFromSurface(renderer->renderer, surface);
        rect.x = WINDOW_WIDTH / 2 - surface->w / 2;
        rect.y = WINDOW_HEIGHT / 2 - surface->h / 2;
        rect.w = surface->w;
        rect.h = surface->h;
        SDL_RenderCopy(renderer->renderer, texture, NULL, &rect);
        SDL_DestroyTexture(texture);
        SDL_FreeSurface(surface);
    }
}

// 渲染完整游戏
void render_game(const Renderer* renderer, const GameBoard* board) {
    clear_screen(renderer);
    
    render_board(renderer, board);
    render_ui(renderer, board);
    render_next_piece(renderer, &board->next);
    
    if (board->game_over) {
        render_game_over(renderer, board);
    } else if (board->paused) {
        render_pause(renderer);
    }
    
    present_frame(renderer);
}