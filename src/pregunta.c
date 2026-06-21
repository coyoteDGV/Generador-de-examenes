#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pregunta.h"

Pregunta* CrearPregunta(void) {
    Pregunta *nueva = (Pregunta*)malloc(sizeof(Pregunta));

    if (nueva == NULL) {
        return NULL;
    }

    nueva->texto[0] = '\0';

    for (int i = 0; i < 4; i++) {
        nueva->opciones[i][0] = '\0';
    }

    nueva->correcta = 0;
    nueva->puntos = 0;
    nueva->seleccion = -1;
    nueva->ant = NULL;
    nueva->sig = NULL;

    return nueva;
}

void InsertarPreguntaFinal(Pregunta **inicio, Pregunta *nueva) {
    if (nueva == NULL) return;

    if (*inicio == NULL) {
        *inicio = nueva;
        return;
    }

    Pregunta *actual = *inicio;

    while (actual->sig != NULL) {
        actual = actual->sig;
    }

    actual->sig = nueva;
    nueva->ant = actual;
}

void LiberarPreguntas(Pregunta **inicio) {
    Pregunta *actual = *inicio;

    while (actual != NULL) {
        Pregunta *temp = actual;
        actual = actual->sig;
        free(temp);
    }

    *inicio = NULL;
}

int ContarPreguntas(Pregunta *inicio) {
    int total = 0;
    Pregunta *actual = inicio;

    while (actual != NULL) {
        total++;
        actual = actual->sig;
    }

    return total;
}
