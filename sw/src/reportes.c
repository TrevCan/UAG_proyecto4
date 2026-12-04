#include <stdio.h>
#include <string.h>
#include "reportes.h"

void ver_reporte_prestamos(Prestamo **prestamos, int total_prestamos,
                           Item **catalogo, int total_items,
                           Usuario **usuarios, int total_usuarios)
{
    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    int activos = 0;
    int vencidos = 0;

    printf("\n--- Prestamos activos y vencidos (Hoy: %s) ---\n", hoy);

    for (int i = 0; i < total_prestamos; i++)
    {
        Prestamo *p = prestamos[i];
        if (p->activo == 0)
            continue;

        activos++;
        int vencido = 0;
        if (strcmp(hoy, p->fecha_limite) > 0)
        {
            vencido = 1;
            vencidos++;
        }

        Item *it = buscar_item_id(catalogo, total_items, p->id_ejemplar);
        Usuario *u = buscar_user_id(usuarios, total_usuarios, p->id_usuario);

        const char *cod = "N/A";
        const char *tit = "Desconocido";
        const char *nom = "Desconocido";
        if (it != NULL)
        {
            cod = it->codigo_ejemplar;
            tit = it->titulo;
        }
        if (u != NULL)
        {
            nom = u->nombre;
        }

        if (vencido)
        {
            printf("[VENCIDO]  ");
        }
        else
        {
            printf("[A tiempo] ");
        }

        printf("Folio:%d | %s (%s) | %s (ID:%d) | Salida: %s | Limite: %s\n",
               p->id_prestamo, cod, tit, nom, p->id_usuario,
               p->fecha_salida, p->fecha_limite);
    }

    if (activos == 0)
    {
        printf("No hay prestamos activos.\n");
    }
    else
    {
        printf("Total activos: %d | Vencidos: %d\n", activos, vencidos);
    }
}

void ver_mis_prestamos(int id_usuario,
                       Prestamo **prestamos, int total_prestamos,
                       Item **catalogo, int total_items)
{
    char hoy[LON_FECHA];
    fecha_hoy(hoy, 0);

    int cont = 0;
    printf("\n--- Mis prestamos ---\n");
    for (int i = 0; i < total_prestamos; i++)
    {
        Prestamo *p = prestamos[i];
        if (p->activo == 1 && p->id_usuario == id_usuario)
        {
            cont++;
            Item *it = buscar_item_id(catalogo, total_items, p->id_ejemplar);
            const char *tit = "Material";
            const char *cod = "N/A";
            if (it != NULL)
            {
                tit = it->titulo;
                cod = it->codigo_ejemplar;
            }

            if (strcmp(hoy, p->fecha_limite) > 0)
            {
                printf("[VENCIDO] ");
            }
            else
            {
                printf("[Activo]  ");
            }
            printf("Folio:%d | %s (%s) | Prestado: %s | Limite: %s\n",
                   p->id_prestamo, tit, cod, p->fecha_salida, p->fecha_limite);
        }
    }

    if (cont == 0)
    {
        printf("No tienes prestamos activos.\n");
    }
}