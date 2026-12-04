#ifndef MITTEL_H
#define MITTEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS_PER_LEXEME 100
#define INITIAL_LINES_ARRAY_SIZE 500

enum token_type { // C keywords start with _
  ident,
  int_lit,
  str_lit,
  char_lit,
  float_lit,
  _int,
  _void,
  str,
  _break,
  _continue,
  _case,
  _default,
  _if,
  _else,
  _switch,
  mov,    // =
  add,    // +
  sub,    // -
  mul,    // *
  _div,   // /
  loop,   // loop
  floop,  // for loop
  wloop,  // while loop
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
  inc1,  //++
  sub1,  //--
};

typedef struct {
  const char *lexeme;
  enum token_type type;
} KeywordMap;

static const KeywordMap keywords[] = {
    {"ret", ret},     {"int", _int},   {"void", _void}, {"str", str},
    {"if", _if},      {"else", _else}, {"loop", loop},  {"for", floop},
    {"while", wloop}, {"=", mov},      {"+", add},      {"-", sub},
    {"*", mul},       {"/", _div},     {"(", rob},      {")", rcb},
    {"{", cob},       {"}", ccb},      {";", semi},     {"==", equ},
    {"<", smth},      {">", bith},     {"<=", smorth},  {">=", biorth},
    {"fn", fn},       {"=>", arrow},   {"++", inc1},    {"--", sub1},
};

struct token {
  int tid;
  enum token_type type;
  bool is_string;
  int nvalue;
  char *svalue;
};

struct line {
  int lid; // line identifier
  int token_count;
  struct token token_table[MAX_TOKENS_PER_LEXEME];
  int line_n; // line number
};

struct lines_t {
  struct line *l;
  int line_count;
  int lc_capacity;
};

extern struct lines_t lines;

int run_lexer(char *file_stream, long file_size);
int run_parser();
int open_file(char *filename);
int read_file_to_buffer(char *content_buffer);

int _return_latest_lexeme_id();
int _return_latest_token_id();
int _return_prev_lexeme_id();
int _return_prev_token_id();

#endif
