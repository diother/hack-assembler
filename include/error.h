/**
 * Error reporting utilities.
 *
 * This module defines the diagnostic information propagated through the
 * assembler when an operation fails.
 *
 * Convention:
 *   - Functions return 0 on success and non-zero on failure.
 *   - On failure, functions populate an Error object describing the cause.
 *
 * The Error object carries diagnostic information only. It does not
 * participate in program control flow.
 */

#ifndef ERROR_H
#define ERROR_H

typedef enum {
        ERR_OK = 0,

        ERR_USAGE,
        ERR_FILE_INPUT,
        ERR_FILE_OUTPUT,

        ERR_MISSING_CLOSING_PAREN,
        ERR_LABEL_TRAILING_CHARACTERS,
        ERR_EMPTY_LABEL,
        ERR_EMPTY_A_VALUE,
        ERR_ADDRESS_OUT_OF_RANGE,
        ERR_MISSING_DEST,
        ERR_MISSING_JUMP,
        ERR_INVALID_DEST,
        ERR_INVALID_COMP,
        ERR_INVALID_JUMP,
        ERR_SYMBOL_FIRST_CHAR,
        ERR_SYMBOL_CHAR,

        ERR_LINE_TOO_LONG,
        ERR_LABEL_REDECLARED,
        ERR_OUT_OF_MEMORY,
} ErrorCode;

typedef struct {
        ErrorCode code;
        int line;
} Error;

void init_error(Error *err);
int set_error(Error *err, ErrorCode code);
int set_error_line(Error *err, int line);
void print_diagnostics(const Error *err);

#endif
