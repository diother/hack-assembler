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

#ifndef CODE_H
#define CODE_H

#include "parser.h"

#define INST_SIZE 16

void a_to_binary(int address, char *buf);
void c_to_binary(DestType dest, CompType comp, JumpType jump, char *buf);

#endif
