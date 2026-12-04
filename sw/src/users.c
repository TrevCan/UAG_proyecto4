#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "users.h"
#include "security.h"
#include "menu.h"

// Reserva memoria y copia un string
// NOTE: hecha a mano porque strdup no jala en Windows por alguna razon que desconozco y que no pienso saber
char *copiar_str(const char *texto)
{
    if (texto == NULL)
        return NULL;
    char *copia = malloc(strlen(texto) + 1);
    if (copia != NULL)
    {
        strcpy(copia, texto);
    }
    return copia;
}

Usuario *buscar_user_id(Usuario **lista, int total, int id)
{
    for (int i = 0; i < total; i++)
    {
        if (lista[i]->ID == id)
        {
            return lista[i];
        }
    }
    return NULL;
}

Usuario *buscar_user_nom(Usuario **lista, int total, const char *user)
{
    for (int i = 0; i < total; i++)
    {
        if (strcmp(lista[i]->username, user) == 0)
        {
            return lista[i];
        }
    }
    return NULL;
}

Usuario *registrar_usuario(Usuario **lista, int *total)
{
    if (*total >= MAX_USUARIOS)
    {
        printf("Ya se llego al limite de usuarios.\n");
        return NULL;
    }

    Usuario *nuevo = malloc(sizeof(Usuario));
    if (nuevo == NULL)
        return NULL;

    // Genera un ID mayor al ultimo que existe
    int ultimo_id = 1000;
    for (int i = 0; i < *total; i++)
    {
        if (lista[i]->ID > ultimo_id)
        {
            ultimo_id = lista[i]->ID;
        }
    }
    nuevo->ID = ultimo_id + 1;

    printf("Nombre completo (sin numeros): ");
    nuevo->nombre = leer_string();

    while (1)
    {
        printf("Usuario (username): ");
        char *aux = leer_linea();
        if (buscar_user_nom(lista, *total, aux) != NULL)
        {
            printf("Ese usuario ya existe, pon otro.\n");
            free(aux);
        }
        else
        {
            nuevo->username = aux;
            break;
        }
    }

    printf("Contrasena: ");
    char *pass = leer_linea();
    nuevo->password = hash_pass(pass);
    free(pass);

    printf("Rol (0 = Estudiante, 1 = Bibliotecario, 2 = Admin): ");
    nuevo->privilegio = leer_entero_rango(0, 2);
    nuevo->num_multas = 0;
    nuevo->itemsprestados = 0;

    lista[*total] = nuevo;
    (*total)++;

    printf("Usuario guardado. ID asignado: %d\n", nuevo->ID);
    return nuevo;
}

// Elimina un usuario con free() solo si no debe libros ni multas
int eliminar_usuario(Usuario **lista, int *total, int id)
{
    int pos = -1;
    for (int i = 0; i < *total; i++)
    {
        if (lista[i]->ID == id)
        {
            pos = i;
            break;
        }
    }

    if (pos == -1)
    {
        printf("No se encontro el usuario %d.\n", id);
        return 1;
    }

    if (lista[pos]->itemsprestados > 0 || lista[pos]->num_multas > 0)
    {
        printf("No se puede eliminar, tiene %d prestamo(s) y %d multa(s).\n",
               lista[pos]->itemsprestados, lista[pos]->num_multas);
        return 1;
    }

    free(lista[pos]->nombre);
    free(lista[pos]->username);
    free(lista[pos]->password);
    free(lista[pos]);

    for (int i = pos; i < *total - 1; i++)
    {
        lista[i] = lista[i + 1];
    }
    (*total)--;

    printf("Usuario eliminado.\n");
    return 0;
}

void ver_usuarios(Usuario **lista, int total)
{
    const char *roles[] = {"Estudiante", "Bibliotecario", "Admin"};
    printf("\n--- Usuarios registrados (%d) ---\n", total);
    for (int i = 0; i < total; i++)
    {
        Usuario *u = lista[i];
        const char *rol = "Desconocido";
        if (u->privilegio >= 0 && u->privilegio <= 2)
        {
            rol = roles[u->privilegio];
        }
        printf("ID: %d | %s (%s) | %s | Prestamos: %d | Multas: %d\n",
               u->ID, u->nombre, u->username, rol, u->itemsprestados, u->num_multas);
    }
}

void limpiar_usuarios(Usuario **lista, int total)
{
    for (int i = 0; i < total; i++)
    {
        free(lista[i]->nombre);
        free(lista[i]->username);
        free(lista[i]->password);
        free(lista[i]);
    }
}