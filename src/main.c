/**
 * Assembler orchestration.
 *
 * Coordinates the two-pass assembly pipeline.
 *
 * First pass:
 *   - collects label definitions
 *
 * Second pass:
 *   - resolves symbolic references
 *   - allocates variable addresses
 *   - generates machine code
 *
 * Contract:
 *   - Reparses the source during each pass.
 *   - Delegates syntax analysis to the parser.
 *   - Delegates symbol management to the symbol resolver.
 *   - Delegates instruction encoding to the code generator.
 *   - Reports errors but does not perform diagnostics.
 *
 * This module defines the assembly workflow. It does not implement the
 * individual stages of the assembler.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "symbol_table.h"
#include "symbol_resolution.h"
#include "error.h"
#include "code_generation.h"
#include "plumbing.h"

static int collect_labels(FILE *in, SymbolTable *tb, Error *err);
static int translate_program(FILE *in, FILE *out, SymbolTable *tb, Error *err);

int main(int argc, char *argv[])
{
        FILE *in = NULL;
        FILE *out = NULL;
        Error err;
        SymbolTable tb;

        if (init_application(argc, argv, &in, &out, &tb, &err))
                goto cleanup;

        if (collect_labels(in, &tb, &err))
                goto cleanup;

        rewind(in);

        if (translate_program(in, out, &tb, &err))
                goto cleanup;

cleanup:
        cleanup_application(in, out);
        print_diagnostics(&err);

        return err.code;
}

static int collect_labels(FILE *in, SymbolTable *tb, Error *err)
{
        char line[256];
        int rom_address = 0;
        int line_number = 0;

        while (read_source_line(in, line, sizeof(line), &line_number, err)) {
                ParsedLine pl;

                if (parse_instruction(line, &pl, err))
                        return set_error_line(err, line_number);

                if (is_empty(&pl)) {
                        continue;
                }

                if (is_label(&pl)) {
                        if (declare_label(&pl, tb, rom_address, err))
                                return set_error_line(err, line_number);

                        continue;
                }

                rom_address++;
        }

        return 0;
}

static int translate_program(FILE *in, FILE *out, SymbolTable *tb, Error *err)
{
        char line[256];
        int line_number = 0;
        int next_variable_address = 16;

        while (read_source_line(in, line, sizeof(line), &line_number, err)) {
                ParsedLine pl;

                if (parse_instruction(line, &pl, err))
                        return set_error_line(err, line_number);

                if (is_empty(&pl) || is_label(&pl))
                        continue;

                ResolvedInstruction ri;

                if (resolve_symbol(&pl, tb, &next_variable_address, &ri, err))
                        return set_error_line(err, line_number);

                char instruction[17];

                if (is_A(&ri))
                        generate_A(&ri, instruction);
                else
                        generate_C(&ri, instruction);

                if (write_instruction(out, instruction, err))
                        return set_error_line(err, line_number);
        }

        return 0;
}
