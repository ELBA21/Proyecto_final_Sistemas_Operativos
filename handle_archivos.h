#ifndef HANDLE_ARCHIVOS_H
#define HANDLE_ARCHIVOS_H

int open_file(char *path, int fd);
void write_to_file(char *buf, int fd);
void read_file(char *buf, int fd);
void stat_file(char *path, int option);
void close_file(int fd);

#endif
