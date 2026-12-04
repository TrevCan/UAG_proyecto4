#ifndef USERS_H
#define USERS_H

#include <stdio.h>

#define MAX_USUARIOS 50

typedef struct Usuario
{

    int ID;
    char *nombre;
    char *username;
    char *password; // Guardada con hash
    int privilegio; // 0 = Estudiante, 1 = Bibliotecario, 2 = Admin
    int num_multas;
    int itemsprestados;
} Usuario;

typedef Usuario NewUser;

char *copiar_str(const char *texto);
Usuario *registrar_usuario(Usuario **lista, int *total);
int eliminar_usuario(Usuario **lista, int *total, int id);
Usuario *buscar_user_id(Usuario **lista, int total, int id);
Usuario *buscar_user_nom(Usuario **lista, int total, const char *user);
void ver_usuarios(Usuario **lista, int total);
void limpiar_usuarios(Usuario **lista, int total);

#endif