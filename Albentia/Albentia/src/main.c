#include <stdio.h>
#include <stdlib.h>
#include "../include/filelist.h"


// argc = número de argumentos pasados por consola
// argv = array de cadenas con los argumentos

int main(int argc, char *argv[]) {

    if (argc != 2) {
      
        printf("Error, usa sólo dos argumentos\n");

        return 1;
    }

    // Guarda el nombre del directorio de logs (primer argumento)
    const char *log_dir = argv[0];

    // Convierte el segundo argumento (texto) en un número entero
    size_t N = atoi(argv[1]);
    
    
    // Lista de archivos encontrados
    FileList files;
    init_file_list(&files);  

    // Busca recursivamente todos los ficheros .log dentro del directorio dado
    find_log_files(log_dir, &files);

/*
    // Reserva memoria para almacenar las estadísticas de cada archivo
    FileStats *stats = malloc(files.count * sizeof(FileStats));

    // Contador global de palabras (para todos los logs juntos)
    WordCounter global_counter;
    init_word_counter(&global_counter);

   
    // --- Procesamiento de cada log ---
    for (size_t i = 0; i < files.count; i++) {
        // Procesa cada archivo .log y guarda sus estadísticas
        // (líneas totales, líneas con ERROR, etc.)
        stats[i] = process_log_file(files.items[i], &global_counter);
    }

    // --- Generación del informe ---
    // Crea "report.txt" con:
    // - estadísticas por archivo
    // - totales globales
    // - top N palabras más frecuentes
    generate_report("report.txt", stats, files.count, &global_counter, N);

    // --- Liberación de memoria dinámica ---
    for (size_t i = 0; i < files.count; i++) {
        free(stats[i].filename);   // liberar cada nombre de archivo
    }
    free(stats);                   // liberar el array de estadísticas
    free_file_list(&files);        // liberar la lista de archivos
    free_word_counter(&global_counter); // liberar el contador global
*/
    return 0; // Fin del programa, éxito
}