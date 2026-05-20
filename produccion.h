#ifndef PRODUCCION_H
#define PRODUCCION_H


#define MAX 5


#define MAX_NOMBRE    20   
#define MAX_LINEA    100   


typedef struct {
    char nombre[50];
    int cantidad;
    float tiempo;
    float recurso;
} Producto;

void ingresarProductos(Producto lista[], int *n);
int buscarProducto(Producto lista[], int n, char nombreBuscar[]);
void editarProducto(Producto lista[], int n);
void eliminarProducto(Producto lista[], int *n);
void calcularProduccion(Producto lista[], int n);
void mostrarProductos(Producto lista[], int n);
void limpiarBuffer(void);
int leerEntero(int *numero);
int leerFlotante(float *numero);
int leerTexto(char destino[], int maxChars);

#endif
