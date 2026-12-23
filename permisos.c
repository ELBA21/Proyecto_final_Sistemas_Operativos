#include "permisos.h"
#include <stdio.h>
#include <sys/stat.h>

static void describir_permisos(int bits)
{
    // NOs quedamos solo con los 3 bits de la categoría
    int p = bits & 7;
    if (p == 0)
    {
        printf("no tiene permisos");
    }
    else if (p == 1)
    {
        printf("ejecutar");
    }
    else if (p == 2)
    {
        printf("escribir");
    }
    else if (p == 3)
    {
        printf("escribir y ejecutar");
    }
    else if (p == 4)
    {
        printf("leer");
    }
    else if (p == 5)
    {
        printf("leer y ejecutar");
    }
    else if (p == 6)
    {
        printf("leer y escribir");
    }
    else
    {
        printf("leer, escribir y ejecutar");
    }
}

// Muestra una categoría en formato rwx y su descripción
static void mostrar_categoria(const char *nombre, int bits)
{
    int r = (bits & 4) ? 'r' : '-';
    int w = (bits & 2) ? 'w' : '-';
    int x = (bits & 1) ? 'x' : '-';
    printf("%s: %c%c%c - ", nombre, r, w, x);
    describir_permisos(bits);
    printf("\n");
}
int consultar_permisos(const char *ruta)
{
    int permisos;
    struct stat informacion;
    if (ruta == NULL)
    {
        printf("ERROR: ruta no es válida\n");
        return -1;
    }
    if (stat(ruta, &informacion) != 0)
    {
        perror("ERROR en stat");
        return -1;
    }
    // Lo de acá es practicamente lo mismo que está en el enunciado :0 casi sin cambios
    permisos = informacion.st_mode & 0777;
    printf("Ruta: %s\n", ruta);
    printf("Tamano: %ld bytes\n", (long)informacion.st_size);
    printf("UID: %d\n", informacion.st_uid);
    printf("GID: %d\n", informacion.st_gid);
    printf("Permisos: %o\n", permisos);
    // Creo que es mejor hacer una variable para cada cosa, pero por el momento lo dejaré así
    mostrar_categoria("Propietario", permisos / 64);
    mostrar_categoria("Grupo", (permisos / 8) % 8);
    mostrar_categoria("Otros", permisos % 8);
    return 0;
}

int modificar_permisos(const char *ruta, int permisos)
{
    struct stat informacion;
    int permisos_actuales;
    if (ruta == NULL)
    {
        printf("ERROR: la ruta no es válida\n");
        return -1;
    }
    if (permisos < 0 || permisos > 0777)
    {
        printf("ERROR: modo de permisos inválido\n");
        return -1;
    }
    if (chmod(ruta, permisos) != 0)
    {
        perror("ERROR en chmod");
        return -1;
    }
    // Con esto verificamos con stat() que el cambio quedó aplicado
    if (stat(ruta, &informacion) != 0)
    {
        perror("ERROR en stat");
        return -1;
    }
    permisos_actuales = informacion.st_mode & 0777;
    if (permisos_actuales != permisos)
    {
        printf("ERROR: los permisos actuales no coinciden con %o\n", permisos);
        return -1;
    }
    printf("Los permisos de %s ahora son %o\n", ruta, permisos_actuales);
    return 0;
}