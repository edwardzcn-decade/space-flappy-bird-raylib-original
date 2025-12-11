#pragma once
#ifndef GAME_PLAY_H
#define GAME_PLAY_H

#include "raylib.h"

#define GAP 214
#define BIRD_WIDTH 34
#define BIRD_HEIGHT 24
#define STONE_WIDTH 140
#define STONE_HEIGHT 600

typedef struct bird_construction
{
  // Image bird_mask[5];
  // Image bird_real[5];
  Texture2D bird_tex[5];
  int bird_x;
  int bird_y;
  int bird_change;
  int bird_up;
  int bird_down;
  bool alive;
} Bird;

typedef struct stone_construction {
    // Image stone_mask[2];
    // Image stone_real[2];
    Texture2D stone_tex[2];
    int stone_x[5];
    int stone_y[5];
} Stones;

extern char user_name[10];
extern int user_present_score;
extern int user_best_record;
extern int esc;
extern Texture2D bg_play, game_score, game_over;
extern bool textures_loaded;

void play();
// Init
void initial_play();
void initial_game(Bird* newbird, Stones* newstones);
// Move
void bird_move(Bird* newbird);
void stone_move(Stones* newstones);
// Plot or print
void print_play(Bird* newbird, Stones* newstones);
void print_bird(Bird* newbird);
void print_stone(Stones* newstones);
void print_score(Bird* newbird, Stones* newstones);
static void show_score();

bool judgement(Bird* newbird, Stones* newstones);
void gameover(Bird* newbird, Stones* newstones);

#endif