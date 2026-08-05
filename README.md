# hack-assembler

A two-pass assembler for the Hack computer platform from the Nand2Tetris course, written in C.

The assembler is intentionally structured around narrow module interfaces. The parser performs all syntactic validation and produces a typed intermediate representation (`ParsedLine`). Symbol resolution and code generation operate only on validated data, allowing each stage to focus on a single responsibility.

---

## Build and usage

```
make
```

```
./bin/assembler input.asm
```

Example:

```
./bin/assembler examples/Pong.asm
```

Produces:

```
examples/Pong.hack
```

Generated `.hack` files can be executed using the Hack CPU Emulator on the [Nand2Tetris Online IDE](https://nand2tetris.github.io/web-ide/cpu).

---

## Project Structure

```text
bin/        executable
build/      object and dependency files
examples/   example .asm files
include/    public interfaces
src/        implementations
```

---

## Architecture

### Modules

| Module      | Responsibility                    |
| ----------- | --------------------------------- |
| `parser`    | Parses assembly into `ParsedLine` |
| `symbol`    | Symbol table management           |
| `code`      | Machine code generation           |
| `assembler` | Two-pass orchestration            |
| `error`     | Error reporting                   |

---

### Control

```
Source (.asm)
      │
      ▼
 parser
      │
      ▼
 ParsedLine
      │
      ├──────────────┐
      ▼              │
 first pass          │
(label collection)   │
      │              │
      ▼              │
 symbol table ◄──────┘
      │
      ▼
 second pass
(resolve symbols)
      │
      ▼
 code generator
      │
      ▼
Hack machine code (.hack)
```

---

## Features

- Two-pass label resolution
- Automatic variable allocation,
- Parser validates all syntax before code generation
- Syntax error reporting with line numbers

---

## Limitations

- Fixed-size symbol table
- No macro support
- No optimization passes

---

## References

- [Nand2Tetris](https://www.nand2tetris.org)
