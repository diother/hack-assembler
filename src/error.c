#include <stdio.h>
#include "error.h"

void error_clear(Error *err) {
        if (!err) return;

        err->code = ERR_OK;
        err->line = -1;
}


void error_set(Error *err, ErrorCode code) {
        if (!err) return;

        err->code = code;
}
void error_set_line(Error *err, int line) {
        if (!err) return;

        err->line = line;
}

static const char *error_message(ErrorCode code) {
        switch (code) {
                case ERR_OK:
                        return "No error";

                case ERR_SYNTAX:
                        return "Syntax error";

                case ERR_SYMBOL_NOT_FOUND:
                        return "Symbol not found";

                case ERR_LABEL_REDECLARED:
                        return "Label redeclared";

                case ERR_IO:
                        return "I/O error";

                case ERR_OUT_OF_MEMORY:
                        return "Out of memory";

                default:
                        return "Unknown error";
        }
}

void error_print(const Error *err) {
        if (!err || err->code == ERR_OK) return;

        printf("Error: %s", error_message(err->code));

        if (err->line >= 0) {
                printf(" (line: %d)", err->line);
        }

        printf("\n");
}
