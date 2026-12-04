#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "users.h"
#include "security.h"
#include "menu.h"

char *copiar_str(const char *texto) {
    if (texto == NULL) {
        return NULL;
    }
    int largo = (int)strlen(texto);
    char *nueva = malloc(largo + 1);
    if (nueva != NULL) {
        strcpy(nueva, texto);
    }
    return nueva;
}

Usuario *buscar_user_id(Usuario **lista, int total, int id) {
    for (int i = 0; i < total; i++) {
        if (lista[i]->ID == id) {
            return lista[i];
        }
    }
    return NULL;
}

Usuario *buscar_user_nom(Usuario **lista, int total, const char *user) {
    for (int i = 0; i < total; i++) {
        if (strcmp(lista[i]->username, user) == 0) {
            return lista[i];
        }
    }
    return NULL;
}

Usuario *registrar_usuario(Usuario **lista, int *total) {
    if (*total >= MAX_USUARIOS) {
        printf("Ya se alcanzo el limite de usuarios.\n");
        return NULL;
    }

    Usuario *nuevo = malloc(sizeof(Usuario));
    if (nuevo == NULL) {
        printf("No se pudo asignar memoria.\n");
        return NULL;
    }

    int mayor_id = 1000;
    for (int i = 0; i < *total; i++) {
        if (lista[i]->ID > mayor_id) {
            mayor_id = lista[i]->ID;
        }
    }
    nuevo->ID = mayor_id + 1;

    printf("Nombre completo (sin numeros): ");
    nuevo->nombre = leer_string();

    while (1) {
        printf("Nombre de usuario: ");
        char *aux = leer_linea();
        if (buscar_user_nom(lista, *total, aux) != NULL) {
            printf("Ese usuario ya esta registrado, intenta con otro.\n");
            free(aux);
        } else {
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

    printf("Usuario registrado con exito. ID asignado: %d\n", nuevo->ID);
    return nuevo;
}

int eliminar_usuario(Usuario **lista, int *total, int id) {
    int indice = -1;
    for (int i = 0; i < *total; i++) {
        if (lista[i]->ID == id) {
            indice = i;
            break;
        }
    }

    if (indice == -1) {
        printf("No se encontro ningun usuario con el ID %d.\n", id);
        return 1;
    }

    if (lista[indice]->itemsprestados > 0 || lista[indice]->num_multas > 0) {
        printf("No se puede eliminar: tiene %d prestamo(s) activo(s) y %d multa(s).\n",
               lista[indice]->itemsprestados, lista[indice]->num_multas);
        return 1;
    }

    free(lista[indice]->nombre);
    free(lista[indice]->username);
    free(lista[indice]->password);
    free(lista[indice]);

    // Recorrer el arreglo para no dejar huecos
    for (int i = indice; i < *total - 1; i++) {
        lista[i] = lista[i + 1];
    }
    (*total)--;

    printf("Usuario eliminado.\n");
    return 0;
}

void ver_usuarios(Usuario **lista, int total) {
    printf("\n--- Usuarios registrados (%d) ---\n", total);
    for (int i = 0; i < total; i++) {
        Usuario *actual = lista[i];
        const char *rol = "Desconocido";
        if (actual->privilegio == 0) {
            rol = "Estudiante";
        } else if (actual->privilegio == 1) {
            rol = "Bibliotecario";
        } else if (actual->privilegio == 2) {
            rol = "Admin";
        }

        printf("ID: %d | %s (%s) | %s | Prestamos: %d | Multas: %d\n",
               actual->ID, actual->nombre, actual->username, rol,
               actual->itemsprestados, actual->num_multas);
    }
}

void limpiar_usuarios(Usuario **lista, int total) {
    for (int i = 0; i < total; i++) {
        free(lista[i]->nombre);
        free(lista[i]->username);
        free(lista[i]->password);
        free(lista[i]);
    }
}
