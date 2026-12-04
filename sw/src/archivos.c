#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"
#include "security.h"

static void limpiar_salto(char *linea) {
    int n = (int)strlen(linea);
    while (n > 0 && (linea[n - 1] == '\n' || linea[n - 1] == '\r')) {
        linea[n - 1] = '\0';
        n--;
    }
}

int cargar_usuarios(Usuario **usuarios, int *total_usuarios) {
    FILE *fp = fopen(ARCHIVO_USUARIOS, "r");
    if (fp == NULL) {
        return 1;
    }

    char linea[512];
    while (fgets(linea, sizeof(linea), fp) != NULL && *total_usuarios < MAX_USUARIOS) {
        limpiar_salto(linea);

        char *campos[6];
        campos[0] = strtok(linea, ";");
        int valido = (campos[0] != NULL);
        for (int i = 1; i < 6 && valido; i++) {
            campos[i] = strtok(NULL, ";");
            if (campos[i] == NULL) {
                valido = 0;
            }
        }
        if (!valido) {
            continue;
        }

        Usuario *u = malloc(sizeof(Usuario));
        if (u == NULL) {
            break;
        }
        u->ID = atoi(campos[0]);
        u->nombre = copiar_str(campos[1]);
        u->username = copiar_str(campos[2]);
        u->password = copiar_str(campos[3]);
        u->privilegio = atoi(campos[4]);
        u->num_multas = atoi(campos[5]);
        u->itemsprestados = 0;

        usuarios[*total_usuarios] = u;
        (*total_usuarios)++;
    }

    fclose(fp);
    return 0;
}

int guardar_usuarios(Usuario **usuarios, int total_usuarios) {
    FILE *fp = fopen(ARCHIVO_USUARIOS, "w");
    if (fp == NULL) {
        return 1;
    }

    for (int i = 0; i < total_usuarios; i++) {
        fprintf(fp, "%d;%s;%s;%s;%d;%d\n",
                usuarios[i]->ID,
                usuarios[i]->nombre,
                usuarios[i]->username,
                usuarios[i]->password,
                usuarios[i]->privilegio,
                usuarios[i]->num_multas);
    }

    fclose(fp);
    return 0;
}

int cargar_catalogo(Item **catalogo, int *total_items) {
    FILE *fp = fopen(ARCHIVO_CATALOGO, "r");
    if (fp == NULL) {
        return 1;
    }

    char linea[512];
    while (fgets(linea, sizeof(linea), fp) != NULL && *total_items < MAX_EJEMPLARES) {
        limpiar_salto(linea);

        char *campos[11];
        campos[0] = strtok(linea, ";");
        int valido = (campos[0] != NULL);
        for (int i = 1; i < 11 && valido; i++) {
            campos[i] = strtok(NULL, ";");
            if (campos[i] == NULL) {
                valido = 0;
            }
        }
        if (!valido) {
            continue;
        }

        Item *nuevo = malloc(sizeof(Item));
        if (nuevo == NULL) {
            break;
        }
        nuevo->id_item = atoi(campos[0]);
        nuevo->codigo_ejemplar = copiar_str(campos[1]);
        nuevo->id_obra = atoi(campos[2]);
        nuevo->num_copia = atoi(campos[3]);
        nuevo->titulo = copiar_str(campos[4]);
        nuevo->autor = copiar_str(campos[5]);
        nuevo->tema = copiar_str(campos[6]);
        nuevo->ubicacion = copiar_str(campos[7]);
        nuevo->tipo = atoi(campos[8]);
        nuevo->modalidad = atoi(campos[9]);
        nuevo->estado = atoi(campos[10]);

        catalogo[*total_items] = nuevo;
        (*total_items)++;
    }

    fclose(fp);
    return 0;
}

int guardar_catalogo(Item **catalogo, int total_items) {
    FILE *fp = fopen(ARCHIVO_CATALOGO, "w");
    if (fp == NULL) {
        return 1;
    }

    for (int i = 0; i < total_items; i++) {
        Item *it = catalogo[i];
        fprintf(fp, "%d;%s;%d;%d;%s;%s;%s;%s;%d;%d;%d\n",
                it->id_item, it->codigo_ejemplar, it->id_obra, it->num_copia,
                it->titulo, it->autor, it->tema, it->ubicacion,
                it->tipo, it->modalidad, it->estado);
    }

    fclose(fp);
    return 0;
}

int cargar_prestamos(Prestamo **prestamos, int *total_prestamos) {
    FILE *fp = fopen(ARCHIVO_PRESTAMOS, "r");
    if (fp == NULL) {
        return 1;
    }

    char linea[512];
    while (fgets(linea, sizeof(linea), fp) != NULL && *total_prestamos < MAX_PRESTAMOS) {
        limpiar_salto(linea);

        char *campos[7];
        campos[0] = strtok(linea, ";");
        int valido = (campos[0] != NULL);
        for (int i = 1; i < 7 && valido; i++) {
            campos[i] = strtok(NULL, ";");
            if (campos[i] == NULL) {
                valido = 0;
            }
        }
        if (!valido) {
            continue;
        }

        Prestamo *p = malloc(sizeof(Prestamo));
        if (p == NULL) {
            break;
        }
        p->id_prestamo = atoi(campos[0]);
        p->id_ejemplar = atoi(campos[1]);
        p->id_usuario = atoi(campos[2]);
        p->fecha_salida = copiar_str(campos[3]);
        p->fecha_limite = copiar_str(campos[4]);
        p->fecha_devolucion = copiar_str(campos[5]);
        p->activo = atoi(campos[6]);

        prestamos[*total_prestamos] = p;
        (*total_prestamos)++;
    }

    fclose(fp);
    return 0;
}

int guardar_prestamos(Prestamo **prestamos, int total_prestamos) {
    FILE *fp = fopen(ARCHIVO_PRESTAMOS, "w");
    if (fp == NULL) {
        return 1;
    }

    for (int i = 0; i < total_prestamos; i++) {
        Prestamo *p = prestamos[i];
        fprintf(fp, "%d;%d;%d;%s;%s;%s;%d\n",
                p->id_prestamo, p->id_ejemplar, p->id_usuario,
                p->fecha_salida, p->fecha_limite, p->fecha_devolucion, p->activo);
    }

    fclose(fp);
    return 0;
}

static Usuario *crear_usuario_inicial(int id, const char *nom, const char *user,
                                      const char *pass, int priv) {
    Usuario *u = malloc(sizeof(Usuario));
    if (u == NULL) {
        return NULL;
    }
    u->ID = id;
    u->nombre = copiar_str(nom);
    u->username = copiar_str(user);
    u->password = hash_pass(pass);
    u->privilegio = priv;
    u->num_multas = 0;
    u->itemsprestados = 0;
    return u;
}

static Item *crear_item_inicial(int id, const char *cod, int obra, int cop,
                                const char *tit, const char *aut, const char *tem,
                                const char *ubi, int tip, int mod, int est) {
    Item *it = malloc(sizeof(Item));
    if (it == NULL) {
        return NULL;
    }
    it->id_item = id;
    it->codigo_ejemplar = copiar_str(cod);
    it->id_obra = obra;
    it->num_copia = cop;
    it->titulo = copiar_str(tit);
    it->autor = copiar_str(aut);
    it->tema = copiar_str(tem);
    it->ubicacion = copiar_str(ubi);
    it->tipo = tip;
    it->modalidad = mod;
    it->estado = est;
    return it;
}

// Si no existen los archivos .txt se crean datos iniciales de prueba
void iniciar_datos(Usuario **usuarios, int *total_usuarios,
                   Item **catalogo, int *total_items,
                   Prestamo **prestamos, int *total_prestamos) {
    int err_u = cargar_usuarios(usuarios, total_usuarios);
    int err_c = cargar_catalogo(catalogo, total_items);
    int err_p = cargar_prestamos(prestamos, total_prestamos);

    if (err_u != 0 && *total_usuarios == 0) {
        usuarios[(*total_usuarios)++] = crear_usuario_inicial(1001, "Admin Biblioteca", "admin", "admin123", 2);
        usuarios[(*total_usuarios)++] = crear_usuario_inicial(1002, "Mario Monte", "biblio", "biblio123", 1);
        usuarios[(*total_usuarios)++] = crear_usuario_inicial(231107, "Fulanito Hernandez", "alumno", "alumno123", 0);
        guardar_usuarios(usuarios, *total_usuarios);
    }

    if (err_c != 0 && *total_items == 0) {
        catalogo[(*total_items)++] = crear_item_inicial(1, "LIB-001-C1", 1, 1, "Algebra Lineal", "Fabricio Gomez", "Matematicas", "Pasillo A", 1, 1, 1);
        catalogo[(*total_items)++] = crear_item_inicial(2, "LIB-001-C2", 1, 2, "Algebra Lineal", "Fabricio Gomez", "Matematicas", "Pasillo A", 1, 1, 0);
        catalogo[(*total_items)++] = crear_item_inicial(3, "REV-002-C1", 2, 1, "Revista Ciencias Hoy", "Varios Autores", "Ingenieria", "Pasillo B", 2, 1, 1);
        catalogo[(*total_items)++] = crear_item_inicial(4, "TES-003-C1", 3, 1, "Tesis Sistemas Embebidos", "Carlos Mendoza", "Electronica", "Sala de Consulta", 3, 0, 1);
        guardar_catalogo(catalogo, *total_items);
    }

    if (err_p != 0 && err_c != 0 && *total_prestamos == 0) {
        Prestamo *p = malloc(sizeof(Prestamo));
        if (p != NULL) {
            p->id_prestamo = 101;
            p->id_ejemplar = 2;
            p->id_usuario = 231107;
            p->fecha_salida = copiar_str("2026-10-01");
            p->fecha_limite = copiar_str("2026-10-08");
            p->fecha_devolucion = copiar_str("PENDIENTE");
            p->activo = 1;
            prestamos[(*total_prestamos)++] = p;
            guardar_prestamos(prestamos, *total_prestamos);
        }
    }

    for (int i = 0; i < *total_usuarios; i++) {
        usuarios[i]->itemsprestados = 0;
    }
    for (int i = 0; i < *total_prestamos; i++) {
        if (prestamos[i]->activo == 1) {
            Usuario *u = buscar_user_id(usuarios, *total_usuarios, prestamos[i]->id_usuario);
            if (u != NULL) {
                u->itemsprestados++;
            }
        }
    }
}
