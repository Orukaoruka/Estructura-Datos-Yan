/**
 * @file inventario.c
 * @brief Funciones relacionadas con la estructura Producto
 */

#include "producto.h"

/**
 * @brief Función que crea una estructura Producto
 * 
 * @param nombre Cadena de caracteres con el nombre del producto
 * @return Producto Estructura Producto
 */

Producto crear_producto(char *nombre){
    Producto producto;

    producto.nombre = (char*)malloc(strlen(nombre)+1);
    if(producto.nombre == NULL)
    {
        printf("No se puede asignar memoria para el nombre\n");
        exit(1);
    }

    strcpy(producto.nombre, nombre);

    producto.cantidad = (rand()%200)+1;
    printf("Ingrese precio para producto: ");

    if (scanf("%d", &producto.precio) != 1) {
        printf("ERROR: entrada inválida\n");
        exit(1);
    }

    if(producto.precio < 0) producto.precio = 0;
    
    producto.proveedor = (char*)malloc(6);

    if(producto.proveedor == NULL)
    {
        printf("No se puede asignar memoria para el proveedor\n");
        exit(1);
    }

    for(int i = 0; i < 6; i++)
    {
        producto.proveedor[i] = (rand()%26) + 97;
        if(i == 5)
            producto.proveedor[i] = '\0';
    }

    return producto;
} 

/**
 * @brief Función que imprime información de una estructura Producto.
 * 
 * @param p Estructura Producto
 */

void mostrar_info(Producto p){
    printf("\n----------------   Producto %s    -------------------\n",p.nombre);
    printf("Nombre: %s\n", p.nombre);
    printf("Cantidad: %d\n", p.cantidad);
    printf("Precio: %d\n", p.precio);
    printf("Proveedor: %s\n", p.proveedor);
    return;
}

/**
 * @brief Elimina la memoria designada a una estructura Producto
 * 
 * @param p Estructura Producto de la que se va a liberar memoria
 */
void liberar_memoria(Producto p){
    free(p.nombre);
    free(p.proveedor);
}

/**
 * @brief Crea un CSV a partir de un arreglo de Productos
 * 
 * @param p Estructura Producto
 */

void productos_to_csv(Producto p[]){
    int i;
    FILE* archivo;
    archivo = fopen("build/productos.csv","w");
    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo\n");
        exit(1);
    }

    fprintf(archivo, "Nombre,Cantidad,Precio,Proveedor\n");
    for(i = 0; i < NUMERO; i++)
    {
        fprintf(archivo, "%s,%d,%d,%s\n",p[i].nombre,p[i].cantidad,p[i].precio,p[i].proveedor);
    }

    fclose(archivo);
}