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

  uint32_t line_length = 0;
  char *c = split_input[0];
  while (*(c++)) {
    line_length++;
  }

  uint32_t square_count_but_we_rotatin_now = 0;
  // Clockwise sweep?
  for (uint32_t line_i = 0; line_i < line_count; line_i++) {
    for (uint32_t row_i = 0; split_input[line_i][row_i]; row_i++) {
      if (split_input[line_i][row_i] == '#') {
        for (uint32_t next_point_line_i = line_i;
             next_point_line_i < line_count; next_point_line_i++) {
          for (uint32_t next_point_row_i = row_i + 1;
               split_input[next_point_line_i][next_point_row_i];
               next_point_row_i++) {
            if (split_input[next_point_line_i][next_point_row_i] == '#') {
              int32_t x_diff = int32_t(next_point_row_i - row_i);
              int32_t y_diff = int32_t(next_point_line_i - line_i);
              if (line_i + x_diff < line_count &&
                  next_point_line_i + x_diff < line_count &&
                  int32_t(row_i) - y_diff >= 0 &&
                  int32_t(next_point_row_i) - y_diff >= 0) {
                if (split_input[line_i + x_diff][row_i - y_diff] == '#' &&
                    split_input[next_point_line_i + x_diff]
                               [next_point_row_i - y_diff] == '#') {
                  square_count_but_we_rotatin_now++;
                }
              }
            }
          }
        }
      }
    }
  }
  printf("%d\n", square_count_but_we_rotatin_now);
}
