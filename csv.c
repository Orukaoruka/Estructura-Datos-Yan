#include <stdio.h>  /* <-- Para usar printf, fopen, fprintf y fclose */

int main(void)
{
	char *frutas[] = {"Manzana", "Platano", "Pera", "Uva", "Naranja"};
	int cantidades[] = {12, 7, 20, 15, 9};
	int n = 5;
    FILE *f = fopen("frutas.csv","w");

	//Manejo de errores
    if(f == NULL)
    {
        printf("archivo no existe o no se puede abrir");
        return 1;
    }
    
	printf("Frutas y cantidades:\n");
	for (int i = 0; i < n; i++)
	{
		printf("%s: %d\n", frutas[i], cantidades[i]);
	}

	fprintf(f,"fruta,cantidad\n");
	for(int i = 0; i < n; i++){
		fprintf(f,"%s,%d\n",frutas[i],cantidades[i]);
	}

    fclose(f);
	return 0;
}
