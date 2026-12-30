#pragma once
#include <raylib.h>
#include <random>
#include <ctime>    // for time()

static std::mt19937 rng(std::random_device{}());

class OpponentPaddle {
    public:
        OpponentPaddle(Rectangle paddle_rectangle, const int speed)
            : speed(speed), paddle_rectangle(paddle_rectangle) {}

        void Update(const int& paddle_direction) {
            paddle_rectangle.y += speed;

            if((paddle_rectangle.y + paddle_rectangle.height >= GetScreenHeight()) || (paddle_rectangle.y <= 0)) {
                speed *= -1;
            }
        }

        void Draw() {
            DrawRectangleRec(paddle_rectangle, WHITE);
        }

        Rectangle GetRectangle() const {
            return paddle_rectangle;
        }

        void IncreaseScore() {
            opponent_score = opponent_score + 1;
        }

        int GetScore() {
            return opponent_score;
        }

    private:
        int speed;
        Rectangle paddle_rectangle;
        int opponent_score = 0;
};