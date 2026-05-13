#include <stdio.h>
#include <string.h>
#include "assembler.h"
#include "symbol.h"
#include "error.h"

static void set_output_name(char *in, const char *out);

int main(int argc, char *argv[]) {
        if (argc != 2) {
                printf("Usage: %s input.asm\n", argv[0]);
                return 1;
        }

        char *input = argv[1];
        char output[256];
        set_output_name(output, input);

        FILE *in = fopen(input, "r");
        if (!in) {
                printf("Could not open file\n");
                return 1;
        }

        FILE *out = fopen(output, "w");
        if (!out) {
                printf("Could not open file\n");
                return 1;
        }

        Error err;
        error_clear(&err);

        SymbolTable table; 
        ErrorCode rc = init_symbol(&table, &err);
        if (rc) {
                error_print(&err);
                return rc;
        }

        rc = first_pass(in, &table, &err);
        if (rc) {
                error_print(&err);
                return rc;
        }

        rewind(in);

        rc = second_pass(in, out, &table, &err);
        if (rc) {
                error_print(&err);
                return rc;
        }

        fclose(in);
        fclose(out);
        return 0;
}

static void set_output_name(char *out, const char *in) {
        strcpy(out, in);

        char *dot = strrchr(out, '.');

        if (dot) {
                strcpy(dot, ".hack");
        } else {
                strcat(out, ".hack");
        }
}
