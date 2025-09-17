#ifndef LOG_PARSER_H
#define LOG_PARSER_H

#include "word_counter.h"

// Estadísticas de cada fichero
typedef struct {
    char *filename;
    int lines_total;
    int lines_error;
    int readable; // 1 si se procesó correctamente, 0 si no
} FileStats;

// Procesa un fichero log y actualiza estadísticas + contador global de palabras
FileStats process_log_file(const char *filepath, WordCounter *global_counter);

#endif
