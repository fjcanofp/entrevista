#include "report.h"
#include <stdio.h>
#include <stdlib.h>

void generate_report(const char *output_file, FileStats *files, size_t file_count,
                     WordCounter *global_counter, size_t topN) {
    FILE *out = fopen(output_file, "w");
    if (!out) {
        fprintf(stderr, "No se pudo crear %s\n", output_file);
        return;
    }

    fprintf(out, "ANÁLISIS DE LOGS\n");
    fprintf(out, "================\n");
    fprintf(out, "Ficheros procesados:\n");
    fprintf(out, "--------------------\n");

    int total_files = file_count;
    int processed = 0;
    int total_lines = 0;
    int total_errors = 0;

    for (size_t i = 0; i < file_count; i++) {
        fprintf(out, "%zu) %s\n", i+1, files[i].filename);
        if (!files[i].readable) {
            fprintf(out, "- [ERROR] No se pudo abrir el fichero\n");
            continue;
        }
        processed++;
        fprintf(out, "- Líneas totales: %d\n", files[i].lines_total);
        fprintf(out, "- Líneas con \"ERROR\": %d\n", files[i].lines_error);

        total_lines += files[i].lines_total;
        total_errors += files[i].lines_error;
    }

    fprintf(out, "\nTotales globales:\n");
    fprintf(out, "-----------------\n");
    fprintf(out, "- Total de ficheros encontrados: %d\n", total_files);
    fprintf(out, "- Total de ficheros procesados correctamente: %d\n", processed);
    fprintf(out, "- Total de líneas: %d\n", total_lines);
    fprintf(out, "- Total de líneas con \"ERROR\": %d\n", total_errors);

    fprintf(out, "\nTop %zu palabras más frecuentes (global):\n", topN);
    fprintf(out, "---------------------------------------\n");
    size_t count;
    WordEntry *top = get_top_words(global_counter, topN, &count);
    for (size_t i = 0; i < count; i++) {
        fprintf(out, "%zu) %s : %d\n", i+1, top[i].word, top[i].count);
    }
    free(top);

    fclose(out);
}
