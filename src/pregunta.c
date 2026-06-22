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

void EliminarPregunta(Pregunta **inicio, Pregunta **actual) {
    if (*actual == NULL) {
        return;
    }

    Pregunta *borrar = *actual;

    if (borrar->ant != NULL) {
        borrar->ant->sig = borrar->sig;
    } else {
        *inicio = borrar->sig;
    }

    if (borrar->sig != NULL) {
        borrar->sig->ant = borrar->ant;
    }

    if (borrar->sig != NULL) {
        *actual = borrar->sig;
    } else {
        *actual = borrar->ant;
    }

    free(borrar);

    if (*actual == NULL) {
        *inicio = CrearPregunta();
        *actual = *inicio;
    }
}
