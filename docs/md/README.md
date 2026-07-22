# cpp-plan-exec — DSL Executor

A C++17 DSL (Domain-Specific Language) executor that parses and runs a custom scripting language.

## Quick Start

```bash
mkdir -p build && cd build
cmake .. && cmake --build .
echo -e "hello world\ntest\n\n" | ./executor ../examples/echo-upper.dsl
```

Output:

```
HELLO WORLD
TEST
```

---

## Language Reference

### Program Structure

A program consists of one or more function definitions. Execution starts at `main`.

```
func-def("name","args",code-block{ ... });
```

### Statements

| Statement           | Syntax                                                         | Description                                     |
| ------------------- | -------------------------------------------------------------- | ----------------------------------------------- |
| **local-var**       | `local-var("name", expr);`                                     | Declares a variable with an initial value       |
| **while**           | `while(condition{ expr }, code-block{ ... });`                 | Loops while condition evaluates to `true`       |
| **if**              | `if(condition{ expr }, code-block{ ... }, code-block{ ... });` | Conditional: if/else (then-branch, else-branch) |
| **loop-break**      | `loop-break;`                                                  | Breaks out of the enclosing `while` loop        |
| **stdio-readline**  | `stdio-readline($var);`                                        | Reads a line from stdin into `$var`             |
| **stdio-writeline** | `stdio-writeline(expr);`                                       | Writes the expression value to stdout           |

### Expressions

| Expression             | Example         | Description           |
| ---------------------- | --------------- | --------------------- |
| **Variable reference** | `$line`         | References a variable |
| **String literal**     | `"hello"`       | A string constant     |
| **Boolean literal**    | `true`, `false` | Boolean constants     |

### Built-in Functions

| Function      | Signature             | Returns | Description                       |
| ------------- | --------------------- | ------- | --------------------------------- |
| **str-upper** | `str-upper(str)`      | `str`   | Converts string to uppercase      |
| **str-equal** | `str-equal(str, str)` | `bool`  | Compares two strings for equality |
| **bool-not**  | `bool-not(bool)`      | `bool`  | Logical NOT                       |
| **bool-true** | `bool-true()`         | `bool`  | Always returns `true`             |

---

## Example: Echo Uppercase

```dsl
func-def("main","args",code-block{
  local-var("line","initial-string");
  while(
    condition{ bool-not(str-equal($line,"")) },
    code-block{
      stdio-readline($line);
      stdio-writeline(str-upper($line));
    }
  );
});
```

This reads lines from stdin and echoes them in uppercase. Stops when an empty line is entered.

### How It Works

1. `local-var("line","initial-string")` declares variable `line` with a non-empty value so the loop enters
2. `while(...)` loops as long as the condition is true
3. `condition{ bool-not(str-equal($line,"")) }` checks that `$line` is not empty
4. `stdio-readline($line)` reads a line from stdin
5. `stdio-writeline(str-upper($line))` prints the uppercased line

---

## Project Architecture

```
cpp-plan-exec/
├── CMakeLists.txt                   # CMake build (C++17)
├── src/
│   ├── token.hpp                    # Token type definitions
│   ├── lexer.hpp / lexer.cpp        # Lexer: source → token stream
│   ├── ast.hpp                      # AST node hierarchy (abstract syntax tree)
│   ├── parser.hpp / parser.cpp      # Parser: tokens → AST
│   ├── executor.hpp / executor.cpp  # Runtime: Environment, Value, built-ins
│   └── main.cpp                     # Entry point
├── examples/
│   └── echo-upper.dsl               # Sample DSL program
└── docs/
    ├── md/                          # Markdown documentation
    └── html/                        # HTML documentation
```

### Pipeline

```
Source (.dsl)
    │
    ▼
[ Lexer ]       — tokenize
    │
    ▼
Token Stream
    │
    ▼
[ Parser ]      — build AST
    │
    ▼
AST
    │
    ▼
[ Executor ]    — walk tree, evaluate
    │
    ▼
Program Output
```

### AST Node Types

| Node            | Purpose                          |
| --------------- | -------------------------------- |
| `Program`       | Root — holds `FunctionDef` list  |
| `FunctionDef`   | `func-def("name","arg", body)`   |
| `Block`         | Sequence of statements `{ ... }` |
| `VariableDecl`  | `local-var("name", expr)`        |
| `WhileLoop`     | `while(cond, body)`              |
| `ReadLineStmt`  | `stdio-readline($var)`           |
| `WriteLineStmt` | `stdio-writeline(expr)`          |
| `CallExpr`      | `func-name(args...)`             |
| `VariableRef`   | `$name`                          |
| `StringLiteral` | `"..."`                          |
| `BoolLiteral`   | `true` / `false`                 |

### Runtime

- **`Value`**: `std::variant<std::string, bool>` — the only two data types
- **`Environment`**: holds variable bindings and built-in function dispatch
- Built-in functions are registered as lambdas in the environment

---

## Building

Requirements: **CMake 3.16+**, **C++17 compiler** (GCC 8+, Clang 7+)

```bash
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
```

## Usage

```bash
./build/executor <source-file.dsl>
```

Input is read from **stdin**; output goes to **stdout**.
