#pragma once
#include "include/raylib.h"



//enum Position { left = -1 , right = 1};
class Paddle
{
    public:
        float width;
        float height;
        float X;
        float Y;
        float speedY;
        Color color = RAYWHITE;
        
    public:
    Paddle(float width, float height, Color color, float x_pos, float y_pos)
    {
        //x, y centre of rectangle
        this -> width = width;
        this -> height = height;
        this -> X = x_pos;
        this -> Y = y_pos;
        this -> color = color;
        
        
    }
    void draw()
    {
        DrawRectangle(X - width/2, Y - height/2 ,width ,height ,color);
    }
    //a to go up, b to go down
    void move(KeyboardKey a, KeyboardKey b)
    {
        speedY = 0;
        if (IsKeyDown(a))   speedY = - 200 * GetScreenWidth() / 640;
        if (IsKeyDown(b))   speedY = + 200 * GetScreenWidth() / 640;
    }
    //update y co-ordinate using speed from move()
    void updateY()
    {
        Y += speedY * GetFrameTime();
    }
    
    
       
};