#include <string.h>
#include <stdio.h>
#include "symbol.h"
#include "error.h"

void init_symbol(SymbolTable *table, Error *err) {
        table->size = 0;

        add_symbol(table, "SP", 0, err);
        add_symbol(table, "LCL", 1, err);
        add_symbol(table, "ARG", 2, err);
        add_symbol(table, "THIS", 3, err);
        add_symbol(table, "THAT", 4, err);

        for (int i = 0; i < 16; i++) {
                char r[4];
                sprintf(r, "R%i", i);
                add_symbol(table, r, i, err);
        }

        add_symbol(table, "SCREEN", 16384, err);
        add_symbol(table, "KBD", 24576, err);
}

ErrorCode find_symbol(
        SymbolTable *table, 
        const char *label, 
        int *address, 
        Error *err
) {
        for (int i = 0; i < table->size; i++) {
                if (strcmp(table->symbols[i].label, label) == 0) {
                        *address = table->symbols[i].address;
                        return ERR_OK;
                }
        }
        error_set(err, ERR_SYMBOL_NOT_FOUND);
        return ERR_SYMBOL_NOT_FOUND;
}

ErrorCode add_symbol(
        SymbolTable *table, 
        const char *label, 
        int address, 
        Error *err
) {
        if (table->size >= SYMBOL_TABLE_SIZE) {
                error_set(err, ERR_OUT_OF_MEMORY);
                return ERR_OUT_OF_MEMORY;
        }
        strcpy(table->symbols[table->size].label, label);
        table->symbols[table->size++].address = address;
        return ERR_OK;
}

