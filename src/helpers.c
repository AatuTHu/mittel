#include "mittel.h"

int _return_latest_lexeme_id() { return lines.line_count; }
int _return_latest_token_id() {
  int lid = _return_latest_lexeme_id();
  return lines.l[lid].token_count;
}

int _return_prev_lexeme_id() {

  if (_return_latest_lexeme_id() == 0) {
    return 0;
  }
  return _return_latest_lexeme_id() - 1;
}

int _return_prev_token_id() {
  if (_return_latest_token_id() == 0) {
    return 0;
  }
  return _return_latest_token_id() - 1;
}
