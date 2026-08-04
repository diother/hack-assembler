/**
 * Error handling utilities.
 *
 * This module provides a simple error reporting mechanism used throughout
 * the assembler. Errors are represented as a combination of an error code
 * and optional line number context.
 *
 * Error objects are typically passed by pointer into functions and updated
 * in-place when failures occur.
 */

#ifndef ERROR_H
#define ERROR_H

/**
 * Error codes returned by all major subsystems.
 *
 * Convention:
 *   - ERR_OK (0) indicates success
 *   - Any non-zero value indicates failure
 *
 * Note:
 *   Error codes are used for program flow control, while the Error struct
 *   provides additional contextual information (e.g., line number)
 */
typedef enum {
        ERR_OK = 0,

        ERR_NOT_FOUND,

        ERR_SYNTAX,
        ERR_LABEL_REDECLARED,

        ERR_IO,
        ERR_USAGE,
        ERR_OUT_OF_MEMORY,

        ERR_UNKNOWN
} ErrorCode;

/**
 * Extended error context.
 *
 * Stores both the error code and optional metadata (such as source line).
 *
 * Fields:
 *   code - error code
 *   line - input file line number where error was detected
 *
 * Notes:
 *   - 'line' is -1 when no line information is available
 *   - The buffer is owned by the caller
 */
typedef struct {
        ErrorCode code;
        int line;
} Error;

/**
 * Resets an Error object to a clean state.
 *
 * After calling this function:
 *   - code is set to ERR_OK
 *   - line is set to -1
 *
 * Parameters:
 *   err - error object to reset (must not be NULL)
 */
void error_clear(Error *err);

/**
 * Sets the error code in the Error object.
 *
 * This does not modify line information.
 *
 * Parameters:
 *   err  - error object to modify (must not be NULL)
 *   code - error code to set
 *
 * Side Effects:
 *   - Overwrites previous error code
 */
void error_set(Error *err, ErrorCode code);

/**
 * Attaches line number context to an existing error.
 *
 * Typically used immediately after error_set().
 *
 * Parameters:
 *   err  - error object to modify (must not be NULL)
 *   line - source line number where error occurred
 *
 * Side Effects:
 *   - Overwrites previous line value
 */
void error_set_line(Error *err, int line);

/**
 * Prints a human-readable representation of an error.
 *
 * If line information is available, it is included in the output.
 *
 * Parameters:
 *   err - error object to print (must not be NULL)
 *
 * Notes:
 *   - Does not modify err
 *   - Output format is intended for debugging / CLI usage
 */
void error_print(const Error *err);

#endif
