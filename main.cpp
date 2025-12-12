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

enum direction_t {
  UP,
  DOWN,
  LEFT,
  RIGHT,
};
 
struct player_t {
  int position[18][32];
  int size;
  int head_hight;
  int head_width;
  int tail_hight;
  int tail_width;
  direction_t direction;
};

global_variable player_t player = {
  .position = {{ 12, 13 }, { 13, 13 }, { 14, 13 }, {15, 13}, {16, 13}, {17, 13}},
  .size = 6,
  .head_hight = player.position[0][0],
  .head_width = player.position[0][1],
  .tail_hight = player.position[player.size - 1][0],
  .tail_width = player.position[player.size - 1][1],
  .direction = UP
};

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

bool can_change_direction(direction_t intended_direction) {
  switch(intended_direction) {
    case UP:
      if (player.head_width == player.position[1][1] && player.direction != DOWN) {
        return true;
      }
      break;
    case DOWN:
      if (player.head_width != player.position[1][1] && player.direction != UP) {
        return true;
      }
      break;
    case RIGHT:
      if ((player.head_width == player.position[1][1] || player.head_hight == player.position[1][0])
          && player.direction != LEFT) {
        return true;
      }
      break;
    case LEFT:
      if ((player.head_width == player.position[1][1] || player.head_hight == player.position[1][0])
          && player.direction != RIGHT) {
        return true;
      }
      break;
  }
  return false;
}

void move_player(direction_t direction) {
  switch(direction) {
    case UP: {
      if (can_change_direction(direction) == true) {
        int y = player.position[player.size - 1][0];
        int x = player.position[player.size - 1][1];

        for (int i = 0; i < player.size; i++) {
          player.position[i][0]--;
        }

        map[y][x] = 0;
        player.direction = direction;
      }
      break;
    }
    case DOWN: {
      if (can_change_direction(direction) == true) {
        int y = player.position[0][0];
        int x = player.position[player.size - 1][1];
        for (int i = 0; i < player.size; i++) {
          player.position[i][0]++;
        }

        map[y][x] = 0;
        player.direction = direction;
      }
      break;
    }
    case RIGHT: {
      if (can_change_direction(direction) == true) {
        int y = player.position[player.size - 1][0];
        int x = player.position[player.size - 1][1];

        for (int i = 0; i < player.size; i++) {
          if (player.position[i][0] == player.head_hight) {
            player.position[i][1]++;
          } 
          if (player.position[i][0] != player.head_hight) {
            player.position[i][0]--;
          } 
        }

        map[y][x] = 0;
        player.direction = direction;
      }
      break;
    }
    case LEFT: {
      if (can_change_direction(direction) == true) {
        int y = player.position[player.size - 1][0];
        int x = player.position[player.size - 1][1];

        for (int i = 0; i < player.size; i++) {
          if (player.position[i][0] == player.head_hight) {
            player.position[i][1]--;
          } 
          if (player.position[i][0] != player.head_hight) {
            player.position[i][0]--;
          } 
        }

        map[y][x] = 0;
        player.direction = direction;
      }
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

    if (map[y][x] == 1 || map[y][x] == 2 || map[x][y] == 3) {
      continue; 
    }
    map[y][x] = 1;
    snacks++;
  }

  SDL_Keycode keycode;

  while (running) {
    SDL_Event event;

    // player function 
    for (int i = 0; i < player.size; i++) {
      int y = player.position[i][0];
      int x = player.position[i][1];

      if (i == 0) {
        map[y][x] = 3;
      } else {
        map[y][x] = 2;
      }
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
            case SDLK_A:
              move_player(LEFT);
              break;
          }
          break;
      }
    }

    for (int height_value = 0; height_value < 18; height_value++) {
      for (int width_value = 0; width_value < 32; width_value++) {
        // draw player
        if (map[height_value][width_value] == 2 || map[height_value][width_value] == 3) {
          SDL_FRect playerRect = {
            (float)width_value * rect_size,
            (float)height_value * rect_size,
            (float)rect_size,
            (float)rect_size
          };

          // head
          if (map[height_value][width_value] == 3) {
            SDL_SetRenderDrawColor(renderer, 128, 0, 32, 0);
          } else {
            SDL_SetRenderDrawColor(renderer, 0, 255, 0, 0);
          }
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

    printf("Player HEAD: %d - %d\n", player.position[0][0], player.position[0][1]);
    printf("Player MID: %d - %d\n", player.position[1][0], player.position[1][1]);
    printf("Player TAIL: %d - %d\n\n", player.position[player.size -1][0], player.position[player.size - 1][1]);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
