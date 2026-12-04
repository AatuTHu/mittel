#include "mittel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void cut_excess_tokens(int line_id, int start_token_id) {
  struct line *l = &lines.l[line_id];

  if (l == NULL) {
    return;
  }
  printf("[PARSER][CET]: Line_id: %d \n", line_id);
  printf("[PARSER][CET]: Starting token: %d \n", start_token_id);

  for (int i = start_token_id; i < l->token_count; i++) {
    l->token_table[i] = l->token_table[i + 1];
  }

  l->token_count--;
}

static void handle_ident(struct token *prev, struct token *target,
                         struct token *next) {

  if (next != NULL && next->type == rob) {
    target->type = fn;
  }

  if (prev != NULL && prev->type == rob && target->is_string &&
      target->svalue[0] == '"') {
    target->type = str_lit;
  }
}

static void handle_mov(int line_id, struct token *prev, struct token *target,
                       struct token *next) {

  if (next != NULL && next->type == mov) {
    target->type = equ;
    cut_excess_tokens(line_id, next->tid);
    return;
  }

  if (prev != NULL && prev->type == smth) {
    prev->type = smorth;
    cut_excess_tokens(line_id, target->tid);
    return;
  }

  if (prev != NULL && prev->type == bith) {
    prev->type = biorth;
    cut_excess_tokens(line_id, target->tid);
    return;
  }
}

int run_parser() {

  if (lines.line_count == 0) {
    return EXIT_FAILURE;
  }

  printf("[PARSER][RUN_PARSER]: Line count: %d\n", lines.line_count);

  for (int l = 0; l < lines.line_count; l++) {
    struct line *current_line = &lines.l[l];

    printf("[PARSER][RUN_PARSER]: Currently analyzing lid: %d\n", l);

    if (current_line->token_count == 0) {
      continue;
    }

    for (int t = 0; t < current_line->token_count; t++) {
      struct token *prev_token = &current_line->token_table[t];
      struct token *current_token = &current_line->token_table[t];
      struct token *next_token = NULL;

      if (t - 1 > 0) {
        prev_token = &current_line->token_table[t - 1];
      }

      if (t + 1 < current_line->token_count) {
        next_token = &current_line->token_table[t + 1];
      }

      if (current_token->type == ident) {
        handle_ident(prev_token, current_token, next_token);
      }

      if (current_token->type == mov) {
        handle_mov(l, prev_token, current_token, next_token);
      }

      if (current_token->type == bith) {
        if (prev_token != NULL && prev_token->type == mov) {
          prev_token->type = arrow;
          cut_excess_tokens(l, current_token->tid);
          continue;
        }
      }

      if (current_token->type == add) {
        if (prev_token != NULL && prev_token->type == add) {
          prev_token->type = inc1;
          cut_excess_tokens(l, current_token->tid);
          continue;
        }
      }

      if (current_token->type == sub) {
        if (prev_token != NULL && prev_token->type == sub) {
          prev_token->type = sub1;
          cut_excess_tokens(l, current_token->tid);
          continue;
        }
      }
    }
  }

  return EXIT_SUCCESS;
}
