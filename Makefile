# 俄罗斯方块游戏 Makefile

# 编译器设置
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2 -finput-charset=UTF-8 -fexec-charset=UTF-8 $(shell pkg-config --cflags sdl2 sdl2_ttf)
LDFLAGS = $(shell pkg-config --libs sdl2 sdl2_ttf)

# 源文件
SRC_DIR = src
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(SOURCES:.c=.o)
TARGET = tetris

# 默认目标
all: $(TARGET)

# 编译可执行文件
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# 编译源文件
$(SRC_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# 清理生成的文件
clean:
	rm -f $(SRC_DIR)/*.o $(TARGET)

# 安装依赖（macOS）
install-deps:
	@echo "安装SDL2依赖..."
	brew install sdl2 sdl2_ttf

# 运行游戏
run: $(TARGET)
	./$(TARGET)

# 调试版本
debug: CFLAGS += -g -DDEBUG
debug: $(TARGET)

# 发布版本
release: CFLAGS += -DNDEBUG
release: $(TARGET)

# 帮助信息
help:
	@echo "可用的目标:"
	@echo "  all         - 编译游戏（默认）"
	@echo "  clean       - 清理生成的文件"
	@echo "  install-deps - 安装依赖库（macOS）"
	@echo "  run         - 编译并运行游戏"
	@echo "  debug       - 编译调试版本"
	@echo "  release     - 编译发布版本"
	@echo "  help        - 显示帮助信息"

.PHONY: all clean install-deps run debug release help