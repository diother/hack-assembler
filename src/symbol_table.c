#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include "symbol_table.h"
#include "error.h"

int init_symbol_table(SymbolTable *tb, Error *err) 
{
        tb->size = 0;

        if (insert_symbol(tb, "SP", 0, err))
                return 1;

        if (insert_symbol(tb, "LCL", 1, err))
                return 1;

        if (insert_symbol(tb, "ARG", 2, err))
                return 1;

        if (insert_symbol(tb, "THIS", 3, err))
                return 1;

        if (insert_symbol(tb, "THAT", 4, err))
                return 1;

        for (int i = 0; i < 16; i++) {
                char r[4];
                sprintf(r, "R%i", i);

                if (insert_symbol(tb, r, i, err))
                        return 1;
        }

        if (insert_symbol(tb, "SCREEN", 16384, err))
                return 1;

        if (insert_symbol(tb, "KBD", 24576, err))
                return 1;

        return 0;
}

bool symbol_found(const SymbolTable *tb, const char *label, int *address) 
{
        for (int i = 0; i < tb->size; i++) {
                if (strcmp(tb->symbols[i].label, label) == 0) {
                        if (address != NULL)
                                *address = tb->symbols[i].address;

                        return true;
                }
        }
        
        return false;
}

int insert_symbol(SymbolTable *tb, const char *label, int address, Error *err) 
{
        if (tb->size >= SYMBOL_TABLE_SIZE)
                return set_error(err, ERR_OUT_OF_MEMORY);

        strcpy(tb->symbols[tb->size].label, label);
        tb->symbols[tb->size++].address = address;

        return 0;
}
