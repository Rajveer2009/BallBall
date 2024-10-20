// Include statements
#include "../assets/Enemy.h"
#include "../assets/Player.h"
#include <gb/gb.h>
#include <rand.h>
#include <stdio.h>

// Constants
const unsigned char square_wave[] = {
    0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
};

// Global variables
int score = 0;

// Utility functions
uint8_t check_collision(uint8_t x1, uint8_t y1, uint8_t w1, uint8_t h1,
                        uint8_t x2, uint8_t y2, uint8_t w2, uint8_t h2) {
  return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

void play_sound() {
  NR52_REG = 0x80;
  NR51_REG = 0xFF;
  NR10_REG = 0x00;
  NR11_REG = 0x3F;
  NR12_REG = 0xF3;
  NR13_REG = 0x20;
  NR14_REG = 0x80;
}

void print_score() { printf("%d\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n", score); }

// Main game function
void main() {
  initrand(DIV_REG);
  set_sprite_data(0, 1, Player);
  set_sprite_data(1, 1, Enemy);
  set_sprite_tile(0, 0);
  set_sprite_tile(1, 1);

  uint8_t player_x = 80;
  uint8_t player_y = 72;
  move_sprite(0, player_x, player_y);

  uint8_t enemy_x = (rand() % 120) + 16;
  uint8_t enemy_y = (rand() % 120) + 16;
  move_sprite(1, enemy_x, enemy_y);

  SHOW_SPRITES;

  while (1) {
    switch (joypad()) {
    case J_LEFT:
      player_x -= 2;
      break;
    case J_RIGHT:
      player_x += 2;
      break;
    case J_UP:
      player_y -= 2;
      break;
    case J_DOWN:
      player_y += 2;
      break;
    case J_A:
      print_score();  
      break;
    }

    move_sprite(0, player_x, player_y);

    if (check_collision(player_x, player_y, 8, 8, enemy_x, enemy_y, 8, 8)) {
      play_sound();
      score += 1;
      enemy_x = (rand() % 120) + 16;
      enemy_y = (rand() % 120) + 16;
      move_sprite(1, enemy_x, enemy_y);
    }

    wait_vbl_done();
  }
}
