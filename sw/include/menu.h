#ifndef MENU_H
#define MENU_H

#include <stdio.h>
#include "users.h"
#include "inventory.h"

typedef struct OpcionMenu {
    int numero_opcion;
    char *texto_mostrar;
} OpcionMenu;

void mostrar_menu(const char *titulo, OpcionMenu *opciones, int n);
int leer_entero(void);
int leer_entero_rango(int min, int max);
char *leer_string(void);
char *leer_linea(void);

void correr_sistema(Usuario **usuarios, int *total_usuarios,
                    Item **catalogo, int *total_items,
                    Prestamo **prestamos, int *total_prestamos);

#endif
