#include "restauracion.h"
#include <stdio.h>

int simular_perdida(const char *ruta_original) 
{
    FILE *origen = fopen(ruta_original, "r"); // Se abre el archivo de calificaciones y se verifica si efectivamente ocurrió sin problemas
    if (origen == NULL)
    {
        perror("simular_perdida - abrir original");
        return -1;
    }

    FILE *temp = fopen("calificaciones.tmp", "w"); // Se crea el documento temporal de calificaciones que almacenará el nuevo estado del registro de calificaciones
    if (temp == NULL)
    {
        perror("simular_perdida - crear temporal");
        fclose(origen);
        return -1;
    }

    char linea[256]; // string en el que se irá almacenando cada linea que se vaya leyendo

    int eliminada = 0; // flag para únicamente eliminar el primer registro 

    while (fgets(linea, sizeof(linea), origen) != NULL) // ciclo para ir leyendo y traspasando uno a uno los registros al archivo temporal
    {
        if (eliminada == 0) // excepción que simula pérdida de datos
        {
            eliminada = 1; // una vez que cambia se queda en 1 para no volver a saltarse una linea
            printf("Registro eliminado: %s", linea); 
            continue;
        }
        fputs(linea, temp);
    }

    // DETECCION DE ERRORES
    
    int error = 0; // flag para detectar errores

    if (ferror(origen) || ferror(temp))
    {
        printf("ERROR: fallo al leer o escribir durante la simulacion.\n");
        error = -1;
    }
    if (fclose(origen) != 0)
    {
        perror("simular_perdida - cerrar original");
        error = -1;
    }
    if (fclose(temp) != 0)
    {
        perror("simular_perdida - cerrar temporal");
        error = -1;
    }

    if (error != 0)
    {
        return -1;
    }
    if (!eliminada)
    {
        printf("ERROR: el archivo esta vacio, no hay registros para eliminar.\n");
        return -1;
    }
    if (rename("calificaciones.tmp", ruta_original) != 0)
    {
        perror("simular_perdida - reemplazar archivo");
        return -1;
    }
    return 0;
}