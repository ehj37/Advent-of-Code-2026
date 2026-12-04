#include <assert.h>
#include <cstring>
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

const char *colors = "roygbv";

uint32_t Length(char *c) {
  uint32_t result = 0;
  while (*(c++)) {
    result++;
  }
  return result;
}

uint32_t GetMinInstructionCount(char *barcode) {
  uint32_t barcode_length = Length(barcode);
  for (uint32_t candidate_instruction_size = 1;
       candidate_instruction_size <= barcode_length;
       candidate_instruction_size++) {
    bool works = true;
    for (uint32_t i = 0; i < candidate_instruction_size; i++) {
      char c_match = barcode[i];
      for (uint32_t j = i + candidate_instruction_size; j < barcode_length;
           j += candidate_instruction_size) {
        char cj = barcode[j];
        if (cj != '?') {
          if (c_match == '?') {
            c_match = cj;
          } else {
            if (c_match != cj) {
              // No dice.
              works = false;
              break;
            }
          }
        }
      }
      if (!works) {
        break;
      }
    };
    if (works) {
      return candidate_instruction_size;
    }
  }
  return 0;
}

int main() {
  char *input = LoadFileText("input.txt");
  int32_t barcode_count;
  char **barcodes = LoadTextLines(input, &barcode_count);
  uint32_t part_1_result = 0;
  for (uint32_t barcode_i = 0; barcode_i < barcode_count; barcode_i++) {
    char *barcode = barcodes[barcode_i];
    part_1_result += GetMinInstructionCount(barcode);
  }
  printf("%d\n", part_1_result);

  // Note: TextJoin runs into problems with
  // MAX_TEXT_BUFFER_LENGTH
  // Note: 20001 because the input text is 20000 chars + one extra for the null
  // terminator.
  char big_barcode[20001] = {};
  uint32_t big_barcode_cursor = 0;
  for (uint32_t barcode_i = 0; barcode_i < barcode_count; barcode_i++) {
    char *c = barcodes[barcode_i];
    while (*c) {
      big_barcode[big_barcode_cursor++] = *c;
      c++;
    }
  }
  uint32_t part_2_result = GetMinInstructionCount(big_barcode);
  printf("%d\n", part_2_result);
}
