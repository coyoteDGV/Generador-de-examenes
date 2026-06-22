#include "raylib.h"
#include "aplicar.h"
#include "archivos.h"
#include "pregunta.h"
#include <stdio.h>

static Pregunta *examen_inicio = NULL;
static Pregunta *pregunta_actual = NULL; 
static int estado_aplicar = 0;
static int puntos_conseguidos = 0;
static int puntos_totales = 0;

static char archivo_actual[128] = "";

// Boton
static int Boton(Rectangle rec, const char *texto, Color normal, Color encima_color) {
    Vector2 mouse = GetMousePosition();
    int encima = CheckCollisionPointRec(mouse, rec);

    if (encima) {
        DrawRectangleRec(rec, encima_color);
    } else {
        DrawRectangleRec(rec, normal);
    }

    DrawRectangleLinesEx(rec, 1, BLACK);
    DrawText(texto, rec.x + 20, rec.y + 10, 18, BLACK);

    return encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

// Limpia el examen cargado y vuelve a la seleccion
static void ReiniciarAplicar(void) {
    LiberarPreguntas(&examen_inicio);
    pregunta_actual = NULL;
    archivo_actual[0] = '\0';
    puntos_conseguidos = 0;
    puntos_totales = 0;
    estado_aplicar = 0;
}

// Suma todos los puntos del examen
static int SumarPuntos(Pregunta *inicio) {
    int total = 0;

    while (inicio != NULL) {
        total += inicio->puntos;
        inicio = inicio->sig;
    }

    return total;
}

// Revisa respuestas correctas
static int CalificarExamen(Pregunta *inicio) {
    int total = 0;

    while (inicio != NULL) {
        if (inicio->seleccion == inicio->correcta) {
            total += inicio->puntos;
        }

        inicio = inicio->sig;
    }

    return total;
}

// Cuenta total de preguntas y da el numero actual
static void ObtenerPosicionPregunta(int *total, int *actual) {
    Pregunta *aux = examen_inicio;
    int contador = 1;

    *total = 0;
    *actual = 0;

    while (aux != NULL) {
        (*total)++;

        if (aux == pregunta_actual) {
            *actual = contador;
        }

        contador++;
        aux = aux->sig;
    }
}

// Dibuja las opciones y deja elegir respuesta
static void DibujarOpciones(void) {
    int teclas[4] = { KEY_ONE, KEY_TWO, KEY_THREE, KEY_FOUR };

    for (int i = 0; i < 4; i++) {
        Color color = BLACK;

        if (pregunta_actual->seleccion == i) {
            color = BLUE;
        }

        DrawText(TextFormat("[%d] %s", i + 1, pregunta_actual->opciones[i]), 80, 230 + i * 55, 22, color);

        if (IsKeyPressed(teclas[i])) {
            pregunta_actual->seleccion = i;
        }
    }
}

// Panel con navegacion
static void DibujarPanelNavegacion(void) {
    int total = 0;
    int actual = 0;

    ObtenerPosicionPregunta(&total, &actual);

    DrawRectangle(830, 360, 330, 210, LIGHTGRAY);
    DrawRectangleLines(830, 360, 330, 210, DARKGRAY);

    DrawText(TextFormat("Pregunta: %d de %d", actual, total), 860, 385, 20, BLACK);
    DrawText(TextFormat("Valor: %d pts", pregunta_actual->puntos), 860, 415, 18, DARKGRAY);

    Rectangle boton_anterior = { 860.0f, 455.0f, 130.0f, 35.0f };
    Rectangle boton_siguiente = { 1010.0f, 455.0f, 130.0f, 35.0f };
    Rectangle boton_finalizar = { 860.0f, 510.0f, 280.0f, 45.0f };

    if (pregunta_actual->ant != NULL) {
        if (Boton(boton_anterior, "<- Anterior", GRAY, WHITE) || IsKeyPressed(KEY_LEFT)) {
            pregunta_actual = pregunta_actual->ant;
        }
    } else {
        DrawRectangleRec(boton_anterior, LIGHTGRAY);
        DrawRectangleLinesEx(boton_anterior, 1, BLACK);
        DrawText("<- Anterior", boton_anterior.x + 20, boton_anterior.y + 10, 18, BLACK);
    }

    if (pregunta_actual->sig != NULL) {
        if (Boton(boton_siguiente, "Siguiente ->", GRAY, WHITE) || IsKeyPressed(KEY_RIGHT)) {
            pregunta_actual = pregunta_actual->sig;
        }
        
    } else {
        DrawRectangleRec(boton_siguiente, LIGHTGRAY);
        DrawRectangleLinesEx(boton_siguiente, 1, BLACK);
        DrawText("Siguiente ->", boton_siguiente.x + 20, boton_siguiente.y + 10, 18, BLACK);
    }

    if (Boton(boton_finalizar, "FINALIZAR EXAMEN", LIME, GREEN) || IsKeyPressed(KEY_F)) {
        puntos_conseguidos = CalificarExamen(examen_inicio);
        estado_aplicar = 2;
    }
}

PantallaActual EjecutarAplicarExamen(void) {
    ClearBackground(RAYWHITE);

    /* Estado 0: seleccionar examen */
    if (estado_aplicar == 0) {
        char examenes[20][64];
        int total = ListarExamenes(examenes, 20);

        DrawText("APLICAR EXAMEN", 60, 40, 30, BLACK);
        DrawText("Selecciona un examen:", 60, 90, 20, DARKGRAY);

        if (total == 0) {
            DrawText("No se encontraron examenes.", 60, 150, 20, RED);
        }

        for (int i = 0; i < total; i++) {
            Rectangle boton = { 60.0f, 140.0f + i * 55.0f, 500.0f, 40.0f };

            if (Boton(boton, examenes[i], WHITE, LIGHTGRAY)) {
                sprintf(archivo_actual, "examenes/%s", examenes[i]);

                if (CargarExamen(archivo_actual, &examen_inicio)) {
                    pregunta_actual = examen_inicio;
                    puntos_totales = SumarPuntos(examen_inicio);
                    puntos_conseguidos = 0;
                    estado_aplicar = 1;
                }
            }
        }

        DrawText("ESC para volver al menu principal.", 60, 660, 18, GRAY);

        if (IsKeyPressed(KEY_ESCAPE)) {
            ReiniciarAplicar();
            return MENU_PRINCIPAL;
        }

        return APLICAR_EXAMEN;
    }

    /* Estado 1: aplicar examen */
    if (estado_aplicar == 1) {
        DrawText("APLICACION DE EXAMEN", 60, 40, 30, BLACK);
        DrawText(archivo_actual, 60, 80, 16, DARKGRAY);

        if (pregunta_actual == NULL) {
            DrawText("Este examen no tiene preguntas.", 60, 150, 22, RED);
            DrawText("ESC para volver a la seleccion.", 60, 660, 18, GRAY);

            if (IsKeyPressed(KEY_ESCAPE)) {
                ReiniciarAplicar();
            }

            return APLICAR_EXAMEN;
        }

        DrawText(pregunta_actual->texto, 60, 140, 24, BLACK);

        DibujarOpciones();
        DibujarPanelNavegacion();

        DrawText("Controles: [1-4] responder | Flechas para navegar | [F] finalizar", 60, 660, 18, DARKGRAY);

        if (IsKeyPressed(KEY_ESCAPE)) {
            ReiniciarAplicar();
        }

        return APLICAR_EXAMEN;
    }

    /* Estado 2: resultado */
    if (estado_aplicar == 2) {
        Rectangle boton_volver = { 60.0f, 340.0f, 320.0f, 45.0f };

        DrawText("EXAMEN FINALIZADO", 60, 100, 34, GREEN);
        DrawText(archivo_actual, 60, 150, 18, DARKGRAY);
        DrawText(TextFormat("Puntaje final: %d/%d", puntos_conseguidos, puntos_totales), 60, 240, 30, BLACK);

        if (Boton(boton_volver, "Volver a examenes", GRAY, LIGHTGRAY) || IsKeyPressed(KEY_ESCAPE)) {
            ReiniciarAplicar();
        }

        return APLICAR_EXAMEN;
    }

    return APLICAR_EXAMEN;
}