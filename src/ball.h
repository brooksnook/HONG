#pragma once
#include <raylib.h>
#include "player_paddle.h"
#include "opponent.h"

class Ball {
    public:
        Ball(int speed, int radius)
            : speed_x(speed), speed_y(speed), radius(radius) {}

        void Draw() {
            DrawCircle(x, y, radius, WHITE);
        }

        void Update(PlayerPaddle& player, OpponentPaddle& opponent) {
            if(y + radius >= GetScreenHeight() || y <= 0) {
                speed_y *= -1;
            }

            if(x + radius >= GetScreenWidth()) {
                player.IncreaseScore();
                speed_x *= -1;
            }

            if(x - radius <= 0) {
                opponent.IncreaseScore();
                speed_x *= -1;
            }

            if (CheckCollisionCircleRec({x, y}, radius, opponent.GetRectangle())) {
                speed_x *= -1;
                x = opponent.GetRectangle().x - radius;
            }

            if (CheckCollisionCircleRec({x, y}, radius, player.GetRectangle())) {
                speed_x *= -1;
                x = player.GetRectangle().x + player.GetPlayerWidth() + radius;
            }

            x += speed_x;
            y += speed_y;
        }

        int GetSpeedY() const {
            return speed_y;
        }

    private:
        float x = GetScreenWidth() / 2;
        float y = GetScreenHeight() / 2;
        int speed_x, speed_y {};
        int radius {};
};