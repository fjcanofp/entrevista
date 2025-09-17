#ifndef REPORT_H
#define REPORT_H

#include "log_parser.h"
#include "word_counter.h"

// Genera el informe en report.txt
void generate_report(const char *output_file, FileStats *files, size_t file_count,
                     WordCounter *global_counter, size_t topN);

#endif
