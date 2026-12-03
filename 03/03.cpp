#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
  int32_t line_count;
  char *input = LoadFileText("input.txt");
  char **split_input = LoadTextLines(input, &line_count);
  uint32_t square_count = 0;
  for (uint32_t line_i = 0; line_i < line_count; line_i++) {
    for (uint32_t row_i = 0; split_input[line_i][row_i]; row_i++) {
      if (split_input[line_i][row_i] == '#') {
        for (uint32_t candidate_upper_right_i = row_i + 1;
             split_input[line_i][candidate_upper_right_i];
             candidate_upper_right_i++) {
          if (split_input[line_i][candidate_upper_right_i] == '#') {
            uint32_t candidate_height = candidate_upper_right_i - row_i;
            if (line_i + candidate_height < line_count) {
              if (split_input[line_i + candidate_height][row_i] == '#' &&
                  split_input[line_i + candidate_height]
                             [candidate_upper_right_i] == '#') {
                square_count++;
              }
            }
          }
        }
      }
    }
  }
  printf("%d\n", square_count);
}
