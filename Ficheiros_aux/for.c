#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct _labirintos /* ver se a estrutura está bem definida */
{
  int num_linhas;
  int num_colunas;
  int **mapa;
  char *modo;
  int dim[2];
  int cordp1[2];
  int cordp2[2];
  int num_pecas;

}labirintos;

int main()
{
  int matriz[100][100];
  int i, j;

  for ( i = 1; i < 10; i++)
  {
    for ( j = 1; j < 10; j++)
    {
      matriz[i][j]=(i+j)*i;
      printf("%2d\t", matriz[i][j]);
    }
    printf("\n");
  }

  return 0;
}