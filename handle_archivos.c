#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int open_file(char *path, int fd) {
  mode_t mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH;

  fd = open(path, O_RDWR | O_CREAT | O_TRUNC,
            mode); // rdwr para poder escribir y leer en vez de wronly

  return fd;
}

void write_to_file(char *buf, int fd) {
  ssize_t nbytes;
  ssize_t bytes_written;

  nbytes = strlen(buf);

  bytes_written = write(fd, buf, nbytes);
  // volver al inicio del archivo
  lseek(fd, 0, SEEK_SET);
}

ssize_t read_file(char *buf, int fd) { // ssize_t para usar los bytes leidos
                                       // para modificar registros despues
  ssize_t bytes_read;

  bytes_read = read(fd, buf, sizeof(buf) - 1);
  buf[bytes_read] = '\0';

  // imprimir buffer de los datos leidos
  // printf("%s\n", buf); // lo comento porque
  // volver al inicio del archivo, no se si es necesario al leer pero lo pongo
  // igual
  lseek(fd, 0, SEEK_SET);
  return bytes_read;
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
