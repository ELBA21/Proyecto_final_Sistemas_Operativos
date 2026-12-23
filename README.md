# Trabajo Final sistemas operativos

## Integrantes

[Andres Hernandez Perez ](https://github.com/Andreh-Achepe)
[Leonardo Sebastian Jofre](https://github.com/schismatiic)
[Emilia Rebeca Osores](https://github.com/Nurodayo)
[Benjamin Alberto Martinez H](https://github.com/ELBA21)

## Compilacion

```bash
# compilacion
make

# ejecucion
./andres

# limpiar ejecutable
make clean
```

## Estructura 
- main.c - Menu principal
- respaldos.c - Manejo de respaldos (Creacion y Restauracion)
- handle_archivos.c - Funciones generales y stat
- modificar_registros.c - agregar/eliminar registros
- permisos.c -  contultar (stat) y modificar (chmod) permisos
- Makefile - automatiza compilacion
- calificaciones.txt - El registro de estudiantes
- respaldos/ - directorio para respaldos
- Se usan archivos .h para la modularidad del proyecto.
