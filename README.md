# hack-assembler

A two-pass assembler for the Hack computer platform from the Nand2Tetris course, written in C.

The assembler is organized as a sequence of small, focused stages. Each module performs a single transformation and communicates through well-defined intermediate representations. The parser performs all syntactic validation and produces a typed `ParsedLine`. Symbol resolution converts parsed instructions into fully resolved instructions, and the code generator emits Hack machine code from resolved data.

---

## Build and usage

```sh
make
```

```sh
./bin/assembler input.asm
```

Example:

```sh
./bin/assembler examples/Pong.asm
```

Produces:

```text
examples/Pong.hack
```

Generated `.hack` files can be executed using the Hack CPU Emulator available in the Nand2Tetris Online IDE:

https://nand2tetris.github.io/web-ide/cpu

---

## Project Structure

```text
bin/        executable
build/      object and dependency files
examples/   sample .asm programs
include/    public interfaces
src/        implementations
```

---

## Architecture

### Modules

| Module              | Responsibility                                          |
| ------------------- | ------------------------------------------------------- |
| `main`              | Coordinates the two-pass assembly pipeline              |
| `plumbing`          | Application initialization and input/output             |
| `parser`            | Parses assembly source into `ParsedLine` objects        |
| `symbol_table`      | Stores predefined symbols, labels, and variables        |
| `symbol_resolution` | Resolves symbolic references into concrete instructions |
| `code_generation`   | Generates Hack machine code                             |
| `error`             | Error handling and diagnostics                          |

---

### Assembly Pipeline

```text
             Source (.asm)
                   │
                   ▼
                parser
                   │
                   ▼
              ParsedLine
                   │
        ┌──────────┴──────────┐
        │                     │
        ▼                     ▼
   First pass            Second pass
 (collect labels)    (resolve symbols)
        │                     │
        └──────► symbol_table │
                              ▼
                    ResolvedInstruction
                              │
                              ▼
                     code_generation
                              │
                              ▼
                    Hack machine code
```

---

## Features

* Parser validates all syntax before later stages
* Dedicated symbol resolution stage
* Error reporting with source line numbers

---

## Limitations

* Fixed-size symbol table
* No macro support
* No optimization passes

---

## References

* Nand2Tetris — https://www.nand2tetris.org
