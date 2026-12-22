# Con esto podemos automatizar la compilación del proyecto. También lo ocupamos en el proyecto de minishell
# Para utilizarlo, hay que ir a la raíz y usar alguno de estos comandos:
# make          ------> Compila el proyecto
# ./andres    	------> Ejecuta el programa
# make clean    ------> Elimina el ejecutable

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -D_POSIX_C_SOURCE=200809L # Esta variable contiene las opciones que se le pasan al compilador

TARGET = andres
SRCS = main.c handle_archivos.c modificar_registros.c respaldos.c permisos.c
HEADERS = handle_archivos.h modificar_registros.h respaldos.h permisos.h


# all compila y clean elimina el ejecutable
all: $(TARGET)
$(TARGET): $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)
clean:
	rm -f $(TARGET)
.PHONY: all clean