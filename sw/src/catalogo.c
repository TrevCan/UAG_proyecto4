#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "inventory.h"
#include "menu.h"

const char *tipo_a_texto(int tipo) {
    if (tipo == 1) return "Libro";
    if (tipo == 2) return "Revista";
    if (tipo == 3) return "Tesis";
    return "Otro";
}

static void pasar_a_minusculas(const char *origen, char *destino, int max_len) {
    int i = 0;
    while (origen[i] != '\0' && i < max_len - 1) {
        char c = origen[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c + ('a' - 'A'));
        }
        destino[i] = c;
        i++;
    }
    destino[i] = '\0';
}

static int contiene_texto(const char *texto, const char *buscar) {
    char base[LON_TEXTO];
    char sub[LON_TEXTO];

    pasar_a_minusculas(texto, base, LON_TEXTO);
    pasar_a_minusculas(buscar, sub, LON_TEXTO);

    if (sub[0] == '\0') {
        return 0;
    }
    return strstr(base, sub) != NULL;
}

void imprimir_item(Item *it) {
    const char *mod = (it->modalidad == 1) ? "Domicilio" : "Solo en sala";
    const char *est = (it->estado == 1) ? "Disponible" : "Prestado";

    printf("[%d | %s] %s - %s | Tema: %s | %s (%s) | %s | %s\n",
           it->id_item, it->codigo_ejemplar, it->titulo, it->autor,
           it->tema, tipo_a_texto(it->tipo), mod, est, it->ubicacion);
}

void ver_catalogo(Item **catalogo, int total) {
    if (total == 0) {
        printf("\nEl catalogo esta vacio.\n");
        return;
    }
    printf("\n--- Catalogo (%d ejemplares) ---\n", total);
    for (int i = 0; i < total; i++) {
        imprimir_item(catalogo[i]);
    }
}

Item *buscar_item_id(Item **catalogo, int total, int id) {
    for (int i = 0; i < total; i++) {
        if (catalogo[i]->id_item == id) {
            return catalogo[i];
        }
    }
    return NULL;
}

void nuevo_material(Item **catalogo, int *total) {
    printf("Titulo: ");
    char *titulo = leer_linea();
    printf("Autor (sin numeros): ");
    char *autor = leer_string();
    printf("Tema: ");
    char *tema = leer_linea();
    printf("Ubicacion (ej. Pasillo A): ");
    char *ubicacion = leer_linea();

    printf("Tipo (1 = Libro, 2 = Revista, 3 = Tesis): ");
    int tipo = leer_entero_rango(1, 3);
    printf("Cantidad de copias fisicas (1-50): ");
    int copias = leer_entero_rango(1, 50);

    if (*total + copias > MAX_EJEMPLARES) {
        printf("No hay espacio suficiente en el catalogo.\n");
        free(titulo);
        free(autor);
        free(tema);
        free(ubicacion);
        return;
    }

    int max_id = 0;
    int max_obra = 0;
    for (int i = 0; i < *total; i++) {
        if (catalogo[i]->id_item > max_id) {
            max_id = catalogo[i]->id_item;
        }
        if (catalogo[i]->id_obra > max_obra) {
            max_obra = catalogo[i]->id_obra;
        }
    }

    int id_obra = max_obra + 1;
    const char *prefijo = "LIB";
    if (tipo == 2) {
        prefijo = "REV";
    } else if (tipo == 3) {
        prefijo = "TES";
    }

    // Las tesis solo se consultan en sala
    int modalidad = (tipo == 3) ? 0 : 1;

    printf("\nEjemplares registrados:\n");
    for (int c = 1; c <= copias; c++) {
        Item *nuevo = malloc(sizeof(Item));
        if (nuevo == NULL) {
            break;
        }

        char codigo[64];
        snprintf(codigo, sizeof(codigo), "%s-%03d-C%d", prefijo, id_obra, c);

        max_id++;
        nuevo->id_item = max_id;
        nuevo->codigo_ejemplar = copiar_str(codigo);
        nuevo->id_obra = id_obra;
        nuevo->num_copia = c;
        nuevo->titulo = copiar_str(titulo);
        nuevo->autor = copiar_str(autor);
        nuevo->tema = copiar_str(tema);
        nuevo->ubicacion = copiar_str(ubicacion);
        nuevo->tipo = tipo;
        nuevo->modalidad = modalidad;
        nuevo->estado = 1;

        catalogo[*total] = nuevo;
        (*total)++;
        printf("  ID: %d -> %s\n", nuevo->id_item, nuevo->codigo_ejemplar);
    }

    free(titulo);
    free(autor);
    free(tema);
    free(ubicacion);
}

// campo: 1 = titulo, 2 = autor, 3 = clasificacion, 4 = tema
static Item **buscar_por_campo(const char *texto, Item **catalogo, int total, int campo) {
    Item **encontrados = malloc(sizeof(Item *) * (total + 1));
    if (encontrados == NULL) {
        return NULL;
    }

    int cont = 0;
    for (int i = 0; i < total; i++) {
        const char *valor = "";
        if (campo == 1) {
            valor = catalogo[i]->titulo;
        } else if (campo == 2) {
            valor = catalogo[i]->autor;
        } else if (campo == 3) {
            valor = tipo_a_texto(catalogo[i]->tipo);
        } else if (campo == 4) {
            valor = catalogo[i]->tema;
        }

        if (contiene_texto(valor, texto)) {
            encontrados[cont] = catalogo[i];
            cont++;
        }
    }

    if (cont == 0) {
        free(encontrados);
        return NULL;
    }
    encontrados[cont] = NULL;
    return encontrados;
}

Item **busqueda_titulo(const char *texto, Item **catalogo, int total) {
    return buscar_por_campo(texto, catalogo, total, 1);
}

Item **busqueda_autor(const char *texto, Item **catalogo, int total) {
    return buscar_por_campo(texto, catalogo, total, 2);
}

Item **busqueda_clasificacion(const char *texto, Item **catalogo, int total) {
    return buscar_por_campo(texto, catalogo, total, 3);
}

Item **busqueda_tema(const char *texto, Item **catalogo, int total) {
    return buscar_por_campo(texto, catalogo, total, 4);
}

void limpiar_catalogo(Item **catalogo, int total) {
    for (int i = 0; i < total; i++) {
        free(catalogo[i]->codigo_ejemplar);
        free(catalogo[i]->titulo);
        free(catalogo[i]->autor);
        free(catalogo[i]->tema);
        free(catalogo[i]->ubicacion);
        free(catalogo[i]);
    }
}
