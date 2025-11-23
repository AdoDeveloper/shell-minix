#include "headers.h"
#include "fshell.h"

void comando_salir() {
    printf("Saliendo del shell...\n");
    exit(0);
}

void comando_saludar(char *nombre) {
    if (nombre == NULL) {
        printf("Uso: saludar <nombre>\n");
        return;
    }
    printf("Hola %s! Bienvenido al shell\n", nombre);
}

void comando_sumar(int num1, int num2) {
    printf("Resultado: %d\n", num1 + num2);
}

int validar_login() {
    char usuario[MAX_LINE];
    char password[MAX_LINE];
    char linea[MAX_LINE];
    int autenticado = 0;
    FILE *archivo;
    char *pos;
    char *user_part;
    char *pass_part;

    archivo = fopen("usuarios.txt", "r");
    if (archivo == NULL) {
        printf("Error: No se encuentra el archivo usuarios.txt\n");
        return 0;
    }

    printf("=== Login requerido ===\n");
    printf("Usuario: ");
    fflush(stdout);

    if (fgets(usuario, MAX_LINE, stdin) == NULL) {
        fclose(archivo);
        return 0;
    }

    /* Eliminar \n y \r del usuario */
    pos = strchr(usuario, '\n');
    if (pos != NULL) *pos = '\0';
    pos = strchr(usuario, '\r');
    if (pos != NULL) *pos = '\0';

    printf("Contrasena: ");
    fflush(stdout);

    if (fgets(password, MAX_LINE, stdin) == NULL) {
        fclose(archivo);
        return 0;
    }

    /* Eliminar \n y \r de la password */
    pos = strchr(password, '\n');
    if (pos != NULL) *pos = '\0';
    pos = strchr(password, '\r');
    if (pos != NULL) *pos = '\0';

    /* Leer archivo y validar */
    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        /* Eliminar \n y \r de la línea */
        pos = strchr(linea, '\n');
        if (pos != NULL) *pos = '\0';
        pos = strchr(linea, '\r');
        if (pos != NULL) *pos = '\0';

        /* Separar usuario:password */
        pos = strchr(linea, ':');
        if (pos != NULL) {
            *pos = '\0';
            user_part = linea;
            pass_part = pos + 1;

            if (strcmp(usuario, user_part) == 0 && strcmp(password, pass_part) == 0) {
                autenticado = 1;
                break;
            }
        }
    }

    fclose(archivo);

    if (autenticado) {
        printf("Login exitoso. Bienvenido %s!\n\n", usuario);
        return 1;
    } else {
        printf("Usuario o contrasena incorrectos.\n");
        return 0;
    }
}

void parsear_linea(char *linea, char **args) {
    int i = 0;
    char *token = strtok(linea, " \t\n\r");

    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n\r");
    }
    args[i] = NULL;
}

void ejecutar_comando(char **args) {
    pid_t pid;
    int status;

    if (args[0] == NULL) {
        return;
    }

    if (strcmp(args[0], "salir") == 0 || strcmp(args[0], "exit") == 0) {
        comando_salir();
    }
    else if (strcmp(args[0], "saludar") == 0) {
        comando_saludar(args[1]);
    }
    else if (strcmp(args[0], "sumar") == 0) {
        if (args[1] == NULL || args[2] == NULL) {
            printf("Uso: sumar <num1> <num2>\n");
            return;
        }
        comando_sumar(atoi(args[1]), atoi(args[2]));
    }
    else {
        pid = fork();

        if (pid < 0) {
            perror("Error al crear proceso hijo");
        }
        else if (pid == 0) {
            execvp(args[0], args);
            printf("mishell: comando no encontrado: %s\n", args[0]);
            exit(1);
        }
        else {
            waitpid(pid, &status, 0);
        }
    }
}

int main() {
    char linea[MAX_LINE];
    char *args[MAX_ARGS];

    while (!validar_login()) {
        printf("Intente nuevamente.\n\n");
    }

    while (1) {
        printf("mishell# ");
        fflush(stdout);

        if (fgets(linea, MAX_LINE, stdin) == NULL) {
            printf("\n");
            break;
        }

        parsear_linea(linea, args);
        ejecutar_comando(args);
    }

    return 0;
}
