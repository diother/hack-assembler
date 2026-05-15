# hack-assembler

A two-pass assembler for the Hack computer platform written in C.

Built as part of the Nand2Tetris curriculum with a focus on:
- modular architecture
- explicit error handling
- incremental Makefile-based builds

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

| Module | Responsibility |
|---|---|
| `parser` | instruction parsing |
| `symbol` | symbol table |
| `code` | binary generation |
| `assembler` | two-pass orchestration |
| `error` | error reporting |

---

## Features

- Two-pass label resolution
- Variable symbol handling
- Syntax error reporting with line numbers
- Automatic dependency tracking via generated `.d` files

---

## Limitations

- Fixed-size symbol table
- No macro support
- No optimization passes

---

## References

- [Nand2Tetris](https://www.nand2tetris.org)
