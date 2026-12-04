#ifndef SECURITY_H
#define SECURITY_H

#include "users.h"

typedef struct Credenciales {
    char *username;
    char *password;
    int estado_autenticacion; // 0 = error, 1 = acceso permitido
} Credenciales;

char *hash_pass(const char *pass);
int login(Usuario *u);
int es_estudiante(Usuario u);
int es_bibliotecario(Usuario u);
int es_administrador(Usuario u);

#endif
