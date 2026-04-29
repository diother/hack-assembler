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
 *   in     - input file, must be opened for reading
 *   table  - initialized symbol table (modified in place)
 *   err    - error object (must not be NULL)
 *
 * Returns:
 *   ERR_OK on success, otherwise an error code.
 *
 * Notes:
 *   - Does not rewind the file.
 *
 * Side Effects:
 *   - Inserts label symbols into 'table'
 * 
 * Errors:
 *   - ERR_SYNTAX for invalid instructions
 *   - ERR_LABEL_REDECLARED for duplicate label definitions
 *   - ERR_OUT_OF_MEMORY for out-of-memory symbol table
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
 *   in     - input file, opened for reading and positioned at the beginning
 *   out    - output file, opened for writing
 *   table  - symbol table populated with label definitions (modified in place)
 *   err    - error object (must not be NULL)
 *
 * Returns:
 *   ERR_OK on success, otherwise an error code.
 *
 * Side Effects:
 *   - Writes binary instructions to 'out'
 *   - Inserts variable symbols into 'table'
 *
 * Notes:
 *   - Does not rewind 'in' or 'out'
 *   - Relies on parser and code modules for instruction decoding and encoding
 *
 * Errors:
 *   - ERR_SYNTAX for invalid instructions
 *   - ERR_SYMBOL_NOT_FOUND for unresolved symbols
 *   - ERR_OUT_OF_MEMORY for out-of-memory symbol table
 */
ErrorCode second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err);

#endif
