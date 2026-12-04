#ifndef INVENTORY_H
#define INVENTORY_H

#include <stdio.h>
#include "users.h"

#define MAX_EJEMPLARES 10000
#define MAX_PRESTAMOS 5000
#define LON_ID_UNICO 20
#define LON_TEXTO 100
#define LON_UBICACION 40
#define LON_FECHA 11

typedef struct Item
{
    int id_item;           // ID numerico unico por copia
    char *codigo_ejemplar; // Codigo fisico
    int id_obra;
    int num_copia;
    char *titulo;
    char *autor;
    char *tema;
    char *ubicacion;
    int tipo;      // 1 = Libro, 2 = Revista, 3 = Tesis
    int modalidad; // 1 = Domicilio, 0 = Solo en sala
    int estado;    // 1 = Disponible, 0 = Prestado
} Item;

typedef struct Prestamo
{
    int id_prestamo;
    int id_ejemplar;
    int id_usuario;
    char *fecha_salida;
    char *fecha_limite;
    char *fecha_devolucion;
    int activo; // 1 = Activo, 0 = Devuelto
} Prestamo;

// Catalogo
const char *tipo_a_texto(int tipo);
void nuevo_material(Item **catalogo, int *total);
void ver_catalogo(Item **catalogo, int total);
void imprimir_item(Item *it);
Item *buscar_item_id(Item **catalogo, int total, int id);
Item **busqueda_titulo(const char *texto, Item **catalogo, int total);
Item **busqueda_autor(const char *texto, Item **catalogo, int total);
Item **busqueda_clasificacion(const char *texto, Item **catalogo, int total);
Item **busqueda_tema(const char *texto, Item **catalogo, int total);
void limpiar_catalogo(Item **catalogo, int total);

// Prestamos
void fecha_hoy(char *dest, int dias);
int hacer_prestamo(Item **catalogo, int total_items,
                   Usuario **usuarios, int total_usuarios,
                   Prestamo **prestamos, int *total_prestamos);
int hacer_devolucion(Item **catalogo, int total_items,
                     Usuario **usuarios, int total_usuarios,
                     Prestamo **prestamos, int total_prestamos);
void limpiar_prestamos(Prestamo **prestamos, int total);

#endif