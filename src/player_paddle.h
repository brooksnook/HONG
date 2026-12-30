#pragma once
#include <raylib.h>

class PlayerPaddle {
    public:
        PlayerPaddle(Rectangle paddle_rectangle, int speed)
            : speed(speed), paddle_rectangle(paddle_rectangle) {}

        void Update() {
            if(IsKeyDown(KEY_DOWN) && (paddle_rectangle.y < GetScreenHeight() - paddle_rectangle.height)) {
                paddle_rectangle.y += speed;
            }
            if(IsKeyDown(KEY_UP) && (paddle_rectangle.y > 0)) {
                paddle_rectangle.y -= speed;
            }
        }

        void Draw() {
            DrawRectangleRec(paddle_rectangle, WHITE);
        }

        int GetPlayerX() const {
            return paddle_rectangle.x;
        }

        int GetPlayerY() const {
            return paddle_rectangle.y;
        }

        int GetPlayerWidth() const {
            return paddle_rectangle.width;
        }
        
        int GetPlayerHeight() const {
            return paddle_rectangle.height;
        }

        Rectangle GetRectangle () const {
            return paddle_rectangle;
        }

        void IncreaseScore() {
            player_score = player_score + 1;
        }

        int GetScore() {
            return player_score;
        }
        const int speed {};
    private:
        Rectangle paddle_rectangle;
        int player_score = 0;
};