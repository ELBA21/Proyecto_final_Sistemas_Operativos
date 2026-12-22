#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
#define ARCHIVO "calificaciones.txt"

int creacion_carpeta(char *direccion) { // le puse * para callar al lsp

  // Lo primero es saber si dicha carpeta existe ya, si no, nos daria error
  struct stat info_carpeta;
  int stat_error = stat(direccion, &info_carpeta);
  //stat retorna 0 cuando sale bien -1 cuando sale mal
  if (stat_error != 0) {
    // En caso de que stat de error, es posible que no haya encontrado nada, creeamos la carpeta
    int retorno = mkdir(direccion, 0755);
    if (retorno != 0) {
      perror("Creacion carpeta");
    }
    return retorno;
  } else {
    // Si stat_error = 0, La carpeta ya ha sido creada.
    printf("Carpeta creada anteriormente \n");
  }
  return 0;
}

int generar_Respaldo() {
  int estado_funcion =0; // -1 mal, 0 bien. Basicamente
  FILE *origen = fopen("calificaciones.txt", "rb");
  if (origen == NULL) {
    perror("Origen");
    return -1;
  }
  // Definimos el buff de memoria donde guardaremos el respaldo.
  FILE *destino = fopen("respaldos/calificaciones.txt", "wb");
  if (destino == NULL) {
    perror("Destino");
    fclose(origen); //Solo corresponde cerrar origen por que si estamos aqui ya se abrio antes.
    return -1;
  }
  char buffer[2048];
  size_t cantidad;

  while ((cantidad =  fread(buffer, 1, sizeof(buffer), origen)) > 0) {
    if (fwrite(buffer, 1, cantidad, destino) != cantidad) {
      perror("Escribir respaldo");
      estado_funcion = -1;
      break;
    }
  }
  // En esta seccion basicamente capturamos estados y definimos error.
  // NO se cierra inmediatamente para poder hacer fclose :D
  if (ferror(origen)) {
    printf("Error durante la lectura \n");
    estado_funcion = -1;
  }
  if (ferror(destino)) {
    printf("Error durante escritura \n");
    estado_funcion = -1;
  }
  if (fclose(origen) != 0) {
    perror("Cerrar origen");
    estado_funcion = -1;
  }
  if (fclose(destino)!=0) {
    perror("cerrar destino");
    estado_funcion =-1;
  }
  return estado_funcion;
}

int restaurar_Respaldo() {
  int estado_funcion = 0;
  FILE *origen = fopen("respaldos/calificaciones.txt", "rb");
  if (origen == NULL) {
    perror("restaurar_Resplado - origen");
    return -1;
  }

  FILE *destino = fopen("calificaciones.txt", "wb");
  if (destino == NULL) {
    perror(" restaurar_Respaldo - destino");
    fclose(origen);
    return -1;
  }
  char buffer[2048];
  size_t cantidad;
  while ((cantidad =  fread(buffer, 1, sizeof(buffer), origen)) > 0) {
    if (fwrite(buffer, 1, cantidad, destino) != cantidad) {
      perror("Restaurar respaldo");
      estado_funcion = -1;
      break;
    }
  }

  if (ferror(origen)) {
    printf("Error durante la lectura \n");
    estado_funcion = -1;
  }
  if (ferror(destino)) {
    printf("Error durante escritura \n");
    estado_funcion = -1;
  }
  if (fclose(origen) != 0) {
    perror("Cerrar origen");
    estado_funcion = -1;
  }
  if (fclose(destino)!=0) {
    perror("cerrar destino");
    estado_funcion =-1;
  }
  return estado_funcion;
}
