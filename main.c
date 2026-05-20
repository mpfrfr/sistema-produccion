#include <stdio.h>
#include "produccion.h"


int main(void) {

    Producto lista[MAX];


    int n = 0;

   
    int opcion;

    do {
    
        printf("  MENU DE PRODUCCION\n");
       
        printf("  1. Ingresar productos\n");
        printf("  2. Ver productos\n");
        printf("  3. Editar producto\n");
        printf("  4. Eliminar producto\n");
        printf("  5. Calcular produccion\n");
        printf("  6. Salir\n");
        printf("=============================\n");
        printf("  Elija una opcion: ");


        if (!leerEntero(&opcion)) {
            printf("  Por favor ingrese un numero del 1 al 6.\n");
            continue; 
        }

        switch (opcion) {

            case 1:
                ingresarProductos(lista, &n); 
                break;

            case 2:
                mostrarProductos(lista, n);
                break;

            case 3:
                editarProducto(lista, n);
                break;

            case 4:
                eliminarProducto(lista, &n); 
                break;

            case 5:
                calcularProduccion(lista, n);
                break;

            case 6:
                printf("\n  Programa finalizado. Hasta luego!\n");
                break;

            default:
                printf("  Opcion invalida. Elija entre 1 y 6.\n");
        }

    } while (opcion != 6);

    return 0;
}
