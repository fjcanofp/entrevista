#ifndef WORD_COUNTER_H
#define WORD_COUNTER_H

#include <stddef.h>

// Estructura para contar palabras dinámicamente
typedef struct {
    char *word;
    int count;
} WordEntry;

typedef struct {
    WordEntry *entries;
    size_t count;
    size_t capacity;
} WordCounter;

void init_word_counter(WordCounter *wc);
void add_word(WordCounter *wc, const char *word);
void free_word_counter(WordCounter *wc);

// Obtener top N palabras más frecuentes
WordEntry *get_top_words(WordCounter *wc, size_t N, size_t *out_count);

#endif
