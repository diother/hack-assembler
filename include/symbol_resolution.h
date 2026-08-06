/**
 * Symbol resolution.
 *
 * Resolves symbolic references in parsed instructions.
 *
 * Contract:
 *   - Declares labels during the first pass.
 *   - Resolves symbolic A-instructions during the second pass.
 *   - Allocates addresses for new variables.
 *   - All returned instructions contain resolved addresses.
 *   - Does not perform syntax analysis.
 *   - Does not generate machine code.
 */

#ifndef SYMBOL_RESOLUTION_H
#define SYMBOL_RESOLUTION_H

#include "parser.h"
#include "symbol_table.h"
#include "error.h"

typedef struct {
        InstructionType instruction_type;

        union {
                int address;

                struct {
                        DestType dest;
                        CompType comp;
                        JumpType jump;
                } c;
        };
} ResolvedInstruction;

int declare_label(
        const ParsedLine *pl, SymbolTable *tb, int rom_address, Error *err);

typedef struct {
        const ParsedLine *pl;
        SymbolTable *tb;
        ResolvedInstruction *ri;
} solver;

int resolve_symbol(
        const ParsedLine *pl, SymbolTable *tb, int *next_variable_address, 
        ResolvedInstruction *ri, Error *err);

bool is_A(const ResolvedInstruction *ri);

#endif
