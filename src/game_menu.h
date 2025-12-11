#pragma once
#ifndef GAME_MENU_H
#define GAME_MENU_H

#define SCORE_WIDTH 200

// Game menu
// Rename from the "menu.h"
extern Texture2D bg_welcome,scorebg,bg_rule;

void beforegame();
void ingame();
void aftergame();

int begin();
extern void play(); // in game_play.h
void information();
extern void record(); // in game_file.h

#endif