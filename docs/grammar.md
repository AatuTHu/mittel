# Mittel Grammar

## Notation

- `stms` = statement; `expr` = expression.
- `A | B` means choose one of `A` or `B`.
- `[ A ]` means `A` is optional (zero or one occurrence).
- `A :: B` means `A` immediately followed by `B` (token or nonterminal sequence).
- `A ....` means one or more repetitions of `A` (`A` repeated 1 to N times).
- `( ... )` groups elements inside a rule.

## Lexical Rules & Tokens

Delimiters, punctuation, and operators map source lexemes to token types used by the lexer and parser.

### Keywords
- `"ret"` -> `ret`
- `"int"` -> `int`
- `"void"` -> `void`
- `"str"` -> `str`
- `"if"` -> `if`
- `"else"` -> `else`
- `"loop"` -> `loop`
- `"fn"` -> `fn`
- `"continue"` -> `cont`
- `"break"` -> `break`

### Delimiters and Punctuation
- `"("` -> `rob`
- `")"` -> `rcb`
- `"{"` -> `cob`
- `"}"` -> `ccb`
- `";"` -> `semi`
- `"=>"` -> `arrow`
- `","` -> `comma`
- `"="` -> `mov`

### Math and Unary Operators
- `"+"` -> `add`
- `"-"` -> `sub`
- `"*"` -> `mul`
- `"/"` -> `div`
- `"++"` -> `inc`
- `"--"` -> `dec`

### Binary Logical Operators
- `"||"` -> `or`
- `"&&"` -> `and`

### Conditional / Relational Operators
- `"=="` -> `equ`
- `"<"` -> `smth`
- `">"` -> `bith`
- `"<="` -> `smorth`
- `">="` -> `biorth`
- `"!="` -> `not`

### Literals and Identifiers
- `ident` — identifier (must be unique within its declaration scope level)
- `str_lit` — double-quoted string literal (`"..."`)
- `int_lit` — integer literal (non-negative digits in the lexer; negative values are formed via unary `sub`)

## Rules

1. **Control Flow Scope Rules:**
  - `cont` and `break` are valid only inside a `block` nested within a `loop` statement.
  - `else` and `else if` attach only to an immediately preceding `if` statement.
  - `ret` with an `expr_list` is valid in `int` and `str` functions; bare `ret;` is valid in `void` functions.
2. Function parameter declaration.
  - `fn_params` can be declared with initial value or if left without initial value the `fn_params` are then initialized as 0 for `int` or `NULL` for `str`.

## Operator Precedence (Highest to Lowest)

1. Calls: `call_stms`
2. Prefix & Postfix Unary: `( sub :: args ) | ( args :: ( inc | dec ) )`
3. Multiplicative: `mul | div`
4. Additive: `add | sub`
5. Relational: `equ | not | smth | bith | smorth | biorth`
6. Logical AND: `and`
7. Logical OR: `or`

## Productions

- `program` :: `(fn_decl)` :: `....` :: `EOF`

- `fn_decl`:
  `fn` :: `int | str` :: `ident` :: `mov` :: `rob` :: `[fn_param_decl]` :: `rcb` :: `arrow` :: `block`
- `fn_param_decl`:
  `(int | str` :: `ident`` :: `[mov :: int_lit | str_lit])` :: `comma)` :: `....`

- `block`:
  `cob` :: `stms` :: `ccb`

- `stms`:
  `assign_stms`
| `loop_stms`
| `if_stms`
| `call_stms`
| `cont_stms`
| `break_stms`
| `inc_dec_stms`
| `ret_stms`

- `assign_stms`:
  `int | strl` :: `ident` :: `mov` :: `expr` :: `semi`

- `loop`:
  `loop` :: `rob` :: `expr | int_lit | ident` :: `rcb` :: `cob` :: `block` :: `ccb`

- `if_stms`:
  `if` :: `rob` :: `expr_list` :: `rcb` :: `block` :: `[else` :: `if` :: `rob` :: `expr_list` :: `rcb` :: `block` :: `....` :: `else` :: `block]`

- `call_stms`:
  `ident` :: `rob` :: `args` :: `rcb` :: `semi`

- `cont_stms`:
  `cont` :: `semi`

- `break_stms`:
  `break` :: `semi`

- `inc_dec_stms`:
  `inc_dec_expr` :: `semi`

- `ret_stms`:
  `ret` :: `args`

- `args`:
  `int_lit | str_lit | ident | expr_list | call_stms`

- `expr`:
  `cond_expr`
| `lw_math_expr`
| `up_math_expr`
| `inc_dec_expr`
| `expr_list`

- `cond_expr`:
  `expr_list` :: `equ | not | smth | bith | smorth | biorth` :: `expr_list`

- `lw_math_expr`:
  `ident | int_lit` :: `sub | add` :: `ident | lit`

- `up_math_expr`:
  `ident | int_lit` :: `mul | div` :: `ident | lit`

- `inc_dec_expr`:
  `ident` :: `inc | dec`

- `expr_list`:
  `cond_expr | lw_math_expr | up_math_expr` :: `[(and | or` :: `cond_expr | lw_math_expr | up_math_expr)` :: `....]`


