#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>
#include "assembler.h"
#include "parser.h"
#include "symbol.h"
#include "code.h"
#include "error.h"

#define VAR_COUNTER_START 16

static bool line_too_long(FILE *in, const char *buf); 
static int assemble_A(
        const ParsedLine *pl,
        SymbolTable *table,
        int *next_var,
        char *inst,
        Error *err
); 

int first_pass(FILE *in, SymbolTable *table, Error *err) {
        char buf[256];
        int rom_address = 0;
        int line_nr = 0;

        while (fgets(buf, sizeof(buf), in)) {
                line_nr++;

                if (line_too_long(in, buf)) {
                        err->code = ERR_LINE_TOO_LONG;
                        err->line = line_nr;
                        return 1;
                }

                ParsedLine pl;
                if (parse_line(buf, &pl, err)) {
                        err->line = line_nr;
                        return 1;
                }

                if (pl.inst_type == INST_NONE) 
                        continue;

                if (pl.inst_type == INST_A || pl.inst_type == INST_C) {
                        rom_address++;
                        continue;
                }

                if (find_symbol(table, pl.value.symbol, NULL)) {
                        err->code = ERR_LABEL_REDECLARED;
                        err->line = line_nr;
                        return 1;
                }

                if (add_symbol(table, pl.value.symbol, rom_address, err)) {
                        err->line = line_nr;
                        return 1;
                }
        }
        return 0;
}

int second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err) {
        char buf[256];
        int line_nr = 0;
        int next_var = VAR_COUNTER_START;

        while (fgets(buf, sizeof(buf), in)) {
                line_nr++;

                if (line_too_long(in, buf)) {
                        err->code = ERR_LINE_TOO_LONG;
                        err->line = line_nr;
                        return 1;
                }

                ParsedLine pl;
                if (parse_line(buf, &pl, err)) {
                        err->line = line_nr;
                        return 1;
                }

                char inst[INST_SIZE + 1];

                if (pl.inst_type == INST_A) {
                        if (assemble_A(&pl, table, &next_var, inst, err)) {
                                err->line = line_nr;
                                return 1;
                        }
                }
                else if (pl.inst_type == INST_C) {
                        c_to_binary(pl.dest, pl.comp, pl.jump, inst);
                }
                else {
                        continue;
                }

                fprintf(out, "%s\n", inst);
        }

        return 0;
}

static int assemble_A(
        const ParsedLine *pl,
        SymbolTable *table,
        int *next_var,
        char *inst,
        Error *err
) {
        int address;

        if (pl->value_type == VALUE_ADDRESS) {
                address = pl->value.address;
        }
        else if (find_symbol(table, pl->value.symbol, &address)) {
                /* existing symbol */
        }
        else {
                address = *next_var;

                if (add_symbol(table, pl->value.symbol, address, err))
                        return 1;

                (*next_var)++;
        }

        a_to_binary(address, inst);
        return 0;
}

static bool line_too_long(FILE *in, const char *buf) {
        return strchr(buf, '\n') == NULL && !feof(in);
}
