#include <stdio.h>
#include <string.h>

#include "code_generation.h"
#include "error.h"

void generate_A(ResolvedInstruction *ri, char *buf) 
{
        int address = ri->address;

        buf[0] = '0';
        buf[INST_SIZE] = '\0';

        for (int i = INST_SIZE - 1; i >= 0; i--) {
                buf[i] = (address & 1) + '0';
                address >>= 1;
        }
}

static const char *const comp_bits[COMP_COUNT] = {
        "0101010", "0111111", "0111010", "0001100", "0110000", "1110000",
        "0001101", "0110001", "1110001", "0001111", "0110011", "1110011",
        "0011111", "0110111", "1110111", "0001110", "0110010", "1110010",
        "0000010", "1000010", "0010011", "1010011", "0000111", "1000111",
        "0000000", "1000000", "0010101", "1010101"
};

void generate_C(ResolvedInstruction *ri, char *buf) 
{
        DestType dest = ri->c.dest;
        CompType comp = ri->c.comp;
        JumpType jump = ri->c.jump;

        memcpy(buf, "111", 3);
        memcpy(buf + 3, comp_bits[comp], 7);

        buf[10] = ((dest >> 2) & 1) + '0';
        buf[11] = ((dest >> 1) & 1) + '0';
        buf[12] = ( dest       & 1) + '0';

        buf[13] = ((jump >> 2) & 1) + '0';
        buf[14] = ((jump >> 1) & 1) + '0';
        buf[15] = ( jump       & 1) + '0';

        buf[16] = '\0';
}
