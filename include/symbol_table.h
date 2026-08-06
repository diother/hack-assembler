/**
 * Symbol table.
 *
 * Maintains the mapping between symbolic names and ROM/RAM addresses.
 *
 * Contract:
 *   - Stores predefined, label, and variable symbols.
 *   - Detects duplicate insertions.
 *   - Performs no syntax validation.
 *
 * No dynamic allocation is used.
 */

#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdbool.h>
#include "error.h"

#define SYMBOL_TABLE_SIZE 1024

typedef struct {
        char label[256];
        int address;
} Symbol;

typedef struct {
        Symbol symbols[SYMBOL_TABLE_SIZE];
        int size;
} SymbolTable;

int init_symbol_table(SymbolTable *tb, Error *err);
bool symbol_found(const SymbolTable *tb, const char *label, int *address);
int insert_symbol(SymbolTable *tb, const char *label, int address, Error *err);

#endif
