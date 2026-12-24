#include <fcntl.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "handle_archivos.h"
#include "modificar_registros.h"
#include "respaldos.h"
#include "permisos.h"

char *path = "./calificaciones.txt";

int main() {
  int file;

  file = open_file(path, file);
  printf("Registro de notas\n");

  bool menu = true;
  char *registro = malloc(64);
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
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      switch (option) {
      case 1:
        fgets(registro, sizeof(registro), stdin);
        agregar_registro(file, registro);
        break;
      case 2:
        // https://www.geeksforgeeks.org/c/fgets-function-in-c/
        fgets(registro, sizeof(registro), stdin);
        registro[strcspn(registro, "\n")] =
            '\0'; // eliminar el \n de fgets para poder comparar luego en el
                  // string tokenizado
        eliminar_registro(file, path, registro);
        break;
      }
      break;
    case 2:
      restaurar_Respaldo(); // Solo tiene perror para seguimietno de errores.
                            // Avisar si quieren/necesitan mas
      break;
    // ============= CONSULTAR Y MODIFICAR PERMISOS =============
    case 3:
      printf("\nPermisos del Registro\n 1) Consultar permisos\n 2) Modificar "
             "permisos\n");
      if (scanf("%d", &option) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c >= 0) {
        }
        printf("ERROR: opción inválida\n");
        break;
      }
      switch (option)
      {
      case 1:
        consultar_permisos(path);
        break;
      case 2: {
        int entrada;
        printf("Ingrese los nuevos permisos en octal: ");
        if (scanf("%d", &entrada) != 1) {
          int c;
          while ((c = getchar()) != '\n' && c >= 0) {
          }
          printf("ERROR: formato de permisos no válido\n");
          break;
        }
        if (entrada < 0 || entrada > 777) {
          printf("ERROR: modo de permisos inválido\n");
          break;
        }
        int propietario = entrada / 100;
        int grupo = (entrada / 10) % 10;
        int otros = entrada % 10;
        if (propietario > 7 || grupo > 7 || otros > 7) {
          printf("ERROR: modo de permisos inválido\n");
          break;
        }
        int permisos = propietario * 64 + grupo * 8 + otros;
        modificar_permisos(path, permisos);
        break;
      }
      default:
        printf("ERROR: opción no válida\n");
        break;
      }
      break;
    case 4:
      // La funcion ahora recibe argumentos, pero puedo cambiarla para que
      // siempre sea "respaldos".
      // Ahora crea cualquier carpeta con cualquier nombre.
      creacion_carpeta("respaldos");
      generar_Respaldo();
      break;
    case 5:
      if (simular_dano(path) != 0) {
        printf("ERROR: fallo la simulacion perdida\n");
      }
      break;
    case 6:
      menu = false;
      break;
    }
  }

  close_file(file);
  return 0;
}
