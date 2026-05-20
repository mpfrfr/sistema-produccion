#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "produccion.h"
#define MAX_NOMBRE    20

void limpiarBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
 

int leerTexto(char destino[], int maxChars) {
    char buffer[MAX_LINEA];
    int largo;
    int i;
 
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        printf("  Error al leer el texto.\n");
        return 0;
    }
 
    largo = (int)strlen(buffer);
 
   
    if (largo > 0 && buffer[largo - 1] != '\n') {
        limpiarBuffer();
        printf("  Texto demasiado largo. Se acepta un maximo de %d caracteres.\n", maxChars);
        return 0;
    }
 
    if (largo > 0 && buffer[largo - 1] == '\n') {
        buffer[largo - 1] = '\0';
        largo--;
    }
 
   
    if (largo == 0) {
        printf("  No puede dejar el campo vacio.\n");
        return 0;
    }

    if (largo > maxChars) {
        printf("  Texto demasiado largo. Maximo %d caracteres, usted ingreso %d.\n", maxChars, largo);
        return 0;
    }
 
   
    for (i = 0; i < largo; i++) {
        if (isdigit((unsigned char)buffer[i])) {
            printf("  Error: el nombre no puede contener numeros.\n");
            return 0;
        }
        if (!isalpha((unsigned char)buffer[i]) && !isspace((unsigned char)buffer[i])) {
            printf("  Error: el nombre solo puede contener letras y espacios.\n");
            return 0;
        }
    }
 
    /* Todo bien, copiamos al destino */
    strncpy(destino, buffer, maxChars);
    destino[maxChars] = '\0';
    return 1;
}
 
int leerEntero(int *numero) {
    char buffer[MAX_LINEA];
    int largo;
    int leidos;
    char extra;
 
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        printf("  Error al leer.\n");
        return 0;
    }
 
    largo = (int)strlen(buffer);
 
    if (largo > 0 && buffer[largo - 1] != '\n') {
        limpiarBuffer();
        printf("  Entrada demasiado larga. Ingrese un numero valido.\n");
        return 0;
    }
 
    leidos = sscanf(buffer, "%d %c", numero, &extra);
 
    if (leidos != 1) {
        printf("  Error: ingrese solo numeros enteros, sin letras ni simbolos.\n");
        return 0;
    }
 
    return 1;
}
 

int leerFlotante(float *numero) {
    char buffer[MAX_LINEA];
    int largo;
    int leidos;
    char extra;
 
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        printf("  Error al leer.\n");
        return 0;
    }
 
    largo = (int)strlen(buffer);
 
    if (largo > 0 && buffer[largo - 1] != '\n') {
        limpiarBuffer();
        printf("  Entrada demasiado larga. Ingrese un numero valido.\n");
        return 0;
    }
 
    leidos = sscanf(buffer, "%f %c", numero, &extra);
 
    if (leidos != 1) {
        printf("  Error: ingrese solo numeros. Puede usar punto decimal (ej: 3.5).\n");
        return 0;
    }
 
    return 1;
}
 

int buscarProducto(Producto lista[], int n, char nombreBuscar[]) {
    int i;
 
    for (i = 0; i < n; i++) {
        if (strcmp(lista[i].nombre, nombreBuscar) == 0) {
            return i;
        }
    }
 
    return -1;
}
 

void mostrarProductos(Producto lista[], int n) {
    int i;
 
    if (n == 0) {
        printf("  No hay productos registrados todavia.\n");
        return;
    }
 
    printf("\n  %-20s %-10s %-12s %-12s\n", "Nombre", "Cantidad", "Tiempo/u", "Recurso/u");
  
 
    for (i = 0; i < n; i++) {
        printf("  %-20s %-10d %-12.2f %-12.2f\n",
               lista[i].nombre,
               lista[i].cantidad,
               lista[i].tiempo,
               lista[i].recurso);
    }
}
 