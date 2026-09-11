/**
 * @file main.c
 */

#include "producto.h"

int main()
{
    int i;
    Producto productos[NUMERO];
    srand(time(NULL));

    productos[0] = crear_producto("Leche");
    productos[1] = crear_producto("Tele");
    productos[2] = crear_producto("Botella de agua");
    productos[3] = crear_producto("Desodorante");

    for(i = 0; i < NUMERO; i++) mostrar_info(productos[i]);

    printf("\n");

    productos_to_csv(productos);
    printf("Archivo guardado en .../build\n");

    for(i = 0; i < NUMERO; i++) liberar_memoria(productos[i]);

    return 0;
}