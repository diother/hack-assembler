#ifndef SYMBOL_H
#define SYMBOL_H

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

void init_symbol(SymbolTable *table, Error *err);

ErrorCode find_symbol(
        SymbolTable *table, 
        const char *label, 
        int *address, 
        Error *err
);

ErrorCode add_symbol(
        SymbolTable *table, 
        const char *label, 
        int address, 
        Error *err
);

#endif
