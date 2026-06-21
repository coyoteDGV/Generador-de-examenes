#include "raylib.h"
#include "interfaz.h"
#include "generar.h"
#include "editor.h"
#include "aplicar.h"



int main(void) {
    InitWindow(1280, 720, "Generador de Examenes");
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
                pantalla = EjecutarGenerarExamen();
                break;
            case MODIFICAR_EXAMEN:
                pantalla = EjecutarModificarExamen();
                break;
            case APLICAR_EXAMEN:
                pantalla = EjecutarAplicarExamen();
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
