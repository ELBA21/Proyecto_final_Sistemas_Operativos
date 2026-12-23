#include "handle_archivos.h"
#include <fcntl.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

// estuve webeando todo un dia para que sea asi de simple
void agregar_registro(int fd, char *registro) {
  lseek(fd, 0, SEEK_END); // ir al final del registro

  char *temp = malloc(strlen(registro) + 2);

  // agregar salto de linea al registro
  strcpy(temp, registro);
  strcat(temp, "\n");

  write_to_file(temp, fd);
}

// para eliminar un registro por ahora tendras que copiar y pegar el registro
// tal cual
void eliminar_registro(int fd, char *path, char *registro) {
  struct stat sb; // sale en man7 stat(2) no se para que sirve
  stat(path, &sb);

  size_t size = sb.st_size + 1;
  char *search = "\n";

  char *buf = read_file(fd, size);
  char *temp = malloc(
      size); // alojo mas memoria de la que es necesaria pero no me importa

  strcpy(temp, "\0");

  char *token = strtok(buf, search);

  while (token != NULL) {
    if (!strcmp(token, registro)) {
      strcat(temp, token);
      strcat(temp, "\n");
    }
    token = strtok(NULL, "\n");
  }
  ftruncate(fd, 0);

  lseek(fd, 0, SEEK_SET); // ir al inicio del registro
  write_to_file(temp, fd);
  free(temp);
}
