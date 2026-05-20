#include <stdio.h>
#include <string.h>
#include "produccion.h"


void ingresarProductos(Producto lista[], int *n) {
    int i;
    int cuantos;
    int valido;

    printf("\n  Cuantos productos desea ingresar? (maximo %d): ", MAX);

    valido = leerEntero(&cuantos);

    if (!valido || cuantos <= 0) {
        printf("  Cantidad invalida. Intente de nuevo.\n");
        return;
    }

    if (cuantos > MAX) {
        printf("  Se permite maximo %d productos. Se ajustara automaticamente.\n", MAX);
        cuantos = MAX;
    }

    *n = cuantos;

    for (i = 0; i < *n; i++) {
        printf("\n  Producto %d de %d \n", i + 1, *n);

      
        do {
            printf("  Nombre (max %d caracteres): ", MAX_NOMBRE);
            valido = leerTexto(lista[i].nombre, MAX_NOMBRE);
        } while (!valido);

   
        do {
            printf("  Cantidad demandada: ");
            valido = leerEntero(&lista[i].cantidad);
            if (valido && lista[i].cantidad <= 0) {
                printf("  La cantidad debe ser mayor que cero.\n");
                valido = 0;
            }
        } while (!valido);

        
        do {
            printf("  Tiempo por unidad (horas): ");
            valido = leerFlotante(&lista[i].tiempo);
            if (valido && lista[i].tiempo <= 0) {
                printf("  El tiempo debe ser mayor que cero.\n");
                valido = 0;
            }
        } while (!valido);

        
        do {
            printf("  Recursos por unidad: ");
            valido = leerFlotante(&lista[i].recurso);
            if (valido && lista[i].recurso <= 0) {
                printf("  El recurso debe ser mayor que cero.\n");
                valido = 0;
            }
        } while (!valido);
    }

    printf("\n  Productos registrados correctamente.\n");
}


void editarProducto(Producto lista[], int n) {
    char nombreBuscar[MAX_NOMBRE + 1];
    int posicion;
    int valido;

    if (n == 0) {
        printf("  No hay productos para editar.\n");
        return;
    }

    mostrarProductos(lista, n);

    do {
        printf("\n  Ingrese el nombre del producto a editar: ");
        valido = leerTexto(nombreBuscar, MAX_NOMBRE);
    } while (!valido);

    posicion = buscarProducto(lista, n, nombreBuscar);

    if (posicion == -1) {
        printf("  Producto \"%s\" no encontrado.\n", nombreBuscar);
        return;
    }

    printf("  Producto encontrado. Ingrese los nuevos datos:\n");

    do {
        printf("  Nuevo nombre (max %d caracteres): ", MAX_NOMBRE);
        valido = leerTexto(lista[posicion].nombre, MAX_NOMBRE);
    } while (!valido);

    do {
        printf("  Nueva cantidad: ");
        valido = leerEntero(&lista[posicion].cantidad);
        if (valido && lista[posicion].cantidad <= 0) {
            printf("  La cantidad debe ser mayor que cero.\n");
            valido = 0;
        }
    } while (!valido);

    do {
        printf("  Nuevo tiempo por unidad: ");
        valido = leerFlotante(&lista[posicion].tiempo);
        if (valido && lista[posicion].tiempo <= 0) {
            printf("  El tiempo debe ser mayor que cero.\n");
            valido = 0;
        }
    } while (!valido);

    do {
        printf("  Nuevo recurso por unidad: ");
        valido = leerFlotante(&lista[posicion].recurso);
        if (valido && lista[posicion].recurso <= 0) {
            printf("  El recurso debe ser mayor que cero.\n");
            valido = 0;
        }
    } while (!valido);

    printf("  Producto editado correctamente.\n");
}


void eliminarProducto(Producto lista[], int *n) {
    char nombreBuscar[MAX_NOMBRE + 1];
    int posicion;
    int i;
    int valido;

    if (*n == 0) {
        printf("  No hay productos para eliminar.\n");
        return;
    }

    mostrarProductos(lista, *n);

    do {
        printf("\n  Ingrese el nombre del producto a eliminar: ");
        valido = leerTexto(nombreBuscar, MAX_NOMBRE);
    } while (!valido);

    posicion = buscarProducto(lista, *n, nombreBuscar);

    if (posicion == -1) {
        printf("  Producto \"%s\" no encontrado.\n", nombreBuscar);
        return;
    }

    for (i = posicion; i < *n - 1; i++) {
        lista[i] = lista[i + 1];
    }

    (*n)--;
    printf("  Producto \"%s\" eliminado correctamente.\n", nombreBuscar);
}


void calcularProduccion(Producto lista[], int n) {
    int i;
    float tiempoTotal = 0.0;
    float recursosTotal = 0.0;
    float tiempoDisponible;
    float recursosDisponible;
    int valido;

    if (n == 0) {
        printf("  No hay productos registrados para calcular.\n");
        return;
    }

    for (i = 0; i < n; i++) {
        tiempoTotal   += lista[i].cantidad * lista[i].tiempo;
        recursosTotal += lista[i].cantidad * lista[i].recurso;
    }

    printf("\n  RESUMEN DE PRODUCCION \n");
    mostrarProductos(lista, n);
    printf("\n  Tiempo total requerido     : %.2f horas\n", tiempoTotal);
    printf("  Recursos totales requeridos: %.2f unidades\n", recursosTotal);

    do {
        printf("\n  Ingrese el tiempo disponible (horas): ");
        valido = leerFlotante(&tiempoDisponible);
        if (valido && tiempoDisponible <= 0) {
            printf("  El tiempo debe ser mayor que cero.\n");
            valido = 0;
        }
    } while (!valido);

    do {
        printf("  Ingrese los recursos disponibles: ");
        valido = leerFlotante(&recursosDisponible);
        if (valido && recursosDisponible <= 0) {
            printf("  Los recursos deben ser mayores que cero.\n");
            valido = 0;
        }
    } while (!valido);

    printf("\n  RESULTADO \n");

    if (tiempoTotal <= tiempoDisponible) {
        printf("  Tiempo   : OK (sobran %.2f horas)\n", tiempoDisponible - tiempoTotal);
    } else {
        printf("  Tiempo   : INSUFICIENTE (faltan %.2f horas)\n", tiempoTotal - tiempoDisponible);
    }

    if (recursosTotal <= recursosDisponible) {
        printf("  Recursos : OK (sobran %.2f unidades)\n", recursosDisponible - recursosTotal);
    } else {
        printf("  Recursos : INSUFICIENTE (faltan %.2f unidades)\n", recursosTotal - recursosDisponible);
    }

    if (tiempoTotal <= tiempoDisponible && recursosTotal <= recursosDisponible) {
        printf("\n  La fabrica SI puede cumplir con la demanda.\n");
    } else {
        printf("\n  La fabrica NO puede cumplir con la demanda.\n");
    }
}
