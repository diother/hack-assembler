/**
 * Machine code generation.
 *
 * Converts syntactically valid parsed instructions into Hack machine code.
 *
 * Contract:
 *   - Assumes ParsedLine has already been validated.
 *   - Assumes symbolic references have been resolved.
 *   - Produces binary output.
 */

#ifndef CODE_GENERATION_H
#define CODE_GENERATION_H

#include "symbol_resolution.h"
#include "parser.h"

#define INST_SIZE 16

void generate_A(ResolvedInstruction *ri, char *buf); 
void generate_C(ResolvedInstruction *ri, char *buf);

#endif
