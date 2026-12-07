# N++

N++ is a statically typed, semi-compiled programming language with a syntax close to C++.
Source files are compiled to bytecode, which is executed by a stack-based virtual machine.

The project is made up of three programs:

| Program        | Role                                                     |
|----------------|----------------------------------------------------------|
| `Compiler`     | Translates `.npp` source files into a bytecode file      |
| `Interpreter`  | Loads a bytecode file and runs it on the virtual machine |
| `Disassembler` | Prints the contents of a bytecode file in readable form  |

The full language reference is in [Syntax.md](Syntax.md).

```cpp
import "math";

func fact(n: int) -> int {
    if (n <= 1) {
        return 1;
    }
    return n * fact(n - 1);
}

let values: array<int, 3> = [1, 2, 3];

for (let i: int = 0; i < 3; i++) {
    print("?! = ?", values[i], fact(values[i]));
}
```

## Building

Requirements:

- CMake 4.2.2 or newer
- A C++20 compiler (Clang, GCC or MSVC)

From the repository root:

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

All executables are written to `bin/`.

## Running the front-end test

Version 1.0.0 includes a test program that lexes and parses
[Compiler/Tests/code.npp](Compiler/Tests/code.npp) and prints the resulting syntax tree.
The program opens the file by a relative path, so it must be run from `bin/`:

```bash
cmake --build build --target Test
```

```bash
cd bin && ./Test
```

On success the program prints the syntax tree and exits with `0`. Every operator is
parenthesised, so precedence and associativity can be checked directly:

```
Program (137 statements)
Let precedence3: int = ((1 - 2) - 3)
Let logic1: bool = (((n1 < n2) and (n2 > 0)) or (n1 == 0))
Func sumArray(values: array<int, ...>, count: int) -> int
    Let total: int = 0
    For (Let k: int = 0; (k < count); (k++))
        Expr (total += values[k])
    Return total
```

If the file contains errors, each one is printed with its source line and position, and
the program exits with `1`:

```
let err1: int = ;
                ^
Parser Error: expected expression
```

## Project structure

```
Compiler/
    Lexer/          Tokenizer and token definitions
    Parser/         Pratt parser
        AST/        Syntax tree nodes (expressions and statements)
    ErrorHandler/   Error types and the error reporter
    Translator/     Bytecode opcodes
    BinaryWriter/   Bytecode file output
    Tests/          Front-end test program and sample source file
Interpreter/        Virtual machine
Disassembler/       Bytecode disassembler
Syntax.md           Language reference
```

## Versions

### Version 1.0.0

This version adds the compiler front end: the lexer, the parser and error reporting.
Code generation is not part of this release, so the `Compiler` executable does not
produce bytecode yet.

**Lexer**

- Converts source text into tokens, recording the line and column of each one.
- Recognises keywords, identifiers, integer, float, char and string literals, and all
  operators and punctuation, matching the longest operator first.
- Skips `//` and `/* */` comments.
- Reports invalid characters, malformed numbers and unterminated literals, then continues
  scanning.

**Parser**

- Pratt (top-down operator precedence) parser driven by a rule table indexed by token type.
- Precedence levels, from lowest to highest: assignment, `or`, `and`, equality,
  comparison, additive, multiplicative, unary, call / index / member access.
- Expressions: literals, variables, array literals, grouping, unary operators
  (`-`, `!`, `not`, `&`, `*`, prefix `++` and `--`), binary operators, assignment and
  compound assignment (`=`, `+=`, `-=`, `*=`, `/=`), postfix `++` and `--`, function
  calls, indexing and member access.
- Statements: `import`, variable and constant declarations (`let`, `set`), functions,
  classes with constructors and destructors, `if` / `elif` / `else`, `for`, `while`,
  `break`, `continue`, `return` and blocks.
- Types: `int`, `float`, `char`, `bool`, `array<T, N>`, `string<N>`, `ptr<T>`, open
  sizes (`...`) and class names, nested to any depth.
- Built-in `new(count, type)` allocation calls.

**Error handling**

- Errors from both stages are collected by a shared `ErrorReporter` instead of stopping
  at the first failure.
- After a syntax error the parser skips to the next statement boundary and continues,
  so a single run reports every independent error in the file.
- Every report shows the offending line, a caret under the error position, the stage
  (lexer or parser) and a message.

### Version 0.1.2

- Defined the language syntax, documented in [Syntax.md](Syntax.md).

### Version 0.1.1

- Added the disassembler, which prints a bytecode file's header, constant pool and
  instructions.

### Version 0.1

- Proof of concept for the whole pipeline: compiled integer arithmetic expressions to
  bytecode and ran them on the virtual machine (`PUSH`, `ADD`, `SUB`, `MUL`, `DIV`,
  `HALT`).

## Authors

Noam Ron and Nitai Weisman
