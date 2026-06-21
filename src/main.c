#include "raylib.h"
#include "interfaz.h"

int main(void) {
    InitWindow(1280, 720, "Generador de Examenes - Raylib");
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    PantallaActual pantalla = MENU_PRINCIPAL;

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (pantalla) {
            case MENU_PRINCIPAL:
                pantalla = DibujarMenuPrincipal();
                break;
            case GENERAR_EXAMEN:
                DibujarPantallaSimple("GENERAR EXAMEN");
                if (IsKeyPressed(KEY_ESCAPE)) pantalla = MENU_PRINCIPAL;
                break;
            case MODIFICAR_EXAMEN:
                DibujarPantallaSimple("MODIFICAR EXAMEN");
                if (IsKeyPressed(KEY_ESCAPE)) pantalla = MENU_PRINCIPAL;
                break;
            case APLICAR_EXAMEN:
                DibujarPantallaSimple("APLICAR EXAMEN");
                if (IsKeyPressed(KEY_ESCAPE)) pantalla = MENU_PRINCIPAL;
                break;
            case SALIR:
                CloseWindow();
                return 0;
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
