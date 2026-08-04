#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "assembler.h"
#include "parser.h"
#include "code.h"
#include "symbol.h"
#include "error.h"

#define VAR_COUNTER_START 16
#define INST_SIZE 16

static int line_truncated(FILE *in, char *buf);
static ErrorCode handle_label(
        ParsedLine *pl, 
        SymbolTable *table, 
        int rom_address, 
        Error *err
);
static ErrorCode handle_instruction(
        FILE *out,
        ParsedLine *pl, 
        SymbolTable *table, 
        int *var_counter, 
        Error *err
);
static ErrorCode handle_a(
        ParsedLine *pl, 
        SymbolTable *table, 
        int *var_counter, 
        Buffer *buf,
        Error *err
);
static ErrorCode handle_c(ParsedLine *pl, Buffer *buf, Error *err);
static int isnumber(const char *s);

ErrorCode first_pass(FILE *in, SymbolTable *table, Error *err) {
        char buf[256];
        int rom_address = 0;
        int line_nr = 0;

        while (fgets(buf, sizeof(buf), in)) {
                line_nr++;

                if (line_truncated(in, buf)) {
                        error_set(err, ERR_SYNTAX);
                        error_set_line(err, line_nr);
                        return ERR_SYNTAX;
                }

                ParsedLine pl;
                ErrorCode rc = parse_line(buf, &pl, err);
                if (rc) {
                        error_set_line(err, line_nr);
                        return rc;
                }

                if (pl.type == INST_NONE) continue;
                if (pl.type != INST_LABEL) {
                        rom_address++;
                        continue;
                }
                
                rc = handle_label(&pl, table, rom_address, err);
                if (rc) {
                        error_set_line(err, line_nr);
                        return rc;
                }
        }
        return ERR_OK;
}

ErrorCode second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err) {
        char buf[256];
        int line_nr = 0;
        int var_counter = VAR_COUNTER_START;

        while (fgets(buf, sizeof(buf), in)) {
                line_nr++;

                if (line_truncated(in, buf)) {
                        error_set(err, ERR_SYNTAX);
                        error_set_line(err, line_nr);
                        return ERR_SYNTAX;
                }

                ParsedLine pl;
                ErrorCode rc = parse_line(buf, &pl, err);
                if (rc) {
                        error_set_line(err, line_nr);
                        return rc;
                }

                if (pl.type == INST_NONE) continue;
                if (pl.type == INST_LABEL) continue;

                rc = handle_instruction(out, &pl, table, &var_counter, err);
                if (rc) {
                        error_set_line(err, line_nr);
                        return rc;
                }
        }
        return ERR_OK;
}

static int line_truncated(FILE *in, char *buf) {
        if (strchr(buf, '\n') == NULL && !feof(in)) {
                return 1;
        }
        return 0;
}

static ErrorCode handle_label(
        ParsedLine *pl, 
        SymbolTable *table, 
        int rom_address, 
        Error *err
) {
        int address;
        ErrorCode rc = find_symbol(table, pl->value, &address);
        if (rc == ERR_OK) {
                error_set(err, ERR_LABEL_REDECLARED);
                return ERR_LABEL_REDECLARED;
        }

        rc = add_symbol(table, pl->value, rom_address, err);
        if (rc) return rc;

        return ERR_OK;
}

static ErrorCode handle_instruction(
        FILE *out,
        ParsedLine *pl, 
        SymbolTable *table, 
        int *var_counter, 
        Error *err
) {
        char buf_data[INST_SIZE + 1];
        Buffer buf = {
                .data = buf_data, 
                .size = sizeof(buf_data)
        };

        if (pl->type == INST_A) {
                ErrorCode rc = handle_a(pl, table, var_counter, &buf, err);
                if (rc) return rc;
        } else {
                ErrorCode rc = handle_c(pl, &buf, err);
                if (rc) return rc;
        }

        fprintf(out, "%s\n", buf.data);
        return ERR_OK;
}

static ErrorCode handle_a(
        ParsedLine *pl, 
        SymbolTable *table, 
        int *var_counter, 
        Buffer *buf,
        Error *err
) {
        const char *value = pl->value;
        if (isnumber(value)) {
                int address = atoi(value);
                a_to_binary(address, buf);
                return ERR_OK;
        } 

        int address;
        ErrorCode rc = find_symbol(table, value, &address);
        if (rc == ERR_OK) {
                a_to_binary(address, buf);
                return ERR_OK;
        } 

        rc = add_symbol(table, value, *var_counter, err);
        if (rc) return rc;

        a_to_binary(*var_counter, buf);
        (*var_counter)++;

        return ERR_OK;
}

static ErrorCode handle_c(ParsedLine *pl, Buffer *buf, Error *err) {
        ErrorCode rc = c_to_binary(pl->dest, pl->comp, pl->jump, buf, err);
        if (rc) return rc;
        return ERR_OK;
}

static int isnumber(const char *s) {
        for (int i = 0; s[i]; i++) {
                if (!isdigit(s[i])) {
                        return 0;
                }
        }
        return 1;
}
