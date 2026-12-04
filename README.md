# sistema-bibliotecario

Sistema bibliotecario en consola hecho en C para la materia de Ingeniería de Software
Permite iniciar sesión según el rol (estudiante, bibliotecario o administrador), consultar y buscar materiales en el catálogo, registrar préstamos y devoluciones con código único por copia, y ver reportes de préstamos vencidos. Los datos se guardan en archivos `.txt`.

## Cómo compilar y ejecutar

Entrar a la carpeta `sw` y compilar con:

```bash
gcc -Iinclude src/*.c -o biblioteca
```

Para ejecutarlo:
- Windows: `.\biblioteca.exe`

Al abrirlo por primera vez se crean solos `usuarios.txt`, `catalogo.txt` y `prestamos.txt` con datos de ejemplo.

## Integrantes

- Héctor Alejandro Canizales Peña
- José Manuel Mercado Díaz
- Fausto Vázquez Peñaflor