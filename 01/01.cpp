#include <cstdlib>
#include <iostream>
#include <raylib.h>
#include <string.h>

struct IdWithCount {
  uint32_t id;
  uint32_t count;
};

int comp(const void *a, const void *b) {
  IdWithCount *id_with_count_a = (IdWithCount *)(a);
  IdWithCount *id_with_count_b = (IdWithCount *)(b);
  if (id_with_count_a->count < id_with_count_b->count) {
    return 1;
  } else if (id_with_count_a->count > id_with_count_b->count) {
    return -1;
  } else {
    return 0;
  }
}

int comp_rev(const void *a, const void *b) {
  IdWithCount *id_with_count_a = (IdWithCount *)(a);
  IdWithCount *id_with_count_b = (IdWithCount *)(b);
  if (id_with_count_a->count > id_with_count_b->count) {
    return 1;
  } else if (id_with_count_a->count < id_with_count_b->count) {
    return -1;
  } else {
    return 0;
  }
}

int main() {
  char *input = LoadFileText("input.txt");
  int32_t line_count = 0;
  char **split_input = LoadTextLines(input, &line_count);
  uint32_t ids[line_count];
  for (int32_t line_i = 0; line_i < line_count; line_i++) {
    uint32_t id = TextToInteger(split_input[line_i]);
    ids[line_i] = id;
  }
  size_t num_unique_ids = 0;
  for (uint32_t id_i = 0; id_i < line_count; id_i++) {
    bool id_appeared_previously = false;
    for (uint32_t id_j = 0; id_j < id_i; id_j++) {
      if (ids[id_i] == ids[id_j]) {
        id_appeared_previously = true;
        break;
      }
    }
    if (!id_appeared_previously) {
      num_unique_ids++;
    }
  }
  IdWithCount id_with_counts[num_unique_ids];
  memset(id_with_counts, 0, sizeof(id_with_counts));
  for (uint32_t id_i = 0; id_i < line_count; id_i++) {
    for (uint32_t id_with_counts_i = 0; id_with_counts_i < num_unique_ids;
         id_with_counts_i++) {
      IdWithCount *id_with_count = id_with_counts + id_with_counts_i;
      if (id_with_count->count == 0) {
        *id_with_count = {.id = ids[id_i], .count = 1};
        break;
      } else if (id_with_count->id == ids[id_i]) {
        id_with_count->count += 1;
        break;
      }
    }
  }

  qsort(id_with_counts, num_unique_ids, sizeof(IdWithCount), comp);
  printf("%d\n",
         id_with_counts[0].id * id_with_counts[1].id * id_with_counts[2].id);

  qsort(id_with_counts, num_unique_ids, sizeof(IdWithCount), comp_rev);
  printf("%d\n",
         id_with_counts[0].id * id_with_counts[1].id * id_with_counts[2].id);
}
