#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "inventory.h"
#include "menu.h"

const char *tipo_a_texto(int tipo)
{
    if (tipo == 1)
        return "Libro";
    if (tipo == 2)
        return "Revista";
    if (tipo == 3)
        return "Tesis";
    return "Otro";
}

// Revisa si "sub" esta dentro de "cadena" sin importar mayusculas usando strncmp
// FIXME: con acentos o la ñ puede fallar la busqueda, mejor escribir sin acentos
// NOTE(Fausto): Que era strncmp? Nunca recuerdo
int contiene_texto(const char *cadena, const char *sub)
{
    char a[LON_TEXTO], b[LON_TEXTO];
    int len_a = (int)strlen(cadena);
    int len_b = (int)strlen(sub);

    if (len_b == 0 || len_b > len_a)
        return 0;
    if (len_a >= LON_TEXTO)
        len_a = LON_TEXTO - 1;
    if (len_b >= LON_TEXTO)
        len_b = LON_TEXTO - 1;

    for (int i = 0; i < len_a; i++)
        a[i] = (char)tolower((unsigned char)cadena[i]);
    a[len_a] = '\0';
    for (int i = 0; i < len_b; i++)
        b[i] = (char)tolower((unsigned char)sub[i]);
    b[len_b] = '\0';

    for (int i = 0; i <= len_a - len_b; i++)
    {
        if (strncmp(a + i, b, len_b) == 0)
            return 1;
    }
    return 0;
}

void imprimir_item(Item *it)
{
    const char *mod = "Solo en sala";
    const char *est = "Prestado";
    if (it->modalidad == 1)
        mod = "Domicilio";
    if (it->estado == 1)
        est = "Disponible";

    printf("[%d | %s] %s - %s | Tema: %s | %s (%s) | %s | %s\n",
           it->id_item, it->codigo_ejemplar, it->titulo, it->autor,
           it->tema, tipo_a_texto(it->tipo), mod, est, it->ubicacion);
}

void ver_catalogo(Item **catalogo, int total)
{
    if (total == 0)
    {
        printf("\nNo hay materiales en el catalogo.\n");
        return;
    }
    printf("\n--- Catalogo (%d ejemplares) ---\n", total);
    for (int i = 0; i < total; i++)
    {
        imprimir_item(catalogo[i]);
    }
}

Item *buscar_item_id(Item **catalogo, int total, int id)
{
    for (int i = 0; i < total; i++)
    {
        if (catalogo[i]->id_item == id)
        {
            return catalogo[i];
        }
    }
    return NULL;
}

// Agrega varias copias fisicas y le da codigo unico a cada una
void nuevo_material(Item **catalogo, int *total)
{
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
    printf("Cuantas copias fisicas son (1-50): ");
    int copias = leer_entero_rango(1, 50);

    if (*total + copias > MAX_EJEMPLARES)
    {
        printf("No caben mas ejemplares en el catalogo.\n");
        free(titulo);
        free(autor);
        free(tema);
        free(ubicacion);
        return;
    }

    int max_id = 0;
    int max_obra = 0;
    for (int i = 0; i < *total; i++)
    {
        if (catalogo[i]->id_item > max_id)
            max_id = catalogo[i]->id_item;
        if (catalogo[i]->id_obra > max_obra)
            max_obra = catalogo[i]->id_obra;
    }

    int id_obra = max_obra + 1;
    const char *pref = "LIB";
    if (tipo == 2)
        pref = "REV";
    if (tipo == 3)
        pref = "TES";

    // Tesis solo se consultan en sala
    int modalidad = 1;
    if (tipo == 3)
        modalidad = 0;

    printf("\nCopias agregadas:\n");
    for (int c = 1; c <= copias; c++)
    {
        Item *it = malloc(sizeof(Item));
        if (it == NULL)
            break;

        char codigo[32];
        snprintf(codigo, sizeof(codigo), "%s-%03d-C%d", pref, id_obra, c);

        max_id++;
        it->id_item = max_id;
        it->codigo_ejemplar = copiar_str(codigo);
        it->id_obra = id_obra;
        it->num_copia = c;
        it->titulo = copiar_str(titulo);
        it->autor = copiar_str(autor);
        it->tema = copiar_str(tema);
        it->ubicacion = copiar_str(ubicacion);
        it->tipo = tipo;
        it->modalidad = modalidad;
        it->estado = 1;

        catalogo[*total] = it;
        (*total)++;
        printf("  ID: %d -> %s\n", it->id_item, it->codigo_ejemplar);
    }

    free(titulo);
    free(autor);
    free(tema);
    free(ubicacion);
}
// XXX: estas 4 busquedas son casi copy-paste, se podrian juntar en una pero ya jala asi que x
Item **busqueda_titulo(const char *texto, Item **catalogo, int total)
{
    Item **res = malloc(sizeof(Item *) * (total + 1));
    if (res == NULL)
        return NULL;

    int k = 0;
    for (int i = 0; i < total; i++)
    {
        if (contiene_texto(catalogo[i]->titulo, texto))
        {
            res[k] = catalogo[i];
            k++;
        }
    }

    if (k == 0)
    {
        free(res);
        return NULL;
    }
    res[k] = NULL;
    return res;
}

Item **busqueda_autor(const char *texto, Item **catalogo, int total)
{
    Item **res = malloc(sizeof(Item *) * (total + 1));
    if (res == NULL)
        return NULL;

    int k = 0;
    for (int i = 0; i < total; i++)
    {
        if (contiene_texto(catalogo[i]->autor, texto))
        {
            res[k] = catalogo[i];
            k++;
        }
    }

    if (k == 0)
    {
        free(res);
        return NULL;
    }
    res[k] = NULL;
    return res;
}

Item **busqueda_clasificacion(const char *texto, Item **catalogo, int total)
{
    Item **res = malloc(sizeof(Item *) * (total + 1));
    if (res == NULL)
        return NULL;

    int k = 0;
    for (int i = 0; i < total; i++)
    {
        if (contiene_texto(tipo_a_texto(catalogo[i]->tipo), texto))
        {
            res[k] = catalogo[i];
            k++;
        }
    }

    if (k == 0)
    {
        free(res);
        return NULL;
    }
    res[k] = NULL;
    return res;
}

Item **busqueda_tema(const char *texto, Item **catalogo, int total)
{
    Item **res = malloc(sizeof(Item *) * (total + 1));
    if (res == NULL)
        return NULL;

    int k = 0;
    for (int i = 0; i < total; i++)
    {
        if (contiene_texto(catalogo[i]->tema, texto))
        {
            res[k] = catalogo[i];
            k++;
        }
    }

    if (k == 0)
    {
        free(res);
        return NULL;
    }
    res[k] = NULL;
    return res;
}

void limpiar_catalogo(Item **catalogo, int total)
{
    for (int i = 0; i < total; i++)
    {
        free(catalogo[i]->codigo_ejemplar);
        free(catalogo[i]->titulo);
        free(catalogo[i]->autor);
        free(catalogo[i]->tema);
        free(catalogo[i]->ubicacion);
        free(catalogo[i]);
    }
}