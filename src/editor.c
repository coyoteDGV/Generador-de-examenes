#include "editor.h"
#include "raylib.h"
#include "archivos.h"
#include "pregunta.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "interfaz.h"

static int estado_editor = 0;
static Pregunta *lista_preguntas = NULL;
static Pregunta *pregunta_actual = NULL;
static char archivo_actual[128] = "";
static int campo_seleccionado = -1;
static char txt_correcta[4] = "";
static char txt_puntos[8] = "";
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

PantallaActual EjecutarModificarExamen(void) {
    ClearBackground(RAYWHITE);
    Vector2 mouse = GetMousePosition();
    
    if (estado_editor == 0) {  
        char examenes[20][64];
        int total = ListarExamenes(examenes, 20);

        DrawText("MODIFICAR EXAMEN", 60, 40, 30, BLACK);
        DrawText("Selecciona un examen:", 60, 90, 20, DARKGRAY);
        
        if (tiempo_mensaje > 0.0f) {
            tiempo_mensaje -= GetFrameTime();
            if (estado_guardado == 3) {
                DrawText("Examen eliminado", 450, 45, 18, RED);
            }
        }

        if (total == 0) {
            DrawText("No se encontraron examenes.", 60, 150, 20, RED);
        }

        for (int i = 0; i < total; i++) {
            Rectangle boton = { 60.0f, 140.0f + i * 55.0f, 500.0f, 40.0f };
            Rectangle boton_borrar = { 580.0f, 140.0f + i * 55.0f, 120.0f, 40.0f };

            // Selección de Examen
            if (CheckCollisionPointRec(mouse, boton)) {
                DrawRectangleRec(boton, LIGHTGRAY);
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    sprintf(archivo_actual, "examenes/%s", examenes[i]);
                    if (CargarExamen(archivo_actual, &lista_preguntas)) {
                        pregunta_actual = lista_preguntas;
                        ActualizarTextos();
                        campo_seleccionado = -1;
                        tiempo_mensaje = 0.0f;
                        estado_guardado = 0;
                        estado_editor = 1;
                    }
                }
            } else {
                DrawRectangleRec(boton, WHITE);
            }
            DrawRectangleLinesEx(boton, 1, BLACK);
            DrawText(examenes[i], boton.x + 15, boton.y + 10, 18, BLACK);

            // Borrar Examen
            if (CheckCollisionPointRec(mouse, boton_borrar)) {
                DrawRectangleRec(boton_borrar, RED);
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    char ruta_borrar[128];
                    sprintf(ruta_borrar, "examenes/%s", examenes[i]);
                    if (remove(ruta_borrar) == 0) {
                        estado_guardado = 3;
                    } else {
                        estado_guardado = 2;
                    }
                    tiempo_mensaje = 2.0f;
                }
            } else {
                DrawRectangleRec(boton_borrar, MAROON);
            }
            DrawRectangleLinesEx(boton_borrar, 1, BLACK);
            DrawText("Borrar", boton_borrar.x + 30, boton_borrar.y + 10, 18, BLACK);
        }

        DrawText("ESC para volver al menu principal.", 60, 660, 18, GRAY);
        if (IsKeyPressed(KEY_ESCAPE)) {
            LiberarPreguntas(&lista_preguntas);
            pregunta_actual = NULL;
            archivo_actual[0] = '\0';
            estado_editor = 0;
            return MENU_PRINCIPAL;
        }
        return MODIFICAR_EXAMEN;
    }

    if (estado_editor == 1) {
        DrawText("MODIFICAR EXAMEN", 60, 30, 28, BLACK);

        if (tiempo_mensaje > 0.0f) {
            tiempo_mensaje -= GetFrameTime();
            if (estado_guardado == 1) {
                DrawText("Cambios guardados", 450, 38, 18, GREEN);
            } else if (estado_guardado == 2) {
                DrawText("Error al guardar el archivo", 450, 38, 18, RED);
            }
        }

        if (pregunta_actual == NULL) {
            DrawText("No hay preguntas.", 60, 140, 22, RED);
            DrawText("ESC para volver a la lista de examenes.", 60, 660, 18, GRAY);

            if (IsKeyPressed(KEY_ESCAPE)) {
                LiberarPreguntas(&lista_preguntas);
                pregunta_actual = NULL;
                archivo_actual[0] = '\0';
                estado_editor = 0;
            }
            return MODIFICAR_EXAMEN;
        }

        // Cajas de texto
        Rectangle cajasTexto[] = {
            { 60.0f, 120.0f, 700.0f, 40.0f },  // Pregunta
            { 60.0f, 200.0f, 330.0f, 35.0f },  // Opción 1
            { 430.0f, 200.0f, 330.0f, 35.0f }, // Opción 2
            { 60.0f, 270.0f, 330.0f, 35.0f },  // Opción 3
            { 430.0f, 270.0f, 330.0f, 35.0f }, // Opción 4
            { 60.0f, 350.0f, 160.0f, 35.0f },  // Opción Correcta
            { 260.0f, 350.0f, 160.0f, 35.0f }, // Puntos asignados
            { 60.0f, 435.0f, 450.0f, 35.0f }   // Nombre/Ruta del archivo (.txt)
        };

        char *camposDatos[] = {
            pregunta_actual->texto,
            pregunta_actual->opciones[0],
            pregunta_actual->opciones[1],
            pregunta_actual->opciones[2],
            pregunta_actual->opciones[3],
            txt_correcta,
            txt_puntos,
            archivo_actual
        };

        const char *titulos[] = {
            "Texto del Reactivo:", "Opcion 1:", "Opcion 2:", "Opcion 3:",
            "Opcion 4:", "Correcta (1-4):", "Puntos:", "Ruta donde se guardara el archivo (.txt):"
        };

        int maxLargos[] = { 255, 127, 127, 127, 127, 1, 4, 127 };

        // Dibujar cajas de texto
        for (int i = 0; i < 8; i++) {
            int esta_activo = (campo_seleccionado == i);
            DibujarCajaTexto(cajasTexto[i], titulos[i], camposDatos[i], esta_activo);
        }

        // Selección con mouse
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            campo_seleccionado = -1;
            for (int i = 0; i < 8; i++) {
                if (CheckCollisionPointRec(mouse, cajasTexto[i])) {
                    campo_seleccionado = i;
                    break;
                }
            }
        }

        // Teclado
        if (campo_seleccionado >= 0 && campo_seleccionado < 8) {
            int solo_numeros = (campo_seleccionado == 5 || campo_seleccionado == 6) ? 1 : 0;
            ControlarTeclado(camposDatos[campo_seleccionado], maxLargos[campo_seleccionado], solo_numeros);

            if (campo_seleccionado == 5) {
                int v = atoi(txt_correcta);
                pregunta_actual->correcta = (v >= 1 && v <= 4) ? (v - 1) : -1;
            }
            if (campo_seleccionado == 6) {
                pregunta_actual->puntos = atoi(txt_puntos);
            }
        }

        // Panel de navegación
        int total_preguntas = 0, indice_actual = 0, contador = 1;
        Pregunta *auxiliar = lista_preguntas;
        while (auxiliar != NULL) {
            total_preguntas++;
            if (auxiliar == pregunta_actual) indice_actual = contador;
            contador++;
            auxiliar = auxiliar->sig;
        }

        DrawRectangle(800, 120, 400, 345, LIGHTGRAY);
        DrawRectangleLines(800, 120, 400, 345, DARKGRAY);
        DrawText(TextFormat("Pregunta Actual: %d de %d", indice_actual, total_preguntas), 830, 145, 20, BLACK);

        Rectangle boton_anterior = { 830, 185, 160, 35 };
        Rectangle boton_siguiente = { 1010, 185, 160, 35 };

        // Boton Anterior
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
        DrawRectangleLinesEx(boton_anterior, 1, BLACK);
        DrawText("<- Anterior", boton_anterior.x + 25, boton_anterior.y + 8, 16, BLACK);

        // Boton Siguiente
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
        DrawRectangleLinesEx(boton_siguiente, 1, BLACK);
        DrawText("Siguiente ->", boton_siguiente.x + 20, boton_siguiente.y + 8, 16, BLACK);

        // Boton Agregar Pregunta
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
        DrawText("[+] Agregar Pregunta", boton_nueva.x + 40, boton_nueva.y + 11, 16, BLACK);

        // Boton Eliminar Pregunta Actual
        Rectangle boton_borrar_preg = { 830, 305, 340, 40 };
        if (CheckCollisionPointRec(mouse, boton_borrar_preg)) {
            DrawRectangleRec(boton_borrar_preg, WHITE);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                EliminarPregunta(&lista_preguntas, &pregunta_actual);
                ActualizarTextos();
                campo_seleccionado = -1;
            }
        } else {
            DrawRectangleRec(boton_borrar_preg, RED);
        }
        DrawRectangleLinesEx(boton_borrar_preg, 1, BLACK);
        DrawText("[-] Eliminar Pregunta", boton_borrar_preg.x + 45, boton_borrar_preg.y + 11, 16, BLACK);

        // Boton Guardar Cambios
        Rectangle boton_guardar = { 830, 390, 340, 45 };
        if (CheckCollisionPointRec(mouse, boton_guardar)) {
            DrawRectangleRec(boton_guardar, GREEN);
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                estado_guardado = (GuardarExamen(archivo_actual, lista_preguntas) == 1) ? 1 : 2;
                tiempo_mensaje = 2.5f;
            }
        } else {
            DrawRectangleRec(boton_guardar, LIME);
        }
        DrawRectangleLinesEx(boton_guardar, 2, BLACK);
        DrawText("GUARDAR CAMBIOS", boton_guardar.x + 70, boton_guardar.y + 12, 18, BLACK);

        DrawText("ESC para volver a la lista de examenes.", 60, 660, 18, GRAY);
        if (IsKeyPressed(KEY_ESCAPE)) {
            LiberarPreguntas(&lista_preguntas);
            pregunta_actual = NULL;
            archivo_actual[0] = '\0';
            campo_seleccionado = -1;
            estado_editor = 0;
            estado_guardado = 0;
            tiempo_mensaje = 0.0f;
        }
        return MODIFICAR_EXAMEN;
    }
    return MODIFICAR_EXAMEN;
}