#include <stddef.h>
#include <stdbool.h>

#include "symbol_resolution.h"
#include "symbol_table.h"

static int resolve_C_instruction(const ParsedLine *pl, ResolvedInstruction *ri);
static int resolve_A_instruction(int address, ResolvedInstruction *ri);

int declare_label(
        const ParsedLine *pl, SymbolTable *tb, int rom_address, Error *err)
{
        if (symbol_found(tb, pl->value.symbol, NULL))
                return set_error(err, ERR_LABEL_REDECLARED);

        return insert_symbol(tb, pl->value.symbol, rom_address, err);
}

int resolve_symbol(
        const ParsedLine *pl, SymbolTable *tb, int *next_variable_address, 
        ResolvedInstruction *ri, Error *err)
{
        if (pl->instruction_type == INSTRUCTION_C)
                return resolve_C_instruction(pl, ri);

        if (pl->value_type == VALUE_ADDRESS)
                return resolve_A_instruction(pl->value.address, ri);

        int address;

        if (symbol_found(tb, pl->value.symbol, &address))
                return resolve_A_instruction(address, ri);

        if (insert_symbol(tb, pl->value.symbol, *next_variable_address, err))
                return 1;

        resolve_A_instruction(*next_variable_address, ri);

        (*next_variable_address)++;

        return 0;
}

static int resolve_C_instruction(const ParsedLine *pl, ResolvedInstruction *ri)
{
        ri->instruction_type = INSTRUCTION_C;
        ri->c.dest = pl->dest;
        ri->c.comp = pl->comp;
        ri->c.jump = pl->jump;

        return 0;
}

static int resolve_A_instruction(int address, ResolvedInstruction *ri)
{
        ri->instruction_type = INSTRUCTION_A;
        ri->address = address;
        return 0;
}

bool is_A(const ResolvedInstruction *ri) 
{
        return ri->instruction_type == INSTRUCTION_A;
}
