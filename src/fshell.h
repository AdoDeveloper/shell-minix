#ifndef FSHELL_H
#define FSHELL_H

#define MAX_LINE 1024
#define MAX_ARGS 64

void ejecutar_comando(char **args);
void parsear_linea(char *linea, char **args);
int validar_login();
void comando_salir();
void comando_saludar(char *nombre);
void comando_sumar(int num1, int num2);

#endif
