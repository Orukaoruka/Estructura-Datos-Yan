/**
 * @file abb.c
 * @brief Funciones de árboles binarios de búsqueda (ABB) de productos
 *
 * Cada nodo del árbol guarda un producto y sus dos hijos. El orden lo da el
 * precio: en el subárbol izquierdo de un nodo están los productos más baratos
 * y en el derecho los más caros, por lo que no puede haber dos productos con
 * el mismo precio.
 *
 * Un árbol vacío es un puntero nulo. Por eso las funciones que pueden cambiar
 * la raíz (abb_insert y abb_delete_tree) retornan el árbol resultante y se
 * usan siempre de la forma ABB = abb_insert(P, ABB).
*/

/*
 * EN CLASE:
 *  1. Define los atributos de `struct Node` en inc/abb.h.
 *  2. Implementa cada función de este archivo: reemplaza el `;` del final de
 *     su prototipo por el cuerpo de la función `{ ... }`.
 */
#include "abb.h"

//==============================================================================
//        FUNCIONES DE INSERCIÓN
//==============================================================================

/**
 * @brief Inserta un producto en el ABB, según su precio
 *
 * Un producto más barato que el del nodo actual se inserta a la izquierda y
 * uno más caro a la derecha. El árbol pasa a ser el dueño de los strings del
 * producto, por lo que quien llama nunca debe liberarlo después de insertarlo.
 *
 * No se permiten precios repetidos: si ya existe un producto con ese precio se
 * imprime "Error" y se libera el producto entregado. Lo mismo ocurre si no hay
 * memoria para el nodo. Si el producto es inválido (name o provider en NULL,
 * es decir, un prod_create fallido) se imprime "Error" y el árbol queda
 * intacto.
 *
 * @param P Producto a insertar
 * @param T ABB donde se debe insertar el producto
 * @return SearchTree Referencia al ABB con el producto insertado
 */
SearchTree abb_insert(Product P, SearchTree T){
    if(P.name == NULL || P.provider == NULL){
        printf("Error al insertar elemento: Nombre del producto o nombre de proveedor inválidos.\n");
        return T;
    }

    if(T == NULL){ /*árbol vacío, se crea raíz*/   
        T = malloc(sizeof(struct  Node));
        if(T==NULL){
            printf("Error al crear árbol: NO se pudo asignar memoria.\n");
            prod_delete(P);
            return T;
        }
        T->Product = P;
        T->Left = NULL;
        T->Right = NULL;
        return T;
    }

    if(P.price == T->Product.price){
        printf("Error al insertar producto: Precio coincide con uno ya existente. Se libera el producto entregado por parámetros.\n");
        prod_delete(P);
        return T;
    }

    
    if(P.price < T->Product.price){// Elemento es menor que la raíz
        T->Left =  abb_insert(P, T->Left);
    }

    if(P.price > T->Product.price){// Elemento es mayor que la raíz
        T->Right =  abb_insert(P, T->Right);
    }

    return T;
}

//==============================================================================
//        FUNCIONES DE BÚSQUEDA
//==============================================================================

/**
 * @brief Busca en el ABB el producto que tiene un precio determinado
 *
 * En cada nodo se compara el precio buscado con el del nodo y se sigue por el
 * subárbol izquierdo (si es menor) o por el derecho (si es mayor), descartando
 * el otro. Se retorna el nodo que contiene el producto, no una copia.
 *
 * Si no existe un producto con ese precio, o el árbol está vacío, se imprime
 * un aviso con el precio buscado y se retorna un puntero nulo.
 *
 * @param price Precio del producto a buscar
 * @param T ABB donde se busca
 * @return Position Nodo que contiene el producto, o NULL si no se encuentra
 */
Position abb_find(float price, SearchTree T){
    if(T==NULL){
        printf("Error: El árbol no tiene un producto de precio %f.\n",price);
        return T;
    }

    if(price == abb_position_get_price(T))
        return T;
    else if(price < abb_position_get_price(T))
        return abb_find(price, T->Left);
    else
        return abb_find(price, T->Right);
}

/**
 * @brief Busca el producto más barato del ABB
 *
 * El más barato es siempre el nodo que queda más a la izquierda. Si el árbol
 * está vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T ABB donde se busca
 * @return Position Nodo con el producto más barato, o NULL si el árbol está vacío
 */
Position abb_find_min(SearchTree T){
    if(T == NULL){
        printf("Error: Árbol vacío.\n");
        return NULL;
    }
    while(T->Left != NULL)
        T = T->Left;
    return T;
}   

/**
 * @brief Busca el producto más caro del ABB
 *
 * El más caro es siempre el nodo que queda más a la derecha. Si el árbol está
 * vacío se imprime "Error" y se retorna un puntero nulo.
 *
 * @param T ABB donde se busca
 * @return Position Nodo con el producto más caro, o NULL si el árbol está vacío
 */
Position abb_find_max(SearchTree T){
    if(T == NULL){
        printf("Error: Árbol vacío.\n");
        return NULL;
    }
    while(T->Right != NULL)
        T = T->Right;
    return T;
}

//==============================================================================
//        FUNCIONES DE RECORRIDO
//==============================================================================

/**
 * @brief Imprime el ABB en inorder (izquierda, raíz, derecha)
 *
 * Los productos salen ordenados de menor a mayor precio. Se imprime una línea
 * por producto, con el formato "nombre [precio]". Si el árbol está vacío no se
 * imprime nada.
 *
 * @param T ABB a imprimir
 */
void abb_print_inorder(SearchTree T){
    if(T == NULL) return;
    abb_print_inorder(T->Left);
    printf("%s [%.2f]\n", T->Product.name, T->Product.price);
    abb_print_inorder(T->Right);
}


/**
 * @brief 
 * Se imprime en preorder el nombre y precio por producto. 
 * Si el árbol esta vacío no se imprime nada.
 * @param T ABB a imprimir
 */
void abb_print_preorder(SearchTree T){
    if(T == NULL)
        return;

    printf("%s [%.2f]\n", T->Product.name, T->Product.price); // raíz
    abb_print_preorder(T->Left); // árbol izq
    abb_print_preorder(T->Right); // árbol der

    return;
}

/**
 * @brief
 * Se imprime en postorder el nombre y precio por producto. 
 * Si el árbol esta vacío no se imprime nada.
 * 
 * @param T ABB a imprimir
 */
void abb_print_postorder(SearchTree T){
    if(T == NULL)
        return;

    abb_print_postorder(T->Left); // árbol izq
    abb_print_postorder(T->Right); // árbol der
    printf("%s [%.2f]\n", T->Product.name, T->Product.price); // raíz

    return;
}


//==============================================================================
//        FUNCIONES DE ELIMINACIÓN
//==============================================================================

/**
 * @brief Elimina todos los nodos del ABB
 *
 * Se libera la memoria de todos los productos y nodos. Los nodos se liberan
 * en postorder (primero los dos subárboles y al final la raíz), porque si se
 * liberara la raíz primero se perdería el acceso a sus hijos. Después de
 * llamarla, T deja de ser válido, por lo que se debe asignar el valor
 * retornado: ABB = abb_delete_tree(ABB).
 *
 * @param T ABB a eliminar
 * @return SearchTree Siempre NULL (el árbol vacío)
 */
SearchTree abb_delete_tree(SearchTree T){
    if(T==NULL){
        return NULL;
    }

    abb_delete_tree(T->Left);
    abb_delete_tree(T->Right);
    prod_delete(T->Product);
    free(T);
    return NULL;
}

/**
 * @brief Elimina del ABB el producto que tiene un precio determinado. Observa los siquientes
 * tres casos: Nodo hoja, nodo con un solo hijo y nodo con dos hijos.
 * Se libera la memoria del producto y del nodo. En caso que no exista un
 * producto con ese precio se imprine un aviso y el árbol queda intacto.
 * 
 * @param price Precio del producto a eliminar
 * @param T ABB del que se elimina
 * @return SearchTree ABB resultante (Puede tener otra raíz o quedar vacío)
 */
SearchTree abb_delete_price(float price, SearchTree T){
    if(T == NULL){
        printf("Error: El árbol no tiene un producto de precio %f.\n", price);
        return NULL;
    }

    if(price < T->Product.price){
        T->Left = abb_delete_price(price, T->Left);
    }

    else if(price > T->Product.price){
        T->Right = abb_delete_price(price, T->Right);
    }

    else if(T->Left != NULL && T->Right != NULL){
        Position m = abb_find_min(T->Right);
        Product copy = prod_create(m->Product.name, m->Product.price, m->Product.stock,
                                    m->Product.provider);
        if(copy.name == NULL){
            return T;
        }

        prod_delete(T->Product);
        T->Product = copy;
        T->Right = abb_delete_price(copy.price, T->Right);
    }

    else{
        Position child;

        if(T->Left != NULL)
            child = T->Left;
        else
            child = T->Right;

        prod_delete(T->Product);
        free(T);
        return child;
    }

    return T;
}


//==============================================================================
//        FUNCIONES AUXILIARES
//==============================================================================

/**
 * @brief Devuelve el precio del producto que está en una posición del ABB
 *
 * Si la posición es nula se imprime "Error" y se retorna -1.
 *
 * @param P Posición (nodo) del ABB
 * @return float Precio del producto, o -1 si la posición es nula
 */
float abb_position_get_price(Position P){
    if(P == NULL){
        printf("Error:\n");
        return -1;
    }
    return P->Product.price;
}




