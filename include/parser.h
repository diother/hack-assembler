/**
 * Assembly parser.
 *
 * Converts raw source lines into a ParsedLine intermediate representation.
 *
 * Contract:
 *   - Each pass reparses the source as it is read.
 *   - All returned ParsedLine objects are syntactically valid.
 *   - Does not resolve symbols.
 *   - Does not generate machine code.
 *
 * String fields in ParsedLine borrow storage from the supplied input
 * buffer and remain valid only until that buffer is modified.
 */

#ifndef PARSER_H
#define PARSER_H

#include <stdbool.h>

#include "error.h"

typedef enum {
        INSTRUCTION_NONE,
        INSTRUCTION_LABEL,
        INSTRUCTION_A,
        INSTRUCTION_C
} InstructionType;

typedef enum {
        VALUE_NONE,
        VALUE_ADDRESS,
        VALUE_SYMBOL
} ValueType;

typedef enum {
        DEST_NONE,
        DEST_M,
        DEST_D,
        DEST_DM,
        DEST_A,
        DEST_AM,
        DEST_AD,
        DEST_ADM
} DestType;

typedef enum {
        COMP_0,
        COMP_1,
        COMP_NEG1,
        COMP_D,
        COMP_A,
        COMP_M,
        COMP_NOT_D,
        COMP_NOT_A,
        COMP_NOT_M,
        COMP_NEG_D,
        COMP_NEG_A,
        COMP_NEG_M,
        COMP_D_PLUS1,
        COMP_A_PLUS1,
        COMP_M_PLUS1,
        COMP_D_MINUS1,
        COMP_A_MINUS1,
        COMP_M_MINUS1,
        COMP_D_PLUS_A,
        COMP_D_PLUS_M,
        COMP_D_MINUS_A,
        COMP_D_MINUS_M,
        COMP_A_MINUS_D,
        COMP_M_MINUS_D,
        COMP_D_AND_A,
        COMP_D_AND_M,
        COMP_D_OR_A,
        COMP_D_OR_M,
        COMP_COUNT
} CompType;

typedef enum {
        JUMP_NONE,
        JUMP_JGT,
        JUMP_JEQ,
        JUMP_JGE,
        JUMP_JLT,
        JUMP_JNE,
        JUMP_JLE,
        JUMP_JMP,
        JUMP_COUNT
} JumpType;

typedef struct {
        InstructionType instruction_type;

        ValueType value_type;

        union {
                int address;
                const char *symbol;
        } value;

        DestType dest;
        CompType comp;
        JumpType jump;
} ParsedLine;

int parse_instruction(char *buf, ParsedLine *pl, Error *err);

bool is_empty(const ParsedLine *pl);
bool is_label(const ParsedLine *pl);

#endif
