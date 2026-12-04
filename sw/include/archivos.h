#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include "users.h"
#include "inventory.h"

#define ARCHIVO_USUARIOS "usuarios.txt"
#define ARCHIVO_CATALOGO "catalogo.txt"
#define ARCHIVO_PRESTAMOS "prestamos.txt"

void iniciar_datos(Usuario **usuarios, int *total_usuarios,
                   Item **catalogo, int *total_items,
                   Prestamo **prestamos, int *total_prestamos);
int cargar_usuarios(Usuario **usuarios, int *total_usuarios);
int guardar_usuarios(Usuario **usuarios, int total_usuarios);
int cargar_catalogo(Item **catalogo, int *total_items);
int guardar_catalogo(Item **catalogo, int total_items);
int cargar_prestamos(Prestamo **prestamos, int *total_prestamos);
int guardar_prestamos(Prestamo **prestamos, int total_prestamos);

#endif
