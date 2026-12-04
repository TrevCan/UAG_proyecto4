#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "security.h"
#include "menu.h"

// Hash sencillo para no guardar contrasenas en texto plano
char *hash_pass(const char *pass) {
    unsigned long valor = 7;
    for (int i = 0; pass[i] != '\0'; i++) {
        int c = pass[i];
        if (c < 0) {
            c += 256;
        }
        valor = valor * 31 + (unsigned long)c;
    }

    char salida[32];
    sprintf(salida, "%lu", valor);
    return copiar_str(salida);
}

int login(Usuario *u) {
    if (u == NULL) {
        return 1;
    }

    Credenciales cred;
    cred.username = u->username;
    cred.estado_autenticacion = 0;

    printf("Contrasena: ");
    cred.password = leer_linea();

    char *hash_ingresado = hash_pass(cred.password);
    if (strcmp(hash_ingresado, u->password) == 0) {
        cred.estado_autenticacion = 1;
    }

    free(hash_ingresado);
    free(cred.password);

    if (cred.estado_autenticacion == 1) {
        return 0;
    }

    printf("Contrasena incorrecta.\n");
    return 1;
}

int es_estudiante(Usuario u) {
    return u.privilegio == 0;
}

int es_bibliotecario(Usuario u) {
    return u.privilegio == 1;
}

int es_administrador(Usuario u) {
    return u.privilegio == 2;
}
