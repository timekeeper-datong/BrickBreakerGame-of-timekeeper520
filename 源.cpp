#include "raylib.h"
#include "Ball.h"
#include "Paddle.h"
#include "Brick.h"
#include <vector>

const int screenWidth = 800;
const int screenHeight = 600;

enum GameState { GAME_START, GAME_PLAYING, GAME_WIN, GAME_OVER };

Ball* ball = nullptr;
Paddle* paddle = nullptr;
std::vector<Brick> bricks;
GameState currentState = GAME_START;
int lives = 3;
int score = 0;

void InitGame() {
    // 清理之前的内存
    if (ball) delete ball;
    if (paddle) delete paddle;
    bricks.clear();

    // 创建新对象
    ball = new Ball(Vector2{ screenWidth / 2.0f, screenHeight / 2.0f },
        Vector2{ 5.0f, 5.0f }, 10.0f);
    paddle = new Paddle(screenWidth / 2 - 60, screenHeight - 30, 120, 20);

    // 创建砖块 - 每行使用不同颜色
    int brickRows = 5;
    int brickCols = 10;
    float brickWidth = 70;
    float brickHeight = 25;
    float brickPadding = 5;
    float offsetX = (screenWidth - (brickCols * (brickWidth + brickPadding))) / 2.0f;

    // 定义每行砖块的颜色
    Color rowColors[5] = {
        RED,        // 第1行：红色
        ORANGE,     // 第2行：橙色
        YELLOW,     // 第3行：黄色
        GREEN,      // 第4行：绿色
        BLUE        // 第5行：蓝色
    };

    for (int row = 0; row < brickRows; ++row) {
        for (int col = 0; col < brickCols; ++col) {
            float x = offsetX + col * (brickWidth + brickPadding);
            float y = 50 + row * (brickHeight + brickPadding);
            // 为每行砖块使用不同的颜色
            bricks.push_back(Brick(x, y, brickWidth, brickHeight, rowColors[row]));
        }
    }

    // 重置状态
    lives = 3;
    score = 0;
    currentState = GAME_PLAYING;
}

void UpdateGame() {
    if (currentState != GAME_PLAYING) return;

    // 移动球
    ball->Move();

    // 边界反弹
    ball->BounceEdge(screenWidth, screenHeight);

    // 控制挡板
    float paddleSpeed = 6.0f;
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) paddle->MoveLeft(paddleSpeed);
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) paddle->MoveRight(paddleSpeed);

    // 球与挡板碰撞
    if (CheckCollisionCircleRec(ball->GetPosition(), ball->GetRadius(), paddle->GetRect())) {
        Vector2 currentSpeed = ball->GetSpeed();
        currentSpeed.y = -abs(currentSpeed.y); // 总是向上反弹
        ball->SetSpeed(currentSpeed);
    }

    // 球与砖块碰撞
    for (auto& brick : bricks) {
        if (brick.IsActive() &&
            CheckCollisionCircleRec(ball->GetPosition(), ball->GetRadius(), brick.GetRect())) {
            brick.SetActive(false);
            score += 10;

            Vector2 currentSpeed = ball->GetSpeed();
            currentSpeed.y = -currentSpeed.y; // 反转Y方向
            ball->SetSpeed(currentSpeed);
            break;
        }
    }

    // 检查球是否掉落
    if (ball->GetPosition().y + ball->GetRadius() >= screenHeight) {
        lives--;
        if (lives <= 0) {
            currentState = GAME_OVER;
        }
        else {
            // 重置球
            delete ball;
            ball = new Ball(Vector2{ screenWidth / 2.0f, screenHeight / 2.0f },
                Vector2{ 5.0f, 5.0f }, 10.0f);
        }
    }

    // 检查胜利
    bool allDestroyed = true;
    for (const auto& brick : bricks) {
        if (brick.IsActive()) {
            allDestroyed = false;
            break;
        }
    }
    if (allDestroyed) currentState = GAME_WIN;
}

void DrawGame() {
    BeginDrawing();
    // 白色背景
    ClearBackground(RAYWHITE);

    // 绘制背景网格（可选），调整为浅灰色以适应白色背景
    for (int i = 0; i < screenWidth; i += 40) {
        DrawLine(i, 0, i, screenHeight, Color{ 220, 220, 220, 100 });  // 浅灰色
    }
    for (int j = 0; j < screenHeight; j += 40) {
        DrawLine(0, j, screenWidth, j, Color{ 220, 220, 220, 100 });
    }

    switch (currentState) {
    case GAME_START:
        // 将文字颜色改为深色以适应白色背景
        DrawText("BREAKOUT GAME", screenWidth / 2 - 150, screenHeight / 2 - 60, 40, DARKBLUE);
        DrawText("Press ENTER to Start", screenWidth / 2 - 120, screenHeight / 2 + 20, 20, DARKGREEN);
        DrawText("Use LEFT/RIGHT or A/D to Move", screenWidth / 2 - 180, screenHeight / 2 + 60, 20, DARKPURPLE);
        break;

    case GAME_PLAYING:
        // 绘制砖块（现在每行颜色不同）
        for (const auto& brick : bricks) brick.Draw();

        // 绘制挡板和球
        paddle->Draw();
        ball->Draw();

        // 绘制分数和生命值，改为深色
        DrawText(TextFormat("Score: %d", score), 20, 20, 24, DARKBLUE);
        DrawText(TextFormat("Lives: %d", lives), screenWidth - 120, 20, 24, DARKBLUE);
        break;

    case GAME_WIN:
        DrawText("YOU WIN!", screenWidth / 2 - 80, screenHeight / 2 - 40, 40, GREEN);
        DrawText(TextFormat("Final Score: %d", score), screenWidth / 2 - 100, screenHeight / 2 + 20, 30, DARKBLUE);
        DrawText("Press ENTER to Restart", screenWidth / 2 - 140, screenHeight / 2 + 80, 20, DARKGREEN);
        break;

    case GAME_OVER:
        DrawText("GAME OVER", screenWidth / 2 - 100, screenHeight / 2 - 40, 40, RED);
        DrawText(TextFormat("Final Score: %d", score), screenWidth / 2 - 100, screenHeight / 2 + 20, 30, DARKBLUE);
        DrawText("Press ENTER to Restart", screenWidth / 2 - 140, screenHeight / 2 + 80, 20, DARKGREEN);
        break;
    }

    DrawFPS(10, screenHeight - 30);
    EndDrawing();
}

void ProcessInput() {
    switch (currentState) {
    case GAME_START:
        if (IsKeyPressed(KEY_ENTER)) InitGame();
        break;

    case GAME_PLAYING:
        if (IsKeyPressed(KEY_R)) InitGame();
        break;

    case GAME_WIN:
    case GAME_OVER:
        if (IsKeyPressed(KEY_ENTER)) InitGame();
        break;
    }
}

void Cleanup() {
    if (ball) delete ball;
    if (paddle) delete paddle;
    ball = nullptr;
    paddle = nullptr;
}

int main() {
    // 初始化窗口
    InitWindow(screenWidth, screenHeight, "Breakout Game - Multi Color Bricks");
    SetTargetFPS(60);

    // 初始化游戏
    InitGame();

    // 主游戏循环
    while (!WindowShouldClose()) {
        ProcessInput();
        UpdateGame();
        DrawGame();
    }

    // 清理资源
    Cleanup();
    CloseWindow();

    return 0;
}