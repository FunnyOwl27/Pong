
#include "include/raylib.h" 
#include "ball.hpp"
#include "paddle.hpp"
#include <iostream>

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------



int main()
{
    // Initialization
    
    const int screenWidth = 640;
    const int screenHeight = 480;

      
    InitWindow(screenWidth, screenHeight, "Pong");
    SetWindowState(FLAG_VSYNC_HINT); // For v-sync  
    //SetWindowState(FLAG_WINDOW_RESIZABLE);
    //ToggleFullscreen();
    ToggleBorderlessWindowed();
    //SetTargetFPS(120);               // Set our game to run at 60 frames-per-second


    //FONT
    Font uk_otf = LoadFontEx("assets/united-kingdom/United Kingdom DEMO.otf", GetScreenWidth() * 0.1, 0, 250);
    SetTextLineSpacing(16); 
    

    Ball ball(0.03f * GetScreenHeight(), Color{0,255,255,255});
    Paddle leftPaddle(0.015625f * GetScreenWidth(), 0.2f * GetScreenHeight(), RED, GetScreenWidth() * 5/64 ,GetScreenHeight() / 2);
    Paddle rightPaddle(0.015625f * GetScreenWidth(), 0.2f * GetScreenHeight(), GREEN, GetScreenWidth() * 59/64 ,GetScreenHeight() / 2);
    //Paddle test(100, 100,GRAY, 100,100);
    //Paddle test2(100, 100,GRAY, 0,0);
    //Paddle paddle_L();
    
    
    float TerminalVelocity = (GetScreenWidth());
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        // TODO: Update your variables here
        //----------------------------------------------------------------------------------

        ball.updateX();
        ball.updateY();
        ball.collide_boundary_Y();
        //ball.collide_boundary_X();

        leftPaddle.move(KEY_W,KEY_S);
        rightPaddle.move(KEY_UP,KEY_DOWN);
        rightPaddle.updateY();
        leftPaddle.updateY();

        if (ball.speedX < 0)    ball.collide_paddle(leftPaddle, 1.2, TerminalVelocity);
        if (ball.speedX > 0)    ball.collide_paddle(rightPaddle, 1.2, TerminalVelocity);

        //score
        ball.score_update();
        
       
        
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            
            ClearBackground(BLACK);
            DrawFPS(10,10);
            display_score(uk_otf);
            ball.draw();
            rightPaddle.draw();
            leftPaddle.draw();
            //test.draw();
            //test2.draw();
            
            
            
            //display_score(uk_otf);
            DrawTextEx(uk_otf, TextFormat("%i", (int)ball.speedX), Vector2{20, 20},(float)(uk_otf.baseSize)/4, 2, YELLOW);
            //DrawText("Congrats! You created your first window!", 190, 200, 20, RAYWHITE);

        EndDrawing();
        //----------------------------------------------------------------------------------
    }
    UnloadFont(uk_otf);
    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}