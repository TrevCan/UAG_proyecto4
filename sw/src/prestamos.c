#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// NOTE(Fausto): Dios salve al que invento time.h
#include <time.h>
#include "inventory.h"
#include "menu.h"
// NOTE: 86400 son los segundos de un dia, no moverle
void fecha_hoy(char *dest, int dias)
{
    time_t t_actual = time(NULL) + (time_t)dias * 86400;
    struct tm *f = localtime(&t_actual);
    strftime(dest, LON_FECHA, "%Y-%m-%d", f);
}
// TODO: ver si luego limitamos a maximo 3 libros por alumno
int hacer_prestamo(Item **catalogo, int total_items,
                   Usuario **usuarios, int total_usuarios,
                   Prestamo **prestamos, int *total_prestamos)
{
    if (*total_prestamos >= MAX_PRESTAMOS)
    {
        printf("Ya se llego al limite de prestamos.\n");
        return 1;
    }

    printf("ID del ejemplar a prestar: ");
    int id_it = leer_entero();
    Item *it = buscar_item_id(catalogo, total_items, id_it);
    if (it == NULL)
    {
        printf("No existe ese ejemplar.\n");
        return 1;
    }

    // Tesis y referencia no salen a domicilio
    if (it->modalidad == 0)
    {
        printf("Este material (%s) es solo para consulta en sala, no se puede prestar.\n",
               it->codigo_ejemplar);
        return 1;
    }

    if (it->estado == 0)
    {
        printf("El ejemplar %s ya esta prestado.\n", it->codigo_ejemplar);
        return 1;
    }

    printf("ID (matricula) del estudiante: ");
    int id_u = leer_entero();
    Usuario *u = buscar_user_id(usuarios, total_usuarios, id_u);
    if (u == NULL)
    {
        printf("No se encontro un usuario con ID %d.\n", id_u);
        return 1;
    }

    // Revistas 3 dias, libros 7 dias
    int dias = 7;
    if (it->tipo == 2)
        dias = 3;

    char salida[LON_FECHA];
    char limite[LON_FECHA];
    fecha_hoy(salida, 0);
    fecha_hoy(limite, dias);

    int folio = 100;
    for (int i = 0; i < *total_prestamos; i++)
    {
        if (prestamos[i]->id_prestamo > folio)
        {
            folio = prestamos[i]->id_prestamo;
        }
    }

    Prestamo *p = malloc(sizeof(Prestamo));
    if (p == NULL)
        return 1;

    p->id_prestamo = folio + 1;
    p->id_ejemplar = it->id_item;
    p->id_usuario = u->ID;
    p->fecha_salida = copiar_str(salida);
    p->fecha_limite = copiar_str(limite);
    p->fecha_devolucion = copiar_str("PENDIENTE");
    p->activo = 1;

    prestamos[*total_prestamos] = p;
    (*total_prestamos)++;

    it->estado = 0;
    u->itemsprestados++;

    printf("Prestamo registrado. Folio: %d | Ejemplar: %s | Usuario: %s | Entregar antes del %s\n",
           p->id_prestamo, it->codigo_ejemplar, u->nombre, p->fecha_limite);
    return 0;
}

int hacer_devolucion(Item **catalogo, int total_items,
                     Usuario **usuarios, int total_usuarios,
                     Prestamo **prestamos, int total_prestamos)
{
    printf("Folio del prestamo a devolver: ");
    int folio = leer_entero();

    Prestamo *p = NULL;
    for (int i = 0; i < total_prestamos; i++)
    {
        if (prestamos[i]->id_prestamo == folio && prestamos[i]->activo == 1)
        {
            p = prestamos[i];
            break;
        }
    }

    if (p == NULL)
    {
        printf("No hay un prestamo activo con folio %d.\n", folio);
        return 1;
    }

    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    p->activo = 0;
    free(p->fecha_devolucion);
    p->fecha_devolucion = copiar_str(hoy);

    Item *it = buscar_item_id(catalogo, total_items, p->id_ejemplar);
    if (it != NULL)
    {
        it->estado = 1;
    }

    Usuario *u = buscar_user_id(usuarios, total_usuarios, p->id_usuario);
    if (u != NULL)
    {
        if (u->itemsprestados > 0)
            u->itemsprestados--;
        if (strcmp(hoy, p->fecha_limite) > 0)
        {
            u->num_multas++;
            printf("Aviso: se entrego tarde (la fecha limite era %s). Se sumo 1 multa.\n",
                   p->fecha_limite);
        }
    }

    printf("Devolucion lista (%s). El ejemplar ya aparece disponible.\n", hoy);
    return 0;
}

void limpiar_prestamos(Prestamo **prestamos, int total)
{
    for (int i = 0; i < total; i++)
    {
        free(prestamos[i]->fecha_salida);
        free(prestamos[i]->fecha_limite);
        free(prestamos[i]->fecha_devolucion);
        free(prestamos[i]);
    }
}
// printf("fecha limite calculada: %s\n", limite);