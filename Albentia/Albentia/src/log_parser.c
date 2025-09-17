#include "log_parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Normaliza palabra: minúsculas y sin signos de puntuación
static void normalize_word(char *word) {
    char *dst = word, *src = word;
    while (*src) {
        if (isalnum((unsigned char)*src))
            *dst++ = tolower((unsigned char)*src);
        src++;
    }
    *dst = '\0';
}

FileStats process_log_file(const char *filepath, WordCounter *global_counter) {
    FileStats stats = {strdup(filepath), 0, 0, 1};

    FILE *f = fopen(filepath, "r");
    if (!f) {
        stats.readable = 0;
        return stats;
    }

    char line[4096];
    while (fgets(line, sizeof(line), f)) {
        stats.lines_total++;
        if (strstr(line, "ERROR")) {
            stats.lines_error++;
        }

        char *token = strtok(line, " \t\n\r");
        while (token) {
            char buf[256];
            strncpy(buf, token, sizeof(buf));
            buf[sizeof(buf)-1] = '\0';
            normalize_word(buf);
            if (strlen(buf) > 0)
                add_word(global_counter, buf);
            token = strtok(NULL, " \t\n\r");
        }
    }

    fclose(f);
    return stats;
}
