
#include "raylib.h"
#include "game_menu.h"

int main()
{
    // const int screenWidth = 840; // 640 playfield + 200 score panel
    // const int screenHeight = 480;
    // const char screenTitle[40] = "Space Flappy Bird 101 (raylib version)";
    // InitWindow(screenWidth, screenHeight, screenTitle);
    // SetTargetFPS(60);

    // Texture2D welcome = {0};
    // if (FileExists("assets/welcome.jpg"))
    // {
    //     Image img = LoadImage("assets/welcome.jpg");
    //     welcome = LoadTextureFromImage(img);
    //     UnloadImage(img);
    // }

    // while (!WindowShouldClose())
    // {
    //     BeginDrawing();
    //     if (welcome.id != 0)
    //     {
    //         DrawTexture(welcome, 0, 0, WHITE);
    //     }
    //     else
    //     {
    //         ClearBackground(RAYWHITE);
    //     }

    //     DrawText("TODO: port EasyX logic to raylib (menu/play/file)", 20, 20, 20, DARKGRAY);
    //     DrawText("Assets loaded from ./assets (original filenames)", 20, 50, 20, DARKGRAY);
    //     DrawText("Press ESC to quit", 20, 80, 20, DARKGRAY);

    //     EndDrawing();
    // }

    // if (welcome.id != 0)
    // {
    //     UnloadTexture(welcome);
    // }
    // CloseWindow();

    beforegame();
    ingame();
    aftergame();
    return 0;
}
