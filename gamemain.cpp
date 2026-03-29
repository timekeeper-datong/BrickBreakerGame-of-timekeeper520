#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"
#include <vector>

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "打砖块2D - 第二周");

    // 创建游戏对象
    Ball ball({ 400, 300 }, { 2, 2 }, 10);
    Paddle paddle(350, 550, 100, 20);

    // 创建砖块
    std::vector<Brick> bricks;
    float brickWidth = 80;
    float brickHeight = 30;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 10; ++j) {
            bricks.emplace_back(j * brickWidth, i * brickHeight, brickWidth, brickHeight);
        }
    }

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        // 更新逻辑
        ball.Move();
        ball.BounceEdge(screenWidth, screenHeight);

        // 挡板移动
        if (IsKeyDown(KEY_LEFT)) paddle.MoveLeft(5);
        if (IsKeyDown(KEY_RIGHT)) paddle.MoveRight(5);

        // 绘制
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 绘制边界
        DrawRectangle(0, 0, 5, screenHeight, GRAY); // 左墙
        DrawRectangle(screenWidth - 5, 0, 5, screenHeight, GRAY); // 右墙
        DrawRectangle(0, 0, screenWidth, 5, GRAY); // 顶墙
        DrawRectangle(0, screenHeight - 5, screenWidth, 5, GRAY); // 底墙

        // 绘制游戏对象
        ball.Draw();
        paddle.Draw();
        for (auto& brick : bricks) brick.Draw();

        EndDrawing();
    }

    CloseWindow();
    return 0;
}