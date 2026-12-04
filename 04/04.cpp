#include <cstring>
#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

const char *colors = "roygbv";

struct Instruction {
  char colors[11];
};

enum class InstructionCheckResult { Works, Impossible, TestFurther };

uint32_t Length(char *c) {
  uint32_t result = 0;
  while (*(c++)) {
    result++;
  }
  return result;
}

uint32_t Length(Instruction *i) { return Length(i->colors); }

InstructionCheckResult
CheckCandidateInstruction(char *barcode, Instruction candidate_instruction) {
  uint32_t candidate_instruction_length = 0;
  for (uint32_t i = 0; candidate_instruction.colors[i]; i++) {
    if (barcode[i] != '?' && candidate_instruction.colors[i] != barcode[i]) {
      return InstructionCheckResult::Impossible;
    }
    candidate_instruction_length++;
  }

  for (uint32_t i = 0; barcode[i]; i++) {
    if (barcode[i] == '?') {
      continue;
    }
    if (barcode[i] !=
        candidate_instruction.colors[i % candidate_instruction_length]) {
      return InstructionCheckResult::TestFurther;
    }
  }

  return InstructionCheckResult::Works;
}

struct Queue {
  Instruction instructions[1000000];
  uint32_t front;
  uint32_t back;
};

uint32_t MaxSize(Queue *q) {
  return sizeof(q->instructions) / sizeof(Instruction);
}

void PushBack(Queue *q, Instruction i) {
  q->instructions[q->back] = i;
  q->back = (q->back + 1) % MaxSize(q);
}

Instruction PopFront(Queue *q) {
  Instruction result = q->instructions[q->front];
  q->front = (q->front + 1) % MaxSize(q);
  return result;
}

uint32_t GetMinInstructionCount(char *barcode) {
  Instruction *min_instruction = 0;
  Queue *queue = (Queue *)calloc(1, sizeof(Queue));
  PushBack(queue, {});
  while (queue->front != queue->back) {
    Instruction test = PopFront(queue);
    for (char *c = (char *)colors; *c; c++) {
      Instruction new_candidate_instruction = {};
      uint32_t test_size = 0;
      for (uint32_t i = 0; test.colors[i]; i++) {
        new_candidate_instruction.colors[i] = test.colors[i];
        test_size++;
      }
      new_candidate_instruction.colors[test_size] = *c;

      InstructionCheckResult check_result =
          CheckCandidateInstruction(barcode, new_candidate_instruction);
      switch (check_result) {
      case InstructionCheckResult::Impossible: {
        // Don't add to queue
        break;
      }
      case InstructionCheckResult::TestFurther: {
        PushBack(queue, new_candidate_instruction);
        break;
      }
      case InstructionCheckResult::Works: {
        min_instruction = &new_candidate_instruction;
      }
      }
      if (min_instruction) {
        break;
      }
    }
    if (min_instruction) {
      break;
    }
  }

  uint32_t min_instruction_length = Length(min_instruction);
  free(queue);

  return min_instruction_length;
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
}
