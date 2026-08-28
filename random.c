#include<stdio.h>
#include<time.h>
#include<stdlib.h>


float nota_rand(int n);

int main(int argc, char *argv[])
{
	int n = -1, i;
	float sum = 0.0;

	srand(time(NULL));

	// Ingreso de notas
	if (argc == 2)
	{
		//Convertir lo del arreglo a entero
		if(atoi(argv[1]) >= 0)
			n = atoi(argv[1]);
		else
		{
			printf("Parámetro inválido");
			return -1;
		}
	}

	else
	{
		printf("Parámetro inválido");
		return -1;		
	}
	 
	float notas[n];

	printf("\nSe recibio el numero %d por consola\n", n);
	printf("\nNotas: \n");

	// Generar notas y sumarlas

	printf("Notas obtenidas (%d): [",n);
	for(i = 0; i <= n; i++)
	{
		/* Generamos numero entre 1.0 y 7.0
		además se divide por 10.0 para que el resultado sea float
		*/
		notas[i] = (rand()%61 + 10) / 10.0; 

		sum += notas[i];
		printf(" %.1f,",notas[i]);
	}
	printf("]");
	printf("\nPromedio obtenido : %.1f",sum / n);
	return 0;
}
