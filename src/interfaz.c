#include "raylib.h"
#include "interfaz.h"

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
    int tituloTam = 38;
    int subtituloTam = 22;

    DrawText(titulo, ancho / 2 - MeasureText(titulo, tituloTam) / 2, 90, tituloTam, BLACK);
    DrawText(subtitulo, ancho / 2 - MeasureText(subtitulo, subtituloTam) / 2, 140, subtituloTam, DARKGRAY);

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