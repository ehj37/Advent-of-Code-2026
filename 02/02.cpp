#include <cstdlib>
#include <raylib.h>
#include <stdio.h>

uint32_t GetRoygbvIndex(char *roygbv, char c) {
  for (uint32_t i = 0; i < 6; i++) {
    if (roygbv[i] == c) {
      return i;
    }
  }
  return 0;
}

uint32_t GetRoygbvDistance(char *roygbv, char current, char target) {
  uint32_t current_i = GetRoygbvIndex(roygbv, current);
  for (uint32_t offset = 1; offset < 7; offset++) {
    if (roygbv[(current_i + offset) % 6] == target) {
      return offset;
    }
  }
  return 0;
}

int main() {
  char *input = LoadFileText("input.txt");
  char *roygbv = "roygbv";
  uint32_t total_distance = 0;
  char current = 'r';
  char *target = input;
  while (*target) {
    total_distance += GetRoygbvDistance(roygbv, current, *target);
    current = *target;
    target++;
  }
  printf("%d\n", total_distance);

  total_distance = 0;
  current = 'r';
  target = input;
  while (*target) {
    // Swap target's value with a better one if there is one!
    char *swap_char = target;
    uint32_t best_distance = GetRoygbvDistance(roygbv, current, *target);
    for (char *swap_candidate = target + 1; *swap_candidate; swap_candidate++) {
      uint32_t distance_to_swap_candidate =
          GetRoygbvDistance(roygbv, current, *swap_candidate);
      if (distance_to_swap_candidate > best_distance) {
        swap_char = swap_candidate;
        best_distance = distance_to_swap_candidate;
      }
    }
    char temp = *swap_char;
    *swap_char = *target;
    *target = temp;

    total_distance += GetRoygbvDistance(roygbv, current, *target);
    current = *target;
    target++;
  }
  printf("%d\n", total_distance);
}
