#include <stdio.h>   /* <-- Para usar printf      */
#include <stdlib.h>  /* <-- Para usar rand y srand */
#include <time.h>    /* <-- Para usar time(NULL)   */

int main()
{
    char carac[21];
	int n = 5, i;
	
	srand(time(0));
	while(1)
	{
		for(i = 0; i < n; i++)
		{
			carac[i] = (rand()%26) + 65; // Genero una letra mayus aleatoria
			if(i == n-1)
				carac[i+1] = '\0';
		}

		n += 5;
		printf("%s\n",carac);
		if(n > 20)
			break;
	}

	/*
	Alternativa hecha en clase (desde el while)

	for(int i = 5; i <= 20; i+=5)
	{
		for(int j = 0; j < i; j++)
		{
			generar numero blahblahblabalhbalbhlbahlbblahblah
		}
		arreglo[i] = "\0"
		printf arreglo
	}
	*/

	return 0;
}