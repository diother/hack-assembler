#ifndef ERROR_H
#define ERROR_H

typedef enum {
        ERR_OK = 0,

        ERR_SYNTAX,
        ERR_SYMBOL_NOT_FOUND,
        ERR_LABEL_REDECLARED,

        ERR_IO,
        ERR_OUT_OF_MEMORY,

        ERR_UNKNOWN
} ErrorCode;

typedef struct {
        ErrorCode code;
        int line;       /* -1 if unknown */
} Error;

void error_clear(Error *err);

void error_set(Error *err, ErrorCode code);
void error_set_line(Error *err, int line);

void error_print(const Error *err);

#endif
