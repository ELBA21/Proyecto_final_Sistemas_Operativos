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

void agregar_registro(char *path, int fd, char *registro) {
  struct stat sb;
  stat(path, &sb);

  char *buf = read_file(fd, sb.st_size);

  if (buf == NULL) {
    buf = malloc(1);

    buf = "\0";
  }
  size_t buf_size = strlen(buf);
  size_t reg_size = strlen(registro);

  char *temp =
      malloc(buf_size + reg_size +
             2); // variable temporal donde alojamos el tamano del buffer mas el
                 // registro para luego escribirlo en el archivo

  strcpy(temp, buf);
  free(buf); // liberar memoria alojada en el buffer

  strcat(temp, registro);

  write_to_file(temp, fd);
  free(temp);
}
