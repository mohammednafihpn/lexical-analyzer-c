# C Lexical Analyzer

A finite-state lexical scanner implemented in C that tokenizes C source files into structured lexemes while performing line-accurate literal validation and stack-based delimiter balance checks.

## Key Features & Validations
* **Complete Token Classification:** Recognizes C keywords (`20` core keywords), identifiers, single and compound operators (`==`, `!=`, `<=`, `>=`, `&&`, `||`, `++`, `--`, `+=`, `-=`, `*=`, `/=`), special characters, string literals, and `#` preprocessor directives.
* **Comment & Whitespace Stripping:** Filters single-line (`//`) and multi-line (`/* ... */`) block comments while maintaining an accurate global line counter (`current_line`).
* **Multi-Base Numeric Literal Validation:**
  * **Binary (`0b` / `0B`):** Verifies strictly binary digits (`0`–`1`) and non-empty payloads.
  * **Hexadecimal (`0x` / `0X`):** Validates hex digits (`0`–`9`, `a`–`f`, `A`–`F`).
  * **Octal (`0...`):** Ensures digits stay strictly within `0`–`7`.
  * **Decimal & Floating-Point:** Rejects malformed identifiers starting with digits (e.g., `2age`, `123abc`) and multiple decimal points.
* **Stack-Based Delimiter Verification:** Tracks line numbers on LIFO stacks (`MAX_STACK_SIZE = 100`) to detect unmatched or unclosed parentheses `()`, curly braces `{}`, and single-line square brackets `[]`, printing ANSI red line-numbered diagnostics.

## Project Architecture
```text
├── main.c          # CLI entry point, token stream loop, and delimiter balance stacks
├── lexer.h         # TokenType enum, Token struct, macros, and function prototypes
├── lexer.c         # Character-by-character scanner, tokenizer, and numeric validators
├── input.c         # Clean sample C source file for valid tokenization testing
└── test_errors.c   # Negative test suite covering malformed literals and unclosed brackets
```

## Build & Run
Compile using GCC:
```bash
gcc main.c lexer.c -Wall -Wextra -o lexical_analyser
```

Run against the valid sample file or the error test suite:
```bash
./lexical_analyser input.c
./lexical_analyser test_errors.c
```

## Sample Terminal Output
```text
Open : input.c : Success
Parsing : input.c : Started

Preprocessor directive   : #include<stdio.h>
Keyword                  : int
Identifier               : main
Operator                 : (
Operator                 : )
Operator                 : {
Keyword                  : int
Identifier               : count
Operator                 : =
Literal                  : 10
Operator                 : ;
...
Parsing : input.c : Done
```
