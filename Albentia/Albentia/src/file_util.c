#include "../include/filelist.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>

// Inicializa la lista de archivos
void init_file_list(FileList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

// Añade un archivo a la lista, ampliando memoria si es necesario
void add_file(FileList *list, const char *path) {
    if (list->count == list->capacity) {
        list->capacity = list->capacity ? list->capacity * 2 : 8;
        list->items = realloc(list->items, list->capacity * sizeof(char*));
    }
    list->items[list->count++] = strdup(path); // ++ dentro del acceso para simplificar
}

// Libera memoria de la lista
void free_file_list(FileList *list) {
    for (size_t i = 0; i < list->count; i++) free(list->items[i]);
    free(list->items);
}

// Verifica si el nombre termina en ".log"
static int ends_with_log(const char *name) {
    size_t len = strlen(name);
    return (len > 4 && strcmp(name + len - 4, ".log") == 0);
}

// Busca archivos .log recursivamente
void find_log_files(const char *dir_path, FileList *list) {
    DIR *dir = opendir(dir_path);
    if (!dir) return;

    struct dirent *entry;
    char path[4096];
    struct stat st;

    while ((entry = readdir(dir))) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;

        snprintf(path, sizeof(path), "%s/%s", dir_path, entry->d_name);
        if (stat(path, &st) == -1) continue;

        if (S_ISDIR(st.st_mode)) find_log_files(path, list);
        else if (S_ISREG(st.st_mode) && ends_with_log(entry->d_name)) add_file(list, path);
    }

    closedir(dir);
}

