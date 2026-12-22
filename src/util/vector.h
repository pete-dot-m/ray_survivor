#ifndef __VECTOR_H__
#define __VECTOR_H__

#include <stdbool.h>
#include <stdlib.h>

#define VECTOR_INITIAL_CAPACITY 4
#define VECTOR_GROWTH_FACTOR 2
#define VECTOR_SIZE_MAX 100

typedef struct {
  off_t offset;
  size_t size;
} line_info;

typedef struct {
  int length;
  int capacity;
  line_info *data;
} line_vector;

void vector_init(line_vector *v);
int vector_push(line_vector *v, line_info *value);
int vector_insert(line_vector *v, line_info *value, int index);
int vector_remove(line_vector *v, int index);
void vector_free(line_vector *v);

#endif // __VECTOR_H__
