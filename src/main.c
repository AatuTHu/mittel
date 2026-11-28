#include "mittel.h"
#include <stdio.h>
#include <stdlib.h>

struct lines_t lines;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "No source file given\n");
    fprintf(stderr, "Try again like lacc <path_to_file.lac>\n");
    return EXIT_FAILURE;
  }

  int file_size = open_file(argv[1]);

  if (file_size == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }

  char *content_buffer = malloc((size_t)file_size + 1);

  if (content_buffer == NULL) {
    fprintf(stderr, "Failed to allocate buffer to read contents of the file\n");
    return EXIT_FAILURE;
  }

  if (read_file_to_buffer(content_buffer) == EXIT_FAILURE) {
    fprintf(stderr, "Reading the file in to a buffer failed!\n");
    free(content_buffer);
    return EXIT_FAILURE;
  }

  if (run_lexer(content_buffer, file_size) == EXIT_FAILURE) {
    fprintf(stderr, "Lexing the buffer failed!\n");
    free(content_buffer);
    return EXIT_FAILURE;
  }

  for (int i = 0; i < lines.line_count; i++) {
    printf("[MAIN][INFO]: Line index: %d\n", i);
    printf("[MAIN][INFO]: Token count: %d\n", lines.l[i].token_count);

    for (int t = 0; t < lines.l[i].token_count; t++) {
      printf("[MAIN][INFO]: Token %d type is: ", t);
      switch (lines.l[i].token_table[t].type) {
      case _int:
        printf(" int\n");
        break;
      case int_lit:
        printf(" int_lit\n");
        break;

      case ret:
        printf(" ret\n");
        break;
      case ident:
        printf(" identifieri: %s\n", lines.l[i].token_table[t].svalue);
        break;
      case semi:
        printf(" semicolon\n");
        break;
      case mov:
        printf(" mov operator\n");
        break;
      default:
        printf("unhandled\n");
        break;
      }
    }
  }

  free(content_buffer);
  return EXIT_SUCCESS;
}
