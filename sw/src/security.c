#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "security.h"
#include "menu.h"

// Convierte la contrasena a un numero hash para no guardarla tal cual
// NOTE: algoritmo djb2, lo saque de internet para no guardar contras en texto plano
char *hash_pass(const char *pass)
{
    unsigned long h = 5381;
    int i = 0;
    while (pass[i] != '\0')
    {
        h = ((h << 5) + h) + (unsigned char)pass[i];
        i++;
    }
    char temp[32];
    sprintf(temp, "%lu", h);
    return copiar_str(temp);
}

// Regresa 0 si entra bien, 1 si fallo
int login(Usuario *u)
{
    if (u == NULL)
        return 1;

    Credenciales c;
    c.username = u->username;
    c.estado_autenticacion = 0;
    // TODO(Fausto): ocultar la contrasena con asteriscos al escribir (si sobra tiempo)
    printf("Contrasena: ");
    c.password = leer_linea();

    char *pass_hash = hash_pass(c.password);
    if (strcmp(pass_hash, u->password) == 0)
    {
        c.estado_autenticacion = 1;
    }

    free(pass_hash);
    free(c.password);

    if (c.estado_autenticacion == 1)
    {
        return 0;
    }

    printf("Datos incorrectos.\n");
    return 1;
}

int es_estudiante(Usuario u)
{
    if (u.privilegio == 0)
        return 1;
    return 0;
}

int es_bibliotecario(Usuario u)
{
    if (u.privilegio == 1)
        return 1;
    return 0;
}

int es_administrador(Usuario u)
{
    if (u.privilegio == 2)
        return 1;
    return 0;
}