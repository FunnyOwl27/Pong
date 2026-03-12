#pragma once
#include "include/raylib.h"
#include "paddle.hpp"
template <class T>
T mod(T f)
{
    if (f <= 0) return f*-1;
    else return f;
}


//score keeping

int score_left = 0;
int score_right = 0; 

void display_score(Font font)
{
    Vector2 l = MeasureTextEx(font, TextFormat("%i", score_left), font.baseSize, 16.0f);
    DrawTextEx(font, TextFormat("%i", score_left), Vector2 {GetScreenWidth()/4 - l.x/2, 10}, font.baseSize, 16, YELLOW);

    Vector2 r = MeasureTextEx(font, TextFormat("%i", score_right), font.baseSize, 16.0f);
    DrawTextEx(font, TextFormat("%i", score_right), Vector2 {GetScreenWidth()*3/4 - r.x/2, 10}, font.baseSize, 16, YELLOW);
    
}

class Ball
{
    public:
        float radius;
        float X;
        float Y;
        float speedX;
        float speedY;
        Color color;
    public:
        //class constructor
        Ball(float r, Color color, float x = (GetScreenWidth() / 2.0f), float y = (GetScreenHeight() / 2.0f))
        {
            this -> radius = r;
            this -> X = x;
            this -> Y = y;
            this -> color = color;
            this -> speedX = 100 * GetScreenWidth() / 640;
            this -> speedY = 200 * GetScreenWidth() /640;
        }
        //draws on ball screen
        void draw()
        {
            DrawCircle((int) X,(int) Y, radius, color);
        }
        //update x position
        void updateX()
        {
            X += speedX * GetFrameTime(); // so that faster fps does not mean faster game
            // for me frametime = 1/60
        }
        //update y position
        void updateY()
        {
            Y += speedY * GetFrameTime();
        }
        //collision with top and bottom
        void collide_boundary_Y(float elasticity = 1)
        {   
            if ( Y - radius < 0)//adding radius to give padding otherwise ball bounces from center of ball
            {   
                Y = 0 + radius;
                speedY *= -1 * elasticity;
            }
            
            if (Y + radius > GetScreenHeight())
            {
                Y = GetScreenHeight() - radius;// to stop ball from getting stuck
                speedY *= -1 * elasticity;
            }  
        }
        //collision with side walls
        void collide_boundary_X(float elasticity = 1)
        {   
            if ( X - radius < 0)//adding radius to give padding otherwise ball bounces from center of ball
            {   
                X = 0 + radius;
                speedX *= -1 * elasticity;
            }
            
            if (X + radius > GetScreenWidth())
            {
                X = GetScreenWidth() - radius;// to stop ball from getting stuck
                speedX *= -1 * elasticity;
            }
            
        }
        void reset_ball()
        {

            X = GetScreenWidth() / 2.0f;
            Y = GetScreenHeight() / 2.0f;
            speedX = 100 * GetScreenWidth() / 640;
            speedY = 200 * GetScreenWidth() /640;
            WaitTime(3);

        }
        void score_update()
        {
            if (X + radius < 0 ) // when the ball has passed the boundary
            {
                score_right++;
                reset_ball();
            }
            if (X - radius > GetScreenWidth())
            {
                score_left++;
                reset_ball();
            }
        }

        bool is_collide_paddle(Paddle paddle)
        {   // x1 is towards left, x2 is towards right
            // y1 is towards top, y2 towards bottom
            float paddle_x1, paddle_x2;
            float paddle_y1, paddle_y2;

            float ball_x1, ball_x2;
            float ball_y1, ball_y2;

            paddle_x1 = paddle.X - paddle.width/2;
            paddle_x2 = paddle.X + paddle.width/2;
            paddle_y1 = paddle.Y - paddle.height/2;
            paddle_y2 = paddle.Y + paddle.height/2;

            ball_x1 = X - radius;
            ball_x2 = X + radius;
            ball_y1 = Y - radius;
            ball_y2 = Y + radius;

            // starting collision checks;
            if ((paddle_x1 < ball_x2) && (paddle_x2 > ball_x1) && (paddle_y1 < ball_y2) && (paddle_y2 > ball_y1))
                return true;
            else
                return false;
        }

        void collide_paddle(Paddle paddle, float elasticity, float TerVelocity)
        {
            if (is_collide_paddle(paddle))
            {   
                int velocity_signum = (speedX >= 0) ? 1 : -1;// signum to make sure ball doesn't teleport
                X = paddle.X - (paddle.width/2 + radius) *  velocity_signum; 
                
                float new_speed = speedX * -1 * elasticity;

                if (mod(new_speed) >= TerVelocity )
                {
                    speedX = TerVelocity * velocity_signum * -1;
                    
                }
                else
                {
                    speedX = new_speed;
                }
                

            }
        }
};

