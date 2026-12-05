#include <assert.h>
#include <math.h>
#include <raylib.h>
#include <regex.h>
#include <stdio.h>

enum class InstructionType { Append, Mult, Div, Replace, Octal, Bksp };

struct InstructionPattern {
  InstructionType instruction_type;
  const char *pattern;
};

struct Instruction {
  InstructionType type;
  uint32_t n1;
  uint32_t n2;
};

struct BagOfNumbers {
  uint32_t registered_number_count;
  uint32_t unique_numbers[100000];
};

const InstructionPattern INSTRUCTION_PATTERNS[] = {
    InstructionPattern{.instruction_type = InstructionType::Append,
                       .pattern = "\\[([0-9]+)\\]"},
    InstructionPattern{.instruction_type = InstructionType::Mult,
                       .pattern = "\\[\\*([0-9]+)\\]"},
    InstructionPattern{.instruction_type = InstructionType::Div,
                       .pattern = "\\[/([0-9]+)\\]"},
    InstructionPattern{.instruction_type = InstructionType::Replace,
                       .pattern = "\\[([0-9]+)->([0-9]+)\\]"},
    InstructionPattern{.instruction_type = InstructionType::Octal,
                       .pattern = "\\[oct\\]"},
    InstructionPattern{.instruction_type = InstructionType::Bksp,
                       .pattern = "\\[bksp\\]"},
};

uint32_t Power(uint32_t n, uint32_t exp) {
  if (exp == 0) {
    return 1;
  }

  return n * Power(n, exp - 1);
}

uint32_t append(uint32_t a, uint32_t b) { return a == 0 ? b : a * 10 + b; }

uint32_t replace(uint32_t n, uint32_t a, uint32_t b) {
  if (n == 0 && a == 0) {
    return b;
  }

  uint32_t result = 0;
  for (uint32_t i = 0; n >= Power(10, i); i++) {
    uint32_t digit = (n / Power(10, i)) % 10;
    uint32_t new_digit = (digit == a) ? b : digit;
    result += new_digit * Power(10, i);
  }
  return result;
}

uint32_t octal(uint32_t n) {
  uint32_t result = 0;
  uint32_t amount_added_dec = 0;
  for (uint32_t i = 0; amount_added_dec != n; i++) {
    uint32_t pow_oct = Power(8, i);
    uint32_t digit_oct = (n / Power(8, i)) % 8;
    amount_added_dec += digit_oct * pow_oct;
    result += digit_oct * Power(10, i);
  }
  return result;
}

uint32_t bksp(uint32_t n) { return n / 10; }

uint32_t GetNumberFromMatch(char *instruction_string, regmatch_t m) {
  uint32_t result = 0;
  uint32_t match_len = m.rm_eo - m.rm_so;
  for (regoff_t i = 0; i < match_len; i++) {
    char c = instruction_string[m.rm_eo - 1 - i];
    result += pow(10, i) * uint32_t(c - '0');
  }
  return result;
}

void AddUniqueNumbers(BagOfNumbers *numbers, Instruction *instructions,
                      uint32_t instruction_ct, uint32_t remaining_presses,
                      uint32_t acc) {
  if (remaining_presses == 0) {
    assert(numbers->registered_number_count < sizeof(*numbers));
    for (uint32_t i = 0; i < numbers->registered_number_count; i++) {
      if (numbers->unique_numbers[i] == acc) {
        return;
      }
    }

    numbers->unique_numbers[numbers->registered_number_count++] = acc;
    return;
  }

  for (uint32_t instruction_i = 0; instruction_i < instruction_ct;
       instruction_i++) {
    Instruction instr = instructions[instruction_i];
    uint32_t n;
    switch (instr.type) {
    case (InstructionType::Append): {
      n = append(acc, instr.n1);
      break;
    }
    case (InstructionType::Mult): {
      n = acc * instr.n1;
      break;
    }
    case (InstructionType::Div): {
      n = acc / instr.n1;
      break;
    }
    case (InstructionType::Replace): {
      n = replace(acc, instr.n1, instr.n2);
      break;
    }
    case (InstructionType::Octal): {
      n = octal(acc);
      break;
    }
    case (InstructionType::Bksp): {
      n = bksp(acc);
      break;
    }
    default: {
      assert(false);
    }
    }

    AddUniqueNumbers(numbers, instructions, instruction_ct,
                     remaining_presses - 1, n);
  }
}

uint32_t UniqueNumberSum(Instruction *instructions, uint32_t instruction_ct,
                         uint32_t remaining_presses) {
  BagOfNumbers bag_of_numbers = {};
  AddUniqueNumbers(&bag_of_numbers, instructions, instruction_ct,
                   remaining_presses, 0);
  uint32_t unique_number_sum = 0;
  for (uint32_t i = 0; i < bag_of_numbers.registered_number_count; i++) {
    unique_number_sum += bag_of_numbers.unique_numbers[i];
  }
  return unique_number_sum;
}

int main() {
  char *input = LoadFileText("input.txt");
  int32_t instruction_count;
  char **instr_strs = TextSplit(input, ' ', &instruction_count);
  Instruction instructions[instruction_count];
  uint32_t num_patterns =
      sizeof(INSTRUCTION_PATTERNS) / sizeof(InstructionPattern);

  for (uint32_t instr_i = 0; instr_i < instruction_count; instr_i++) {
    char *instruction_str = instr_strs[instr_i];
    for (uint32_t instr_pattern_i = 0; instr_pattern_i < num_patterns;
         instr_pattern_i++) {
      InstructionPattern instr_pattern = INSTRUCTION_PATTERNS[instr_pattern_i];
      regex_t regex;
      // Note: first is the whole thing, second and third are capture groups.
      regmatch_t match[3];
      if (regcomp(&regex, instr_pattern.pattern, REG_EXTENDED)) {
        assert(false);
      }
      int32_t result = regexec(&regex, instruction_str, 3, match, 0);
      // Note: result is 0 for a match
      if (!result) {
        Instruction *instruction = instructions + instr_i;
        instruction->type = instr_pattern.instruction_type;
        switch (instr_pattern.instruction_type) {
        case (InstructionType::Append): {
          instruction->n1 = GetNumberFromMatch(instruction_str, match[1]);
          break;
        }
        case (InstructionType::Mult): {
          instruction->n1 = GetNumberFromMatch(instruction_str, match[1]);
          break;
        }
        case (InstructionType::Div): {
          instruction->n1 = GetNumberFromMatch(instruction_str, match[1]);
          break;
        }
        case (InstructionType::Replace): {
          instruction->n1 = GetNumberFromMatch(instruction_str, match[1]);
          instruction->n2 = GetNumberFromMatch(instruction_str, match[2]);
          break;
        }
        case (InstructionType::Octal): {
          break;
        }
        case (InstructionType::Bksp): {
          break;
        }
        }
        break;
      } else if (result != REG_NOMATCH) {
        assert(false);
      }
      regfree(&regex);
    }
  }

  uint32_t part_1 = UniqueNumberSum(instructions, instruction_count, 3);
  printf("%d\n", part_1);
}
