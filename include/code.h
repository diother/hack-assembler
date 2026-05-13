/**
 * Instruction encoding module.
 *
 * This module is responsible for translating parsed assembly instructions
 * into their binary string representation.
 *
 * It does NOT:
 *   - parse input strings
 *   - resolve symbols
 *   - manage files
 *
 * It only encodes already-resolved instruction fields into binary form.
 */

#ifndef CODE_H
#define CODE_H

#include "error.h" 

/**
 * Simple fixed-size output buffer for binary encoding.
 *
 * Fields:
 *   data - pointer to writable character array
 *   size - total capacity of the buffer
 *
 * Notes:
 *   - The buffer is owned by the caller
 */
typedef struct {
        char *data;
        int size;
} Buffer;

/**
 * Encodes an A-instruction into binary representation.
 *
 * The instruction is defined by the address value.
 *
 * The result is written into the provided buffer.
 *
 * Parameters:
 *   address - non-negative integer memory address
 *   buf     - output buffer (must have size >= required encoding length)
 *
 * Side Effects:
 *   - Writes binary string into buf->data
 *
 * Notes:
 *   - Output is a fixed-length binary string
 */
void a_to_binary(int address, Buffer *buf);

/**
 * Encodes a C-instruction into its binary representation.
 *
 * The instruction is defined by its symbolic fields:
 *   dest = destination register(s)
 *   comp = computation
 *   jump = jump condition
 *
 * The result is written into the provided buffer.
 *
 * Parameters:
 *   dest - destination field (may be NULL or empty string)
 *   comp - computation field (required)
 *   jump - jump field (may be NULL or empty string)
 *   buf  - output buffer (must have sufficient capacity)
 *   err  - error object for reporting failures
 *
 * Returns:
 *   ERR_OK on success, otherwise an error code.
 *
 * Side Effects:
 *   - Writes binary instruction into buf->data
 *
 * Notes:
 *   - Output is a fixed-length binary string
 *
 * Errors:
 *   - ERR_SYNTAX if any field is invalid or unrecognized
 */
ErrorCode c_to_binary(
        const char *dest, 
        const char *comp, 
        const char *jump, 
        Buffer *buf,
        Error *err
);

#endif
