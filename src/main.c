#include <stdio.h>
#include <string.h>
#include "assembler.h"
#include "symbol.h"
#include "error.h"

static void set_output_name(const char *in, char *out);

int main(int argc, char *argv[]) {
        FILE *in = NULL;
        FILE *out = NULL;
        Error err;
        error_clear(&err);
        ErrorCode rc = ERR_OK;

        if (argc != 2) {
                printf("Usage: %s input.asm\n", argv[0]);
                rc = ERR_USAGE;
                goto cleanup;
        }

        char *input = argv[1];
        char output[256];
        set_output_name(input, output);

        in = fopen(input, "r");
        if (!in) {
                printf("Could not open input file\n");
                rc = ERR_IO;
                goto cleanup;
        }

        out = fopen(output, "w");
        if (!out) {
                printf("Could not open output file\n");
                rc = ERR_IO;
                goto cleanup;
        }

        SymbolTable table; 
        rc = init_symbol(&table, &err);
        if (rc) goto cleanup;

        rc = first_pass(in, &table, &err);
        if (rc) goto cleanup;

        rewind(in);

        rc = second_pass(in, out, &table, &err);
        if (rc) goto cleanup;

cleanup:
        if (out) fclose(out);
        if (in) fclose(in);

        error_print(&err);
        return rc;
}

static void set_output_name(const char *in, char *out) {
        strcpy(out, in);

        char *dot = strrchr(out, '.');

        if (dot) {
                strcpy(dot, ".hack");
        } else {
                strcat(out, ".hack");
        }
}
