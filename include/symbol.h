/**
 * Symbol table module.
 *
 * Stores and resolves labels and variable symbols used in assembly code.
 *
 * This module provides:
 *   - Initialization of the symbol table
 *   - Lookup of existing symbols
 *   - Insertion of new symbols
 *
 * Symbol table is implemented as a fixed-size array.
 *
 * No dynamic memory allocation is used.
 */

#ifndef SYMBOL_H
#define SYMBOL_H

#include "error.h"

#define SYMBOL_TABLE_SIZE 1024

/**
 * Represents a single symbol entry.
 *
 * Fields:
 *   label   - null-terminated symbol name (max length 255)
 *   address - resolved memory address associated with symbol
 *
 * Notes:
 *   - Label must always be null-terminated
 *   - Ownership of label is internal to the table (copied on insert)
 */
typedef struct {
        char label[256];
        int address;
} Symbol;

/**
 * Fixed-size symbol table.
 *
 * Implements a simple linear symbol storage system.
 *
 * Fields:
 *   symbols - array that stores symbol entries
 *   size    - number of valid entries in 'symbols'
 *
 * Notes:
 *   - This implementation uses linear search (O(n))
 *   - Suitable for assembler-scale workloads
 */
typedef struct {
        Symbol symbols[SYMBOL_TABLE_SIZE];
        int size;
} SymbolTable;

/**
 * Initializes the symbol table.
 *
 * Pre-populates the table with predefined system symbols
 * and resets internal state.
 *
 * Parameters:
 *   table - symbol table to initialize
 *   err   - error object (must not be NULL)
 *
 * Returns:
 *   ERR_OK on success
 *   ERR_OUT_OF_MEMORY for out-of-memory symbol table
 *
 * Side Effects:
 *   - Sets table->size to initial value
 *   - Inserts predefined symbols
 */
ErrorCode init_symbol(SymbolTable *table, Error *err);

/**
 * Looks up a symbol in the symbol table.
 *
 * Parameters:
 *   table   - initialized symbol table
 *   label   - null-terminated symbol name to search for
 *   address - output pointer for resolved address (if found)
 *   err     - error object
 *
 * Returns:
 *   ERR_OK if symbol is found
 *   ERR_SYMBOL_NOT_FOUND if symbol does not exist
 *
 * Side Effects:
 *   - Sets the symbol's address to *address
 *
 * Notes:
 *   - Does not modify the symbol table
 *   - Performs linear search
 */
ErrorCode find_symbol(
        const SymbolTable *table, 
        const char *label, 
        int *address, 
        Error *err
);

/**
 * Adds a new symbol to the symbol table.
 *
 * Parameters:
 *   table   - symbol table (modified in place)
 *   label   - null-terminated symbol name (max length 255)
 *   address - associated memory address
 *   err     - error object
 *
 * Returns:
 *   ERR_OK on success
 *   ERR_LABEL_REDECLARED if symbol already exists
 *   ERR_OUT_OF_MEMORY if table is full
 *
 * Side Effects:
 *   - Inserts new entry into symbol table
 *
 * Notes:
 *   - Performs duplicate check before insertion
 *   - Copies label into internal storage (no pointer aliasing)
 */
ErrorCode add_symbol(
        SymbolTable *table, 
        const char *label, 
        int address, 
        Error *err
);

#endif
