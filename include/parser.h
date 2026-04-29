#ifndef PARSER_H
#define PARSER_H

#include "error.h"

typedef enum {
        INST_NONE,
        INST_LABEL,
        INST_A,
        INST_C
} InstructionType;

typedef struct {
        InstructionType type;
        const char *value;
        const char *dest;
        const char *comp;
        const char *jump;
} ParsedLine;

ErrorCode parse_line(char *buf, ParsedLine *pl, Error *err);

#endif
