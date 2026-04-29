#ifndef CODE_H
#define CODE_H

#include "error.h" 

typedef struct {
        char *data;
        int size;
} Buffer;

void a_to_binary(int address, Buffer *buf);

ErrorCode c_to_binary(
        const char *dest, 
        const char *comp, 
        const char *jump, 
        Buffer *buf,
        Error *err
);

#endif
