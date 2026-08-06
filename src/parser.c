#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include "parser.h"

static int parse_empty(ParsedLine *pl); 
static int parse_label(char *line, ParsedLine *pl, Error *err);
static int parse_A(char *line, ParsedLine *pl, Error *err); 
static int parse_C(char *line, ParsedLine *pl, Error *err); 

static int validate_symbol(const char *symbol, Error *err); 
static bool is_decimal_literal(const char *s); 

static int lookup_dest(const char *dest, DestType *out); 
static int lookup_comp(const char *comp, CompType *out); 
static int lookup_jump(const char *jump, JumpType *out); 

static void normalize_line(char **line); 

int parse_instruction(char *line, ParsedLine *pl, Error *err) 
{
        normalize_line(&line);

        if (*line == '\0') {
                return parse_empty(pl);
        }

        if (*line == '(') {
                return parse_label(line, pl, err);
        }

        if (*line == '@') {
                return parse_A(line, pl, err);
        }

        return parse_C(line, pl, err);
}

static int parse_empty(ParsedLine *pl) 
{
        pl->instruction_type = INSTRUCTION_NONE;
        return 0;
}

static int parse_label(char *line, ParsedLine *pl, Error *err) 
{
        char *close = strchr(line, ')');
        if (!close)
                return set_error(err, ERR_MISSING_CLOSING_PAREN);

        if (close[1] != '\0')
                return set_error(err, ERR_LABEL_TRAILING_CHARACTERS);

        line++;

        if (line == close)
                return set_error(err, ERR_EMPTY_LABEL);

        *close = '\0';

        if (validate_symbol(line, err))
                return 1;

        pl->instruction_type = INSTRUCTION_LABEL;
        pl->value_type = VALUE_SYMBOL; 
        pl->value.symbol = line;

        return 0;
}

static int parse_A(char *line, ParsedLine *pl, Error *err) 
{
        char *value = line + 1;

        if (*value == '\0')
                return set_error(err, ERR_EMPTY_A_VALUE);

        if (is_decimal_literal(value)) {
                long address = strtol(value, NULL, 10);

                if (address > 32767)
                        return set_error(err, ERR_ADDRESS_OUT_OF_RANGE);

                pl->value_type = VALUE_ADDRESS;
                pl->value.address = (int)address;
        }
        else {
                if (validate_symbol(value, err))
                        return 1;

                pl->value_type = VALUE_SYMBOL;
                pl->value.symbol = value;
        }

        pl->instruction_type = INSTRUCTION_A;

        return 0;
}

static int parse_C(char *line, ParsedLine *pl, Error *err) 
{
        char *dest_str = "";
        char *comp_str = line;
        char *jump_str = "";

        char *eq = strchr(comp_str, '=');
        if (eq) {
                *eq = '\0';
                dest_str = comp_str;
                comp_str = eq + 1;

                if (*dest_str == '\0')
                        return set_error(err, ERR_MISSING_DEST);
        }

        char *sc = strchr(comp_str, ';');
        if (sc) {
                *sc = '\0';
                jump_str = sc + 1;

                if (*jump_str == '\0')
                        return set_error(err, ERR_MISSING_JUMP);
        }

        if (lookup_dest(dest_str, &pl->dest))
                return set_error(err, ERR_INVALID_DEST);

        if (lookup_comp(comp_str, &pl->comp))
                return set_error(err, ERR_INVALID_COMP);

        if (lookup_jump(jump_str, &pl->jump))
                return set_error(err, ERR_INVALID_JUMP);

        pl->instruction_type = INSTRUCTION_C;

        return 0;
}

static bool is_symbol_start(char c)
{ 
        return isalpha((unsigned char)c)
                || c == '_'
                || c == '.'
                || c == '$'
                || c == ':';
}

static bool is_symbol_char(char c) 
{
        return isalnum((unsigned char)c)
                || c == '_'
                || c == '.'
                || c == '$'
                || c == ':';
}

static int validate_symbol(const char *symbol, Error *err) 
{
        if (!is_symbol_start(*symbol))
                return set_error(err, ERR_SYMBOL_FIRST_CHAR);

        symbol++;

        while (*symbol) {
                if (!is_symbol_char(*symbol))
                        return set_error(err, ERR_SYMBOL_CHAR);

                symbol++;
        }

        return 0;
}

static bool is_decimal_literal(const char *s) 
{
        if (*s == '\0')
                return false;

        while (*s) {
                if (!isdigit((unsigned char)*s))
                        return false;
                s++;
        }

        return true;
}


static int lookup_dest(const char *dest, DestType *out) 
{
        bool a = false, d = false, m = false;

        for (const char *p = dest; *p; p++) {
                switch (*p) {
                        case 'A':
                                if (a) return 1;
                                a = true;
                                break;

                        case 'D':
                                if (d) return 1;
                                d = true;
                                break;

                        case 'M':
                                if (m) return 1;
                                m = true;
                                break;

                        default:
                                return 1;
                }
        }

        *out = (DestType)((a << 2) | (d << 1) | m);

        return 0;
}

static const char *const comp_table[COMP_COUNT] = {
        "0",   "1",   "-1",  "D",   "A",   "M",   "!D",  "!A",  "!M",  "-D", 
        "-A", "-M",   "D+1", "A+1", "M+1", "D-1", "A-1", "M-1", "D+A", "D+M", 
        "D-A", "D-M", "A-D", "M-D", "D&A", "D&M", "D|A", "D|M"
};

static int lookup_comp(const char *comp, CompType *out) 
{
        for (int c = 0; c < COMP_COUNT; c++) {
                if (strcmp(comp, comp_table[c]) == 0) {
                        *out = (CompType)c;
                        return 0;
                }
        }

        return 1;
}

static const char *const jump_table[JUMP_COUNT] = {
        "",  "JGT", "JEQ", "JGE", "JLT", "JNE", "JLE", "JMP"
};

static int lookup_jump(const char *jump, JumpType *out) 
{
        for (int c = 0; c < JUMP_COUNT; c++) {
                if (strcmp(jump, jump_table[c]) == 0) {
                        *out = (JumpType)c;
                        return 0;
                }
        }

        return 1;
}

static void normalize_line(char **line) 
{
        char *comment = strstr(*line, "//");
        if (comment) *comment = '\0';

        while (isspace((unsigned char)**line)) 
                (*line)++;

        size_t len = strlen(*line);

        while (len > 0 && isspace((unsigned char)(*line)[len - 1]))
                len--;

        (*line)[len] = '\0';
}

bool is_empty(const ParsedLine *pl) 
{
        return pl->instruction_type == INSTRUCTION_NONE;
}

bool is_label(const ParsedLine *pl) 
{
        return pl->instruction_type == INSTRUCTION_LABEL;
}
