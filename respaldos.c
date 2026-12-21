#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>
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
void generar_Respaldo() {
  FILE *origen = fopen("calificaciones.txt", "rb");
  FILE *destino = fopen("respaldos/calificaciones_backup.txt", "wb");

  char buffer[1024];
  size_t cantidad;

  if (origen == NULL || destino == NULL) {
    printf("Error al abrir archivos \n");
    if (origen != NULL) {
      perror("Error en destino \n");
      fclose(origen);
    }
    if (destino != NULL) {
      perror("Error en origen \n");
      fclose(destino);
    }
    return;
  }

  while ((cantidad =  fread(buffer, 1, sizeof(buffer), origen)) > 0) {
    if (fwrite(buffer, 1, cantidad, destino) != cantidad) {
      perror("Escribir respaldo");
      break;
    }
  }

  if (ferror(origen)) {
    printf("Error durante la lectura \n");
  }
  fclose(origen);
  fclose(destino);
}




int main() {
  creacion_carpeta("respaldo");
  generar_Respaldo();
  return 0;
}
