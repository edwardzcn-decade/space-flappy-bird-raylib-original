#include <ctime>
#include <cstdlib>
#include "game_play.h"
#include "game_file.h"

char user_name[10] = "TODO";
int user_present_score = 0;
int user_best_record = 0;
int esc = 0;
Texture2D bg_play = {0, 0, 0, 0, 0}, game_score = {0, 0, 0, 0, 0}, game_over = {0, 0, 0, 0, 0};
bool textures_loaded = false; // ensure load texture once

void play()
{
  initial_play();
  // draw text?

  // user_login and read history
  user_login();
  user_history();
  show_score();

  // Prepare entity
  Bird newbird{};
  Stones newstones{};

  // Random seed
  std::srand(std::time(nullptr) * std::time(nullptr));

  // load texture
  if (!textures_loaded)
  {
    bg_play = LoadTexture("assets/bgbig.gif");
    game_score = LoadTexture("assets/playscorebg1.jpg");
    game_over = LoadTexture("assets/game_over.jpg");

    auto LoadImageAndAlphaMask = [](const char *realPath, const char *maskPath)
    {
      Image real = LoadImage(realPath);
      Image mask = LoadImage(maskPath);
      // Invert black/white for mask image
      ImageColorInvert(&mask);
      // Alpha Mask
      ImageAlphaMask(&real, mask);
      Texture2D tex = LoadTextureFromImage(real);
      UnloadImage(mask);
      UnloadImage(real);
      return tex;
    };
    newbird.bird_tex[0] = LoadImageAndAlphaMask("assets/bird_real1.gif", "assets/bird_mask1.gif");
    newbird.bird_tex[1] = LoadImageAndAlphaMask("assets/bird_real2.gif", "assets/bird_mask2.gif");
    newbird.bird_tex[2] = LoadImageAndAlphaMask("assets/bird_real3.gif", "assets/bird_mask3.gif");
    newbird.bird_tex[3] = LoadImageAndAlphaMask("assets/bird_real1.gif", "assets/bird_mask1.gif");
    newbird.bird_tex[4] = LoadImageAndAlphaMask("assets/bird_real4.gif", "assets/bird_mask4.gif");
    // newbird.bird_real[0] = LoadImage("assets/bird_real1.gif");
    // newbird.bird_real[1] = LoadImage("assets/bird_real2.gif");
    // newbird.bird_real[2] = LoadImage("assets/bird_real3.gif");
    // newbird.bird_real[3] = LoadImage("assets/bird_real1.gif");
    // newbird.bird_real[4] = LoadImage("assets/bird_real4.gif");

    // newbird.bird_mask[0] = LoadImage("assets/bird_mask1.gif");
    // newbird.bird_mask[1] = LoadImage("assets/bird_mask2.gif");
    // newbird.bird_mask[2] = LoadImage("assets/bird_mask3.gif");
    // newbird.bird_mask[3] = LoadImage("assets/bird_mask1.gif");
    // newbird.bird_mask[4] = LoadImage("assets/bird_mask4.gif");

    newstones.stone_tex[0] = LoadImageAndAlphaMask("assets/stone_realup.gif", "assets/stone_maskup.gif");
    newstones.stone_tex[1] = LoadImageAndAlphaMask("assets/stone_realdown.gif", "assets/stone_maskdown.gif");
    // newstones.stone_real[0] = LoadImage("assets/stone_realup.gif");
    // newstones.stone_real[1] = LoadImage("assets/stone_realdown.gif");

    // newstones.stone_mask[0] = LoadImage("assets/stone_maskup.gif");
    // newstones.stone_mask[1] = LoadImage("assets/stone_maskdown.gif");

    textures_loaded = true;
  }

  while (!esc && !WindowShouldClose())
  {
    initial_game(&newbird, &newstones);
    while (newbird.alive && !esc && !WindowShouldClose())
    {
      bird_move(&newbird);
      stone_move(&newstones);

      BeginDrawing();
      ClearBackground(BLACK);
      print_play(&newbird, &newstones);  // print entity
      print_score(&newbird, &newstones); // print score
      EndDrawing();
      newbird.alive = judgement(&newbird, &newstones);
    }
    if (!esc && !WindowShouldClose())
    {
      gameover(&newbird, &newstones);

      user_savescore();
    }
    user_history();
  }
}
void initial_play()
{
  esc = 0;
  user_present_score = 0;
  user_best_record = 0;
}
void initial_game(Bird *newbird, Stones *newstones)
{
  // place the bird
  newbird->bird_x = 80;
  newbird->bird_y = 300;
  newbird->bird_change = 0;
  newbird->bird_up = 0;
  newbird->bird_down = 1;
  newbird->alive = true;

  // reset present score
  user_present_score = 0;

  // place the stones (length 5)
  for (int i = 0; i < 5; i++)
  {
    (newstones->stone_x)[i] = 200 + GAP * i;
    (newstones->stone_y)[i] = rand() % 220 - 545;
  }

  // initial print
  while (true)
  {
    if (WindowShouldClose())
    {
      esc = 1; // TODO
      break;
    }
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexture(bg_play, 0, 0, WHITE);
    print_bird(newbird);
    print_stone(newstones);
    show_score();
    EndDrawing();
    int key = GetKeyPressed();
    if (key != 0)
      break;
  }
}
void bird_move(Bird *newbird)
{
  if (IsKeyPressed(KEY_SPACE))
  {
    newbird->bird_y -= 17;
    newbird->bird_up = 15;
  }
  else if (IsKeyPressed(KEY_ESCAPE))
  {
    esc = 1;
  }
  else if (newbird->bird_up > 2)
  {
    newbird->bird_y -= (newbird->bird_up - 2);
    newbird->bird_up -= 1;
  }
  else if (newbird->bird_down)
  {
    newbird->bird_y += 4;
  }
}
void stone_move(Stones *newstones)
{
  if (newstones->stone_x[0] < -STONE_WIDTH)
  {
    // pop stone and generate new one
    for (int i = 0; i < 4; i++)
    {
      newstones->stone_x[i] = newstones->stone_x[i + 1];
      newstones->stone_y[i] = newstones->stone_y[i + 1];
    }
    newstones->stone_x[4] = newstones->stone_x[3] + GAP;
    newstones->stone_y[4] = rand() % 220 - 545;
  }
  for (int i = 0; i < 5; i++)
    newstones->stone_x[i]--;
}
void print_play(Bird *newbird, Stones *newstones)
{
  WaitTime(0.025); // TODO how to solve sleep(25);
  DrawTexture(bg_play, 0, 0, WHITE);
  print_bird(newbird);
  print_stone(newstones);
}
void print_bird(Bird *newbird)
{
  DrawTexture(newbird->bird_tex[newbird->bird_change % 4], newbird->bird_x, newbird->bird_y, WHITE);
  newbird->bird_change = (newbird->bird_change + 1) % 4;
}
void print_stone(Stones *newstones)
{
  for (int i = 0; i < 5; i++)
  {
    DrawTexture(newstones->stone_tex[0], newstones->stone_x[i], newstones->stone_y[i], WHITE);                      // top
    DrawTexture(newstones->stone_tex[1], newstones->stone_x[i], newstones->stone_y[i] + STONE_HEIGHT + 150, WHITE); // bottom
  }
}
void print_score(Bird *newbird, Stones *newstones)
{
  if ((newstones->stone_x)[0] == newbird->bird_x - STONE_WIDTH)
  {
    user_present_score++;
  }
  show_score();
}
static void show_score()
{
  DrawTexture(game_score, 640, 0, WHITE);
  DrawText(user_name, 675, 105, 30, WHITE);
  DrawText(TextFormat("%d", user_present_score), 675, 205, 30, WHITE);
  DrawText(TextFormat("%d", user_best_record), 675, 305, 30, WHITE);
}

bool judgement(Bird *newbird, Stones *newstones)
{
  if ((newstones->stone_x)[0] + STONE_WIDTH > newbird->bird_x && (newstones->stone_x)[0] < newbird->bird_x + BIRD_WIDTH)
  {
    if (newbird->bird_y > (newstones->stone_y)[0] + STONE_HEIGHT && newbird->bird_y < (newstones->stone_y)[0] + STONE_HEIGHT + 150 - BIRD_HEIGHT)
    {
      return true;
    }
    else
    {
      return false;
    }
  }
  else if ((newstones->stone_x)[0] + GAP < newbird->bird_x + BIRD_WIDTH) // TODO need further check
  {
    if (newbird->bird_y > (newstones->stone_y)[1] + STONE_HEIGHT && newbird->bird_y < (newstones->stone_y)[1] + STONE_HEIGHT + 150 - BIRD_HEIGHT)
    {
      return true;
    }
    else
    {
      return false; // TODO double double check
    }
  }
  else if (newbird->bird_y > 480 - BIRD_HEIGHT)
  {
    return false;
  }
  else
  {
    return true;
  }
}
void gameover(Bird *newbird, Stones *newstones)
{
  const int magicHeight = 480 - 34;
  if (newbird->bird_y < magicHeight)
  {
    while (newbird->bird_y < magicHeight && !WindowShouldClose())
    {
      WaitTime(0.02); // Sleep(20)
      BeginDrawing();
      ClearBackground(BLACK);
      DrawTexture(bg_play, 0, 0, WHITE);
      print_stone(newstones);
      DrawTexture(newbird->bird_tex[4], newbird->bird_x, newbird->bird_y, WHITE);
      show_score();
      EndDrawing();

      newbird->bird_y += 5; // down speed
    }
  }
  // if(WindowShouldClose()) return;

  BeginDrawing();
  ClearBackground(BLACK);
  // Draw the final again
  DrawTexture(bg_play, 0, 0, WHITE);
  print_stone(newstones);
  DrawTexture(newbird->bird_tex[4], newbird->bird_x, newbird->bird_y, WHITE);
  show_score();
  // Draw the Game Over
  DrawTexture(game_over, 100, 100, WHITE);
  EndDrawing();

  WaitTime(1.0); // Sleep(1000)
  while (true)
  {
    PollInputEvents();
    if (WindowShouldClose())
    {
      esc = 1;
      return;
    }
    int key = GetKeyPressed();
    if (key != 0)
    {
      return;
    }
  }
}
