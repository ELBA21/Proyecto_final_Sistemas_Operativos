#include "respaldos.h"
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

int open_file(char *path) {
  mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;
  int fd;
  fd = open(path, O_RDWR | O_CREAT,
            mode); // rdwr para poder escribir y leer en vez de wronly

  return fd;
}

void write_to_file(char *buf, int fd) {
  ssize_t nbytes;
  ssize_t bytes_written;

  nbytes = strlen(buf);

  bytes_written = write(fd, buf, nbytes);

  if (bytes_written == -1) {
    perror("write");
    return;
  }
}

char *read_file(int fd, size_t size) {

  ssize_t bytes_read;
  char *buf = malloc(size + 1);
  lseek(fd , 0, SEEK_SET);
  bytes_read = read(fd, buf, size);

  if (bytes_read == -1) {
    perror("read");
    return NULL;
  }
  buf[bytes_read] = '\0';

  // printf("%s\n", buf);
  return buf;
}

void stat_file(char *path, int option) {
  // pide que se reviseh solamente los permisos pero voy a hacer esta funcion de
  // forma modular para poder mostrar mas cosas del stat si es necesario agregar
  // mas cosas despues

  struct stat sb; // sale en man7 stat(2) no se para que sirve
  stat(path, &sb);

  switch (option) {
  case 0: // permisos
    printf("Permisos: %03o\n", sb.st_mode & 0777);
    break;
  case 1: // Bytes
    printf("Tamaño: %ldb\n", (long)sb.st_size);
    break;
  }
}

void close_file(int fd) { close(fd); }

void mostrar_contenido(const char *ruta){
  FILE *archivo = fopen(ruta, "r");
  if (archivo == NULL) {
    perror("mostrar contenido");
    return;
  }
  char linea[1024]; //Basicamente abrimos el archivo y mostraos su buffer con un prinf
  while (fgets(linea, sizeof(linea), archivo) != NULL) {
    printf("%s", linea);
  }
  fclose(archivo);
}

int verificar_restauracion(const char *original, const char *backup) {
  FILE *archivo_original = fopen(original, "rb");
  FILE *archivo_backup = fopen(backup, "rb");
  if (archivo_original == NULL || archivo_backup == NULL) {
    if (archivo_original != NULL) {
      fclose(archivo_original);
    }
    if (archivo_backup != NULL) {
      fclose(archivo_backup);
    }
    return -1;
  }
  int comodin_1, comodin_2;
  int es_igual = 0; // 0 para "si", -1 para "no". Por nomenclatura.
  do {
    comodin_1 = fgetc(archivo_original);
    comodin_2 = fgetc(archivo_backup);
    if (comodin_1 !=  comodin_2) {
      es_igual = -1;
    }
  } while (comodin_1 != EOF && comodin_2 != EOF && es_igual == 0);

  fclose(archivo_original);
  fclose(archivo_backup);
  return es_igual;
}

int simular_dano(const char *ruta) {
  FILE *damage = fopen(ruta, "w");
  if (damage == NULL) {
    perror("simular_dano");
    return -1;
  }
  fprintf(damage, "ARCHIVO MODIFICADO - registro eliminado \n");
  fclose(damage);

  printf("\nContenido tras perdida \n");
  mostrar_contenido(ruta);
  if (restaurar_Respaldo() != 0) {
    printf("ERROR: no se pudo restaurar");
    return -1;
  }
  printf("\nContenido recuperado\n");
  mostrar_contenido(ruta);
  if (verificar_restauracion(ruta, "respaldos/calificaciones.txt") == 0) {
    printf("OK: Contenido recuperado\n");
    return 0;
  } else {
    printf("ERROR: el contenido restaurado NO coincide \n");
    return -1;
  }
}
