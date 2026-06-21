#include "generar.h"
#include "raylib.h"
#include "pregunta.h"
#include "archivos.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static Pregunta *lista_preguntas = NULL;
static Pregunta *pregunta_actual = NULL;
static int iniciado = 0;
static int campo_seleccionado = -1;

static char txt_correcta[4] = "";
static char txt_puntos[8] = "";
static char txt_archivo[64] = "examenes/nuevo_examen.txt";
static float tiempo_mensaje = 0.0f;
static int estado_guardado = 0;

static void ActualizarTextos() {
    if (pregunta_actual == NULL) return;

    if (pregunta_actual->correcta >= 0 && pregunta_actual->correcta < 4) {
        sprintf(txt_correcta, "%d", pregunta_actual->correcta + 1);
    } else {
        txt_correcta[0] = '\0';
    }
    sprintf(txt_puntos, "%d", pregunta_actual->puntos);
}

static void DibujarCajaTexto(Rectangle rectangulo, const char *titulo, const char *texto, int esta_activo) {
    DrawText(titulo, rectangulo.x, rectangulo.y - 18, 14, DARKGRAY);
    
    if (esta_activo == 1) {
        DrawRectangleRec(rectangulo, LIGHTGRAY);
        DrawRectangleLinesEx(rectangulo, 2, BLUE);
    } else {
        DrawRectangleRec(rectangulo, WHITE);
        DrawRectangleLinesEx(rectangulo, 1, BLACK);
    }
    
    DrawText(texto, rectangulo.x + 8, rectangulo.y + 10, 16, BLACK);
}

static void ControlarTeclado(char *texto, int maximo, int solo_numeros) {
    int tecla = GetCharPressed();
    while (tecla > 0) {
        if (solo_numeros == 1) {
            if (tecla >= '0' && tecla <= '9') {
                int largo = strlen(texto);
                if (largo < maximo) {
                    texto[largo] = (char)tecla;
                    texto[largo + 1] = '\0';
                }
            }
        } else {
            int largo = strlen(texto);
            if (largo < maximo) {
                texto[largo] = (char)tecla;
                texto[largo + 1] = '\0';
            }
        }
        tecla = GetCharPressed();
    }
    
    if (IsKeyPressed(KEY_BACKSPACE)) {
        int largo = strlen(texto);
        if (largo > 0) {
            texto[largo - 1] = '\0';
        }
    }
}

PantallaActual EjecutarGenerarExamen(void) {
    if (iniciado == 0) {
        LiberarPreguntas(&lista_preguntas);
        lista_preguntas = CrearPregunta();
        pregunta_actual = lista_preguntas;
        ActualizarTextos();
        iniciado = 1;
        campo_seleccionado = -1;
        tiempo_mensaje = 0.0f;
        estado_guardado = 0;
    }

    ClearBackground(RAYWHITE);
    DrawText("CREAR NUEVO EXAMEN", 60, 30, 28, BLACK);

    if (tiempo_mensaje > 0.0f) {
        tiempo_mensaje -= GetFrameTime();
        if (estado_guardado == 1) {
            DrawText("Examen guardado", 450, 38, 18, GREEN);
        } else if (estado_guardado == 2) {
            DrawText("Error al guardar el archivo", 450, 38, 18, RED);
        }
    }

    Rectangle caja_pregunta = { 60, 120, 700, 40 };
    Rectangle caja_opcion1  = { 60, 200, 330, 35 };
    Rectangle caja_opcion2  = { 430, 200, 330, 35 };
    Rectangle caja_opcion3  = { 60, 270, 330, 35 };
    Rectangle caja_opcion4  = { 430, 270, 330, 35 };
    Rectangle caja_correcta = { 60, 350, 160, 35 };
    Rectangle caja_puntos   = { 260, 350, 160, 35 };
    Rectangle caja_archivo  = { 60, 430, 450, 35 };

    int act0 = 0, act1 = 0, act2 = 0, act3 = 0, act4 = 0, act5 = 0, act6 = 0, act7 = 0;
    if (campo_seleccionado == 0) act0 = 1;
    if (campo_seleccionado == 1) act1 = 1;
    if (campo_seleccionado == 2) act2 = 1;
    if (campo_seleccionado == 3) act3 = 1;
    if (campo_seleccionado == 4) act4 = 1;
    if (campo_seleccionado == 5) act5 = 1;
    if (campo_seleccionado == 6) act6 = 1;
    if (campo_seleccionado == 7) act7 = 1;

    DibujarCajaTexto(caja_pregunta, "Texto del Reactivo:", pregunta_actual->texto, act0);
    DibujarCajaTexto(caja_opcion1, "Opcion 1:", pregunta_actual->opciones[0], act1);
    DibujarCajaTexto(caja_opcion2, "Opcion 2:", pregunta_actual->opciones[1], act2);
    DibujarCajaTexto(caja_opcion3, "Opcion 3:", pregunta_actual->opciones[2], act3);
    DibujarCajaTexto(caja_opcion4, "Opcion 4:", pregunta_actual->opciones[3], act4);
    DibujarCajaTexto(caja_correcta, "Correcta (1-4):", txt_correcta, act5);
    DibujarCajaTexto(caja_puntos, "Puntos:", txt_puntos, act6);
    DibujarCajaTexto(caja_archivo, "Guardar en (.txt):", txt_archivo, act7);

    Vector2 mouse = GetMousePosition();
    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        campo_seleccionado = -1;
        if (CheckCollisionPointRec(mouse, caja_pregunta)) campo_seleccionado = 0;
        if (CheckCollisionPointRec(mouse, caja_opcion1)) campo_seleccionado = 1;
        if (CheckCollisionPointRec(mouse, caja_opcion2)) campo_seleccionado = 2;
        if (CheckCollisionPointRec(mouse, caja_opcion3)) campo_seleccionado = 3;
        if (CheckCollisionPointRec(mouse, caja_opcion4)) campo_seleccionado = 4;
        if (CheckCollisionPointRec(mouse, caja_correcta)) campo_seleccionado = 5;
        if (CheckCollisionPointRec(mouse, caja_puntos)) campo_seleccionado = 6;
        if (CheckCollisionPointRec(mouse, caja_archivo)) campo_seleccionado = 7;
    }

    if (campo_seleccionado == 0) ControlarTeclado(pregunta_actual->texto, 255, 0);
    if (campo_seleccionado == 1) ControlarTeclado(pregunta_actual->opciones[0], 127, 0);
    if (campo_seleccionado == 2) ControlarTeclado(pregunta_actual->opciones[1], 127, 0);
    if (campo_seleccionado == 3) ControlarTeclado(pregunta_actual->opciones[2], 127, 0);
    if (campo_seleccionado == 4) ControlarTeclado(pregunta_actual->opciones[3], 127, 0);
    if (campo_seleccionado == 5) {
        ControlarTeclado(txt_correcta, 1, 1);
        int v = atoi(txt_correcta);
        if (v >= 1 && v <= 4) {
            pregunta_actual->correcta = v - 1;
        } else {
            pregunta_actual->correcta = -1;
        }
    }
    if (campo_seleccionado == 6) {
        ControlarTeclado(txt_puntos, 4, 1);
        pregunta_actual->puntos = atoi(txt_puntos);
    }
    if (campo_seleccionado == 7) ControlarTeclado(txt_archivo, 63, 0);

    int total_preguntas = 0;
    int indice_actual = 0;
    int contador = 1;
    Pregunta *auxiliar = lista_preguntas;
    while (auxiliar != NULL) {
        total_preguntas++;
        if (auxiliar == pregunta_actual) {
            indice_actual = contador;
        }
        contador++;
        auxiliar = auxiliar->sig;
    }

    DrawRectangle(800, 120, 400, 345, LIGHTGRAY);
    DrawRectangleLines(800, 120, 400, 345, DARKGRAY);
    DrawText(TextFormat("Pregunta Actual: %d de %d", indice_actual, total_preguntas), 830, 145, 20, BLACK);

    Rectangle boton_anterior = { 830, 185, 160, 35 };
    Rectangle boton_siguiente = { 1010, 185, 160, 35 };

    if (pregunta_actual->ant != NULL) {
        if (CheckCollisionPointRec(mouse, boton_anterior)) {
            DrawRectangleRec(boton_anterior, WHITE);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                pregunta_actual = pregunta_actual->ant;
                ActualizarTextos();
                campo_seleccionado = -1;
            }
        } else {
            DrawRectangleRec(boton_anterior, GRAY);
        }
    } else {
        DrawRectangleRec(boton_anterior, LIGHTGRAY);
    }
    DrawText("<- Anterior", boton_anterior.x + 25, boton_anterior.y + 8, 16, BLACK);

    if (pregunta_actual->sig != NULL) {
        if (CheckCollisionPointRec(mouse, boton_siguiente)) {
            DrawRectangleRec(boton_siguiente, WHITE);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                pregunta_actual = pregunta_actual->sig;
                ActualizarTextos();
                campo_seleccionado = -1;
            }
        } else {
            DrawRectangleRec(boton_siguiente, GRAY);
        }
    } else {
        DrawRectangleRec(boton_siguiente, LIGHTGRAY);
    }
    DrawText("Siguiente ->", boton_siguiente.x + 20, boton_siguiente.y + 8, 16, BLACK);

    Rectangle boton_nueva = { 830, 245, 340, 40 };
    if (CheckCollisionPointRec(mouse, boton_nueva)) {
        DrawRectangleRec(boton_nueva, WHITE);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Pregunta *n = CrearPregunta();
            if (n != NULL) {
                InsertarPreguntaFinal(&lista_preguntas, n);
                pregunta_actual = n;
                ActualizarTextos();
                campo_seleccionado = 0;
            }
        }
    } else {
        DrawRectangleRec(boton_nueva, GRAY);
    }
    DrawRectangleLinesEx(boton_nueva, 1, BLACK);
    DrawText("[+] Insertar Pregunta Al Final", boton_nueva.x + 40, boton_nueva.y + 11, 16, BLACK);

    Rectangle boton_guardar = { 830, 390, 340, 45 };
    if (CheckCollisionPointRec(mouse, boton_guardar)) {
        DrawRectangleRec(boton_guardar, GREEN);
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            if (GuardarExamen(txt_archivo, lista_preguntas) == 1) {
                estado_guardado = 1;
            } else {
                estado_guardado = 2;
            }
            tiempo_mensaje = 2.5f;
        }
    } else {
        DrawRectangleRec(boton_guardar, LIME);
    }
    DrawRectangleLinesEx(boton_guardar, 2, BLACK);
    DrawText("GUARDAR EXAMEN", boton_guardar.x + 55, boton_guardar.y + 12, 18, BLACK);

    DrawText("Controles: ESC para salir al menu.", 60, 660, 15, DARKGRAY);

    if (IsKeyPressed(KEY_ESCAPE)) {
        LiberarPreguntas(&lista_preguntas);
        iniciado = 0;
        return MENU_PRINCIPAL;
    }

    return GENERAR_EXAMEN;
}