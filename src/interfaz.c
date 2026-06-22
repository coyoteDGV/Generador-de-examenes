#include "raylib.h"
#include "interfaz.h"
#include "string.h"

static int Boton(Rectangle rec, const char *texto) {
    Vector2 mouse = GetMousePosition();
    int encima = CheckCollisionPointRec(mouse, rec);

    Color color = encima ? LIGHTGRAY:GRAY;

    DrawRectangleRec(rec, color);
    DrawRectangleLinesEx(rec, 2, BLACK);

    int anchoTexto = MeasureText(texto, 24);
    DrawText(texto, rec.x + rec.width / 2 - anchoTexto / 2, rec.y + 16, 24, BLACK);

    return encima && IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
}

PantallaActual DibujarMenuPrincipal(void) {
    int ancho = GetScreenWidth();
    const char *titulo = "GENERADOR DE EXAMENES";
    const char *subtitulo = "Proyecto final - Estructura de Datos";
    int titTam = 38;
    int subtTam = 22;

    DrawText(titulo, ancho / 2 - MeasureText(titulo, titTam) / 2, 90, titTam, BLACK);
    DrawText(subtitulo, ancho / 2 - MeasureText(subtitulo, subtTam) / 2, 140, subtTam, DARKGRAY);

    float btnAncho = 360;
    float btnAlto = 60;
    float btnX = ancho / 2.0f - btnAncho / 2.0f;

    Rectangle btnGenerar = {btnX, 230.0f, btnAncho, btnAlto};
    Rectangle btnModificar = {btnX, 310.0f, btnAncho, btnAlto};
    Rectangle btnAplicar = {btnX, 390.0f, btnAncho, btnAlto};
    Rectangle btnSalir = {btnX, 470.0f, btnAncho, btnAlto};

    if (Boton(btnGenerar, "Generar examen")) return GENERAR_EXAMEN;
    if (Boton(btnModificar, "Modificar examen")) return MODIFICAR_EXAMEN;
    if (Boton(btnAplicar, "Aplicar examen")) return APLICAR_EXAMEN;
    if (Boton(btnSalir, "Salir")) return SALIR;

    return MENU_PRINCIPAL;
}

void DibujarPantallaSimple(const char *titulo) {
    int alto = GetScreenHeight();
    DrawText(titulo, 60, 60, 34, BLACK);
    DrawText("Presiona ESC para volver al menu principal.", 60, alto - 50, 20, GRAY);
}

void DibujarCajaTexto(Rectangle rectangulo, const char *titulo, const char *texto, int esta_activo) {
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

void ControlarTeclado(char *texto, int maximo, int solo_numeros) {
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