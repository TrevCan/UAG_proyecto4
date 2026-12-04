#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "inventory.h"
#include "menu.h"

void fecha_hoy(char *dest, int dias) {
    time_t segundos = time(NULL) + (time_t)dias * 86400;
    struct tm *fecha = localtime(&segundos);
    sprintf(dest, "%04d-%02d-%02d",
            fecha->tm_year + 1900,
            fecha->tm_mon + 1,
            fecha->tm_mday);
}

static int es_fecha_posterior(const char *f1, const char *f2) {
    int a1 = 0, m1 = 0, d1 = 0;
    int a2 = 0, m2 = 0, d2 = 0;

    if (sscanf(f1, "%d-%d-%d", &a1, &m1, &d1) != 3) return 0;
    if (sscanf(f2, "%d-%d-%d", &a2, &m2, &d2) != 3) return 0;

    if (a1 != a2) return a1 > a2;
    if (m1 != m2) return m1 > m2;
    return d1 > d2;
}

int hacer_prestamo(Item **catalogo, int total_items,
                   Usuario **usuarios, int total_usuarios,
                   Prestamo **prestamos, int *total_prestamos) {
    if (*total_prestamos >= MAX_PRESTAMOS) {
        printf("Se alcanzo el limite maximo de prestamos.\n");
        return 1;
    }

    printf("ID del ejemplar a prestar: ");
    int id_item = leer_entero();
    Item *item = buscar_item_id(catalogo, total_items, id_item);
    if (item == NULL) {
        printf("No se encontro un ejemplar con ese ID.\n");
        return 1;
    }

    // Tesis y material de referencia no salen a domicilio
    if (item->modalidad == 0) {
        printf("El material %s es solo para consulta en sala.\n", item->codigo_ejemplar);
        return 1;
    }

    if (item->estado == 0) {
        printf("El ejemplar %s ya esta prestado.\n", item->codigo_ejemplar);
        return 1;
    }

    printf("ID (matricula) del usuario: ");
    int id_usuario = leer_entero();
    Usuario *user = buscar_user_id(usuarios, total_usuarios, id_usuario);
    if (user == NULL) {
        printf("No existe un usuario con ID %d.\n", id_usuario);
        return 1;
    }

    // Revistas se prestan 3 dias, libros 7 dias
    int dias = (item->tipo == 2) ? 3 : 7;

    char salida[LON_FECHA];
    char limite[LON_FECHA];
    fecha_hoy(salida, 0);
    fecha_hoy(limite, dias);

    int ultimo_folio = 100;
    for (int i = 0; i < *total_prestamos; i++) {
        if (prestamos[i]->id_prestamo > ultimo_folio) {
            ultimo_folio = prestamos[i]->id_prestamo;
        }
    }

    Prestamo *nuevo = malloc(sizeof(Prestamo));
    if (nuevo == NULL) {
        printf("Error de memoria al crear el prestamo.\n");
        return 1;
    }

    nuevo->id_prestamo = ultimo_folio + 1;
    nuevo->id_ejemplar = item->id_item;
    nuevo->id_usuario = user->ID;
    nuevo->fecha_salida = copiar_str(salida);
    nuevo->fecha_limite = copiar_str(limite);
    nuevo->fecha_devolucion = copiar_str("PENDIENTE");
    nuevo->activo = 1;

    prestamos[*total_prestamos] = nuevo;
    (*total_prestamos)++;

    item->estado = 0;
    user->itemsprestados++;

    printf("Prestamo registrado. Folio: %d | Ejemplar: %s | Usuario: %s | Fecha limite: %s\n",
           nuevo->id_prestamo, item->codigo_ejemplar, user->nombre, nuevo->fecha_limite);
    return 0;
}

int hacer_devolucion(Item **catalogo, int total_items,
                     Usuario **usuarios, int total_usuarios,
                     Prestamo **prestamos, int total_prestamos) {
    printf("Folio del prestamo a devolver: ");
    int folio = leer_entero();

    Prestamo *pres = NULL;
    for (int i = 0; i < total_prestamos; i++) {
        if (prestamos[i]->id_prestamo == folio && prestamos[i]->activo == 1) {
            pres = prestamos[i];
            break;
        }
    }

    if (pres == NULL) {
        printf("No existe un prestamo activo con folio %d.\n", folio);
        return 1;
    }

    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    pres->activo = 0;
    free(pres->fecha_devolucion);
    pres->fecha_devolucion = copiar_str(hoy);

    Item *item = buscar_item_id(catalogo, total_items, pres->id_ejemplar);
    if (item != NULL) {
        item->estado = 1;
    }

    Usuario *user = buscar_user_id(usuarios, total_usuarios, pres->id_usuario);
    if (user != NULL) {
        if (user->itemsprestados > 0) {
            user->itemsprestados--;
        }
        if (es_fecha_posterior(hoy, pres->fecha_limite)) {
            user->num_multas++;
            printf("Entrega con retraso (limite: %s). Se agrego 1 multa al usuario.\n",
                   pres->fecha_limite);
        }
    }

    printf("Devolucion registrada (%s). Ejemplar disponible nuevamente.\n", hoy);
    return 0;
}

void limpiar_prestamos(Prestamo **prestamos, int total) {
    for (int i = 0; i < total; i++) {
        free(prestamos[i]->fecha_salida);
        free(prestamos[i]->fecha_limite);
        free(prestamos[i]->fecha_devolucion);
        free(prestamos[i]);
    }
}
