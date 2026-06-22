#ifndef PREGUNTA_H
#define PREGUNTA_H

#define MAX_PREGUNTA 256
#define MAX_OPCION 128

typedef struct Pregunta {
    char texto[MAX_PREGUNTA];
    char opciones[4][MAX_OPCION];
    int correcta;      
    int puntos;
    int seleccion;      

    struct Pregunta *ant;
    struct Pregunta *sig;
} Pregunta;

Pregunta* CrearPregunta(void);
void InsertarPreguntaFinal(Pregunta **inicio, Pregunta *nueva);
void LiberarPreguntas(Pregunta **inicio);
int ContarPreguntas(Pregunta *inicio);
void EliminarPregunta(Pregunta **inicio, Pregunta **actual);

#endif
