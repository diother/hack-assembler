#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "plumbing.h"
#include "error.h"
#include "symbol_table.h"

static void set_output_name(const char *in, char *out) 
{
        strcpy(out, in);

        char *dot = strrchr(out, '.');

        if (dot) {
                strcpy(dot, ".hack");
        } else {
                strcat(out, ".hack");
        }
}

int init_application(
        int argc, char *argv[], FILE **in, FILE **out, SymbolTable *tb, 
        Error *err)
{
        init_error(err);

        if (argc != 2)
                return set_error(err, ERR_USAGE);

        char *input = argv[1];
        char output[256];
        set_output_name(input, output);

        *in = fopen(input, "r");
        if (!*in)
                return set_error(err, ERR_FILE_INPUT);

        *out = fopen(output, "w");
        if (!*out)
                return set_error(err, ERR_FILE_OUTPUT);

        return init_symbol_table(tb, err);
}


void cleanup_application(FILE *in, FILE *out) 
{
        if (in)
                fclose(in);

        if (out)
                fclose(out);
}

int read_source_line(
        FILE *in, char *line, size_t size, int *line_number, Error *err)
{
        if (!fgets(line, size, in)) {
                if (ferror(in))
                        return set_error(err, ERR_FILE_INPUT);

                return 0;
        }

        (*line_number)++;

        if (!strchr(line, '\n') && !feof(in))
                return set_error(err, ERR_LINE_TOO_LONG);

        return 1;
}

int write_instruction(FILE *out, const char *instruction, Error *err)
{
        if (fprintf(out, "%s\n", instruction) < 0)
                return set_error(err, ERR_FILE_OUTPUT);

        return 0;
}
