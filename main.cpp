#include <SDL3/SDL_audio.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_gamepad.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <vector>

#define global_variable static

typedef int random_rects[3][2];
 
global_variable int player_position[18][32] = {{ 12, 13 }, { 13, 13 }, { 14, 13 }, {15, 13}, {16, 13}, {17, 13}};
global_variable int player_size = 6;

global_variable int map[18][32] {
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

enum map_coordinates {
  WIDTH,
  HEIGHT
};

enum direction_t {
  UP,
  DOWN,
  LEFT,
  RIGHT,
};

void move_player(direction_t direction) {
  switch(direction) {
    case UP: {
      for (int i = 0; i < player_size; i++) {
        player_position[i][0]--;
      }
      int y = player_position[player_size - 1][0] + 1;
      int x = player_position[player_size - 1][1];
      map[y][x] = 0;

      break;
    }
    case DOWN: {
      for (int i = 0; i < player_size; i++) {
        player_position[i][0]++;
      }
      int y = player_position[0][0] - 1;
      int x = player_position[player_size - 1][1];
      map[y][x] = 0;

      break;
    }
    case RIGHT: {
      // int player_position[18][32] = {{ 12, 13 }, { 13, 13 }, { 14, 13 }};
      int y = player_position[player_size - 1][0];
      int x = player_position[player_size - 1][1];

      int head_hight = player_position[0][0];

      for (int i = 0; i < player_size; i++) {
        if (player_position[i][0] == head_hight) {
          player_position[i][1]++;
        } 
      }
      
      for (int i = 0; i < player_size; i++) {
        if (player_position[i][0] != head_hight) {
          player_position[i][0]--;
        } 
      }

      map[y][x] = 0;

      break;
    }
    case LEFT: {
      for (int i = 0; i < player_size; i++) {
        player_position[i][0]++;
      }
      int y = player_position[player_size - 1][0] - 1;
      int x = player_position[player_size - 1][1];
      map[y][x] = 0;

      break;
    }
  }
}

int main(){
  SDL_Window *window;
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
  int width = 1280;
  int height = 720;
  int rect_size = 40;
  int x_cells = width / rect_size;
  int y_cells = height / rect_size;

  window = SDL_CreateWindow("Snake C", width, height, SDL_WINDOW_EXTERNAL);

  SDL_Renderer *renderer = SDL_CreateRenderer(window, 0);

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
  SDL_RenderClear(renderer);

  bool running = true;


  srand(time(NULL));

  int snacks = 0;
  while (snacks < 3) {
    int y = rand() % 18;
    int x = rand() % 32;

    if (map[y][x] == 1 || map[y][x] == 2) {
      continue; 
    }
    map[y][x] = 1;
    snacks++;
  }

  SDL_Keycode keycode;

  while (running) {
    SDL_Event event;

    // player function 
    for (int i = 0; i < player_size; i++) {
      int y = player_position[i][0];
      int x = player_position[i][1];

      map[y][x] = 2;
    }

    while (SDL_PollEvent(&event)) {
      switch(event.type) {
        case SDL_EVENT_QUIT:
          running = false;
          break;
        case SDL_EVENT_KEY_DOWN:
          keycode = event.key.key;
          switch(keycode) {
            case SDLK_W:
              move_player(UP);
              break;
            case SDLK_S:
              move_player(DOWN);
              break;
            case SDLK_D:
              move_player(RIGHT);
              break;
          }
          break;
      }
    }

    for (int height_value = 0; height_value < 18; height_value++) {
      for (int width_value = 0; width_value < 32; width_value++) {
        // draw player
        if (map[height_value][width_value] == 2) {
          SDL_FRect playerRect = {
            (float)width_value * rect_size,
            (float)height_value * rect_size,
            (float)rect_size,
            (float)rect_size
          };
          SDL_SetRenderDrawColor(renderer, 0, 255, 0, 0);
          SDL_RenderFillRect(renderer, &playerRect);
        } else if (map[height_value][width_value] == 0) {
          SDL_FRect playerRect = {
            (float)width_value * rect_size,
            (float)height_value * rect_size,
            (float)rect_size,
            (float)rect_size
          };
          SDL_SetRenderDrawColor(renderer, 0, 0, 0, 0);
          SDL_RenderFillRect(renderer, &playerRect);
        }

        // draw snacks
        if (map[height_value][width_value] == 1) {
          SDL_FRect rect = { (float)width_value * rect_size, (float)height_value * rect_size, (float)rect_size, (float)rect_size};
          SDL_SetRenderDrawColor(renderer, 0, 122, 255, 30);
          SDL_RenderFillRect(renderer, &rect);
        }

        char buffer[32];
        char width_buffer[32];
        snprintf(buffer, sizeof(buffer), "%d\n", height_value);
        snprintf(width_buffer, sizeof(width_buffer), "%d", width_value);
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

        SDL_RenderDebugText(
          renderer,
          (float)width_value * rect_size,
          (float)height_value * rect_size,
          buffer
        );

        SDL_RenderDebugText(
          renderer,
          (float)width_value * rect_size,
          (float)height_value * rect_size + 15,
          width_buffer
        );
      }
    }

    printf("Player HEAD: %d - %d\n", player_position[0][0], player_position[0][1]);
    printf("Player MID: %d - %d\n", player_position[1][0], player_position[1][1]);
    printf("Player TAIL: %d - %d\n\n", player_position[player_size -1][0], player_position[player_size - 1][1]);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
