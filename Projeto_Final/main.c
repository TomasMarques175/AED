/******************************************************************************
 * Trabalho realizado por:
 *      Tomás Marques nº100104
 *      Miguel Tavares nº100040
 * Programa: roap
 *
 * DESCRIPTION
 *      Implementação que permite determinar qual o menor custo para atravessar
 *      um caminho num labirinto partindo paredes com um X custo
 *
 * File NAME
 *      main.c
 * 
 *  DESCRIPTION
 *      após a leitura dos argumentos da linha de comandos é destinguida qual 
 *      a opção do utilizador e é corrido o programa da 1ª ou 2ª fase do projeto
 *
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

/* nossos includes */
#include "roap.h"

int main(int argc, char *argv[])
{
    FILE *fp_in; /* apontador do ficheiro de leitura */
    FILE *fp_out; /* apontador do ficheiro de escrita */

    char *nome_do_ficheiro = NULL;
    char *nome_do_ficheiro_out = NULL;
    char extOut1[6] = ".sol1";
    char extOut2[5] = ".sol";
    const char *last_four_in;
    int len_in;
    
    int i;
    int option1 = 0; 

    if (strcmp(argv[1],"-s") == 0) /* permite destingir a opção de execução do programa */
    {
        option1 = 1;
    }else
        option1 = 0;

    if (option1 == 1)
    {
        if (argc != 3)
            return (0);
        nome_do_ficheiro = (char*) malloc(sizeof(char)*(strlen(argv[2]) + 1));
        if (nome_do_ficheiro == NULL)
            return (0);

        /* validações do ficheiro de entrada */
        if (sscanf(argv[2], "%s", nome_do_ficheiro) != 1)
            return (0);
        len_in = strlen(nome_do_ficheiro);
        last_four_in = &nome_do_ficheiro[len_in-4];
        if  ( strcmp(last_four_in, ".in1") != 0 )
            return (0);
        fp_in = fopen(nome_do_ficheiro, "r");
        if ( fp_in == NULL)
            return (0);
        for(i = strlen(nome_do_ficheiro); i > 0; i--) {
            if(nome_do_ficheiro[i] == '.')
            {
                nome_do_ficheiro[i]='\0';
                break;
            }
        }

        /* criação do ficheiro de saida */
        nome_do_ficheiro_out = (char*) malloc(sizeof(char)*(strlen(nome_do_ficheiro) + strlen(".sol1") + 1));
        if(nome_do_ficheiro_out == NULL)
            return (0);
        strcpy(nome_do_ficheiro_out, nome_do_ficheiro);
        strcat(nome_do_ficheiro_out, extOut1);
        fp_out = fopen(nome_do_ficheiro_out, "w");
        if ( fp_out == NULL)
            return (0);
        ler_ficheiro_fase1(fp_in, fp_out);
    }else
    {
        if (argc != 2)
            return (0);

        nome_do_ficheiro = (char*) malloc(sizeof(char)*(strlen(argv[1]) + 1));
        if (nome_do_ficheiro == NULL)
            return (0);

        /* validações do ficheiro de entrada */
        if (sscanf(argv[1], "%s", nome_do_ficheiro) != 1)
            return (0);
        len_in = strlen(nome_do_ficheiro);
        last_four_in = &nome_do_ficheiro[len_in-3];
        if (strcmp(last_four_in, ".in") != 0)
            return (0);
        
        fp_in = fopen(nome_do_ficheiro, "r");
        if ( fp_in == NULL)
            return (0);
        for(i = strlen(nome_do_ficheiro); i > 0; i--) {
            if(nome_do_ficheiro[i] == '.')
            {
                nome_do_ficheiro[i]='\0';
                break;
            }
        }

        /* criação do ficheiro de saida */
        nome_do_ficheiro_out = (char*) malloc(sizeof(char)*(strlen(nome_do_ficheiro) + strlen(".sol") + 1));
        if(nome_do_ficheiro_out == NULL)
            return (0);
        strcpy(nome_do_ficheiro_out, nome_do_ficheiro);
        strcat(nome_do_ficheiro_out, extOut2);
        fp_out = fopen(nome_do_ficheiro_out, "w");
        if ( fp_out == NULL)
            return (0);
        ler_ficheiro_fase2(fp_in, fp_out);
    }

    free(nome_do_ficheiro);
    free(nome_do_ficheiro_out);
    fclose(fp_out);
    fclose(fp_in);

    return (0);
}
