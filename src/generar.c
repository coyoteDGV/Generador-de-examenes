#include "raylib.h"
#include "generar.h"
#include "archivos.h"
#include "pregunta.h"
#include <stdio.h>

static Pregunta *examen_inicio = NULL;
static Pregunta *pregunta_actual = NULL;
static int examen_cargado = 0;
static int error = 0;
static int mostrar_resultado = 0;
static int puntos_conseguidos = 0;
static int puntos_totales_examen = 0;

PantallaActual EjecutarAplicarExamen(void)
{
    if (!examen_cargado && !error)
    {
        if (CargarExamen("examenes/ejemplo.txt", &examen_inicio))
        {
            pregunta_actual = examen_inicio;
            examen_cargado = 1;
            mostrar_resultado = 0;
            puntos_conseguidos = 0;
            puntos_totales_examen = 0;

            Pregunta *revisar_puntos = examen_inicio;
            while (revisar_puntos != NULL)
            {
                puntos_totales_examen += revisar_puntos->puntos;
                revisar_puntos = revisar_puntos->sig;
            }
        }
        else
        {
            error = 1;
        }
    }

    if (error)
    {
        DrawText("Error: No se pudo encontrar o leer el archivo", 60, 200, 24, RED);
        DrawText("Presiona ESC para regresar al menu.", 60, 300, 20, DARKGRAY);
        if (IsKeyPressed(KEY_ESCAPE))
        {
            error = 0;
            return MENU_PRINCIPAL;
        }
        return APLICAR_EXAMEN;
    }

    if (mostrar_resultado)
    {
        DrawText("EXAMEN FINALIZADO", 60, 100, 34, GREEN);

        char texto_resultado[128];
        sprintf(texto_resultado, "Puntaje final: %d/%d", puntos_conseguidos, puntos_totales_examen);
        DrawText(texto_resultado, 60, 220, 28, BLACK);

        DrawText("Presiona ESC para regresar al menu.", 60, 600, 20, GRAY);

        if (IsKeyPressed(KEY_ESCAPE))
        {
            LiberarPreguntas(&examen_inicio);
            examen_cargado = 0;
            mostrar_resultado = 0;
            return MENU_PRINCIPAL;
        }
        return APLICAR_EXAMEN;
    }

    DrawText("APLICACION DE EXAMEN", 60, 50, 34, BLACK);

    if (pregunta_actual != NULL)
    {
        DrawText(pregunta_actual->texto, 60, 140, 24, BLACK);

        for (int i = 0; i < 4; i++)
        {
            Color color_opcion = BLACK;
            if (pregunta_actual->seleccion == i)
            {
                color_opcion = BLUE;
            }

            char texto_opcion[256];
            sprintf(texto_opcion, "[%d] %s", i + 1, pregunta_actual->opciones[i]);
            DrawText(texto_opcion, 80, 240 + (i * 55), 22, color_opcion);
        }

        char texto_puntos[64];
        sprintf(texto_puntos, "Valor de reactivo: %d pts", pregunta_actual->puntos);
        DrawText(texto_puntos, 60, 490, 18, DARKGRAY);

        if (IsKeyPressed(KEY_ONE))
            pregunta_actual->seleccion = 0;
        if (IsKeyPressed(KEY_TWO))
            pregunta_actual->seleccion = 1;
        if (IsKeyPressed(KEY_THREE))
            pregunta_actual->seleccion = 2;
        if (IsKeyPressed(KEY_FOUR))
            pregunta_actual->seleccion = 3;

        if (IsKeyPressed(KEY_RIGHT) && pregunta_actual->sig != NULL)
        {
            pregunta_actual = pregunta_actual->sig;
        }
        if (IsKeyPressed(KEY_LEFT) && pregunta_actual->ant != NULL)
        {
            pregunta_actual = pregunta_actual->ant;
        }

        Rectangle btn_finalizar = {950, 600, 250, 50};
        Vector2 posicion_mouse = GetMousePosition();
        int mouse_encima = CheckCollisionPointRec(posicion_mouse, btn_finalizar);
        Color color_btn = mouse_encima ? LIGHTGRAY : GRAY;

        DrawRectangleRec(btn_finalizar, color_btn);
        DrawRectangleLinesEx(btn_finalizar, 2, BLACK);
        DrawText("Finalizar Examen", btn_finalizar.x + 35, btn_finalizar.y + 14, 20, BLACK);

        if ((mouse_encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) || IsKeyPressed(KEY_F))
        {
            puntos_conseguidos = 0;
            Pregunta *recorrido_evaluacion = examen_inicio;
            while (recorrido_evaluacion != NULL)
            {
                if (recorrido_evaluacion->seleccion == recorrido_evaluacion->correcta)
                {
                    puntos_conseguidos += recorrido_evaluacion->puntos;
                }
                recorrido_evaluacion = recorrido_evaluacion->sig;
            }
            mostrar_resultado = 1;
        }
    }

    DrawText("Controles: [1-4] Elegir Opcion | [Flechas Izq/Der] Navegar Reactivos | [F] Terminar Examen", 60, 660, 18, DARKGRAY);

    if (IsKeyPressed(KEY_ESCAPE))
    {
        LiberarPreguntas(&examen_inicio);
        examen_cargado = 0;
        return MENU_PRINCIPAL;
    }

    return APLICAR_EXAMEN;
}

PantallaActual EjecutarGenerarExamen(void)
{
    DibujarPantallaSimple("GENERAR EXAMEN");
    if (IsKeyPressed(KEY_ESCAPE))
        return MENU_PRINCIPAL;
    return GENERAR_EXAMEN;
}

PantallaActual EjecutarModificarExamen(void)
{
    DibujarPantallaSimple("MODIFICAR EXAMEN");
    if (IsKeyPressed(KEY_ESCAPE))
        return MENU_PRINCIPAL;
    return MODIFICAR_EXAMEN;
}