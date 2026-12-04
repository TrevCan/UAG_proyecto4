#include <stdio.h>
#include <string.h>
#include "reportes.h"

static int esta_vencido(const char *hoy, const char *limite) {
    int ah = 0, mh = 0, dh = 0;
    int al = 0, ml = 0, dl = 0;

    if (sscanf(hoy, "%d-%d-%d", &ah, &mh, &dh) != 3) return 0;
    if (sscanf(limite, "%d-%d-%d", &al, &ml, &dl) != 3) return 0;

    if (ah != al) return ah > al;
    if (mh != ml) return mh > ml;
    return dh > dl;
}

void ver_reporte_prestamos(Prestamo **prestamos, int total_prestamos,
                           Item **catalogo, int total_items,
                           Usuario **usuarios, int total_usuarios) {
    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    int activos = 0;
    int vencidos = 0;

    printf("\n--- Prestamos activos y vencidos (Fecha: %s) ---\n", hoy);

    for (int i = 0; i < total_prestamos; i++) {
        Prestamo *p = prestamos[i];
        if (p->activo == 0) {
            continue;
        }

        activos++;
        int vencido = esta_vencido(hoy, p->fecha_limite);
        if (vencido) {
            vencidos++;
        }

        Item *it = buscar_item_id(catalogo, total_items, p->id_ejemplar);
        Usuario *u = buscar_user_id(usuarios, total_usuarios, p->id_usuario);

        const char *codigo = (it != NULL) ? it->codigo_ejemplar : "N/A";
        const char *titulo = (it != NULL) ? it->titulo : "Desconocido";
        const char *nombre = (u != NULL) ? u->nombre : "Desconocido";

        if (vencido) {
            printf("[VENCIDO]  ");
        } else {
            printf("[A tiempo] ");
        }

        printf("Folio:%d | %s (%s) | %s (ID:%d) | Salida: %s | Limite: %s\n",
               p->id_prestamo, codigo, titulo, nombre, p->id_usuario,
               p->fecha_salida, p->fecha_limite);
    }

    if (activos == 0) {
        printf("No hay prestamos activos en este momento.\n");
    } else {
        printf("Total activos: %d | Vencidos: %d\n", activos, vencidos);
    }
}

void ver_mis_prestamos(int id_usuario,
                       Prestamo **prestamos, int total_prestamos,
                       Item **catalogo, int total_items) {
    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    int encontrados = 0;
    printf("\n--- Mis prestamos ---\n");

    for (int i = 0; i < total_prestamos; i++) {
        Prestamo *p = prestamos[i];
        if (p->activo == 1 && p->id_usuario == id_usuario) {
            encontrados++;
            Item *it = buscar_item_id(catalogo, total_items, p->id_ejemplar);
            const char *titulo = (it != NULL) ? it->titulo : "Material";
            const char *codigo = (it != NULL) ? it->codigo_ejemplar : "N/A";

            if (esta_vencido(hoy, p->fecha_limite)) {
                printf("[VENCIDO] ");
            } else {
                printf("[Activo]  ");
            }
            printf("Folio:%d | %s (%s) | Prestado: %s | Limite: %s\n",
                   p->id_prestamo, titulo, codigo, p->fecha_salida, p->fecha_limite);
        }
    }

    if (encontrados == 0) {
        printf("No tienes prestamos activos.\n");
    }
}
