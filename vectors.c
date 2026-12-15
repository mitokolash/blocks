#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char *buf;
  size_t len;
  size_t cap;
} vecchar;

#define vec_append(vec, item)                                           \
  do {                                                                  \
    if ((vec)->len >= (vec)->cap) {                                     \
      size_t newcap = (vec)->cap == 0 ? 8 : (vec)->cap * 2;             \
      void *buf = realloc((vec)->buf, newcap * sizeof(*(vec)->buf));    \
      if (!buf) abort();                                                \
      (vec)->buf = buf;                                                 \
      (vec)->cap = newcap;                                              \
    }                                                                   \
    (vec)->buf[(vec)->len++] = (item);                                  \
  } while (0)

#define vec_free(vec)    \
  do {                   \
    free((vec)->buf);    \
    (vec)->buf = NULL;   \
    (vec)->len = 0;      \
    (vec)->cap = 0;      \
  } while (0)

#define vec_print(vec)                           \
  do {                                           \
    putchar('[');                                \
    for (size_t i = 0; i < (vec)->len; ++i) {    \
      if (i != 0) printf(", ");                  \
      putchar((vec)->buf[i]);                    \
    }                                            \
    putchar(']');                                \
  } while (0)

int main(void) {
  vecchar vec = {0};
  vec_append(&vec, 'h');

  printf("vec.len = %zu\n", vec.len);
  printf("vec.buf = ");
  vec_print(&vec);
  putchar('\n');

  putchar('\n');

  vec_append(&vec, 'e');
  vec_append(&vec, 'l');
  vec_append(&vec, 'l');
  vec_append(&vec, 'o');
  vec_append(&vec, ' ');
  vec_append(&vec, 'w');
  vec_append(&vec, 'o');
  vec_append(&vec, 'r');
  vec_append(&vec, 'l');
  vec_append(&vec, 'd');

  printf("vec.len = %zu\n", vec.len);
  printf("vec.buf = ");
  vec_print(&vec);
  putchar('\n');

  vec_free(&vec);
  return 0;
}
