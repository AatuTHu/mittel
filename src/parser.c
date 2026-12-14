#include "mittel.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int cur_tid;
static int ast_capacity;
int ast_count;

static const char *print_type(enum token_type t) {

  int arr_size = sizeof(types) / sizeof(types[0]);
  for (int k = 0; k < arr_size; k++) {
    if (t == types[k].type) {
      return types[k].lexeme;
    }

    if (t == ident) {
      return "ident";
    }

    if (t == int_lit) {
      return "int_lit";
    }

    if (t == str_lit) {
      return "str_lit";
    }
  }

  return "";
}

static struct token_t *advance() { return token_table[++cur_tid]; }
static struct token_t *current() { return token_table[cur_tid]; }
static struct token_t *peek() { return token_table[cur_tid + 1]; }

static bool expect(enum token_type t) {
  if (peek()->type != t) {
    printf("Expected type: %s but the next type was: %s\n", print_type(t),
           print_type(peek()->type));
    exit(EXIT_FAILURE);
  }
  cur_tid++;
  return peek()->type == t;
}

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

static struct ast_t *parse_block() {
  struct ast_t *block = allocate_node();
  return block;
}

static struct ast_t *parse_fn_params() {
  struct ast_t *fn_param = allocate_node();
  return fn_param;
}

static struct ast_t *parse_fn() {
  printf("[PARSER][FN]: Starting to parse a function\n");
  struct ast_t *fn = allocate_node();
  fn->node_type = n_fn;

  struct token_t *t = advance();

  if (t->type != _int && t->type != str && t->type != _void) {
    printf("[PARSER][FN]: Tried to declare function without a return type at "
           "line: %d. The type was %s\n",
           t->line_n, print_type(t->type));
    exit(EXIT_FAILURE);
  }

  printf("[PARSER][FN]: Fn ret type is: %s\n", print_type(t->type));
  fn->token_type = t->type;
  expect(ident);
  printf("[PARSER][FN]: Fn name is: %s\n", current()->svalue);
  fn->svalue = current()->svalue;
  advance();

  expect(rob);

  if (peek()->type != rcb) {
    printf("[PARSER][FN]: Fn has param declarations\n");
    fn->left = parse_fn_params();
  }

  advance();
  expect(arrow);
  expect(cob);

  printf("[PARSER][FN]: Parsing function block now\n");
  fn->right = parse_block();

  printf("[PARSER][FN]: Function parsed\n");
  return fn;
}

int run_parser() {

  while (peek()->type != _EOF) {
    struct token_t *t = current();
    if (t->type == fn) {
      grow_ast_table();
      ast_table[ast_count] = parse_fn();
      ast_count++;
    }
    advance();
  }
  return EXIT_SUCCESS;
}
