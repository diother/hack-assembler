#include <stdio.h>
#include <string.h>

#include "code.h"
#include "error.h"

#define ARRAY_SIZE(t) (sizeof(t) / sizeof((t)[0]))

typedef struct {
        const char *mnemonic;
        const char *bin;
} Map;

typedef struct {
        Map *data;
        const int size;
} MapTable;

static const char *dest_data[] = {
        "000",
        "001",
        "010",
        "011",
        "100",
        "101",
        "110",
        "111"
};
static Map comp_data[] = {
        {"0",   "0101010"},
        {"1",   "0111111"},
        {"-1",  "0111010"},
        {"D",   "0001100"},
        {"A",   "0110000"},
        {"M",   "1110000"},
        {"!D",  "0001101"},
        {"!A",  "0110001"},
        {"!M",  "1110001"},
        {"-D",  "0001111"},
        {"-A",  "0110011"},
        {"-M",  "1110011"},
        {"D+1", "0011111"},
        {"A+1", "0110111"},
        {"M+1", "1110111"},
        {"D-1", "0001110"},
        {"A-1", "0110010"},
        {"M-1", "1110010"},
        {"D+A", "0000010"},
        {"D+M", "1000010"},
        {"D-A", "0010011"},
        {"D-M", "1010011"},
        {"A-D", "0000111"},
        {"M-D", "1000111"},
        {"D&A", "0000000"},
        {"D&M", "1000000"},
        {"D|A", "0010101"},
        {"D|M", "1010101"}
};
static Map jump_data[] = {
        {"",    "000"},
        {"JGT", "001"},
        {"JEQ", "010"},
        {"JGE", "011"},
        {"JLT", "100"},
        {"JNE", "101"},
        {"JLE", "110"},
        {"JMP", "111"}
};
static MapTable comp_table = {
        .data = comp_data,
        .size = ARRAY_SIZE(comp_data)
};
static MapTable jump_table = {
        .data = jump_data,
        .size = ARRAY_SIZE(jump_data)
};

static ErrorCode dest_lookup(const char *dest, const char **bin, Error *err);
static ErrorCode comp_lookup(const char *comp, const char **bin, Error *err);
static ErrorCode jump_lookup(const char *jump, const char **bin, Error *err);

void a_to_binary(int address, Buffer *buf) {
        buf->data[buf->size - 1] = '\0';
        for (int i = buf->size - 2; i >= 0; i--) {
                buf->data[i] = (address & 1) + '0';
                address >>= 1;
        }
}

ErrorCode c_to_binary(
        const char *dest, 
        const char *comp, 
        const char *jump, 
        Buffer *buf,
        Error *err
) {
        const char *comp_bin, *dest_bin, *jump_bin;

        ErrorCode rc = comp_lookup(comp, &comp_bin, err);
        if (rc) return rc;

        rc = dest_lookup(dest, &dest_bin, err);
        if (rc) return rc;

        rc = jump_lookup(jump, &jump_bin, err);
        if (rc) return rc;

        sprintf(buf->data, "111%s%s%s", comp_bin, dest_bin, jump_bin);
        return ERR_OK;
}

static ErrorCode dest_lookup(const char *dest, const char **bin, Error *err) {
        int a = 0, d = 0, m = 0;
        for (const char *p = dest; *p; p++) {
                switch (*p) {
                        case 'A':
                                if (a) goto error;
                                a = 1;
                                break;
                        case 'D':
                                if (d) goto error;
                                d = 1;
                                break;
                        case 'M':
                                if (m) goto error;
                                m = 1;
                                break;
                        default:
                                goto error;
                }
        }
        *bin = dest_data[(a << 2) | (d << 1) | m];
        return ERR_OK;
error:
        error_set(err, ERR_SYNTAX);
        return ERR_SYNTAX;
}

static ErrorCode table_lookup(
        MapTable *table,
        const char *mnemonic,
        const char **bin, 
        Error *err
) {
        for (int i = 0; i < table->size; i++) {
                if (strcmp(table->data[i].mnemonic, mnemonic) == 0) {
                        *bin = table->data[i].bin;
                        return ERR_OK;
                }
        }
        error_set(err, ERR_SYNTAX);
        return ERR_SYNTAX;
}

static ErrorCode comp_lookup(const char *comp, const char **bin, Error *err) {
        return table_lookup(&comp_table, comp, bin, err);
}

static ErrorCode jump_lookup(const char *jump, const char **bin, Error *err) {
        return table_lookup(&jump_table, jump, bin, err);
}
