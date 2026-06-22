#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "pregunta.h"

int CargarExamen(const char *ruta, Pregunta **inicio);
int GuardarExamen(const char *ruta, Pregunta *inicio);
int ListarExamenes(char nombres[][64], int maximo);

#endif
