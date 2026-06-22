#ifndef INTERFAZ_H
#define INTERFAZ_H
#include "raylib.h"

typedef enum
{
    MENU_PRINCIPAL,
    GENERAR_EXAMEN,
    MODIFICAR_EXAMEN,
    APLICAR_EXAMEN,
    SALIR
} PantallaActual;

PantallaActual DibujarMenuPrincipal(void);
void DibujarPantallaSimple(const char *titulo);
void DibujarCajaTexto(Rectangle rectangulo, const char *titulo, const char *texto, int esta_activo);
void ControlarTeclado(char *texto, int maximo, int solo_numeros);
#endif
