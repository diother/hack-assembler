/**
 * Application environment interface.
 *
 * Provides initialization, cleanup, and input/output operations
 * required by the assembler pipeline.
 *
 * Contract:
 *   - Owns interaction with external resources such as FILE streams.
 *   - Converts generated instructions into output stream writes.
 */

#ifndef PLUMBING_H
#define PLUMBING_H

#include "error.h"
#include "symbol_table.h"

int init_application(
        int argc, char *argv[], FILE **in, FILE **out, SymbolTable *tb, 
        Error *err);

void cleanup_application(FILE *in, FILE *out);

int read_source_line(
        FILE *in, char *line, size_t size, int *line_number, Error *err);

int write_instruction(FILE *out, const char *instruction, Error *err);

#endif
