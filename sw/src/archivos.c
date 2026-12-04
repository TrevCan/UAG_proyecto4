#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "archivos.h"
#include "security.h"

int cargar_usuarios(Usuario **usuarios, int *total_usuarios)
{
    FILE *arch = fopen(ARCHIVO_USUARIOS, "r");
    if (arch == NULL)
        return 1;

    char linea[512];
    while (fgets(linea, sizeof(linea), arch) != NULL && *total_usuarios < MAX_USUARIOS)
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        char *c1 = strtok(linea, ";");
        char *c2 = strtok(NULL, ";");
        char *c3 = strtok(NULL, ";");
        char *c4 = strtok(NULL, ";");
        char *c5 = strtok(NULL, ";");
        char *c6 = strtok(NULL, ";");

        if (!c1 || !c2 || !c3 || !c4 || !c5 || !c6)
            continue;

        Usuario *u = malloc(sizeof(Usuario));
        if (u == NULL)
            break;
        u->ID = atoi(c1);
        u->nombre = copiar_str(c2);
        u->username = copiar_str(c3);
        u->password = copiar_str(c4);
        u->privilegio = atoi(c5);
        u->num_multas = atoi(c6);
        u->itemsprestados = 0;

        usuarios[*total_usuarios] = u;
        (*total_usuarios)++;
    }
    fclose(arch);
    return 0;
}

int guardar_usuarios(Usuario **usuarios, int total_usuarios)
{
    FILE *arch = fopen(ARCHIVO_USUARIOS, "w");
    if (arch == NULL)
        return 1;

    for (int i = 0; i < total_usuarios; i++)
    {
        Usuario *u = usuarios[i];
        fprintf(arch, "%d;%s;%s;%s;%d;%d\n",
                u->ID, u->nombre, u->username, u->password, u->privilegio, u->num_multas);
    }
    fclose(arch);
    return 0;
}
// XXX: no moverle a los ';' en los archivos txt a mano porque strtok se muere :1
int cargar_catalogo(Item **catalogo, int *total_items)
{
    FILE *arch = fopen(ARCHIVO_CATALOGO, "r");
    if (arch == NULL)
        return 1;

    char linea[512];
    while (fgets(linea, sizeof(linea), arch) != NULL && *total_items < MAX_EJEMPLARES)
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        char *c1 = strtok(linea, ";");
        char *c2 = strtok(NULL, ";");
        char *c3 = strtok(NULL, ";");
        char *c4 = strtok(NULL, ";");
        char *c5 = strtok(NULL, ";");
        char *c6 = strtok(NULL, ";");
        char *c7 = strtok(NULL, ";");
        char *c8 = strtok(NULL, ";");
        char *c9 = strtok(NULL, ";");
        char *c10 = strtok(NULL, ";");
        char *c11 = strtok(NULL, ";");

        if (!c1 || !c2 || !c3 || !c4 || !c5 || !c6 ||
            !c7 || !c8 || !c9 || !c10 || !c11)
            continue;

        Item *it = malloc(sizeof(Item));
        if (it == NULL)
            break;
        it->id_item = atoi(c1);
        it->codigo_ejemplar = copiar_str(c2);
        it->id_obra = atoi(c3);
        it->num_copia = atoi(c4);
        it->titulo = copiar_str(c5);
        it->autor = copiar_str(c6);
        it->tema = copiar_str(c7);
        it->ubicacion = copiar_str(c8);
        it->tipo = atoi(c9);
        it->modalidad = atoi(c10);
        it->estado = atoi(c11);

        catalogo[*total_items] = it;
        (*total_items)++;
    }
    fclose(arch);
    return 0;
}

int guardar_catalogo(Item **catalogo, int total_items)
{
    FILE *arch = fopen(ARCHIVO_CATALOGO, "w");
    if (arch == NULL)
        return 1;

    for (int i = 0; i < total_items; i++)
    {
        Item *it = catalogo[i];
        fprintf(arch, "%d;%s;%d;%d;%s;%s;%s;%s;%d;%d;%d\n",
                it->id_item, it->codigo_ejemplar, it->id_obra, it->num_copia,
                it->titulo, it->autor, it->tema, it->ubicacion,
                it->tipo, it->modalidad, it->estado);
    }
    fclose(arch);
    return 0;
}

int cargar_prestamos(Prestamo **prestamos, int *total_prestamos)
{
    FILE *arch = fopen(ARCHIVO_PRESTAMOS, "r");
    if (arch == NULL)
        return 1;

    char linea[512];
    while (fgets(linea, sizeof(linea), arch) != NULL && *total_prestamos < MAX_PRESTAMOS)
    {
        linea[strcspn(linea, "\r\n")] = '\0';
        char *c1 = strtok(linea, ";");
        char *c2 = strtok(NULL, ";");
        char *c3 = strtok(NULL, ";");
        char *c4 = strtok(NULL, ";");
        char *c5 = strtok(NULL, ";");
        char *c6 = strtok(NULL, ";");
        char *c7 = strtok(NULL, ";");

        if (!c1 || !c2 || !c3 || !c4 || !c5 || !c6 || !c7)
            continue;

        Prestamo *p = malloc(sizeof(Prestamo));
        if (p == NULL)
            break;
        p->id_prestamo = atoi(c1);
        p->id_ejemplar = atoi(c2);
        p->id_usuario = atoi(c3);
        p->fecha_salida = copiar_str(c4);
        p->fecha_limite = copiar_str(c5);
        p->fecha_devolucion = copiar_str(c6);
        p->activo = atoi(c7);

        prestamos[*total_prestamos] = p;
        (*total_prestamos)++;
    }
    fclose(arch);
    return 0;
}
// printf("debug usuarios cargados: %d\n", *total_usuarios);
int guardar_prestamos(Prestamo **prestamos, int total_prestamos)
{
    FILE *arch = fopen(ARCHIVO_PRESTAMOS, "w");
    if (arch == NULL)
        return 1;

    for (int i = 0; i < total_prestamos; i++)
    {
        Prestamo *p = prestamos[i];
        fprintf(arch, "%d;%d;%d;%s;%s;%s;%d\n",
                p->id_prestamo, p->id_ejemplar, p->id_usuario,
                p->fecha_salida, p->fecha_limite, p->fecha_devolucion, p->activo);
    }
    fclose(arch);
    return 0;
}

Usuario *user_default(int id, const char *nom, const char *user,
                      const char *pass, int priv)
{
    Usuario *u = malloc(sizeof(Usuario));
    u->ID = id;
    u->nombre = copiar_str(nom);
    u->username = copiar_str(user);
    u->password = hash_pass(pass);
    u->privilegio = priv;
    u->num_multas = 0;
    u->itemsprestados = 0;
    return u;
}

Item *item_default(int id, const char *cod, int obra, int cop,
                   const char *tit, const char *aut, const char *tem,
                   const char *ubi, int tip, int mod, int est)
{
    Item *it = malloc(sizeof(Item));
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

// Carga los txt; si no existen, mete datos de ejemplo
// NOTE: si borras los .txt el programa vuelve a crear los datos de prueba solo
void iniciar_datos(Usuario **usuarios, int *total_usuarios,
                   Item **catalogo, int *total_items,
                   Prestamo **prestamos, int *total_prestamos)
{
    int falta_u = cargar_usuarios(usuarios, total_usuarios);
    int falta_c = cargar_catalogo(catalogo, total_items);
    int falta_p = cargar_prestamos(prestamos, total_prestamos);

    if (falta_u != 0 && *total_usuarios == 0)
    {
        usuarios[(*total_usuarios)++] = user_default(1001, "Administrador General", "admin", "admin123", 2);
        usuarios[(*total_usuarios)++] = user_default(1002, "Mario Monte", "biblio", "biblio123", 1);
        usuarios[(*total_usuarios)++] = user_default(231107, "Fulanito Hernandez", "alumno", "alumno123", 0);
        guardar_usuarios(usuarios, *total_usuarios);
    }

    if (falta_c != 0 && *total_items == 0)
    {
        catalogo[(*total_items)++] = item_default(1, "LIB-001-C1", 1, 1, "Algebra Lineal", "Fabricio Gomez", "Matematicas", "Pasillo A", 1, 1, 1);
        catalogo[(*total_items)++] = item_default(2, "LIB-001-C2", 1, 2, "Algebra Lineal", "Fabricio Gomez", "Matematicas", "Pasillo A", 1, 1, 0);
        catalogo[(*total_items)++] = item_default(3, "REV-002-C1", 2, 1, "Revista IEEE Software", "Varios Autores", "Ingenieria", "Pasillo B", 2, 1, 1);
        catalogo[(*total_items)++] = item_default(4, "TES-003-C1", 3, 1, "Tesis Redes Neuronales", "Ana Lopez", "Inteligencia Artificial", "Sala de Consulta", 3, 0, 1);
        guardar_catalogo(catalogo, *total_items);
    }

    if (falta_p != 0 && falta_c != 0 && *total_prestamos == 0)
    {
        Prestamo *p = malloc(sizeof(Prestamo));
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

    // Actualiza el conteo de prestamos activos en cada usuario
    for (int i = 0; i < *total_usuarios; i++)
    {
        usuarios[i]->itemsprestados = 0;
    }
    for (int i = 0; i < *total_prestamos; i++)
    {
        if (prestamos[i]->activo == 1)
        {
            Usuario *u = buscar_user_id(usuarios, *total_usuarios, prestamos[i]->id_usuario);
            if (u != NULL)
                u->itemsprestados++;
        }
    }
}