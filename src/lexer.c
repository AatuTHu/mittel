#include "mittel.h"
#include <ctype.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int token_capacity = 0;
static int line_n = 1;
int token_count = 0;

static int grow_token_table() {
  if (token_count >= token_capacity) {
    int new_cap =
        (token_capacity == 0) ? INITIAL_TOKEN_CAP : token_capacity * 2;

    struct token_t **temp =
        realloc(token_table, new_cap * sizeof(struct token_t *));

    if (temp == NULL) {
      printf("[LEXER][_CREATE_TOKEN]: Unable to resize token table\n");
      return EXIT_FAILURE;
    }

    token_table = temp;
    token_capacity = new_cap;
  }

  return EXIT_SUCCESS;
}

static bool is_token_type(char c) {
  int arr_size = sizeof(types) / sizeof(types[0]);
  for (int i = 0; i < arr_size; i++) {
    if (strcmp(&c, types[i].lexeme) == 0) {
      return true;
    }
  }

  if (c == '|' || c == '&' || c == '!') {
    return true;
  }

  return false;
}

static void handle_non_keyword(char *buffer, struct token_t *new_token) {
  if (!isdigit(buffer[0])) {
    int buffer_len = strlen(buffer);

    if (buffer_len > 0) {
      new_token->svalue = malloc(buffer_len + 1);
      memcpy(new_token->svalue, buffer, strlen(buffer));
      new_token->svalue[buffer_len] = '\0';
    }
    new_token->type = ident;

    if (buffer[0] == '"') {
      new_token->type = str_lit;
    }

  } else {
    new_token->nvalue = atoi(buffer);
    new_token->type = int_lit;
  }
}

static int _create_token(char *buffer) {

  // printf("[_create_token]: Received buffer: %s\n", buffer);

  if (grow_token_table() == EXIT_FAILURE) {
    return EXIT_FAILURE;
  }

  struct token_t *new_token = malloc(sizeof(struct token_t));
  if (new_token == NULL) {
    // printf("[LEXER][_CREATE_TOKEN]: Unable to allocate space to new
    // token\n");
    return EXIT_FAILURE;
  }

  bool was_keyword = false;

  memset(new_token, 0, sizeof(struct token_t));
  int arr_size = sizeof(types) / sizeof(types[0]);

  for (int i = 0; i < arr_size; i++) {
    if (strcmp(buffer, types[i].lexeme) == 0) {
      // printf("[_create_token]: Found a match: %s\n", types[i].lexeme);
      new_token->type = types[i].type;
      was_keyword = true;
    }
  }

  if (!was_keyword) {
    handle_non_keyword(buffer, new_token);
  }

  new_token->tid = token_count;
  new_token->line_n = line_n;

  token_table[token_count] = new_token;

  token_count++;
  return EXIT_SUCCESS;
}

int run_lexer(char *file_stream, long file_size) {

  int word_pos = 0;
  int char_id = 0;
  bool reading_str_lit = false;

  char *word = malloc(file_size + 1);
  if (word == NULL) {
    fprintf(stderr, "Could not allocate a buffer");
    return EXIT_FAILURE;
  }

  while (1) {
    char c = file_stream[char_id];
    char next_c = '\0';

    if (c == '\0') {
      word[0] = '@';
      word[1] = c;
      _create_token(word);
      break;
    }

    if (char_id + 1 < file_size) {
      next_c = file_stream[char_id + 1];
    }

    if (!reading_str_lit) {
      if (c == '\n') {
        line_n++;
      }

      if (c == '\t' || c == '\n' || (c == ' ' && next_c == ' ')) {
        char_id++;
        continue;
      }
    }

    if (c == '"') {
      reading_str_lit = !reading_str_lit;
    }

    if (!reading_str_lit && is_token_type(c)) {

      if (word_pos != 0) {
        printf("[LEXER][ANALYZE_LINE]: Sending word: %s\n", word);
        _create_token(word);
        memset(word, 0, file_size);
        word_pos = 0;
      }

      // printf("[LEXER]: current char was a keyword: %c\n", c);
      word[word_pos] = c;
      word_pos++;

      if (next_c == '=' || next_c == '>' || next_c == '-' || next_c == '+') {
        // printf("[LEXER]: next_char was a keyword: %c\n", next_c);
        word[word_pos] = next_c;
        word_pos++;
        char_id++;
      }

      word[word_pos] = '\0';
      word_pos++;

      if (_create_token(word) == EXIT_FAILURE) {
        return EXIT_FAILURE;
      }

      memset(word, 0, file_size);
      word_pos = 0;
      char_id++;

      continue;
    }

    if (c != ' ') {
      word[word_pos] = c;
      word_pos++;
    }

    if (next_c == ' ' || next_c == ';') {
      word[word_pos] = '\0';
      _create_token(word);
      memset(word, 0, file_size);
      word_pos = 0;
    }
    char_id++;
  }

  free(word);
  return EXIT_SUCCESS;
}
