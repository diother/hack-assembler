/**
 * Assembly parser module.
 *
 * Converts raw input lines into a structured intermediate representation
 * (ParsedLine) used by later compilation stages.
 *
 * Responsibilities:
 *   - Remove whitespace and comments
 *   - Classify instruction type (A, C, label, or empty line)
 *   - Extract instruction fields into a structured form
 *
 * This module does NOT:
 *   - Resolve symbols
 *   - Generate binary
 */

#ifndef PARSER_H
#define PARSER_H

#include "error.h"

/**
 * Classification of a single assembly instruction.
 *
 * INST_NONE   - empty line or comment (should be skipped)
 * INST_LABEL  - label declaration (e.g. (LOOP))
 * INST_A      - A-instruction (e.g. @value or @symbol)
 * INST_C      - C-instruction (dest=comp;jump)
 */
typedef enum {
        INST_NONE,
        INST_LABEL,
        INST_A,
        INST_C
} InstructionType;

/**
 * Intermediate representation of a parsed assembly line.
 *
 * IMPORTANT:
 *   All string fields point into the original input buffer.
 *   No memory is allocated or copied.
 *
 * Lifetime:
 *   Valid only as long as the original input buffer remains unchanged.
 *
 * Fields:
 *   type  - instruction classification
 *   value - raw value (A-instruction or label name, if applicable)
 *   dest  - destination field (C-instruction only)
 *   comp  - computation field (C-instruction only)
 *   jump  - jump field (C-instruction only)
 */
typedef struct {
        InstructionType type;
        const char *value;
        const char *dest;
        const char *comp;
        const char *jump;
} ParsedLine;

/**
 * Parses a single line of assembly code into a structured format.
 *
 * The input buffer is modified during parsing (whitespace/comments removed).
 *
 * Parameters:
 *   buf - mutable null-terminated input line (will be modified in-place)
 *   pl  - output parsed representation
 *   err - error object for reporting syntax errors
 *
 * Returns:
 *   ERR_OK on successful parsing
 *   ERR_SYNTAX if the line contains invalid syntax
 *
 * Output Rules:
 *   - For INST_NONE, no fields are populated
 *   - For INST_A, only 'value' is set
 *   - For INST_LABEL, only 'value' is set
 *   - For INST_C, dest/comp/jump are populated as available
 *
 * Side Effects:
 *   - Modifies input buffer (trims whitespace, inserts null terminators)
 *   - Populates ParsedLine with pointers into buf
 *
 * Lifetime Warning:
 *   - ParsedLine fields are invalid if 'buf' is freed or modified
 */
ErrorCode parse_line(char *buf, ParsedLine *pl, Error *err);

#endif
