/**
 * @file inventory.c
 * @brief Funciones relacionadas con inventarios de productos
*/
#include "inventory.h"


//==============================================================================
//        FUNCIONES RELACIONADAS CON LOS PRODUCTOS DEL INVENTARIO
//==============================================================================
/**
 * @brief Inserta un producto en el inventario, justo después de una posición
 *
 * El inventario pasa a ser el dueño de los strings del producto. Si la
 * inserción falla (producto inválido, es decir, con name o provider en NULL,
 * o falta de memoria) se imprime "Error", el inventario queda intacto y el
 * producto sigue siendo responsabilidad de quien llama. La posición puede ser
 * la cabecera.
 * 
 * @param P Producto a insertar.
 * @param I Inventario donde se inserta.
 * @param Position Elemento después del cual se inserta el producto.
 * @return El inventario I.
 */
Inventory inv_insert(Product P, Inventory I, InventoryElement Position){
    
    if(P.name == NULL || P.provider == NULL || Position == NULL){
        printf("Error: Inserción fallida (nombre producto, nombre proveedor o posicion en NULL)\n");
        return I;
    }

    InventoryElement aux = malloc(sizeof(struct Node));
    if(aux == NULL){
        printf("Error: No hay suficiente memoria\n");
        return I;
    }

    aux->product = P;
    aux->next = Position->next;
    aux->prev = Position;
    Position->next = aux;
    aux->next->prev = aux;

    return I;
}

/**
 * @brief Inserta un producto al principio del inventario
 *
 * Equivale a insertar justo después de la cabecera. Aplican las mismas
 * condiciones de error que inv_insert.
 *  
 * @param P Producto a insertar.
 * @param I Inventario donde se inserta.
 * @return El inventario I.
 */
Inventory inv_insert_first(Product P, Inventory I){
    /*No hay validaciones, porque utilizando la función inv_insert estas se hacen allí
    Como se ocupa el inv_insert se toma en cuenta que inserta después de una posicion, por
    eso se utiliza inv_header() y no inv_first()*/
    inv_insert(P, I, inv_header(I));
    return I;
}

/**
 * @brief Inserta un producto al final del inventario
 *
 * Equivale a insertar justo después del último elemento. Aplican las mismas
 * condiciones de error que inv_insert.
 * 
 * @param P Producto a insertar.
 * @param I Inventario donde se inserta.
 * @return El inventario I.
 */
Inventory inv_insert_last(Product P, Inventory I){
     /*No hay validaciones, porque utilizando la función inv_insert estas se hacen allí*/
    
    inv_insert(P, I, inv_last(I));
    return I;
}

/**
 * @brief Elimina del inventario el producto que se encuentra en una posición
 *
 * Se libera la memoria del producto y del nodo. La cabecera del inventario no
 * contiene un producto real, por lo que no se puede eliminar con esta
 * función: se imprime "Error" y no se hace nada.
 * 
 * @param Position Elemento a eliminar (no puede ser la cabecera ni NULL).
 * @param I Inventario del que se elimina.
 * @return El inventario I
 */
Inventory inv_delete(InventoryElement Position, Inventory I){
    if(Position == I || Position == NULL){
        printf("Error: No se puede eliminar la cabecera del inventario\n");
        return I;
    }

    Position->prev->next = Position->next; /**/
    Position->next->prev = Position->prev;
    prod_delete(Position->product);
    free(Position);


    return I;
}

/**
 * @brief Retorna el producto que se encuentra en la posición indicada
 *
 * Se retorna un puntero al producto que está dentro del nodo, no una copia.
 * La cabecera del inventario no contiene un producto real, por lo que no se
 * puede consultar: se imprime "Error" y se retorna un puntero nulo.
 * 
 * @param Position Elemento cuyo producto se consulta.
 * @param I Inventario al que pertenece el elemento.
 * @return Puntero al producto dentro del nodo, o NULL si Position es la
 * cabecera o NULL.
 */
Product* inv_retrieve(InventoryElement Position, Inventory I){

    if(Position == inv_header(I) || Position == NULL){
        printf("Error: No se puede consultar la cabecera del inventario\n");
        return NULL;
    }

    return &Position->product;
}

//==============================================================================
//        FUNCIONES RELACIONADAS CON LOS ÍNDICES DEL INVENTARIO
//==============================================================================
/**
 * @brief Devuelve la cabecera del inventario
 * 
 * @param I Inventario.
 * @return La cabecera del inventario.
 */
InventoryElement inv_header(Inventory I){
   return I;
}

/**
 * @brief Devuelve el primer elemento del inventario
 *
 * Si el inventario está vacío se retorna la cabecera.
 * 
 * @param I Inventario.
 * @return El primer elemento.
 */
InventoryElement inv_first(Inventory I){
    return inv_forward(I);
}

/**
 * @brief Devuelve el último elemento del inventario
 *
 * Si el inventario está vacío se retorna la cabecera.
 * 
 * @param I Inventario.
 * @return El último elemento.
 */
InventoryElement inv_last(Inventory I){
    return inv_backward(I);
}

/**
 * @brief Devuelve el elemento siguiente del inventario
 * 
 * @param Position Elemento de referencia.
 * @return El elemento que precede a Position
 */
InventoryElement inv_forward(InventoryElement Position){
 return Position->next;
}

/**
 * @brief Devuelve el elemento anterior del inventario
 */
InventoryElement inv_backward(InventoryElement Position){
    return Position->prev;
}

//==============================================================================
//        FUNCIONES RELACIONADAS CON LA TOTALIDAD DEL INVENTARIO
//==============================================================================

/**
 * @brief Elimina todos los elementos del inventario, incluida su cabecera
 *
 * Se libera toda la memoria del inventario. Después de llamarla, I deja de
 * ser válido.
 * 
 * @param I Inventario a destruir. Si es NULL no se hace nada.
 */
void inv_destroy(Inventory I){
    if (I == NULL)
        return;

    InventoryElement i = inv_first(I);
    while(i != I){/*Mientras el nodo ha eliminar no sea el encabezado*/    
        InventoryElement aux = inv_forward(i);
        prod_delete(i->product);
        free(i);
        i = aux;
    } 

    free(I);

    return;
}


/**
 * @brief Crea un inventario vacío o vacía uno ya existente
 *
 * Si no hay memoria disponible se imprime "Error" y se retorna un puntero
 * nulo.
 *
 * @warning Si I no es NULL, el inventario se destruye (se libera I y todos sus
 * elementos) y se crea uno nuevo. Cualquier otra referencia al inventario
 * anterior queda inválida, por lo que se debe usar siempre el valor retornado.
 * Si I no está inicializado (ni es NULL ni apunta a un inventario válido) el
 * comportamiento es indefinido.
 * 
 * @param I Inventario a vaciar, o NULL para crear uno nuevo.
 * @return El nuevo inventario vacío, o NULL si no hay
 * memoria disponible.
 */
Inventory inv_make_empty(Inventory I){
    if(I != NULL){
        inv_destroy(I);
    }

    I = malloc(sizeof(struct Node));
    if(I == NULL){
        printf("Error: No hay memoria suficiente\n");
        return NULL;
    }

    I->next = I;
    I->prev = I;
    I->product.stock = -1;

    return I;
}

//==============================================================================
//        FUNCIONES DE COMPROBACIÓN DE ESTADO
//==============================================================================

/**
 * @brief Devuelve el estado del inventario
 *
 * Retorna 1 si el inventario está vacío y 0 en caso contrario. Un inventario
 * NULL se considera vacío.
 * 
 * @param I Inventario a comprobar.
 * @return 1 si el inventario está vacío (o es NULL), 0 en caso contrario.
 */
int inv_is_empty(Inventory I){
    if(I == NULL || inv_first(I) == I)
        return 1;
    return 0;
}

/**
 * @brief Devuelve si el elemento indicado es el último del inventario
 *
 * Retorna 1 si el elemento es el último y 0 en caso contrario. Si el
 * inventario es NULL retorna 0.
 * 
 * @param Position Elemento a comprobar.
 * @param I Inventario al que pertenece el elemento.
 * @return 1 si Position es el último elemento de I, 0 en caso contrario.
 */
int inv_is_last(InventoryElement Position, Inventory I){
    if(I == NULL || Position == I || inv_last(I) != Position)
        return 0;
    return 1;
}

//==============================================================================
//        FUNCIONES DE BUSQUEDA
//==============================================================================

/**
 * @brief Busca un producto por su nombre en el inventario
 *
 * La búsqueda revisa ambos extremos del inventario al mismo tiempo: un
 * puntero avanza desde el primer elemento y otro retrocede desde el último,
 * hasta que se encuentra el producto o los punteros se encuentran o se cruzan.
 * Cada vuelta en la que se compara el elemento de cada extremo cuenta como una
 * iteración. Si en una misma iteración coinciden ambos extremos, se prefiere
 * el puntero de avance.
 *
 * Con una cantidad impar de elementos los punteros terminan sobre el elemento
 * central, que también se debe comparar (contando una iteración más). Un
 * inventario vacío no contiene ningún producto.
 *
 * Retorna un puntero al producto encontrado (no una copia) o un puntero nulo
 * si no se encuentra. Cuando se encuentra, se imprime en cuántas iteraciones
 * se encontró y qué puntero lo encontró (el de avance, el de retroceso, o
 * ambos si estaban sobre el elemento central). Cuando no se encuentra, se
 * imprime un aviso indicando el nombre buscado.
 * 
 * @param name Nombre del producto a buscar.
 * @param I Inventario donde se busca.
 * @return Puntero al producto encontrado dentro del inventario, o NULL si no
 * se encuentra (o si name es NULL).
 */
Product* inv_find_by_name(char* name, Inventory I){
    if(name == NULL){
        printf("Nombre vacío\n");
        return NULL;
    }

     if(I == NULL){
        printf("No se ha encontrado el producto '%s'\n", name);
        return NULL;
    }

    InventoryElement front = inv_first(I);
    InventoryElement back = inv_last(I);
    int cont = 0;

    while(front != I){ 
        cont++;

        if(front == back){ /*Elemento central */
            if(strcmp(front->product.name, name) == 0){
                printf("El producto fue encontrado en %d iteraciones (Punteros en elemento central)\n", cont);
                return &back->product;
            }
            break;
        }
        
        if(strcmp(front->product.name, name) == 0){
            printf("El producto fue encontrado en %d iteraciones (Puntero avanzar)\n", cont);
            return &front->product;
        }

        if(strcmp(back->product.name, name) == 0){
            printf("El producto fue encontrado en %d iteraciones (Puntero retroceso)\n", cont);
            return &back->product;
        }
        
        if(inv_forward(front) == back){/*Si los punteros ya cubrieron las posiciones posibles*/
            printf("No se ha encontrado el producto '%s' \n", name);
            break;
        }

        front = inv_forward(front);
        back = inv_backward(back);
    }
    
    return NULL;/*Solo llega hasta aquí si no encuentra el nombre del producto*/
}