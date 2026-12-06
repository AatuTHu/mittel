# Mittel Grammar

## Notation

- `stms` = statement; `expr` = expression; `list_expr` = logical chain (`&&` / `||`).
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
  - `ret` with an `list_expr` is valid in `int` and `str` functions; bare `ret;` is valid in `void` functions.
2. Function parameter declaration.
  - `fn_params` can be declared with initial value or if left without initial value the `fn_params` are then initialized as 0 for `int` or `NULL` for `str`.

## Operator Precedence (Highest to Lowest)

1. Primary & Calls: `int_lit | str_lit | ident | call_expr | rob :: list_expr :: rcb`
2. Prefix & Postfix Unary: `( sub :: primary ) | ( primary :: ( inc | dec ) )`
3. Multiplicative: `mul | div`
4. Additive: `add | sub`
5. Relational: `equ | not | smth | bith | smorth | biorth`
6. Logical AND: `and`
7. Logical OR: `or`

## Productions

- `program`:
  `fn_decl` :: `....`

- `fn_params`:
  `rob` :: `[ ( int | str ) :: ident :: [ mov :: ( int_lit | str_lit) ] :: [ comma :: ( int | str ) :: ident :: [ mov ::( int_lit | str_lit) ] .... ] ]` :: `rcb`

- `fn_decl`:
  `fn` :: `( int | str | void )` :: `ident` :: `fn_params` :: `arrow` :: `block`

- `block`:
  `cob` :: `[ stms_list ]` :: `ccb`

- `stms_list`:
  `stms` :: `....`

- `expr`:
| `unary_expr`
| `mul_expr`
| `add_expr`
| `rel_expr`
| `expr`
| `list_expr`
| `call_expr`

- `unary_expr`:
  `sub` :: `unary_expr`
| `primary` :: `[ inc | dec ]`

- `mul_expr`:
  `unary_expr` :: `[ ( mul | div ) :: unary_expr :: .... ]`

- `add_expr`:
  `mul_expr` :: `[ ( add | sub ) :: mul_expr :: .... ]`

- `rel_expr`:
  `add_expr` :: `[ ( equ | not | smth | bith | smorth | biorth ) :: add_expr ]`

- `expr`:
  `rel_expr`

- `list_expr`:
  `expr` :: `[ ( and | or ) :: expr :: .... ]`

- `call_expr`:
  `ident` :: `rob` :: `[ list_expr :: [ comma :: list_expr :: .... ] ]` :: `rcb`

- `stms`:
  `assign_stms`
| `inc_dec_stms`
| `call_stms`
| `math_stms`
| `ret_stms`
| `cont_stms`
| `break_stms`
| `if_stms`
| `loop_stms`

- `assign_stms`:
  `ident` :: `mov` :: `expr` :: `semi`

- `inc_dec_core`:
  `ident` :: `( inc | dec )`

- `inc_dec_stms`:
  `inc_dec_core` :: `semi`

- `call_stms`:
  `call_expr` :: `semi`

- `math_atom`:
  `int_lit`
| `ident`
| `call_expr`

- `math_stms`:
  `math_expr` :: `semi`

- `ret_stms`:
  `ret` :: `[ list_expr ]` :: `semi`

- `cont_stms`:
  `cont` :: `semi`

- `break_stms`:
  `break` :: `semi`

- `if_stms`:
  `if` :: `rob` :: `list_expr` :: `rcb` :: `block` :: `[ else :: if :: rob :: list_expr :: rcb :: block :: .... ]` :: `[ else :: block ]`

- `loop_stms`:
  `loop` :: `rob` :: `( inc_dec_core | ident  )` :: `rcb` :: `block`

- `primary`:
  `int_lit`
| `str_lit`
| `ident`
| `call_expr`
| `rob` :: `list_expr` :: `rcb`

