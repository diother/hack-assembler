#ifndef ASSEMBLER_H
#define ASSEMBLER_H

#include <stdio.h>
#include "symbol.h"
#include "error.h"

ErrorCode first_pass(FILE *in, SymbolTable *table, Error *err);
ErrorCode second_pass(FILE *in, FILE *out, SymbolTable *table, Error *err);

#endif
