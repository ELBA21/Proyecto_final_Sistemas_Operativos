#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
//
#include "handle_archivos.h"
#include "respaldos.h"

char *path = "./calificaciones.txt";

int main() {
  int file;

  open_file(path, file);
  printf("Registro de notas\n");

  bool menu = false;
  int option;
  while (menu) {
    printf("Seleccione una opcion\n 1) Modificar Registros\n 2) Restaurar "
           "Documento desde Respaldo\n 3) Consultar permisos del Registro\n 4) "
           "Generar respaldo\n 5) "
           "Simular perdida de Datos\n 6) Cerrar");
    scanf("%d", &option);
    switch (option) {
    case 1:
      printf(
          "\nModificar Registros\n 1) Agregar Registro\n 2) Eliminar Registro");
      scanf("%d", &option);
      switch (option) {
      case 1:

        break;
      case2:

        break;
      }
      break;
    case 2:
      restaurar_Respaldo(); // Solo tiene perror para seguimietno de errores. Avisar si quieren/necesitan mas
      break;
    case 3:

      break;
    case 4:
      // La funcion ahora recibe argumentos, pero puedo cambiarla para que
      // siempre sea "respaldos".
      // Ahora crea cualquier carpeta con cualquier nombre.
      creacion_carpeta("respaldos");
      generar_Respaldo();
      break;
    case 5:

      break;
    case 6:
      menu = true;
      break;
    }
  }

  close_file(file);
  return 0;
}
