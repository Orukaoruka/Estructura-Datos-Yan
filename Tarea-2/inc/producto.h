/**
 * @file header.h
 * @brief Archivo de cabecera para la estructura Producto
 */

#ifndef PRODUCTO
#define PRODUCTO 
#define NUMERO 4 /** < Cantidad de tipos de Productos */
#include<stdio.h>
#include<string.h>
#include<time.h>
#include<stdlib.h>

/**
 * @brief Estructura que define un producto
 */

typedef struct _Producto
{
    char *nombre; /**< Nombre del producto */
    int cantidad; /**< Cantidad de producto (stock) */
    char *proveedor; /**< Nombre del proveedor del producto */
    int precio; /**< Precio del producto*/
}Producto;


Producto crear_producto(char *nombre);
void mostrar_info(Producto p);
void liberar_memoria(Producto p);
void productos_to_csv(Producto p[]);




#endif