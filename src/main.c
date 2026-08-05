#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "assembler.h"
#include "symbol.h"
#include "error.h"

static void set_output_name(const char *in, char *out);

int main(int argc, char *argv[]) {
        FILE *in = NULL;
        FILE *out = NULL;
        Error err;
        error_clear(&err);
        int exit_status = EXIT_FAILURE;

        if (argc != 2) {
                printf("Usage: %s input.asm\n", argv[0]);
                goto cleanup;
        }

        char *input = argv[1];
        char output[256];
        set_output_name(input, output);

        in = fopen(input, "r");
        if (!in) {
                printf("Could not open input file\n");
                goto cleanup;
        }

        out = fopen(output, "w");
        if (!out) {
                printf("Could not open output file\n");
                goto cleanup;
        }

        SymbolTable table; 
        if (init_symbol(&table, &err))
                goto cleanup;

        if (first_pass(in, &table, &err)) 
                goto cleanup;

        rewind(in);

        if (second_pass(in, out, &table, &err)) 
                goto cleanup;

        exit_status = EXIT_SUCCESS;

cleanup:
        if (out) fclose(out);
        if (in) fclose(in);

        error_print(&err);
        return exit_status;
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
