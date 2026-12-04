#ifndef REPORTES_H
#define REPORTES_H

#include "inventory.h"
#include "users.h"

void ver_reporte_prestamos(Prestamo **prestamos, int total_prestamos,
                           Item **catalogo, int total_items,
                           Usuario **usuarios, int total_usuarios);
void ver_mis_prestamos(int id_usuario,
                       Prestamo **prestamos, int total_prestamos,
                       Item **catalogo, int total_items);

#endif
