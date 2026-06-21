#include "editor.h"
#include "raylib.h"

PantallaActual EjecutarModificarExamen(void) {
    ClearBackground(RAYWHITE);
    DrawText("PANTALLA: MODIFICAR EXAMEN (EDITOR)", 60, 50, 32, BLACK);
    DrawText("Presiona ESC para volver al menu principal...", 60, 120, 18, DARKGRAY);

    if (IsKeyPressed(KEY_ESCAPE)) {
        return MENU_PRINCIPAL;
    }
    return MODIFICAR_EXAMEN;
}