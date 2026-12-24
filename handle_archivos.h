#ifndef HANDLE_ARCHIVOS_H
#define HANDLE_ARCHIVOS_H

#include <stddef.h>

int open_file(char *path, int fd);
void write_to_file(char *buf, int fd);
char *read_file(int fd, size_t size);
void stat_file(char *path, int option);
void close_file(int fd);
void mostrar_contenido(const char *ruta);
int verificar_restauracion(const char *original, const char *backup);
int simular_dano(const char *ruta);

#endif
