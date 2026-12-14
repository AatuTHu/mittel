#include "mittel.h"
#include <stdio.h>
#include <stdlib.h>

struct token_t **token_table = NULL;
struct ast_t **ast_table = NULL;

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "No source file given\n");
    fprintf(stderr, "Try again like lacc <path_to_file.mtl>\n");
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

  if (run_parser() == EXIT_FAILURE) {
    fprintf(stderr, "Failed to parse");
    free(content_buffer);

    return EXIT_FAILURE;
  }

  for (int tid = 0; tid < token_count; tid++) {

    struct token_t *t = token_table[tid];

    printf("[MAIN][INFO]: Token %d at line: %d type is: ", tid, t->line_n);

    int arr_size = sizeof(types) / sizeof(types[0]);
    for (int k = 0; k < arr_size; k++) {
      if (t->type == types[k].type) {
        printf("%s\n", types[k].lexeme);
        break;
      }

      if (t->type == ident) {
        printf("ident %s\n", t->svalue);
        break;
      }

      if (t->type == int_lit) {
        printf("%d\n", t->nvalue);
        break;
      }

      if (t->type == str_lit) {
        printf(" %s\n", t->svalue);
        break;
      }
    }
  }

  /*for (int i = 0; i < lines.line_count; i++) {
    printf("[MAIN][INFO]: Line index: %d\n", i);
    printf("[MAIN][INFO]: Token count: %d\n", lines.l[i].token_count);

    for (int t = 0; t < lines.l[i].token_count; t++) {
      printf("[MAIN][INFO]: Token %d type is: ", t);

      int arr_size = sizeof(types) / sizeof(types[0]);
      for (int k = 0; k < arr_size; k++) {
        if (lines.l[i].token_table[t].type == types[k].type) {
          printf(" %s\n", types[k].lexeme);
          break;
        }

        if (lines.l[i].token_table[t].type == ident) {
          printf(" ident: %s\n", lines.l[i].token_table[t].svalue);
          break;
        }

        if (lines.l[i].token_table[t].type == fn &&
            lines.l[i].token_table[t].is_string) {
          printf(" fn: %s\n", lines.l[i].token_table[t].svalue);
          break;
        }

        if (lines.l[i].token_table[t].type == int_lit) {
          printf(" int_lit: %d\n", lines.l[i].token_table[t].nvalue);
          break;
        }

        if (lines.l[i].token_table[t].type == str_lit) {
          printf(" str_lit: %s\n", lines.l[i].token_table[t].svalue);
          break;
        }
      }
    }
  }*/

  free(content_buffer);
  return EXIT_SUCCESS;
}
