#include <string.h>
#include <stdio.h>
#include "symbol.h"
#include "error.h"

ErrorCode init_symbol(SymbolTable *table, Error *err) {
        table->size = 0;

        ErrorCode rc = add_symbol(table, "SP", 0, err);
        if (rc) return rc;
        
        rc = add_symbol(table, "LCL", 1, err);
        if (rc) return rc;

        rc = add_symbol(table, "ARG", 2, err);
        if (rc) return rc;

        rc = add_symbol(table, "THIS", 3, err);
        if (rc) return rc;

        rc = add_symbol(table, "THAT", 4, err);
        if (rc) return rc;

        for (int i = 0; i < 16; i++) {
                char r[4];
                sprintf(r, "R%i", i);
                rc = add_symbol(table, r, i, err);
                if (rc) return rc;
        }

        rc = add_symbol(table, "SCREEN", 16384, err);
        if (rc) return rc;

        rc = add_symbol(table, "KBD", 24576, err);
        if (rc) return rc;

        return ERR_OK;
}

ErrorCode find_symbol(
        const SymbolTable *table, 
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

