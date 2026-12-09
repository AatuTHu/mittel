#include "mittel.h"
#include <stdbool.h>
#include <stdlib.h>

static int cur_tid;
static int ast_capacity;
int ast_count;

static struct token_t *consume() { return token_table[cur_tid]; }
static struct token_t *peek() { return token_table[cur_tid + 1]; }
static bool expect(enum token_type t) { return peek()->type == t; }

static int grow_ast_table() {
  if (ast_count >= ast_capacity) {
    int new_cap = (ast_capacity == 0) ? INITIAL_AST_CAP : ast_capacity * 2;

    struct ast_t **temp = realloc(ast_table, new_cap * sizeof(struct ast_t *));

    if (temp == NULL) {
      printf("[LEXER][_CREATE_TOKEN]: Unable to resize token table\n");
      return EXIT_FAILURE;
    }

    ast_table = temp;
    ast_capacity = new_cap;
  }

  return EXIT_SUCCESS;
}

static struct ast_t *allocate_node() {
  struct ast_t *node = malloc(sizeof(struct ast_t));

  if (node == NULL) {
    exit(EXIT_FAILURE);
  }

  return node;
}

static struct ast_t *parse_fn() {
  struct ast_t *fn = allocate_node();

  return fn;
}

int run_parsr() {

  while (peek()->type != _EOF) {
    if (expect(fn)) {
      grow_ast_table();
      ast_table[ast_count] = parse_fn();
      ast_count++;
    }
    consume();
  }
  return EXIT_SUCCESS;
}
