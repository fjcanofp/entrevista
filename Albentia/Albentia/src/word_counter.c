#include "word_counter.h"
#include <stdlib.h>
#include <string.h>

void init_word_counter(WordCounter *wc) {
    wc->entries = NULL;
    wc->count = 0;
    wc->capacity = 0;
}

void add_word(WordCounter *wc, const char *word) {
    for (size_t i = 0; i < wc->count; i++) {
        if (strcmp(wc->entries[i].word, word) == 0) {
            wc->entries[i].count++;
            return;
        }
    }
    if (wc->count == wc->capacity) {
        wc->capacity = wc->capacity ? wc->capacity * 2 : 16;
        wc->entries = realloc(wc->entries, wc->capacity * sizeof(WordEntry));
    }
    wc->entries[wc->count].word = strdup(word);
    wc->entries[wc->count].count = 1;
    wc->count++;
}

void free_word_counter(WordCounter *wc) {
    for (size_t i = 0; i < wc->count; i++)
        free(wc->entries[i].word);
    free(wc->entries);
}

static int cmp_words(const void *a, const void *b) {
    const WordEntry *wa = a, *wb = b;
    return wb->count - wa->count;
}

WordEntry *get_top_words(WordCounter *wc, size_t N, size_t *out_count) {
    if (wc->count == 0) {
        *out_count = 0;
        return NULL;
    }

    WordEntry *copy = malloc(wc->count * sizeof(WordEntry));
    for (size_t i = 0; i < wc->count; i++) {
        copy[i].word = wc->entries[i].word;
        copy[i].count = wc->entries[i].count;
    }

    qsort(copy, wc->count, sizeof(WordEntry), cmp_words);

    *out_count = wc->count < N ? wc->count : N;
    return copy;
}
