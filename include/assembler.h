/**
 * Assembler orchestration.
 *
 * Coordinates the two-pass assembly process.
 *
 * Each pass reparses the source as it is read.
 *
 * First pass:
 *   - records label definitions
 *
 * Second pass:
 *   - resolves symbolic references
 *   - allocates variables
 *   - emits machine code
 *
 * Assumptions:
 *   - All syntax validation is performed by the parser.
 *   - ParsedLine objects reaching this module are syntactically valid.
 *
 * This module coordinates the assembly process and delegates parsing,
 * symbol management, and machine code generation to their respective
 * modules.
 */

#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdio.h>
#include "symbol.h"
#include "error.h"

int first_pass(FILE *in, SymbolTable *table, Error *err);
int second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err);

#endif
