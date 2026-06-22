#include "generar.h"
#include "raylib.h"
#include "pregunta.h"
#include "archivos.h"
#include "interfaz.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static Pregunta *lista_preguntas = NULL;
static Pregunta *pregunta_actual = NULL;
static int iniciado = 0;
static int campo_seleccionado = -1;

static char txt_correcta[4] = "";
static char txt_puntos[8] = "";
static char txt_archivo[64] = "examenes/examen.txt";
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

    Rectangle cajas[] = {
        { 60, 120, 700, 40 },  // Pregunta
        { 60, 200, 330, 35 },  // Op1
        { 430, 200, 330, 35 }, // Op2
        { 60, 270, 330, 35 },  // Op3
        { 430, 270, 330, 35 }, // Op4
        { 60, 350, 160, 35 },  // Correcta
        { 260, 350, 160, 35 }, // Puntos
        { 60, 430, 450, 35 }   // Archivo
    };

    char *buffers[] = {
        pregunta_actual->texto, pregunta_actual->opciones[0], pregunta_actual->opciones[1],
        pregunta_actual->opciones[2], pregunta_actual->opciones[3], txt_correcta, txt_puntos, txt_archivo
    };

    const char *titulos[] = {
        "Texto del Reactivo:", "Opcion 1:", "Opcion 2:", "Opcion 3:",
        "Opcion 4:", "Correcta (1-4):", "Puntos:", "Guardar en (.txt):"
    };

    int limites[] = { 255, 127, 127, 127, 127, 1, 4, 63 };

    Vector2 mouse = GetMousePosition();

    // Dibujo y detección de click
    for (int i = 0; i < 8; i++) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(mouse, cajas[i])) {
            campo_seleccionado = i;
        }
        DibujarCajaTexto(cajas[i], titulos[i], buffers[i], (campo_seleccionado == i));
    }

    // Procesa entrada de teclado
    if (campo_seleccionado >= 0 && campo_seleccionado < 8) {
        int es_numerico = (campo_seleccionado == 5 || campo_seleccionado == 6);
        ControlarTeclado(buffers[campo_seleccionado], limites[campo_seleccionado], es_numerico);

        if (campo_seleccionado == 5) {
            int v = atoi(txt_correcta);
            pregunta_actual->correcta = (v >= 1 && v <= 4) ? (v - 1) : -1;
        } else if (campo_seleccionado == 6) {
            pregunta_actual->puntos = atoi(txt_puntos);
        }
    }

    // administrar de la lista doblemente enlazada
    int total_preguntas = 0, indice_actual = 0, contador = 1;
    Pregunta *aux = lista_preguntas;
    while (aux != NULL) {
        total_preguntas++;
        if (aux == pregunta_actual) indice_actual = contador;
        contador++;
        aux = aux->sig;
    }

    DrawRectangle(800, 120, 400, 345, LIGHTGRAY);
    DrawRectangleLines(800, 120, 400, 345, DARKGRAY);
    DrawText(TextFormat("Pregunta Actual: %d de %d", indice_actual, total_preguntas), 830, 145, 20, BLACK);

    Rectangle btn_ant = { 830, 185, 160, 35 };
    Rectangle btn_sig = { 1010, 185, 160, 35 };

    // Boton Anterior
    if (pregunta_actual->ant != NULL) {
        int encima = CheckCollisionPointRec(mouse, btn_ant);
        DrawRectangleRec(btn_ant, encima ? WHITE : GRAY);
        if (encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            pregunta_actual = pregunta_actual->ant;
            ActualizarTextos();
            campo_seleccionado = -1;
        }
    } else {
        DrawRectangleRec(btn_ant, LIGHTGRAY);
    }
    DrawText("<- Anterior", btn_ant.x + 25, btn_ant.y + 8, 16, BLACK);

    // Boton Siguiente
    if (pregunta_actual->sig != NULL) {
        int encima = CheckCollisionPointRec(mouse, btn_sig);
        DrawRectangleRec(btn_sig, encima ? WHITE : GRAY);
        if (encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            pregunta_actual = pregunta_actual->sig;
            ActualizarTextos();
            campo_seleccionado = -1;
        }
    } else {
        DrawRectangleRec(btn_sig, LIGHTGRAY);
    }
    DrawText("Siguiente ->", btn_sig.x + 20, btn_sig.y + 8, 16, BLACK);

    // Boton Agregar Pregunta
    Rectangle btn_nueva = { 830, 245, 340, 40 };
    int encima_nueva = CheckCollisionPointRec(mouse, btn_nueva);
    DrawRectangleRec(btn_nueva, encima_nueva ? WHITE : GRAY);
    DrawRectangleLinesEx(btn_nueva, 1, BLACK);
    DrawText("[+] Agregar Pregunta", btn_nueva.x + 40, btn_nueva.y + 11, 16, BLACK);
    if (encima_nueva && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        Pregunta *n = CrearPregunta();
        if (n != NULL) {
            InsertarPreguntaFinal(&lista_preguntas, n);
            pregunta_actual = n;
            ActualizarTextos();
            campo_seleccionado = 0;
        }
    }

    // Boton Eliminar Pregunta
    Rectangle btn_borrar = { 830, 305, 340, 40 };
    int encima_borrar = CheckCollisionPointRec(mouse, btn_borrar);
    DrawRectangleRec(btn_borrar, encima_borrar ? WHITE : RED);
    DrawRectangleLinesEx(btn_borrar, 1, BLACK);
    DrawText("[-] Eliminar Pregunta Actual", btn_borrar.x + 45, btn_borrar.y + 11, 16, BLACK);
    if (encima_borrar && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        EliminarPregunta(&lista_preguntas, &pregunta_actual);
        ActualizarTextos();
        campo_seleccionado = -1;
    }

    // Boton Guardar Examen
    Rectangle btn_guardar = { 830, 390, 340, 45 };
    int encima_guardar = CheckCollisionPointRec(mouse, btn_guardar);
    DrawRectangleRec(btn_guardar, encima_guardar ? GREEN : LIME);
    DrawRectangleLinesEx(btn_guardar, 2, BLACK);
    DrawText("GUARDAR EXAMEN", btn_guardar.x + 55, btn_guardar.y + 12, 18, BLACK);
    if (encima_guardar && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        estado_guardado = GuardarExamen(txt_archivo, lista_preguntas) ? 1 : 2;
        tiempo_mensaje = 2.5f;
    }

    DrawText("ESC para salir al menu.", 60, 660, 15, DARKGRAY);
    if (IsKeyPressed(KEY_ESCAPE)) {
        LiberarPreguntas(&lista_preguntas);
        iniciado = 0;
        return MENU_PRINCIPAL;
    }

    return GENERAR_EXAMEN;
}