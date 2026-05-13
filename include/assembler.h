/**
 * Assembler orchestration module.
 *
 * Coordinates the full two-pass assembly process:
 *
 *   1. First pass:
 *      - parses input lines
 *      - collects label definitions
 *      - populates the symbol table
 *
 *   2. Second pass:
 *      - translates A- and C-instructions into binary form
 *      - resolves symbols using the symbol table
 *      - allocates variable symbols as needed
 *      - writes binary instructions to the output file
 *
 * This module acts as the high-level control layer of the assembler and
 * delegates parsing, symbol management, and instruction encoding to their
 * respective modules.
 *
 * This module does NOT:
 *   - implement parsing logic
 *   - manage symbol storage internals
 *   - perform binary encoding directly
 *
 * Responsibilities are delegated to:
 *   - parser module
 *   - symbol table module
 *   - code generation module
 */

#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdio.h>
#include "symbol.h"
#include "error.h"

/**
 * Performs the first pass over the input file.
 *
 * Collects label definitions and populates the symbol table.
 *
 * Parameters:
 *   in    - input file, must be opened for reading
 *   table - initialized symbol table (modified in place)
 *   err   - error object (must not be NULL)
 *
 * Returns:
 *   ERR_OK on success
 *   ERR_SYNTAX for invalid instructions
 *   ERR_LABEL_REDECLARED for duplicate label definitions
 *   ERR_OUT_OF_MEMORY for out-of-memory symbol table
 *
 * Notes:
 *   - Does not rewind the file.
 *
 * Side Effects:
 *   - Inserts label symbols into 'table'
 */
ErrorCode first_pass(FILE *in, SymbolTable *table, Error *err);

/**
 * Performs the second pass over the input file and generates binary output.
 *
 * Translates A- and C-instructions into binary form and writes them to 'out'.
 * Resolves symbols using the provided symbol table, adding new variable
 * symbols as needed.
 *
 * Parameters:
 *   in    - input file, opened for reading and positioned at the beginning
 *   out   - output file, opened for writing
 *   table - symbol table populated with label definitions (modified in place)
 *   err   - error object (must not be NULL)
 *
 * Returns:
 *   ERR_OK on success
 *   ERR_SYNTAX for invalid instructions
 *   ERR_SYMBOL_NOT_FOUND for unresolved symbols
 *   ERR_OUT_OF_MEMORY for out-of-memory symbol table
 *
 * Side Effects:
 *   - Writes binary instructions to 'out'
 *   - Inserts variable symbols into 'table'
 *
 * Notes:
 *   - Does not rewind 'in' or 'out'
 *   - Relies on parser and code modules for instruction decoding and encoding
 */
ErrorCode second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err);

#endif
