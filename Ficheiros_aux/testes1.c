#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

typedef struct _labirintos
{ /* ver se a estrutura está bem definida */

  int num_linhas;
  int num_colunas;
  char** mapa;
  char modo[2];
  int dim[2];
  int cordp1[2];
  int cordp2[2];
  int num_p;

}labirintos;

int main()
{
    FILE *fp_in;
    FILE *fp_out;
    labirintos *labirinto;

    fp_in = fopen("enunciado116.in1", "r");
    if ( fp_in == NULL) 
    {
        printf("ERROR 1: Can't open input file %s!\n", "enunciado116.in1");
        exit(EXIT_FAILURE);
    }
    fp_out = fopen("enunciado116.sol1", "w");
    if ( fp_out == NULL) 
    {
        printf("ERROR 1: Can't open input file %s!\n", "enunciado116.sol1");
        exit(EXIT_FAILURE);
    }

    char line[100]; /* variável onde é guardada uma linha lida do ficheiro */
    char token[10]; /* token retirado da linha com o strtok */
    char **dado;

    dado = (char**) calloc(100,sizeof(char*));

    int linha = 0; 
    int coluna = 0;
    int lab_couter = 0; /* contador de tabuleiro */
    int counter = 0;
    int counter_aux = 0;
    char modo[2] = {0};
    int plinha = 0;
    int p2linha = 0;
    int pcoluna = 0;
    int p2coluna = 0;
    int pxlinha = 0;
    int pxcoluna = 0;
    int num_pecas = 0;
    int num_pecas_aux = 0;
    int ptype = 0;
    int tamanho;

    while(fscanf(fp_in, "%s ", token) == 1)
    {
        /*
        tamanho = strlen(token);
        printf("sizeof(%s)=%d\n", token, tamanho);
        if (token != NULL)
        {
            if (counter != 7 )
            {
                counter++;
            }else
            {
                num_pecas_aux--;
                if (counter_aux != 3)
                {
                    counter_aux++;
                }else
                {
                    counter_aux = 1;
                }       
            }    

            if (counter == 1)
            {
                sscanf(token,"%d", &linha);
                lab_couter++;
            }else if (counter == 2)
            {
                sscanf(token,"%d", &coluna);
                labirinto->num_colunas = coluna;
                printf("%d\n", labirinto->num_colunas);
            }else if (counter == 3)
            {
                sscanf(token,"%d", &plinha);
            }else if (counter == 4)
            {
                sscanf(token,"%d", &pcoluna);
            }else if (counter == 5)
            {
                strcpy(modo,token);
                if(strcmp("A6", modo) == 0)
                {
                    counter = 8;
                }
            }else if (counter == 6)
            {
                sscanf(token,"%d", &num_pecas);
                num_pecas_aux = num_pecas*3;
            }else if (counter == 7)
            {
                if (counter_aux == 1)
                {
                    sscanf(token,"%d", &pxlinha);    
                }else if (counter_aux == 2)
                {
                    sscanf(token,"%d", &pxcoluna);    
                }else 
                {
                    sscanf(token,"%d", &ptype);
                } 
            }else if (counter == 8)
            {
                sscanf(token,"%d", &p2linha);
            }else if (counter == 9)
            {
                sscanf(token,"%d", &p2coluna);
                counter = 5;
            }
        }
        */
        labirinto = (labirintos*) malloc(sizeof(labirintos));
        sscanf(token,"%d", &labirinto->cordp1[0]);
        fprintf(fp_out, "%d\n\n", labirinto->cordp1[0]);
    }
    printf("fim\n");
    return 0;
}