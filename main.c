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
#include "modificar_registros.h"
#include "respaldos.h"

char *path = "./calificaciones.txt";

int main() {
  int file;

  open_file(path, file);
  printf("Registro de notas\n");

  char
      registro[64]; // no creo que necesite mas de x caracteres para el registro
  bool menu = false;
  int option;
  while (menu) {
    printf("Seleccione una opcion\n 1) Modificar Registros\n 2) Restaurar "
           "Documento desde Respaldo\n 3) Consultar permisos del Registro\n 4) "
           "Generar respaldo\n 5) "
           "Simular perdida de Datos\n 6) Cerrar\n");
    scanf("%d", &option);
    switch (option) {
    case 1:
      printf("\nModificar Registros\n 1) Agregar Registro\n 2) Eliminar "
             "Registro\n");
      scanf("%d", &option);
      switch (option) {
      case 1:
        scanf("%s", registro);
        agregar_registro(path, file, registro);
        break;
      case 2:

        break;
      }
      break;
    case 2:

      break;
    case 3:

      break;
    case 4:
      generar_Respaldo(path);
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
