#include "mittel.h"
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool is_keyword(char *word) {
  int arr_size = sizeof(keywords) / sizeof(keywords[0]);
  for (int i = 0; i < arr_size; i++) {
    if (strcmp(word, keywords[i].lexeme) == 0) {
      return true;
    }
  }
  return false;
}

static void _create_tokken(char *word) {

  int lex_id = _return_latest_lexeme_id();
  int token_id = _return_latest_token_id();

  // printf("[LEXER][ANALYZE_LINE]: Line count: %d\n", lex_id);
  // printf("[LEXER][ANALYZE_LINE]: Token count: %d\n", token_id);

  struct token *t = &lines.l[lex_id].token_table[token_id];

  memset(t, 0, sizeof(struct token));
  t->tid = token_id;

  int arr_size = sizeof(keywords) / sizeof(keywords[0]);

  for (int i = 0; i < arr_size; i++) {
    if (strcmp(word, keywords[i].lexeme) == 0) {
      t->type = keywords[i].type;
      lines.l[lex_id].token_table[token_id] = *t;
      lines.l[lex_id].token_count++;
      return;
    }
  }

  if (isdigit(word[0])) {
    t->nvalue = atoi(word);
    t->type = int_lit;
    lines.l[lex_id].token_table[token_id] = *t;
    lines.l[lex_id].token_count++;
    return;
  }

  int word_len = strlen(word);

  if (word_len > 0) {
    t->svalue = malloc(word_len + 1);
    memcpy(t->svalue, word, strlen(word));
    t->svalue[word_len] = '\0';
    t->is_string = true;
  }

  if (_return_prev_token_id() == 0) {
    t->type = fn;
  } else if (lines.l[lex_id].token_table[_return_prev_token_id()].type == rob) {
    t->type = str_lit;
  } else {
    t->type = ident;
  }

  /*printf("[_CREATE_TOKKEN]: Token created with the following attributes: \n");
  printf("[_CREATE_TOKKEN]: Tid: %d\n", t->tid);
  printf("[_CREATE_TOKKEN]: Type: %d\n", t->type);
  printf("[_CREATE_TOKKEN]: Is_string: %d\n", t->is_string);
  printf("[_CREATE_TOKKEN]: N_value: %d\n", t->nvalue);
  printf("[_CREATE_TOKKEN]: S_value: %s\n", t->svalue);*/

  lines.l[lex_id].token_table[token_id] = *t;
  lines.l[lex_id].token_count++;
}

static void analyze_line(char *line, int line_length) {

  // printf("[LEXER][ANALYZE_LINE]: Received line: %s\n", line);

  int word_pos = 0;
  char *word = malloc(line_length);

  if (word == NULL) {
    fprintf(stderr, "Unable to allocate word buffer");
  }

  memset(word, 0, line_length);

  for (int i = 0; i < line_length; i++) {

    char c = line[i];
    char next_c = line[i + 1];

    // printf("[LEXER][ANALYZE_LINE]: _cur_c: %c\n", c);
    // printf("[LEXER][ANALYZE_LINE]: next_c: %c\n", next_c);
    // printf("[LEXER][ANALYZE_LINE]: state of word buffer: %s\n", word);

    if (c == '\0')
      break;

    if (c == ' ' && next_c == ' ') {
      printf("[LEXER][ANALYZE_LINE]: Skipping a double space\n");
      continue;
    }

    if (c == '\n') {
      continue;
    }

    if (is_keyword(&c)) {
      printf(
          "[LEXER][ANALYZE_LINE]: Char was a keyword: %c, word length: %ld\n",
          c, strlen(word));

      if (word_pos != 0) {
        printf("[LEXER][ANALYZE_LINE]: Sending word: %s\n", word);
        _create_tokken(word);
        memset(word, 0, line_length);
        word_pos = 0;
      }

      word[0] = c;
      word[1] = '\0';

      _create_tokken(word);

      memset(word, 0, line_length);
      word_pos = 0;

      if (c == ';') {
        break;
      }

      continue;
    }

    if (c != ' ') {
      // printf("[LEXER][ANALYZE_LINE]: Saving char: %c\n", c);
      word[word_pos] = c;
      word_pos++;
    }

    if (c == '"') {
      i++;
      for (int s = i; s < line_length; s++) {
        char temp_c = line[s];

        if (temp_c == '\0') {
          break;
        }

        if (temp_c == '"') {
          printf("[LEXER][ANALYZE_LINE]: word atm: %s\n", word);
          word[word_pos] = temp_c;
          word_pos++;
          word[word_pos] = '\0';
          _create_tokken(word);

          memset(word, 0, line_length);
          word_pos = 0;
          break;
        }

        i++;
        word[word_pos] = temp_c;
        word_pos++;
      }

      continue;
    }

    if (next_c == ' ' || next_c == ';') {
      _create_tokken(word);
      memset(word, 0, line_length);
      word_pos = 0;
    }
  }

  free(word);
}

int run_lexer(char *file_stream, long file_size) {

  lines.l = malloc(INITIAL_LINES_ARRAY_SIZE * sizeof(struct line));
  if (lines.l == NULL) {
    return EXIT_FAILURE;
  }
  lines.lc_capacity = INITIAL_LINES_ARRAY_SIZE;

  int lb_pos = 0;
  int current_char = 0;
  char *line_buffer = malloc(file_size + 1);

  if (line_buffer == NULL) {
    fprintf(stderr, "Could not allocate a buffer");
    return EXIT_FAILURE;
  }

  while (1) {
    char c = file_stream[current_char];
    if (c == '\0') {
      char endl[2] = {'@', '\0'};
      analyze_line(endl, strlen(endl));
      break;
    }

    if (c == '\t') {
      current_char++;
      continue;
    }

    if (c == ';' || c == '\n') {
      line_buffer[lb_pos] = c;
      lb_pos++;
      line_buffer[lb_pos] = '\0';

      analyze_line(line_buffer, strlen(line_buffer));
      lines.line_count++;
      printf("[LEXER][RUN_LEXER]: File line count: %d\n", lines.line_count);

      memset(line_buffer, 0, file_size);
      lb_pos = 0;
      current_char++;

      if (file_stream[current_char] == '\n') {
        current_char++;
      }

      continue;
    }

    line_buffer[lb_pos] = c;
    lb_pos++;
    current_char++;
  }

  free(line_buffer);
  return EXIT_SUCCESS;
}
