# Mittel grammar

- Statements are shortened to `stms` and expressions are shortened to `expr`.
- In this document options are separated by `|` and optionals are placed inside `[` and `]`.
Meaning inside section can be left blank or provided by what is in this document specified as correct grammar.
- Tokens are separated with `::`.
- `....` means repeating the left from 1 to N.

- `block` - starts with `{` (`cob`) and ends with `}` (`ccb`), containing zero or more statements (`cob :: [ stms_list ] :: ccb`).

- `expr` - constructed out of literals, identifiers, conditional- and math operators. Is placed inside `rob` and `rcb` when grouping or used inside conditional and loop headers.
- `expr_list` - is a list of expressions concatenated by binary operators. Each but the first `expr` depends on the `expr` left of it.

- `stms` - a single statement constructed out of keywords, delimiters, punctuation, literals and identifiers. Simple statements (declarations, assignments, `ret`, `cont`, `break`) are placed inside a `block` and terminated with `;` (`semi`). Compound statements (`if`, `else`, `loop`, `for`) attach to a `block` without needing a trailing `semi`.
- `stms_list` - a sequence of one or more `stms` inside a `block` (`stms :: ....`). Each statement is independent of adjacent statements.

## Tokens

Delimiters, punctuation, and operators map source lexemes to token types used by the lexer and parser (for example, `{` is a lexeme with token type `cob`).

### Keyword:
    "ret" - ret           "int" - int           "void" - void
    "str" - str           "if" - if             "else" - else
    "loop" - loop         "for" - for           "fn" - fn
    "continue" - cont     "break" - break,

Some keywords are dependant of the other keywords. For example there cannot be `else` without `if` + `block` preceding it.
`cont` and `break` can only be found inside `blocks` following `loop` and `for` statements. 

### Delimiters and Punctuation:
    "(" - rob     ")" - rcb     "{" - cob
    "}" - ccb     ";" - semi    "=>" - arrow
    "," - comma,  "=" - mov

### Math operators:
    "+" - add     "-" - sub     "*" - mul
    "/" - div    "++" - inc   "--" - dec 

### Binary operators:
    "||" - or     "&&" - and

### Conditional operators
    "==" - equ    "<" - smth    ">" - bith
    "<=" - smorth ">=" - biorth "!=" - not

### Literals and Identifiers:
    ident, str_lit, int_lit

`str_lit` must be enclosed with `"`.

## Operator precedence

Ordered from highest precedence to lowest precedence:

1. `int_lit | str_lit | ident | rob :: expr_list :: rcb`
2. `sub | inc | dec` (prefix unary)
3. `mul | div`
4. `add | sub`
5. `equ | not | smth | bith | smorth | biorth`
6. `and`
7. `or`

## Productions

This should be read as "product:" followed with the different ways of constructing the product.

- `program`:
  `fn_decl` :: `....`

- `param`:
  `int` :: `ident` :: `mov` :: `int_lit` :: `semi`
| `str` :: `ident` :: `mov` :: `str_lit` :: `semi`
| `int` :: `ident` :: `comma` :: `ident` :: `....` :: `mov` :: `int_lit` :: `semi`  notes: All `idents` initialized with the same literal.
| `str` :: `ident` :: `comma` :: `ident` :: `....` :: `mov` :: `str_lit` :: `semi`  notes: All `idents` initialized with the same literal.

After `param` is declared it can be noted to by using its `ident`. Thus identifiers are unique in its own scope level.

- `fn_params`:
  `rob` :: `int | str` :: `ident` :: `rcb`
| `rob` :: `int | str` :: `ident` :: `comma` :: `int | str` :: `ident` :: `....` :: `rcb`
| `rob` :: `rcb`

- `fn_decl`:
`fn` :: `int | str | void` :: `ident` :: `fn_params` :: `arrow` :: `block`

- `stms`:
  `param`
| `assign_stms`
| `ret_stms`
| `cont_stms`
| `break_stms`
| `if_stms`
| `else_stms`
| `loop_stms`
| `for_stms`


- `assign_stms`:
  `ident` :: `mov` :: `int_lit | math_stms | ident` :: `semi`

- `math_stms`:
  `inc` :: `ident` :: `semi`
| `dec` :: `ident` :: `semi`
| `ident` :: `mul | div | add | sub` :: `ident | int literal`
Math statements are as long as there are `int_liters` or `identifier` separated by `add | sub | mul | div`

- `ret_stms`:
  `ret` :: `[ expr_list ]` :: `semi`

- `cont_stms`:
  `cont` :: `semi`  notes: Only valid inside `block` following `loop` or `for`. Starts new cycle at the top of the function.

- `break_stms`:
  `break` :: `semi`  notes: Only valid inside `block` following `loop` or `for`. Exits loop instantly.

- conditional statements:
`if` :: `rob` :: `expr_list` :: `rcb` :: `block`
| `else` :: `block`
| `else` :: `if` :: `rob` :: `expr_list` :: `rcb` :: `block`

- loop statements:
`loop` :: `rob` :: `expr` :: `rcb` :: `block`  notes: Repeats `block` for the count evaluated in `expr` (for example, `loop(5)` runs 5 times). Mutating an identifier used in `expr` inside `block` (such as `loop(number) { ++number; }`) extends the iteration target dynamically as the loop runs.

| `for` :: `rob` :: `[ param | assign_stms ]` :: `[ expr ]` :: `semi` :: `[ math_stms ]` :: `rcb` :: `block`
