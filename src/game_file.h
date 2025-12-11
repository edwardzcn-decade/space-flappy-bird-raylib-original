#pragma once
#ifndef GAME_FILE_H
#define GAME_FILE_H

extern char user_name[10];
extern int user_present_score;
extern int user_best_record;

typedef struct userdata* User;
extern Texture2D bg_record,bg_login;
extern bool bg_record_loaded,bg_login_loaded;
User creat_udcpy();
void destroy_udcpy(User partlist);
void quick_sort(User namelist, int left, int right);

void record();
void user_login();
void user_history();
void user_savescore();

#endif