#include "vector.h"
#include <string.h>

void vector_init(line_vector *v) {
  v->data = NULL;
  v->length = 0;
  v->capacity = 0;
}

int vector_push(line_vector *v, line_info *value) {
  if (v->length == v->capacity) {
    size_t new_capacity = v->capacity == 0 ? VECTOR_INITIAL_CAPACITY
                                           : v->capacity * VECTOR_GROWTH_FACTOR;

    if (new_capacity > VECTOR_SIZE_MAX) {
      return -1;
    }

    line_info *new_data = realloc(v->data, new_capacity * sizeof(*v->data));
    if (new_data == NULL)
      return -1;

    v->data = new_data;
    v->capacity = new_capacity;
  }

  v->data[v->length++] = *value;
  return v->length;
}

int vector_insert(line_vector *v, line_info *value, int index) {
  if (vector_push(v, value) == -1) {
    // couldnt make room?
    return -1;
  }

  memmove(&v->data[index + 1], &v->data[index],
          (v->length - index - 1) * sizeof(*v->data));

  v->data[index] = *value;

  return v->length;
}

int vector_remove(line_vector *v, int index) {
  if (index < 0 || index >= v->length) {
    return -1; // invalid index
  }

  v->data[index] = (line_info){0}; // optional: clear the removed element
  v->length--;                     // decrement the length but not the capacity
  memmove(&v->data[index], &v->data[index + 1],
          (v->length - index) * sizeof(*v->data));

  return v->length;
}

void vector_free(line_vector *v) {
  if (v->data != NULL) {
    free(v->data);
    v->data = NULL;
  }
}
