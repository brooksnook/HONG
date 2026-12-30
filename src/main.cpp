#include <raylib.h>
#include <cmath>
#include <random>
#include <src/ball.h>
#include <src/player_paddle.h>
#include <src/opponent.h>

int main() 
{
    const int screen_width = 1280;
    const int screen_height = 720;
    const int paddle_width = 25;
    const int paddle_height = 120;
    const int ball_radius = 20;
    const int ball_speed = 10;
    const int paddle_speed(sqrt(ball_speed * ball_speed * 2));

    InitWindow(screen_width, screen_height, "HONG");
    SetTargetFPS(60);
    SetExitKey(0);

    Ball ball(ball_speed, ball_radius);
    PlayerPaddle player(
        Rectangle{
            25,
            screen_height / 2 - paddle_height / 2,
            paddle_width,
            paddle_height
        },
        paddle_speed
    );
    OpponentPaddle opponent(
        Rectangle {
            (screen_width - paddle_width - 25), 
            (screen_height / 2 - paddle_height / 2), 
            paddle_width, 
            paddle_height
        },
        paddle_speed
    );
    while(WindowShouldClose() == false) {
        BeginDrawing();

        // update
        player.Update();
        ball.Update(player, opponent);
        opponent.Update(ball.GetSpeedY());

        // draw
        ClearBackground(BLACK);
        ball.Draw();
        player.Draw(); 
        opponent.Draw();
        DrawText(TextFormat("Player Score: %d", player.GetScore()), screen_width / 2, 0, 30, BLUE);
        DrawText(TextFormat("Opponent Score: %d", opponent.GetScore()), screen_width / 2, screen_height - 50, 30, BLUE);
        DrawLine(screen_width / 2, 0, screen_width / 2, screen_height, WHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}