#include <cstdlib>
#include <raylib.h>
#include <stdio.h>

int main() {
  char *input = LoadFileText("input.txt");
  char *roygbiv = "roygbv";
  uint32_t total_distance = 0;
  char current = 'r';
  char *target = input;
  while (*target) {
    uint32_t current_i = 0;
    for (uint32_t i = 0; i < 6; i++) {
      if (roygbiv[i] == current) {
        current_i = i;
        break;
      }
    }
    for (uint32_t offset = 1; offset < 7; offset++) {
      if (roygbiv[(current_i + offset) % 6] == *target) {
        total_distance += offset;
        break;
      }
    }

    current = *target;
    target++;
  }
  printf("%d\n", total_distance);
}
