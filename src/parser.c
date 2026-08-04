#include <string.h>
#include <ctype.h>
#include "parser.h"

static void clean_line(char **line);
static ErrorCode extract_label(char **line, Error *err);
static void parse_C_inst(
        char *line, 
        const char **dest, 
        const char **comp, 
        const char **jump
);

ErrorCode parse_line(char *line, ParsedLine *pl, Error *err) {
        clean_line(&line);

        if (strlen(line) == 0) {
                pl->type = INST_NONE;
        } 
        else if (*line == '(') {
                ErrorCode rc = extract_label(&line, err);
                if (rc) return rc;

                pl->type = INST_LABEL;
                pl->value = line;
        } 
        else if (*line == '@') {
                pl->type = INST_A;
                pl->value = line + 1;
        } 
        else {
                const char *dest, *comp, *jump; 
                parse_C_inst(line, &dest, &comp, &jump);

                pl->type = INST_C;
                pl->dest = dest;
                pl->comp = comp;
                pl->jump = jump;
        }
        return ERR_OK;
}

static void clean_line(char **line) {
        char *comment = strstr(*line, "//");
        if (comment) *comment = '\0';

        while (isspace((unsigned char)**line)) (*line)++;

        int i = strlen(*line) - 1;
        while (i >= 0 && isspace((unsigned char)(*line)[i])) i--;

        (*line)[i + 1] = '\0';
}

static ErrorCode extract_label(char **line, Error *err) {
        char *close = strrchr(*line, ')');
        if (!close) {
                error_set(err, ERR_SYNTAX);
                return ERR_SYNTAX;
        }
        (*line)++;

        if (*line == close) {
                error_set(err, ERR_SYNTAX);
                return ERR_SYNTAX;
        }
        *close = '\0';

        return ERR_OK;
}

static void parse_C_inst(
        char *line, 
        const char **dest, 
        const char **comp, 
        const char **jump
) {
        *dest = "";
        *comp = line;
        *jump = "";

        char *eq = strchr(*comp, '=');
        if (eq) {
                *eq = '\0';
                *dest = *comp;
                *comp = eq + 1;
        }

        char *sc = strchr(*comp, ';');
        if (sc) {
                *sc = '\0';
                *jump = sc + 1;
        }
}
