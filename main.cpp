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
#include <memory>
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
 
struct Node {
  int hight;
  int width;
  bool head;
  bool tail;
  direction_t direction;
  struct Node* next;
};

global_variable int size = 5;
global_variable std::vector<std::unique_ptr<Node>> player_nodes;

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

void set_player() {
  // head
  player_nodes.push_back(std::make_unique<Node>(
        Node{ .hight = 12, .width = 13, .head = true, .tail = false, .direction = UP}
        ));
  player_nodes.push_back(std::make_unique<Node>(
        Node{ .hight = 13, .width = 13, .head = false, .tail = false}
        ));
  // tail
  player_nodes.push_back(std::make_unique<Node>(
        Node{ .hight = 14, .width = 13, .head = false, .tail = false}
        ));

  player_nodes.push_back(std::make_unique<Node>(
        Node{ .hight = 15, .width = 13, .head = false, .tail = false}
        ));

  player_nodes.push_back(std::make_unique<Node>(
        Node{ .hight = 16, .width = 13, .head = false, .tail = true}
        ));

  player_nodes[0].get()->next = player_nodes[1].get();
  player_nodes[1].get()->next = player_nodes[2].get();
  player_nodes[2].get()->next = player_nodes[3].get();
  player_nodes[3].get()->next = player_nodes[4].get();
}

void move(direction_t direction) {
  int prev_hight = player_nodes[0].get()->hight;
  int prev_width = player_nodes[0].get()->width; 

  Node *node = player_nodes[0].get();
  switch(direction) {
    case UP:
      if (node->hight - 1 == node->next->hight) { return; }

      if (node->hight - 1 < 0) {
        node->hight = 17;
      } else {
        node->hight--;
      }
      break;
    case DOWN: 
      if (node->hight + 1 == node->next->hight) { return; }

      if (node->hight + 1 > 17) {
        node->hight = 0;
      } else {
        node->hight++;
      }
      break;
    case RIGHT:
      if (node->width + 1 == node->next->width) { return; }

      if (node->width + 1 > 31) {
        node->width = 0;
      } else {
        node->width++;
      }
      break;
    case LEFT:
      if (node->width - 1 == node->next->width) { return; }

      if (node->width - 1 < 0) {
        node->width = 31;
      } else {
        node->width--;
      }
      break;
  }

  while (node->next != NULL) {
    Node copy = *node->next;

    node = node->next;
    node->hight = prev_hight;
    node->width = prev_width;

    prev_hight = copy.hight;
    prev_width = copy.width;
  }

  map[prev_hight][prev_width] = 0;
}

void move_player(direction_t direction) {
  switch(direction) {
    case UP: {
      move(direction);
      break;
    }
    case DOWN: {
      move(direction);
      break;
    }
    case RIGHT: {
      move(direction);
      break;
    }
    case LEFT: {
      move(direction);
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
  set_player();

  while (running) {
    SDL_Event event;

    for (int i = 0; i < size; i++) {
      Node *node = player_nodes[i].get();
      int y = node->hight;
      int x = node->width;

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

    printf("Player HEAD: %d - %d\n", player_nodes[0].get()->hight, player_nodes[0].get()->width);
    printf("Player MID: %d - %d\n", player_nodes[1].get()->hight, player_nodes[1].get()->width);
    printf("Player TAIL: %d - %d\n\n", player_nodes[2].get()->hight, player_nodes[2].get()->width);
    SDL_RenderPresent(renderer);
  }

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
