#include "raylib.h"
#include "game_file.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>

// Describe user data/score
struct userdata_node
{
  char user_name[15];
  int user_score;
  char user_date[15]; // overflow for "2017-12-26" when setting 10 bytes long
  char user_time[15];
};

struct userdata
{
  std::vector<userdata_node> user_list;
};
typedef struct userdata *User;

Texture2D bg_record = {0, 0, 0, 0, 0};
Texture2D bg_login = {0, 0, 0, 0, 0};
Texture2D bg_score = {0, 0, 0, 0, 0};
bool bg_record_loaded = false;
bool bg_login_loaded = false;

User creat_udcpy() { return new userdata; }

void destroy_udcpy(User partlist)
{
  delete partlist;
}

// Quick sort by score, ascending (same顺序 as原版，再反向取最大值)
void quick_sort(User namelist, int left, int right)
{
  if (!namelist)
    return;
  if (left >= right || namelist->user_list.empty())
    return;
  int i = left;
  int j = right;
  int marknum = namelist->user_list[i].user_score;
  userdata_node trans = namelist->user_list[i];
  while (i < j)
  {
    while (i < j && namelist->user_list[j].user_score > marknum)
      j--;
    if (i < j)
      namelist->user_list[i++] = namelist->user_list[j];
    while (i < j && namelist->user_list[i].user_score < marknum)
      i++;
    if (i < j)
      namelist->user_list[j--] = namelist->user_list[i];
  }
  namelist->user_list[i] = trans;
  quick_sort(namelist, left, i - 1);
  quick_sort(namelist, i + 1, right);
}

// 排行榜显示：读取 all.txt，排序并绘制前 13 条
void record()
{
  if (!bg_record_loaded)
  {
    bg_record = LoadTexture("assets/bg_record.jpg");
    bg_score = LoadTexture("assets/scorebg.jpg");
    bg_record_loaded = true;
  }

  User newuser = creat_udcpy();
  FILE *fp = fopen("data/all.txt", "r");
  if (fp)
  {
    userdata_node node{};
    while (true)
    {
      fscanf(fp, "%10s", node.user_name);
      fscanf(fp, "%d", &node.user_score);
      fscanf(fp, "%10s", node.user_date);
      fscanf(fp, "%10s", node.user_time);
      newuser->user_list.push_back(node);
      if (feof(fp))
      {
        TraceLog(LOG_INFO, "Read records till end of file. Get %d records.", newuser->user_list.size());
        break;
      }
      else
      {
        TraceLog(LOG_INFO, "Read records. Get %d records now.", newuser->user_list.size());
      }
    }
    fclose(fp);
  }

  int num = static_cast<int>(newuser->user_list.size());
  if (num > 1)
    quick_sort(newuser, 0, num - 1);

  while (!WindowShouldClose())
  {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawTexture(bg_record, 0, 0, WHITE);
    DrawTexture(bg_score, 640, 0, WHITE);
    if (num == 0)
    {
      DrawText("No records yet.", 60, 240, 20, WHITE);
    }
    else
    {
      int startY = 230;
      int lineHeight = 15;
      int k = 13; // max number of records to show
      for (int i = 0; i < num && i < k; i++)
      {
        // map to user_rank
        DrawText(TextFormat("%d", i + 1), 50, startY + lineHeight * i, 20, WHITE); // rank
        // user_name
        DrawText(newuser->user_list[num - i - 1].user_name, 100, startY + lineHeight * i, 20, WHITE); // name
        // map to user_score
        DrawText(TextFormat("%d", newuser->user_list[num - i - 1].user_score), 190, startY + lineHeight * i, 20, WHITE); // score
        // user_date
        DrawText(newuser->user_list[num - i - 1].user_date, 250, startY + lineHeight * i, 20, WHITE); // date
      }
    }
    EndDrawing();

    if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
      break;
  }

  destroy_udcpy(newuser);
}

void user_login()
{
  if (!bg_login_loaded)
  {
    bg_login = LoadTexture("assets/bgbig.gif");
    bg_login_loaded = true;
  }
  if (!bg_record_loaded)
  {
    bg_record = LoadTexture("assets/bg_record.jpg");
    bg_score = LoadTexture("assets/scorebg.jpg");
    bg_record_loaded = true;
  }
  std::string name;
  const std::string hint = "Please log in (Enter to confirm)";
  while (!WindowShouldClose())
  {
    int ch = GetCharPressed();
    while (ch > 0)
    {
      if (ch >= 32 && ch <= 126 && name.size() < 9)
        name.push_back(static_cast<char>(ch));
      ch = GetCharPressed();
    }
    if (IsKeyPressed(KEY_BACKSPACE) && !name.empty())
      name.pop_back();
    if (IsKeyPressed(KEY_ENTER))
      break;
    if (IsKeyPressed(KEY_ESCAPE))
    {
      name = "stranger";
      break;
    }

    BeginDrawing();
    ClearBackground(RAYWHITE);
    DrawTexture(bg_login, 0, 0, WHITE);
    DrawTexture(bg_score, 640, 0, WHITE);
    DrawText(hint.c_str(), 80, 180, 20, WHITE);
    DrawText("Name: ", 80, 230, 20, WHITE);
    DrawText(name.c_str(), 150, 230, 20, ORANGE);
    DrawText("Esc to cancel -> stranger", 80, 280, 20, LIGHTGRAY);
    EndDrawing();
  }
  if (name.empty())
    name = "stranger";
  std::strncpy(user_name, name.c_str(), sizeof(user_name) - 1);
  user_name[sizeof(user_name) - 1] = '\0';
}

void user_history()
{
  char save_user_name[20] = "";
  std::strcpy(save_user_name, user_name);
  std::strcat(save_user_name, ".txt");
  std::string path = std::string("data/") + save_user_name;

  User user1 = creat_udcpy();
  FILE *fp = fopen(path.c_str(), "r");
  if (fp)
  {
    userdata_node node{};
    while (true)
    {
      fscanf(fp, "%10s", node.user_name);
      fscanf(fp, "%d", &node.user_score);
      fscanf(fp, "%10s", node.user_date);
      fscanf(fp, "%10s", node.user_time);
      user1->user_list.push_back(node);
      if (feof(fp))
      {
        TraceLog(LOG_INFO, "Read user_name:%s records till end of file. Get %d records.", user_name, user1->user_list.size());
        break;
      }
    }
    fclose(fp);
  }

  int num = static_cast<int>(user1->user_list.size());
  if (!num)
  {
    user_best_record = 0;
  }
  else
  {
    if (num > 1)
      quick_sort(user1, 0, num - 1);
    user_best_record = user1->user_list[num - 1].user_score;
  }
  destroy_udcpy(user1);
}

void user_savescore()
{
  char save_user_name[20] = "";
  std::strcpy(save_user_name, user_name);
  std::strcat(save_user_name, ".txt");
  std::string path = std::string("data/") + save_user_name;

  time_t tt = time(nullptr);
  char gametime[80] = "";
  std::strftime(gametime, sizeof(gametime), "%Y-%m-%d      %H:%M:%S\n", std::localtime(&tt));

  // write to personal txt
  FILE *fp = fopen(path.c_str(), "a");
  if (fp)
  {
    int size = static_cast<int>(std::strlen(user_name));
    std::fprintf(fp, "%s", user_name);
    for (int i = 0; i < 10 - size; i++)
      std::fprintf(fp, " ");
    std::fprintf(fp, "%-10d", user_present_score);
    std::fprintf(fp, "%s", gametime);
    fclose(fp);
  }

  // write to all txt
  fp = fopen("data/all.txt", "a");
  if (fp)
  {
    int size = static_cast<int>(std::strlen(user_name));
    std::fprintf(fp, "%s", user_name);
    for (int i = 0; i < 10 - size; i++)
      std::fprintf(fp, " ");
    std::fprintf(fp, "%-10d", user_present_score);
    std::fprintf(fp, "%s", gametime);
    fclose(fp);
  }
}
