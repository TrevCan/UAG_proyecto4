#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "menu.h"
#include "security.h"
#include "reportes.h"
#include "archivos.h"

void mostrar_menu(const char *titulo, OpcionMenu *opciones, int n)
{
    printf("\n--- %s ---\n", titulo);
    for (int i = 0; i < n; i++)
    {
        printf("%d. %s\n", opciones[i].numero_opcion, opciones[i].texto_mostrar);
    }
}
// NOTE(trevor): usamos fgets en vez de scanf porque scanf se ciclaba con los enters
// NOTE(Fausto): :|
int leer_entero(void)
{
    char buf[64];
    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return 0;
        buf[strcspn(buf, "\r\n")] = '\0';

        char *fin;
        long num = strtol(buf, &fin, 10);
        if (buf[0] != '\0' && *fin == '\0')
        {
            return (int)num;
        }
        printf("Ingresa un numero entero valido: ");
    }
}

int leer_entero_rango(int min, int max)
{
    int num;
    while (1)
    {
        num = leer_entero();
        if (num >= min && num <= max)
            return num;
        printf("Debe estar entre %d y %d: ", min, max);
    }
}

// Lee texto sin numeros
char *leer_string(void)
{
    char buf[LON_TEXTO];
    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return copiar_str("");
        buf[strcspn(buf, "\r\n")] = '\0';

        int hay_num = 0;
        for (int i = 0; buf[i] != '\0'; i++)
        {
            if (isdigit((unsigned char)buf[i]))
                hay_num = 1;
            // NOTE(Fausto): cambiamos ';' por ',' para no romper las columnas de los .txt
            if (buf[i] == ';')
                buf[i] = ',';
        }

        if (buf[0] != '\0' && hay_num == 0)
        {
            return copiar_str(buf);
        }
        printf("No se permiten numeros ni vacios, intenta de nuevo: ");
    }
}

// Lee texto normal permitiendo numeros
char *leer_linea(void)
{
    char buf[LON_TEXTO];
    while (1)
    {
        if (fgets(buf, sizeof(buf), stdin) == NULL)
            return copiar_str("");
        buf[strcspn(buf, "\r\n")] = '\0';

        for (int i = 0; buf[i] != '\0'; i++)
        {
            if (buf[i] == ';')
                buf[i] = ',';
        }

        if (buf[0] != '\0')
            return copiar_str(buf);
        printf("No puede ir vacio, intenta de nuevo: ");
    }
}

void menu_buscar(Item **catalogo, int total_items)
{
    OpcionMenu ops[] = {
        {1, "Por titulo"},
        {2, "Por autor"},
        {3, "Por clasificacion (Libro, Revista, Tesis)"},
        {4, "Por tema"},
        {0, "Regresar"}};

    mostrar_menu("Buscar material", ops, 5);
    printf("Opcion: ");
    int opc = leer_entero_rango(0, 4);
    if (opc == 0)
        return;

    printf("Texto a buscar: ");
    char *txt = leer_linea();

    Item **res = NULL;
    switch (opc)
    {
    case 1:
        res = busqueda_titulo(txt, catalogo, total_items);
        break;
    case 2:
        res = busqueda_autor(txt, catalogo, total_items);
        break;
    case 3:
        res = busqueda_clasificacion(txt, catalogo, total_items);
        break;
    case 4:
        res = busqueda_tema(txt, catalogo, total_items);
        break;
    }

    if (res == NULL)
    {
        printf("\nNo se encontro nada con '%s'.\n", txt);
    }
    else
    {
        printf("\nResultados:\n");
        for (int i = 0; res[i] != NULL; i++)
        {
            imprimir_item(res[i]);
        }
        free(res);
    }
    free(txt);
}

void guardar_cambios(Usuario **u, int tu, Item **c, int tc, Prestamo **p, int tp)
{
    guardar_usuarios(u, tu);
    guardar_catalogo(c, tc);
    guardar_prestamos(p, tp);
}

void menu_estudiante(Usuario *actual, Item **catalogo, int total_items,
                     Prestamo **prestamos, int total_prestamos)
{
    OpcionMenu ops[] = {
        {1, "Ver catalogo"},
        {2, "Buscar material"},
        {3, "Ver mis prestamos"},
        {0, "Cerrar sesion"}};

    int opc;
    do
    {
        mostrar_menu("Menu Estudiante", ops, 4);
        printf("Opcion: ");
        opc = leer_entero_rango(0, 3);

        switch (opc)
        {
        case 1:
            ver_catalogo(catalogo, total_items);
            break;
        case 2:
            menu_buscar(catalogo, total_items);
            break;
        case 3:
            ver_mis_prestamos(actual->ID, prestamos, total_prestamos, catalogo, total_items);
            break;
        }
    } while (opc != 0);
}

void menu_bibliotecario(Usuario **usuarios, int total_usuarios,
                        Item **catalogo, int *total_items,
                        Prestamo **prestamos, int *total_prestamos)
{
    OpcionMenu ops[] = {
        {1, "Ver catalogo"},
        {2, "Buscar material"},
        {3, "Agregar material"},
        {4, "Registrar prestamo"},
        {5, "Registrar devolucion"},
        {6, "Ver prestamos activos y vencidos"},
        {0, "Cerrar sesion"}};

    int opc;
    do
    {
        mostrar_menu("Menu Bibliotecario", ops, 7);
        printf("Opcion: ");
        opc = leer_entero_rango(0, 6);

        switch (opc)
        {
        case 1:
            ver_catalogo(catalogo, *total_items);
            break;
        case 2:
            menu_buscar(catalogo, *total_items);
            break;
        case 3:
            nuevo_material(catalogo, total_items);
            guardar_catalogo(catalogo, *total_items);
            break;
        case 4:
            if (hacer_prestamo(catalogo, *total_items, usuarios, total_usuarios, prestamos, total_prestamos) == 0)
            {
                guardar_cambios(usuarios, total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
            }
            break;
        case 5:
            if (hacer_devolucion(catalogo, *total_items, usuarios, total_usuarios, prestamos, *total_prestamos) == 0)
            {
                guardar_cambios(usuarios, total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
            }
            break;
        case 6:
            ver_reporte_prestamos(prestamos, *total_prestamos, catalogo, *total_items, usuarios, total_usuarios);
            break;
        }
    } while (opc != 0);
}
// TODO(trevor): limpiar la consola entre menus para que no se haga tanto texto (system clear)
void menu_admin(Usuario *actual, Usuario **usuarios, int *total_usuarios,
                Item **catalogo, int *total_items,
                Prestamo **prestamos, int *total_prestamos)
{
    OpcionMenu ops[] = {
        {1, "Ver catalogo"},
        {2, "Buscar material"},
        {3, "Agregar material"},
        {4, "Registrar prestamo"},
        {5, "Registrar devolucion"},
        {6, "Ver prestamos activos y vencidos"},
        {7, "Registrar usuario"},
        {8, "Eliminar usuario"},
        {9, "Ver usuarios"},
        {0, "Cerrar sesion"}};

    int opc;
    do
    {
        mostrar_menu("Menu Administrador", ops, 10);
        printf("Opcion: ");
        opc = leer_entero_rango(0, 9);

        switch (opc)
        {
        case 1:
            ver_catalogo(catalogo, *total_items);
            break;
        case 2:
            menu_buscar(catalogo, *total_items);
            break;
        case 3:
            nuevo_material(catalogo, total_items);
            guardar_catalogo(catalogo, *total_items);
            break;
        case 4:
            if (hacer_prestamo(catalogo, *total_items, usuarios, *total_usuarios, prestamos, total_prestamos) == 0)
            {
                guardar_cambios(usuarios, *total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
            }
            break;
        case 5:
            if (hacer_devolucion(catalogo, *total_items, usuarios, *total_usuarios, prestamos, *total_prestamos) == 0)
            {
                guardar_cambios(usuarios, *total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
            }
            break;
        case 6:
            ver_reporte_prestamos(prestamos, *total_prestamos, catalogo, *total_items, usuarios, *total_usuarios);
            break;
        case 7:
            if (registrar_usuario(usuarios, total_usuarios) != NULL)
            {
                guardar_usuarios(usuarios, *total_usuarios);
            }
            break;
        case 8:
        {
            ver_usuarios(usuarios, *total_usuarios);
            printf("ID del usuario a eliminar: ");
            int id = leer_entero();
            if (id == actual->ID)
            {
                printf("No puedes eliminar tu propia cuenta mientras estas conectado.\n");
            }
            else if (eliminar_usuario(usuarios, total_usuarios, id) == 0)
            {
                guardar_usuarios(usuarios, *total_usuarios);
            }
            break;
        }
        case 9:
            ver_usuarios(usuarios, *total_usuarios);
            break;
        }
    } while (opc != 0);
}

void correr_sistema(Usuario **usuarios, int *total_usuarios,
                    Item **catalogo, int *total_items,
                    Prestamo **prestamos, int *total_prestamos)
{
    while (1)
    {
        printf("\n=== Sistema Bibliotecario ===\n");
        printf("Usuario (escribe 'salir' para cerrar): ");
        char *user = leer_linea();

        if (strcmp(user, "salir") == 0)
        {
            free(user);
            break;
        }

        Usuario *u = buscar_user_nom(usuarios, *total_usuarios, user);
        free(user);

        if (u == NULL)
        {
            printf("Datos incorrectos.\n");
            continue;
        }

        if (login(u) == 0)
        {
            printf("\nHola %s (ID: %d)\n", u->nombre, u->ID);
            if (es_estudiante(*u))
            {
                menu_estudiante(u, catalogo, *total_items, prestamos, *total_prestamos);
            }
            else if (es_bibliotecario(*u))
            {
                menu_bibliotecario(usuarios, *total_usuarios, catalogo, total_items, prestamos, total_prestamos);
            }
            else if (es_administrador(*u))
            {
                menu_admin(u, usuarios, total_usuarios, catalogo, total_items, prestamos, total_prestamos);
            }
        }
    }
}