#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include "symbol.h"
#include "error.h"

int init_symbol(SymbolTable *table, Error *err) {
        table->size = 0;

        if (add_symbol(table, "SP", 0, err))
                return 1;

        if (add_symbol(table, "LCL", 1, err))
                return 1;

        if (add_symbol(table, "ARG", 2, err))
                return 1;

        if (add_symbol(table, "THIS", 3, err))
                return 1;

        if (add_symbol(table, "THAT", 4, err))
                return 1;

        for (int i = 0; i < 16; i++) {
                char r[4];
                sprintf(r, "R%i", i);

                if (add_symbol(table, r, i, err))
                        return 1;
        }

        if (add_symbol(table, "SCREEN", 16384, err))
                return 1;

        if (add_symbol(table, "KBD", 24576, err))
                return 1;

        return 0;
}

bool find_symbol(const SymbolTable *table, const char *label, int *address) {
        for (int i = 0; i < table->size; i++) {
                if (strcmp(table->symbols[i].label, label) == 0) {
                        if (address != NULL)
                                *address = table->symbols[i].address;

                        return true;
                }
        }
        
        return false;
}

int add_symbol(SymbolTable *table, const char *label, int address, Error *err) {
        if (table->size >= SYMBOL_TABLE_SIZE) {
                err->code = ERR_OUT_OF_MEMORY;
                return 1;
        }

        strcpy(table->symbols[table->size].label, label);
        table->symbols[table->size++].address = address;

        return 0;
}
