#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "menu.h"
#include "security.h"
#include "reportes.h"
#include "archivos.h"

static void quitar_salto(char *cad) {
    int len = (int)strlen(cad);
    while (len > 0 && (cad[len - 1] == '\n' || cad[len - 1] == '\r')) {
        cad[len - 1] = '\0';
        len--;
    }
}

void mostrar_menu(const char *titulo, OpcionMenu *opciones, int n) {
    printf("\n--- %s ---\n", titulo);
    for (int i = 0; i < n; i++) {
        printf("%d. %s\n", opciones[i].numero_opcion, opciones[i].texto_mostrar);
    }
}

int leer_entero(void) {
    char buffer[64];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }
        quitar_salto(buffer);

        int inicio = 0;
        if (buffer[0] == '-' || buffer[0] == '+') {
            inicio = 1;
        }

        int es_numero = (buffer[inicio] != '\0');
        for (int i = inicio; buffer[i] != '\0'; i++) {
            if (buffer[i] < '0' || buffer[i] > '9') {
                es_numero = 0;
                break;
            }
        }

        if (es_numero) {
            return atoi(buffer);
        }
        printf("Ingresa un numero entero valido: ");
    }
}

int leer_entero_rango(int min, int max) {
    int valor;
    while (1) {
        valor = leer_entero();
        if (valor >= min && valor <= max) {
            return valor;
        }
        printf("Ingresa una opcion entre %d y %d: ", min, max);
    }
}

// Lee texto sin permitir digitos
char *leer_string(void) {
    char buffer[LON_TEXTO];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return copiar_str("");
        }
        quitar_salto(buffer);

        int tiene_numero = 0;
        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] >= '0' && buffer[i] <= '9') {
                tiene_numero = 1;
            }
            // Evitar punto y coma porque es el separador de los archivos .txt
            if (buffer[i] == ';') {
                buffer[i] = ',';
            }
        }

        if (buffer[0] != '\0' && !tiene_numero) {
            return copiar_str(buffer);
        }
        printf("No se permiten numeros ni campos vacios, intenta de nuevo: ");
    }
}

char *leer_linea(void) {
    char buffer[LON_TEXTO];
    while (1) {
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return copiar_str("");
        }
        quitar_salto(buffer);

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ';') {
                buffer[i] = ',';
            }
        }

        if (buffer[0] != '\0') {
            return copiar_str(buffer);
        }
        printf("El campo no puede quedar vacio, intenta de nuevo: ");
    }
}

static void menu_buscar(Item **catalogo, int total_items) {
    OpcionMenu ops[] = {
        {1, "Por titulo"},
        {2, "Por autor"},
        {3, "Por clasificacion (Libro, Revista, Tesis)"},
        {4, "Por tema"},
        {0, "Regresar"}
    };

    mostrar_menu("Buscar material", ops, 5);
    printf("Opcion: ");
    int op = leer_entero_rango(0, 4);
    if (op == 0) {
        return;
    }

    printf("Texto a buscar: ");
    char *texto = leer_linea();

    Item **resultados = NULL;
    if (op == 1) {
        resultados = busqueda_titulo(texto, catalogo, total_items);
    } else if (op == 2) {
        resultados = busqueda_autor(texto, catalogo, total_items);
    } else if (op == 3) {
        resultados = busqueda_clasificacion(texto, catalogo, total_items);
    } else if (op == 4) {
        resultados = busqueda_tema(texto, catalogo, total_items);
    }

    if (resultados == NULL) {
        printf("\nNo se encontraron coincidencias para '%s'.\n", texto);
    } else {
        printf("\nResultados:\n");
        for (int i = 0; resultados[i] != NULL; i++) {
            imprimir_item(resultados[i]);
        }
        free(resultados);
    }
    free(texto);
}

static void guardar_todo(Usuario **u, int tu, Item **c, int tc, Prestamo **p, int tp) {
    guardar_usuarios(u, tu);
    guardar_catalogo(c, tc);
    guardar_prestamos(p, tp);
}

static void menu_estudiante(Usuario *actual, Item **catalogo, int total_items,
                            Prestamo **prestamos, int total_prestamos) {
    OpcionMenu ops[] = {
        {1, "Ver catalogo"},
        {2, "Buscar material"},
        {3, "Ver mis prestamos"},
        {0, "Cerrar sesion"}
    };

    int op;
    do {
        mostrar_menu("Menu Estudiante", ops, 4);
        printf("Opcion: ");
        op = leer_entero_rango(0, 3);

        switch (op) {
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
    } while (op != 0);
}

static void menu_bibliotecario(Usuario **usuarios, int total_usuarios,
                               Item **catalogo, int *total_items,
                               Prestamo **prestamos, int *total_prestamos) {
    OpcionMenu ops[] = {
        {1, "Ver catalogo"},
        {2, "Buscar material"},
        {3, "Agregar material"},
        {4, "Registrar prestamo"},
        {5, "Registrar devolucion"},
        {6, "Ver prestamos activos y vencidos"},
        {0, "Cerrar sesion"}
    };

    int op;
    do {
        mostrar_menu("Menu Bibliotecario", ops, 7);
        printf("Opcion: ");
        op = leer_entero_rango(0, 6);

        switch (op) {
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
                if (hacer_prestamo(catalogo, *total_items, usuarios, total_usuarios, prestamos, total_prestamos) == 0) {
                    guardar_todo(usuarios, total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
                }
                break;
            case 5:
                if (hacer_devolucion(catalogo, *total_items, usuarios, total_usuarios, prestamos, *total_prestamos) == 0) {
                    guardar_todo(usuarios, total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
                }
                break;
            case 6:
                ver_reporte_prestamos(prestamos, *total_prestamos, catalogo, *total_items, usuarios, total_usuarios);
                break;
        }
    } while (op != 0);
}

static void menu_admin(Usuario *actual, Usuario **usuarios, int *total_usuarios,
                       Item **catalogo, int *total_items,
                       Prestamo **prestamos, int *total_prestamos) {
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
        {0, "Cerrar sesion"}
    };

    int op;
    do {
        mostrar_menu("Menu Administrador", ops, 10);
        printf("Opcion: ");
        op = leer_entero_rango(0, 9);

        switch (op) {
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
                if (hacer_prestamo(catalogo, *total_items, usuarios, *total_usuarios, prestamos, total_prestamos) == 0) {
                    guardar_todo(usuarios, *total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
                }
                break;
            case 5:
                if (hacer_devolucion(catalogo, *total_items, usuarios, *total_usuarios, prestamos, *total_prestamos) == 0) {
                    guardar_todo(usuarios, *total_usuarios, catalogo, *total_items, prestamos, *total_prestamos);
                }
                break;
            case 6:
                ver_reporte_prestamos(prestamos, *total_prestamos, catalogo, *total_items, usuarios, *total_usuarios);
                break;
            case 7:
                if (registrar_usuario(usuarios, total_usuarios) != NULL) {
                    guardar_usuarios(usuarios, *total_usuarios);
                }
                break;
            case 8: {
                ver_usuarios(usuarios, *total_usuarios);
                printf("ID del usuario a eliminar: ");
                int id = leer_entero();
                if (id == actual->ID) {
                    printf("No puedes eliminar tu propia cuenta con la sesion abierta.\n");
                } else if (eliminar_usuario(usuarios, total_usuarios, id) == 0) {
                    guardar_usuarios(usuarios, *total_usuarios);
                }
                break;
            }
            case 9:
                ver_usuarios(usuarios, *total_usuarios);
                break;
        }
    } while (op != 0);
}

void correr_sistema(Usuario **usuarios, int *total_usuarios,
                    Item **catalogo, int *total_items,
                    Prestamo **prestamos, int *total_prestamos) {
    while (1) {
        printf("\n=== Sistema Bibliotecario ===\n");
        printf("Usuario (escribe 'salir' para cerrar): ");
        char *user = leer_linea();

        if (strcmp(user, "salir") == 0) {
            free(user);
            break;
        }

        Usuario *u = buscar_user_nom(usuarios, *total_usuarios, user);
        free(user);

        if (u == NULL) {
            printf("Usuario no encontrado.\n");
            continue;
        }

        if (login(u) == 0) {
            printf("\nBienvenido, %s (ID: %d)\n", u->nombre, u->ID);
            if (es_estudiante(*u)) {
                menu_estudiante(u, catalogo, *total_items, prestamos, *total_prestamos);
            } else if (es_bibliotecario(*u)) {
                menu_bibliotecario(usuarios, *total_usuarios, catalogo, total_items, prestamos, total_prestamos);
            } else if (es_administrador(*u)) {
                menu_admin(u, usuarios, total_usuarios, catalogo, total_items, prestamos, total_prestamos);
            }
        }
    }
}
