#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char *name;
  char *version;
  char **depends; // Null terminated list
  char **sources; // Null terminated list
} Pkg;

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

int main(int argc, char **argv) {
  if (argc < 2) {
    fprintf(stderr, "Please give a package file to parse from.\n");
    return 1;
  }

  char *filename = argv[1];

  FILE *file = fopen(filename, "r");
  if (!file) {
    perror("fopen");
    return 1;
  }

  vecchar parsebuf = {0};

  char ch;
  int comment = 0;
  while ((ch = fgetc(file)) != EOF) {
    if (ch == '#') comment = 1;
    if (ch == '\n') comment = 0;

    if (comment) continue;

    if (ch != ';') {
      vec_append(&parsebuf, ch);
      continue;
    }

    size_t eqsign = 0;
    while (parsebuf.buf[eqsign] != '=' && eqsign < parsebuf.len) eqsign++;

    printf("Left: ");
    for (size_t i = 0; i < eqsign; i++) {
      putchar(parsebuf.buf[i]);
    }
    putchar('\n');

    printf("Right: ");
    for (size_t i = eqsign + 1; i < parsebuf.len; i++) {
      putchar(parsebuf.buf[i]);
    }
    putchar('\n');

    parsebuf.len = 0;
  }

  vec_free(&parsebuf);
  fclose(file);
  return 0;
}
