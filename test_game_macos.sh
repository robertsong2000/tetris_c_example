#!/bin/bash

echo "=== 俄罗斯方块游戏测试 (macOS 版本) ==="
echo "编译状态:"

# 清理并编译
if make clean && make; then
    echo "✅ 编译成功！"
else
    echo "❌ 编译失败！"
    exit 1
fi

echo -e "\n=== 运行游戏测试 ==="
echo "游戏将在 5 秒后自动退出测试模式..."
echo ""

# 创建一个后台进程来运行游戏
./tetris &
GAME_PID=$!

# 等待 5 秒
sleep 5

# 检查游戏是否还在运行
if kill -0 $GAME_PID 2>/dev/null; then
    echo "✅ 游戏运行正常，正在停止测试..."
    # 优雅地终止游戏进程
    kill -TERM $GAME_PID 2>/dev/null
    sleep 1
    # 如果还在运行，强制终止
    kill -KILL $GAME_PID 2>/dev/null
else
    echo "⚠️  游戏进程已结束"
fi

echo -e "\n=== 测试完成 ==="
echo "如果看到窗口创建成功等信息，说明游戏运行正常"
echo "你可以手动运行 ./tetris 来完整体验游戏"