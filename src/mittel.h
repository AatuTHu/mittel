#ifndef MITTEL_H
#define MITTEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_TOKEN_CAP 200
#define INITIAL_AST_CAP 20

enum token_type { // C keywords start with _
  ident,
  int_lit,
  str_lit,
  _int,
  _void,
  str,
  _break,
  cont,
  _if,
  _else,
  mov,    // =
  add,    // +
  sub,    // -
  mul,    // *
  _div,   // /
  loop,   // loop
  _for,   // for loop
  rob,    // round open brackets
  rcb,    // round closing brackets
  cob,    // curly open brackets
  ccb,    // curly closing brackets
  ret,    // return
  equ,    // ==
  smth,   //<
  bith,   //>
  smorth, //<=
  biorth, //>=
  semi,   //;
  fn,
  arrow, //=>
  inc,   //++
  dec,   //--
  comma,
  _and, // &&
  _or,  //||
  _not, //!=
  _EOF,
};

typedef struct {
  const char *lexeme;
  enum token_type type;
} Token_type_map;

static const Token_type_map types[] = {
    {"ret", ret},       {"int", _int},     {"void", _void}, {"str", str},
    {"if", _if},        {"else", _else},   {"loop", loop},  {"for", _for},
    {"continue", cont}, {"break", _break}, {"fn", fn},      {"=>", arrow},
    {"=", mov},         {"+", add},        {"-", sub},      {"*", mul},
    {"/", _div},        {"(", rob},        {")", rcb},      {"{", cob},
    {"}", ccb},         {";", semi},       {"==", equ},     {"<", smth},
    {">", bith},        {"<=", smorth},    {">=", biorth},  {"++", inc},
    {"--", dec},        {",", comma},      {"&&", _and},    {"||", _or},
    {"!=", _not},       {"@", _EOF},
};

struct token_t {
  int tid;
  int line_n;
  enum token_type type;
  int nvalue;
  char *svalue;
};

extern struct token_t **token_table;
extern int token_count;

enum node_type {
  n_program,
  n_fn,
  n_args,
  n_block_param,
  n_loop,
  n_if,
  n_cond_expr,
  n_call,
  n_break,
  n_cont,
  n_dec_inc,
  n_fn_call,
  n_ret,
  n_lw_math,
  n_up_math,
};

struct ast_t {
  enum node_type node_type;
  enum token_type token_type;
  struct ast_t *left, *right;
  char *svalue;
  int nvalue;
  int line;
};

extern struct ast_t **ast_table;
extern int ast_count;

int run_lexer(char *file_stream, long file_size);
int run_parser();
int open_file(char *filename);
int read_file_to_buffer(char *content_buffer);

#endif
