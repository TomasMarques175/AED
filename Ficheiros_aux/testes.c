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

    fp_in = fopen("enunciado116.in1", "r");
    if ( fp_in == NULL) 
    {
        printf("ERROR 1: Can't open input file %s!\n", "enunciado116.in1");
        exit(EXIT_FAILURE);
    }

    char line[100]; /* variável onde é guardada uma linha lida do ficheiro */
    char *token; /* token retirado da linha com o strtok */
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

    while(fgets(line, 100, fp_in) != NULL)
    {
        token = strtok(line," \t\n");
        dado[0] = token;
        if (dado[0] != NULL)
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
                sscanf(dado[0],"%d", &linha);
                lab_couter++;
            }else if (counter == 2)
            {
                sscanf(dado[0],"%d", &coluna);
                if (lab_couter == 1)
                {

                }else
                {
                    continue;
                }
                
                
            }else if (counter == 3)
            {
                sscanf(dado[0],"%d", &plinha);
            }else if (counter == 4)
            {
                sscanf(dado[0],"%d", &pcoluna);
            }else if (counter == 5)
                {
                    strcpy(modo,dado[0]);
                    if(strcmp("A6", modo) == 0)
                    {
                        counter = 8;
                    }
                }else if (counter == 6)
                {
                    sscanf(dado[0],"%d", &num_pecas);
                    num_pecas_aux = num_pecas*3;
                }else if (counter == 7)
                {
                    if (counter_aux == 1)
                    {
                        sscanf(dado[0],"%d", &pxlinha);    
                    }else if (counter_aux == 2)
                    {
                        sscanf(dado[0],"%d", &pxcoluna);    
                    }else 
                    {
                        sscanf(dado[0],"%d", &ptype);
                    } 
                }else if (counter == 8)
                {
                    sscanf(dado[0],"%d", &p2linha);
                }else if (counter == 9)
                {
                    sscanf(dado[0],"%d", &p2coluna);
                    counter = 5;
                }
                
        }
 
        int t = 0;
        while (token != NULL)
        {
            token = strtok(NULL," \t\n");
            t++;

            if (dado[t] != NULL)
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
                    sscanf(dado[t],"%d", &linha);
                    lab_couter++;
                }else if (counter == 2)
                {
                    sscanf(dado[t],"%d", &coluna);
                    if (lab_couter == 1)
                    {
                        for (int a = 0; a < linha; a++)
                        {
                            labirintos[a] = (int**)malloc(linha * sizeof(int*));

                            if (labirintos[a] == NULL)
                            {
                                printf("Erro: Não foi possível alocar o bloco de memória\n");
                                fclose(fp_in);
                                exit(EXIT_FAILURE);
                            }

                            for (int b = 0; b < coluna; b++)
                            {
                                labirintos[a][b] = (int*)malloc(coluna * sizeof(int));
                                if (labirintos[a][b] == NULL)
                                {
                                    printf("Erro: Não foi possível alocar o bloco de memória\n");
                                    fclose(fp_in);
                                    exit(EXIT_FAILURE);
                                }
                            }
                        }

                        // assign values to the allocated memory
                        for (int a = 0; a < 1; a++)
                        {
                            for (int b = 0; b < linha; b++)
                            {
                                for (int c = 0; c < coluna; c++) {
                                    labirintos[a][b][c] = 0;
                                }
                            }
                        }

                    }else
                    {
                        break;
                    }

                }else if (counter == 3)
                {
                    sscanf(dado[t],"%d", &plinha);
                }else if (counter == 4)
                {
                    sscanf(dado[t],"%d", &pcoluna);
                }else if (counter == 5)
                {
                    strcpy(modo,dado[t]);
                    if(strcmp("A6", modo) == 0)
                    {
                        counter = 8;
                    }
                }else if (counter == 6)
                {
                    sscanf(dado[t],"%d", &num_pecas);
                    num_pecas_aux = num_pecas*3;
                }else if (counter == 7)
                {
                    if (counter_aux == 1)
                    {
                        sscanf(dado[t],"%d", &pxlinha);    
                    }else if (counter_aux == 2)
                    {
                        sscanf(dado[t],"%d", &pxcoluna);    
                    }else 
                    {
                        sscanf(dado[t],"%d", &ptype);    
                    } 
                }else if (counter == 8)
                {
                    sscanf(dado[t],"%d", &p2linha);    
                }else if (counter == 9)
                {
                    sscanf(dado[t],"%d", &p2coluna);    
                    counter = 5;
                }    
            }
        }

        
        if (counter_aux == 3)
        {
            //labirintos[lab_couter][pxlinha][pxcoluna] = ptype;
            if ( num_pecas_aux == 0 )
            {
                counter = 0;
            }
        }
    
        printf("coluna:%d\tlinha:%d\n", coluna, linha);
    }

    fclose(fp_in);
    
    printf("fim\n");
    return 0;
}