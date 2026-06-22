#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"
#include <dirent.h>

static void QuitarSaltoLinea(char *cadena) {
    int len = strlen(cadena);

    while (len > 0 && (cadena[len - 1] == '\n' || cadena[len - 1] == '\r')) {
        cadena[len - 1] = '\0';
        len--;
    }
}

int CargarExamen(const char *ruta, Pregunta **inicio) {
    FILE *archivo = fopen(ruta, "r");

    if (archivo == NULL) {
        return 0;
    }

    LiberarPreguntas(inicio);

    char linea[512];
    Pregunta *actual = NULL;

    while (fgets(linea, sizeof(linea), archivo)) {
        QuitarSaltoLinea(linea);

        if (strncmp(linea, ":p;", 3) == 0) {
            actual = CrearPregunta();

            if (actual == NULL) {
                fclose(archivo);
                return 0;
            }

            strcpy(actual->texto, linea + 3);
            InsertarPreguntaFinal(inicio, actual);
        }
        else if (actual != NULL && strncmp(linea, ":op1;", 5) == 0) {
            strcpy(actual->opciones[0], linea + 5);
        }
        else if (actual != NULL && strncmp(linea, ":op2;", 5) == 0) {
            strcpy(actual->opciones[1], linea + 5);
        }
        else if (actual != NULL && strncmp(linea, ":op3;", 5) == 0) {
            strcpy(actual->opciones[2], linea + 5);
        }
        else if (actual != NULL && strncmp(linea, ":op4;", 5) == 0) {
            strcpy(actual->opciones[3], linea + 5);
        }
        
        else if (actual != NULL && strncmp(linea, ":r;op", 5) == 0) {
            int op = atoi(linea + 5);
            actual->correcta = op - 1;
        }
        else if (actual != NULL) {
            int puntos = atoi(linea);
            if (puntos > 0) {
                actual->puntos = puntos;
            }
        }
    }

    fclose(archivo);
    return 1;
}

int GuardarExamen(const char *ruta, Pregunta *inicio) {
    FILE *archivo = fopen(ruta, "w");

    if (archivo == NULL) {
        return 0;
    }

    Pregunta *actual = inicio;

    while (actual != NULL) {
        fprintf(archivo, ":p;%s\n", actual->texto);
        fprintf(archivo, ":op1;%s\n", actual->opciones[0]);
        fprintf(archivo, ":op2;%s\n", actual->opciones[1]);
        fprintf(archivo, ":op3;%s\n", actual->opciones[2]);
        fprintf(archivo, ":op4;%s\n", actual->opciones[3]);
        fprintf(archivo, ":r;op%d\n", actual->correcta + 1);
        fprintf(archivo, "%d.\n", actual->puntos);

        actual = actual->sig;
    }

    fclose(archivo);
    return 1;
}

int ListarExamenes(char nombres[][64], int maximo) {
    DIR *carpeta = opendir("examenes");

    if (carpeta == NULL) {
        return 0;
    }

    struct dirent *entrada;
    int total = 0;

    while ((entrada = readdir(carpeta)) != NULL && total < maximo) {
        char *extension = strrchr(entrada->d_name, '.');

        if (extension != NULL && strcmp(extension, ".txt") == 0) {
            strcpy(nombres[total], entrada->d_name);
            total++;
        }
    }
    closedir(carpeta);
    return total;
}
