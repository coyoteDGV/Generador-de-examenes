#ifndef INTERFAZ_H
#define INTERFAZ_H

typedef enum {
    MENU_PRINCIPAL,
    GENERAR_EXAMEN,
    MODIFICAR_EXAMEN,
    APLICAR_EXAMEN,
    SALIR
} PantallaActual;

PantallaActual DibujarMenuPrincipal(void);
void DibujarPantallaSimple(const char *titulo);
#endif
