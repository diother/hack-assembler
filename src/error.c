#include <stdio.h>
#include "error.h"

void init_error(Error *err) 
{
        if (!err) 
                return;

        err->code = ERR_OK;
        err->line = -1;
}

int set_error(Error *err, ErrorCode code)
{
        if (err->code == ERR_OK)
                err->code = code;

        return 1;
}

int set_error_line(Error *err, int line)
{
        if (err->line == -1)
                err->line = line;

        return 1;
}

static const char *error_message(ErrorCode code) 
{
        switch (code) {
                case ERR_USAGE:
                        return "Usage: ./bin/assembler input.asm";

                case ERR_FILE_INPUT:
                        return "Input file error";

                case ERR_FILE_OUTPUT:
                        return "Output file error";

                case ERR_MISSING_CLOSING_PAREN:
                        return "Missing closing parenthesis";

                case ERR_LABEL_TRAILING_CHARACTERS:
                        return "Trailing characters after label declaration";

                case ERR_EMPTY_LABEL:
                        return "Empty label";

                case ERR_EMPTY_A_VALUE:
                        return "Missing A-instruction value";

                case ERR_ADDRESS_OUT_OF_RANGE:
                        return "Address out of range";

                case ERR_MISSING_DEST:
                        return "Missing destination";

                case ERR_MISSING_JUMP:
                        return "Missing jump mnemonic";

                case ERR_INVALID_DEST:
                        return "Invalid destination mnemonic";

                case ERR_INVALID_COMP:
                        return "Invalid computation mnemonic";

                case ERR_INVALID_JUMP:
                        return "Invalid jump mnemonic";

                case ERR_SYMBOL_FIRST_CHAR:
                        return "Invalid first character in symbol";

                case ERR_SYMBOL_CHAR:
                        return "Invalid character in symbol";

                case ERR_LINE_TOO_LONG:
                        return "Line exceeds maximum length";

                case ERR_LABEL_REDECLARED:
                        return "Label redeclared";

                case ERR_OUT_OF_MEMORY:
                        return "Out of memory";

                default:
                        return "Unknown error";
        }
}

void print_diagnostics(const Error *err) 
{
        if (!err || err->code == ERR_OK) 
                return;

        printf("Error: %s", error_message(err->code));

        if (err->line >= 0)
                printf(" (line: %d)", err->line);

        printf("\n");
}
