#include <stdio.h>
#include <stdlib.h>
#include "users.h"
#include "inventory.h"
#include "menu.h"
#include "archivos.h"

int main(void) {
    Usuario **usuarios = calloc(MAX_USUARIOS, sizeof(Usuario *));
    Item **catalogo = calloc(MAX_EJEMPLARES, sizeof(Item *));
    Prestamo **prestamos = calloc(MAX_PRESTAMOS, sizeof(Prestamo *));

    if (usuarios == NULL || catalogo == NULL || prestamos == NULL) {
        printf("Error al reservar memoria para el sistema.\n");
        free(usuarios);
        free(catalogo);
        free(prestamos);
        return 1;
    }

    int total_usuarios = 0;
    int total_items = 0;
    int total_prestamos = 0;

    iniciar_datos(usuarios, &total_usuarios,
                  catalogo, &total_items,
                  prestamos, &total_prestamos);

    correr_sistema(usuarios, &total_usuarios,
                   catalogo, &total_items,
                   prestamos, &total_prestamos);

    guardar_usuarios(usuarios, total_usuarios);
    guardar_catalogo(catalogo, total_items);
    guardar_prestamos(prestamos, total_prestamos);

    limpiar_usuarios(usuarios, total_usuarios);
    limpiar_catalogo(catalogo, total_items);
    limpiar_prestamos(prestamos, total_prestamos);

    free(usuarios);
    free(catalogo);
    free(prestamos);

    printf("Sistema cerrado.\n");
    return 0;
}
