#include "raylib.h"
#include "game_menu.h"
#include "game_file.h"

Texture2D bg_welcome = {0, 0, 0, 0, 0}, scorebg = {0, 0, 0, 0, 0}, bg_rule = {0,0,0,0,0};

void beforegame()
{
  const int windowWidth = 640 + SCORE_WIDTH;
  const int windowHeight = 480;
  const char windowTitle[30] = "Space Flappy Bird (raylib)";
  InitWindow(windowWidth, windowHeight, windowTitle);
  SetExitKey(KEY_NULL);
  SetTargetFPS(60);
}
void ingame()
{
  int key = 1;
  while (key)
  {
    key = begin(); // Init game menu
    switch (key)
    {
    case 'a':
    case 'A':
      TraceLog(LOG_INFO, "Hit key A/a");
      play();
      break;
    case 'b':
    case 'B':
      TraceLog(LOG_INFO, "Hit key B/b");
      information();
      break;
    case 'c':
    case 'C':
      TraceLog(LOG_INFO, "Hit key C/c");
      record();
      break;
    case 'd':
    case 'D':
      key = 0; // exit while-loop
      break;
    default:
      break;
    }
  }
}
void aftergame()
{
  CloseWindow();
}
int begin()
{
  bg_welcome = LoadTexture("assets/welcome.jpg");
  scorebg = LoadTexture("assets/playscorebg1.jpg");
  bg_rule = LoadTexture("assets/bg_rule.jpg");
  while (true)
  {
    if (WindowShouldClose())
    {
      return 0;
    }
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexture(bg_welcome, 0, 0, WHITE);
    DrawTexture(scorebg, 640, 0, WHITE);
    EndDrawing();
    // PollInputEvents();
    int key = GetKeyPressed();
    if (key != 0)
    {
      return key;
    }
  }
}
void information() {
  while (true)
  {
    if (WindowShouldClose()) {
      return;
    }
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexture(bg_rule, 0, 0, WHITE);
    DrawTexture(scorebg, 640, 0, WHITE);
    EndDrawing();
    // PollInputEvents();
    int key = GetKeyPressed();
    if (key != 0)
    {
      return;
    }
  }
}