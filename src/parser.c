#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include "parser.h"

static int parse_empty(ParsedLine *pl); 
static int parse_label(char *line, ParsedLine *pl, Error *err);
static int parse_A(char *line, ParsedLine *pl, Error *err); 
static int parse_C(char *line, ParsedLine *pl, Error *err); 

static bool valid_symbol(const char *symbol, Error *err); 
static bool is_decimal_literal(const char *s); 

static bool lookup_dest(const char *dest, DestType *out); 
static bool lookup_comp(const char *comp, CompType *out); 
static bool lookup_jump(const char *jump, JumpType *out); 

static void clean_line(char **line); 

int parse_line(char *line, ParsedLine *pl, Error *err) {
        clean_line(&line);

        if (*line == '\0')
                return parse_empty(pl);

        if (*line == '(')
                return parse_label(line, pl, err);

        if (*line == '@')
                return parse_A(line, pl, err);

        return parse_C(line, pl, err);
}

static int parse_empty(ParsedLine *pl) {
        pl->inst_type = INST_NONE;
        return 0;
}

static int parse_label(char *line, ParsedLine *pl, Error *err) {
        char *close = strchr(line, ')');
        if (!close) {
                err->code = ERR_MISSING_CLOSING_PAREN;
                return 1;
        }

        if (close[1] != '\0') {
                err->code = ERR_LABEL_TRAILING_CHARACTERS;
                return 1;
        }

        line++;

        if (line == close) {
                err->code = ERR_EMPTY_LABEL;
                return 1;
        }
        *close = '\0';

        if (!valid_symbol(line, err))
                return 1;

        pl->inst_type = INST_LABEL;
        pl->value_type = VALUE_SYMBOL; 
        pl->value.symbol = line;

        return 0;
}

static int parse_A(char *line, ParsedLine *pl, Error *err) {
        char *value = line + 1;

        if (*value == '\0') {
                err->code = ERR_EMPTY_A_VALUE;
                return 1;
        }

        if (is_decimal_literal(value)) {
                long address = strtol(value, NULL, 10);

                if (address > 32767) {
                        err->code = ERR_ADDRESS_OUT_OF_RANGE;
                        return 1;
                }

                pl->value_type = VALUE_ADDRESS;
                pl->value.address = (int)address;
        }
        else {
                if (!valid_symbol(value, err))
                        return 1;

                pl->value_type = VALUE_SYMBOL;
                pl->value.symbol = value;
        }

        pl->inst_type = INST_A;

        return 0;
}

static int parse_C(char *line, ParsedLine *pl, Error *err) {
        char *dest_str = "";
        char *comp_str = line;
        char *jump_str = "";

        char *eq = strchr(comp_str, '=');
        if (eq) {
                *eq = '\0';
                dest_str = comp_str;
                comp_str = eq + 1;

                if (*dest_str == '\0') {
                        err->code = ERR_MISSING_DEST;
                        return 1;
                }
        }

        char *sc = strchr(comp_str, ';');
        if (sc) {
                *sc = '\0';
                jump_str = sc + 1;

                if (*jump_str == '\0') {
                        err->code = ERR_MISSING_JUMP;
                        return 1;
                }
        }

        if (!lookup_dest(dest_str, &pl->dest)) {
                err->code = ERR_INVALID_DEST;
                return 1;
        }

        if (!lookup_comp(comp_str, &pl->comp)) {
                err->code = ERR_INVALID_COMP;
                return 1;
        }

        if (!lookup_jump(jump_str, &pl->jump)) {
                err->code = ERR_INVALID_JUMP;
                return 1;
        }

        pl->inst_type = INST_C;

        return 0;
}

static bool valid_symbol(const char *symbol, Error *err) {
        if (!(isalpha((unsigned char)*symbol)
                || *symbol == '_'
                || *symbol == '.'
                || *symbol == '$'
                || *symbol == ':')) {
                err->code = ERR_SYMBOL_FIRST_CHAR;
                return false;
        }

        symbol++;

        while (*symbol) {
                if (!(isalnum((unsigned char)*symbol)
                        || *symbol == '_'
                        || *symbol == '.'
                        || *symbol == '$'
                        || *symbol == ':')) {
                        err->code = ERR_SYMBOL_CHAR;
                        return false;
                }
                symbol++;
        }

        return true;
}

static bool is_decimal_literal(const char *s) {
        if (*s == '\0')
                return false;

        while (*s) {
                if (!isdigit((unsigned char)*s))
                        return false;
                s++;
        }

        return true;
}


static bool lookup_dest(const char *dest, DestType *out) {
        bool a = false, d = false, m = false;

        for (const char *p = dest; *p; p++) {
                switch (*p) {
                        case 'A':
                                if (a) return false;
                                a = true;
                                break;

                        case 'D':
                                if (d) return false;
                                d = true;
                                break;

                        case 'M':
                                if (m) return false;
                                m = true;
                                break;

                        default:
                                return false;
                }
        }

        *out = (DestType)((a << 2) | (d << 1) | m);

        return true;
}

static const char *const comp_table[COMP_COUNT] = {
        "0",   "1",   "-1",  "D",   "A",   "M",   "!D",  "!A",  "!M",  "-D", 
        "-A", "-M",   "D+1", "A+1", "M+1", "D-1", "A-1", "M-1", "D+A", "D+M", 
        "D-A", "D-M", "A-D", "M-D", "D&A", "D&M", "D|A", "D|M"
};

static bool lookup_comp(const char *comp, CompType *out) {
        for (int c = 0; c < COMP_COUNT; c++) {
                if (strcmp(comp, comp_table[c]) == 0) {
                        *out = (CompType)c;
                        return true;
                }
        }

        return false;
}

static const char *const jump_table[JUMP_COUNT] = {
        "",  "JGT", "JEQ", "JGE", "JLT", "JNE", "JLE", "JMP"
};

static bool lookup_jump(const char *jump, JumpType *out) {
        for (int c = 0; c < JUMP_COUNT; c++) {
                if (strcmp(jump, jump_table[c]) == 0) {
                        *out = (JumpType)c;
                        return true;
                }
        }

        return false;
}

static void clean_line(char **line) {
        char *comment = strstr(*line, "//");
        if (comment) *comment = '\0';

        while (isspace((unsigned char)**line)) 
                (*line)++;

        size_t len = strlen(*line);

        while (len > 0 && isspace((unsigned char)(*line)[len - 1]))
                len--;

        (*line)[len] = '\0';
}
