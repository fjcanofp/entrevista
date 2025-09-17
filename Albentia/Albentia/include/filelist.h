#define FILE_UTILS_H
#include <stddef.h>       

// Estructura que representa una lista dinámica de strings.
// Se usará para guardar las rutas de los ficheros .log encontrados.

typedef struct {
    char **items;        // Array dinámico de cadenas (cada cadena es un path de un archivo)
    size_t count;        // Número actual de elementos en la lista
    size_t capacity;     // Capacidad máxima reservada (antes de necesitar redimensionar)
} FileList;

// Inicializa una lista de ficheros (reserva memoria inicial)
void init_file_list(FileList *list);

// Añade un nuevo fichero a la lista (amplía memoria si es necesario)
void add_file(FileList *list, const char *path);

// Libera la memoria ocupada por la lista y sus elementos
void free_file_list(FileList *list);

// Recorre recursivamente un directorio y añade todos los ficheros con extensión ".log"
void find_log_files(const char *dir_path, FileList *list);

