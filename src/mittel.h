#ifndef MITTEL_H
#define MITTEL_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_TOKEN_CAP 200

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

int run_lexer(char *file_stream, long file_size);
int open_file(char *filename);
int read_file_to_buffer(char *content_buffer);

#endif
