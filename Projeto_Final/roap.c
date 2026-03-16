/******************************************************************************
 *
 * NAME
 *      graph.c
 *
 * DESCRIPTION
 *      Funções responsaveis pela criação e libertação dos dados no grafo 
 *      tal como funções que utilizam os dados presentes no grafo para e 
 *      encontrar o caminho de menor custo entra 2 pontos
 *
 *
 *  Implementation details:
 *      o grafo apresenta uma lista de adjacências e todas as funções são 
 *      utilizadas com base num grafo com lista de adjacências
 *
 *****************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

/* nossos includes */
#include "roap.h"
#include "LinkedList.h"
#include "graph.h"

typedef struct Fila fila; 
struct Fila{int value; fila *next;};
struct graph {int V; int E; LinkedList **adj;};
struct node {int nod; int custo; int parede;};
typedef struct Paredecin paredecin;
struct Paredecin{int cord_l; int cord_c; paredecin *next;};


/******************************************************************************
 * ler_ficheiro_fase1 ()
 *
 * Arguments: fp_in - ficheiro de entrada
 *            fp_out - ficheiro de saida
 * Returns: void
 * Side-Effects: nenhum
 *
 * Description: Esta função tem como obejtivo ler o ficheiro de entrada, criar 
 *              o mapa com o labirinto e realizar sobre todas as operação 
 *              essencias para a 1ª fase do projeto
 *****************************************************************************/
void ler_ficheiro_fase1(FILE *fp_in, FILE *fp_out)
{
    char token[20]; /* token retirado da linha com o fscanf */
    
    char *modo = NULL;

    int num_l = 0;  /* nº de linhas*/
    int num_c = 0;  /* nº de colunas */
    int *mapa = NULL;

    int counter = 0;
    int counter_aux = 0;
    int free_pass = 0; /*  */

    int pecas_nbrancas = 0; /* numero de pecas n brancas à volta de p1 */
    int pecas_nbrancas1 = 0; /* numero de pecas brancas na mesma linha de p1 */
    int pecas_nbrancas2 = 0; /* numero de pecas brancas na mesma linha de p2 */
    int celula_nbranca = 0;

    int num_pecas = 0;
    int num_pecas_aux = 0;

    int pxl = 0;    /* coordenada da linha da célula (cinzentas/ pretas) */
    int pxc = 0;    /* coordenada da coluna da célula (cinzentas/ pretas)  */
    int ptype = 0;  /* peso da célula (cinzentas/ pretas) */
    
    int p1l = 0;  /* coordenada da linha da célula dada */
    int p1c = 0;  /*coordenada da coluna da célula dada */

    int p2l = 0;  /* coordenada da linha da 2ª célula dada (apenas para A6) */
    int p2c = 0;  /*coordenada da coluna da  2ª célula dada */
    
    int i; /* variaveis auxiliares */

    int M_branca=0; /* Indicador que o labirinto é constituído apenas por células brancas*/




    /* *********************************************************
    *Lê o ficheiro. 
    *
    * Counter=0; recebe nº de linhas do labirinto
    * Counter=1; recebe nº de colunas do labirinto
    * Counter=2; recebe coordenada da linha da celula
    * Counter=3; recebe coordenada da coluna da celula
    * Counter=4; recebe a Variante ( se for A6 salta para o counter=7)
    * Counter=5; recebe nº de peças cinzentas/pretas
    * Counter=6; recebe os valores das coordenadas da linha/coluna e peso das células (cinzentas/pretas)
    * Counter=7; recebe coordenada da linha da 2ª celula (apenas no A6)
    * Counter=8; recebe coordenada da coluna da 2ª celula (Apenas no A6); depois passa para o count=5; 
    * 
    * 
    ***********************************************************/
    

    while(fscanf(fp_in, "%s ", token) == 1)
    {
        if (token != NULL)
        {
            if (counter == 0)
            {
                if(sscanf(token,"%d", &num_l) != 1)
                {
                    exit (0);
                }

                free_pass = 0;
                counter++;
            }else if (counter == 1)
            {
                if(sscanf(token,"%d", &num_c) != 1)
                {
                    exit (0);
                }

                counter++;
            }else if (counter == 2)
            {
                if(sscanf(token,"%d", &p1l) != 1)
                {
                    exit (0);
                }

                counter++;
            }else if (counter == 3)
            {
                if(sscanf(token,"%d", &p1c) != 1)
                {
                    exit (0);
                }

                counter++;
            }else if (counter == 4 )
            {
                modo = (char*) malloc(sizeof(char)*(strlen(token) + 1));
                if (modo == NULL)
                {
                    exit (0);
                }
                strcpy(modo, token);

                if(strcmp("A6", modo) == 0)
                {
                    counter = 7;
                }else
                {
                    counter++;
                }
            }else if (counter == 5)
            {
                if(sscanf(token,"%d", &num_pecas) != 1)
                {
                    exit (0);
                }

                /* *********************************************************
                *verifica se o Labirinto têm apenas células brancas 
                *se sim avança para o final do programa
                *
                ***********************************************************/

                if (num_pecas == 0) 
                {
                    
                    free_pass=1;
                    M_branca=5;
                
                }else
                {
                    num_pecas_aux = num_pecas*3;

                    if(strcmp(modo, "A6") == 0)
                    {
                        if ((p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) || (p2l > num_l || p2c > num_c || p2l <= 0 || p2c <= 0))
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else
                        {
                            /* criação da matriz de dimensão numero de linhas * numero de colunas */
                            mapa = (int*) malloc((num_l*num_c)*sizeof(int));
                            if (mapa == NULL)
                            {
                                exit (0);
                            } 
                            for (i = 0; i < (num_l*num_c); i++)
                            {
                                mapa[i] = 0;
                            }
                        }
                    }

                    counter++;
                }
            }else if (counter == 6 && free_pass == 0)
            {
                if (counter_aux == 0)
                {
                    if(sscanf(token,"%d", &pxl) != 1)
                    {
                        exit (0);
                    }
                    counter_aux++;
                    num_pecas_aux--;  
                }else if (counter_aux == 1)
                {
                    if(sscanf(token,"%d", &pxc) != 1)
                    {
                        exit (0);
                    }
                    counter_aux++;
                    num_pecas_aux--;
                }else 
                {
                    if(sscanf(token,"%d", &ptype) != 1)
                    {
                        exit (0);
                    }
                    counter_aux = 0;
                    num_pecas_aux--;


                /***********************************************************
                *
                * DESCRIPTION
                *     Implementação das Variantes (A1 a A6)
                *
                *  Implementation details:
                *      
                *Da variante A1 a A5 não se cria a matriz, as informações para as comparações vai se buscar diretamente aos dados do ficheiro de entrada
                *
                * Na variante A6 criou se uma matriz (L * C) com os valores de cada célula e usou-se a conectividade para chegar à soluçao. (–Weighted Quick Union com compressão)
                 * *********************************************************/

                    if (strcmp("A1", modo) == 0)
                    {
                        
                        if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0)  /* Se está fora do tabuleiro */
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else if ( pxl == p1l && pxc == p1c)
                        {
                            if (pxl <= num_l &&pxc <= num_c && pxl >= 1 && pxc >= 1 )
                            {
                                free_pass = 1;
                                fprintf(fp_out,"%d\n\n", ptype);
                            }
                        }else if ( num_pecas_aux == 0)
                        {
                            fprintf(fp_out,"0\n\n");
                        }
                    }
                    
                    if (strcmp("A2", modo) == 0)
                    {
                        if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0)  /* Se está fora do tabuleiro */
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else if ( ((p1l - pxl) == 0 && ( ((p1c - pxc) == -1) || ((p1c - pxc) == 1) )) || /* vê se estão na mesma linha ou coluna */
                                   ((p1c - pxc) == 0 && ( ((p1l - pxl) == -1) || ((p1l - pxl) == 1) )) )
                        {
                            if (pxl < num_l && pxc < num_c && pxl > 1 && pxc > 1 )
                            {
                                if (ptype != 0)
                                {
                                    pecas_nbrancas++;
                                    if (pecas_nbrancas == 4)
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas = 0;
                                        free_pass = 1;
                                    }
                                }
                            }else if (  (pxl == 1 && (pxc != 1 && pxc != num_c))        ||
                                        (pxl == num_l && (pxc != 1 && pxc != num_c))    ||
                                        (pxc == 1 && (pxl != 1 && pxl != num_l))        ||
                                        (pxc == num_c && (pxl != 1 && pxl != num_l)) )
                            {
                                if (ptype != 0)
                                {
                                    pecas_nbrancas++;
                                    if (pecas_nbrancas == 3)
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas = 0;
                                        free_pass = 1;
                                    }
                                }
                            }else if (  (pxl == 1 && pxc == 1)          ||
                                        (pxl == 1 && pxc == num_c)      ||
                                        (pxl == num_l && pxc == 1)      ||
                                        (pxl == num_l && pxc == num_c) ) 
                            {
                                if (ptype != 0)
                                {
                                    pecas_nbrancas++;
                                    if (pecas_nbrancas == 2)
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas = 0;
                                        free_pass = 1;
                                    }
                                }
                            }
                        }else if (num_pecas_aux == 0)
                        {			    
                            fprintf(fp_out,"1\n\n");
                            pecas_nbrancas = 0;
                        }
                    }

                    if (strcmp("A3", modo) == 0)
                    {
                        if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else if ( ((p1l - pxl) == 0 && ( ((p1c - pxc) == -1) || ((p1c - pxc) == 1) )) ||
                                    ((p1c - pxc) == 0 && ( ((p1l - pxl) == -1) || ((p1l - pxl) == 1) )) )
                        {
                            if (pxl <= num_l && pxc <= num_c && pxl >= 1 && pxc >= 1 )
                            {
                                if (ptype > 0)
                                {
                                    free_pass = 1;
                                    fprintf(fp_out,"1\n\n");
                                }
                            }
                        }else if (num_pecas_aux == 0)
                        {
                            fprintf(fp_out,"0\n\n");
                        }
                    }

                    if (strcmp("A4", modo) == 0)
                    {
                        if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else if ( ((p1l - pxl) == 0 && ( ((p1c - pxc) == -1) || ((p1c - pxc) == 1) )) ||
                                   ((p1c - pxc) == 0 && ( ((p1l - pxl) == -1) || ((p1l - pxl) == 1) )) )
                        {
                            if (pxl <= num_l && pxc <= num_c && pxl >= 1 && pxc >= 1 )
                            {
                                if (ptype == -1)
                                {
                                    free_pass = 1;
                                    fprintf(fp_out,"1\n\n");
                                }
                            }
                        }else if (num_pecas_aux == 0)
                        {
                            fprintf(fp_out,"0\n\n");
                        }  
                    }

                    if (strcmp("A5", modo) == 0)
                    {
                        if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                        {
                            free_pass = 1;
                            fprintf(fp_out,"-2\n\n");
                        }else if (pxl == p1l && pxc == p1c && ptype > 0 )
                        {
                            celula_nbranca = 1;
                        }else if ( ((p1l - pxl) == 0 && ( ((p1c - pxc) == -1) || ((p1c - pxc) == 1) )) )
                        {
                            if (pxl <= num_l && pxc <= num_c && pxl >= 1 && pxc >= 1 )
                            {
                                if (ptype != 0)
                                {
                                    pecas_nbrancas1++; 
                                }
                            }     
                        }else if (((p1c - pxc) == 0 && ( ((p1l - pxl) == -1) || ((p1l - pxl) == 1) )) )
                        {
                            if (pxl <= num_l || pxc <= num_c || pxl >= 1 || pxc >= 1 )
                            {
                                if (ptype != 0)
                                {
                                    pecas_nbrancas2++;
                                }
                            }
                        }

                        if (num_pecas_aux == 0)
                        {
                            if(celula_nbranca == 1)
                            {
                                if ((p1l == 1 && p1c == 1) || (p1l == 1 && p1c == num_c) || (p1l == num_l && p1c == 1) || (p1l == num_l && p1c == num_c) )
                                {
                                    fprintf(fp_out,"0\n\n");
                                    pecas_nbrancas2 = 0;
                                    pecas_nbrancas1 = 0;
                                    celula_nbranca = 0;
                                    free_pass = 1;                     
                                }else if (p1l == 1 || p1l == num_l)
                                {
                                    if (pecas_nbrancas1 == 0 )
                                    {
                                        fprintf(fp_out,"1\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }else
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }
                                }else if ( p1c == 1 || p1c == num_c)
                                {
                                    if (pecas_nbrancas2 == 0 )
                                    {
                                        fprintf(fp_out,"1\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }else
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }
                                }else if ( p1l > 1 && p1l < num_l && p1c > 1 && p1c < num_c)
                                {
                                    if (pecas_nbrancas2 == 0 || pecas_nbrancas1 == 0)
                                    {
                                        fprintf(fp_out,"1\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }else
                                    {
                                        fprintf(fp_out,"0\n\n");
                                        pecas_nbrancas2 = 0;
                                        pecas_nbrancas1 = 0;
                                        celula_nbranca = 0;
                                    }
                                }
                            }else
                            {
                                fprintf(fp_out,"-1\n\n");
                                pecas_nbrancas2 = 0;
                                pecas_nbrancas1 = 0;
                                celula_nbranca = 0;
                            }
                        }
                    }
                    
                    if (strcmp("A6", modo) == 0)
                    {
                        if ( pxl > 0 && pxc > 0 && pxl <= num_l && pxc <= num_c )
                        {
                            mapa[(pxl-1)*num_c+pxc-1] = ptype;
                        }

                        if ( num_pecas_aux == 0 )
                        {
                        
                            if ( (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0 ) || (p2l > num_l || p2c > num_c || p2l <= 0 || p2c <= 0 ) ) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else if ( (mapa[(p1l-1)*num_c+(p1c-1)] != 0) || (mapa[(p2l-1)*num_c+(p2c-1)] != 0) )
                            {
                                fprintf(fp_out,"0\n\n");

                              
                            }else    /* Conectividade, –Weighted Quick Union com compressão*/  
                            {
                                int i, j, t, x, w;
                                int a, b;
                                int p, q;

                                int *sz;
                                int *mapa_aux; 

                                mapa_aux = (int*) malloc(sizeof(int)*(num_l*num_c));
                                if (mapa_aux == NULL)
                                {
                                    exit(0);
                                }
                                sz = (int*) malloc(sizeof(int)*(num_l*num_c));
                                if (sz == NULL)
                                {
                                    exit(0);
                                }

                                for (i = 0; i < (num_l*num_c); i++)
                                {
                                    mapa_aux[i] = i;
                                    sz[i] = 1;
                                }

                                for (i = 0; i < num_l; i++)
                                {
                                    for ( j = 0; j < num_c; j++)
                                    {   
                                        if ( (i + 1) < num_l)
                                        { 
                                            p = i*num_c +j;
                                            q = (i+1)*num_c +j;
                                            
                                            for (a = p; a != mapa_aux[a]; a = mapa_aux[a]);   
                                            for (b = q; b != mapa_aux[b]; b = mapa_aux[b]);

                                            if (mapa[p] != mapa[q]) 
                                            {
                                                continue;
                                            }

                                            if (sz[a] < sz[b]) {
                                                mapa_aux[a] = b;
                                                sz[b] += sz[a];
                                                t = b;
                                            }
                                            else {
                                                mapa_aux[b] = a;
                                                sz[a] += sz[b];
                                                t = a;
                                            }

                                            for (a = i*num_c + j; a != mapa_aux[a]; a = x) {
                                                x = mapa_aux[a];
                                                mapa_aux[a] = t;
                                            }
                                            for (b = (i+1)*num_c + j; b != mapa_aux[b]; b = x) {
                                                x = mapa_aux[b];
                                                mapa_aux[b] = t;
                                            }
                                        }
                                    }
                                }

                                for (i = 0; i < num_l; i++)
                                {
                                    for ( j = 0; j < num_c; j++)
                                    {   
                                        if ( (j + 1) < num_c)
                                        { 
                                            p = i*num_c +j;
                                            q = i*num_c +j+1;

                                            for (a = p; a != mapa_aux[a]; a = mapa_aux[a]);   
                                            for (b = q; b != mapa_aux[b]; b = mapa_aux[b]);

                                            if (mapa[p] != mapa[q]) 
                                            {
                                                continue;
                                            }

                                            if (sz[a] < sz[b]) {
                                                mapa_aux[a] = b;
                                                sz[b] += sz[a];
                                                t = b;
                                            }
                                            else {
                                                mapa_aux[b] = a;
                                                sz[a] += sz[b];
                                                t = a;
                                            }

                                            for (a = i*num_c + j; a != mapa_aux[a]; a = x) {
                                                x = mapa_aux[a];
                                                mapa_aux[a] = t;
                                            }
                                            for (b = i*num_c + j+1; b != mapa_aux[b]; b = x) {
                                                x = mapa_aux[b];
                                                mapa_aux[b] = t;
                                            }
                                        }
                                    }
                                }

                                for (x = (p1l-1)*num_c+(p1c-1); x != mapa_aux[x]; x = mapa_aux[x]);
                                for (w = (p2l-1)*num_c+(p2c-1); w != mapa_aux[w]; w = mapa_aux[w]);   
                                if (x == w)
                                {
                                    fprintf( fp_out,"1\n\n");
                                }else
                                {
                                    fprintf( fp_out,"0\n\n");
                                }

                                free(sz);
                                free(mapa_aux);
                            }
                            
                            free(mapa);
                        }
                    }

                    if ( num_pecas_aux == 0 && free_pass == 0)
                    {
                        counter = 0;
                        free(modo);
                    }
                
                }
            }else if (counter == 7)
            {
                if(sscanf(token,"%d", &p2l) != 1)
                {
                    exit (0);
                }
                counter++;
            }else if (counter == 8)
            {
                if(sscanf(token,"%d", &p2c) != 1)
                {
                    exit (0);
                }
                counter = 5;
            }

            if (free_pass == 1)
            {
                if (num_pecas_aux > 0 )
                {
                    num_pecas_aux--;
                }else
                {
                   
                /* *********************************************************
                * Variantes de A1 a A6 mas apenas quando o labirinto é só tem células brancas 
                *
                ***********************************************************/
                    if (M_branca == 5)
                    {
                       
                        if (strcmp("A1", modo) == 0)
                        {   
                            if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"0\n\n");
                            }
                            
                              
                        }else if (strcmp("A2", modo) == 0)
                        {
                             if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"1\n\n");
                            }

                        }else if (strcmp("A3", modo) == 0)
                        {
                             if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"0\n\n");
                            }

                        }else if (strcmp("A4", modo) == 0)
                        {
                             if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"0\n\n");
                            }
                        }else if (strcmp("A5", modo) == 0)
                        {
                             if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"-1\n\n");
                            }

                        }else if (strcmp("A6", modo) == 0)
                        {
                           if ( (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0 ) || (p2l > num_l || p2c > num_c || p2l <= 0 || p2c <= 0 ) ) /* Se está fora do tabuleiro*/
                            {
                                fprintf(fp_out,"-2\n\n");
                            }else
                            {
                                fprintf(fp_out,"1\n\n");
                            }
                        }
                    }
                    
                /* *********************************************************
                * "Reset" das variáveis para o tabuleiro seguinte.
                *
                ***********************************************************/
                
                    pecas_nbrancas = 0;
                    pecas_nbrancas1 = 0;
                    pecas_nbrancas2 = 0;
                    counter_aux = 0;
                    counter = 0;
                    free_pass = 0;
                    free(modo);
		            celula_nbranca = 0; 
                    M_branca=0;             
		        }  
            }
        }
    }
}


/******************************************************************************
 * ler_ficheiro_fase2 ()
 *
 * Arguments: fp_in - ficheiro de entrada
 *            fp_out - ficheiro de saida
 * Returns: void
 * Side-Effects: nenhum
 *
 * Description: Esta função tem como obejtivo ler o ficheiro de entrada, criar 
 *              o mapa com o labirinto e realizar sobre todas as operação 
 *              essencias para a 2ª fase do projeto
 *****************************************************************************/
void ler_ficheiro_fase2(FILE *fp_in, FILE *fp_out)
{
    char token[20]; /* token retirado da linha com o fscanf */
    
    int num_l = 0; /* número de linhas do labirinto */ 
    int num_c = 0; /* número de colunas do labirinto */
    int *mapa = NULL;
    paredecin *filaparedes = NULL;

    int counter = 0; /* variavel auxiliar para saber que parte do ficheiro estamos a ler */
    int free_pass = 0; /* quando igual a 1 apenas lê o labirinto até ao fim ignorando os dados lidos */

    int num_pecas = 0;
    int counter_aux = 0; /* variavel auxiliar para saber o que é que já se leu da mesma peça cinzenta */
    int num_pecas_aux = 0; /* variavel auxiliar para saber o que é que já se leu das peças cinzentas */

    int pxl = 0; /* linha de uma peça cinzenta lida do tabuleiro */
    int pxc = 0; /* coluna de uma peça cinzenta lida do tabuleiro */
    int ptype = 0; /* coluna da peca a que queremos chegar partindo da partida */
    
    int p1l = 0; /* linha da peca a que queremos chegar partindo da partida */
    int p1c = 0; /* coluna da peca a que queremos chegar partindo da partida */

    int i; /* variavel auxiliar */

    int count_num_pecas = 0;


    while(fscanf(fp_in, "%s ", token) == 1)
    {
        if (token != NULL)
        {
            if (counter == 0)
            {
                if(sscanf(token,"%d", &num_l) != 1)
                    exit (0);
                free_pass = 0;
                counter++;
            }else if (counter == 1)
            {
                if(sscanf(token,"%d", &num_c) != 1)
                    exit (0);
                counter++;
            }else if (counter == 2)
            {
                if(sscanf(token,"%d", &p1l) != 1)
                    exit (0);
                counter++;
            }else if (counter == 3)
            {
                if(sscanf(token,"%d", &p1c) != 1)
                    exit (0);
                counter++;
            }else if (counter == 4)
            {
                if(sscanf(token,"%d", &num_pecas) != 1)
                    exit (0);
                if (num_pecas == 0)
                {
                    free_pass = 1;
                    fprintf(fp_out,"0\n\n\n");
                }else
                {
                    num_pecas_aux = num_pecas*3;
                    if (p1l > num_l || p1c > num_c || p1l <= 0 || p1c <= 0)
                    {
                        free_pass = 1;
                        fprintf(fp_out,"-1\n\n\n");
                    }else
                    {
                        mapa = (int*) malloc((num_l*num_c)*sizeof(int));
                        if (mapa == NULL)
                            exit (0);
                        for (i = 0; i < (num_l*num_c); i++)
                            mapa[i] = 0;
                    }
                    counter++;
                }
            }else if (counter == 5 && free_pass == 0)
            {
                count_num_pecas++;
                if (counter_aux == 0)
                {
                    if(sscanf(token,"%d", &pxl) != 1)
                        exit (0);
                    counter_aux++;
                    num_pecas_aux--;  
                }else if (counter_aux == 1)
                {
                    if(sscanf(token,"%d", &pxc) != 1)
                        exit (0);
                    counter_aux++;
                    num_pecas_aux--;
                }else 
                {
                    if(sscanf(token,"%d", &ptype) != 1)
                        exit (0);
                    counter_aux = 0;
                    num_pecas_aux--;
                    if (pxl > 0 && pxc > 0 && pxl <= num_l && pxc <= num_c)
                    {
                        mapa[(pxl-1)*num_c+pxc-1] = ptype;
                        if (ptype != -1)
                        {
                            paredecin *novaparede;

                            novaparede = (paredecin*) malloc(sizeof(paredecin));
                            /* guarda coordenadas na matriz n as coordenadas no labirinto */
                            novaparede->cord_l = (pxl-1);
                            novaparede->cord_c = (pxc-1);
                            novaparede->next = NULL;

                            if (filaparedes == NULL)
                            {
                                filaparedes = novaparede;
                            }else
                            {
                                novaparede->next = filaparedes;
                                filaparedes = novaparede;
                            }
                        }
                    }

                    if (num_pecas_aux == 0)
                    {
                        
                        if ((mapa[(p1l-1)*num_c+(p1c-1)] != 0) || (mapa[0] != 0))
                        {
                            fprintf(fp_out,"-1\n\n\n");
                            while (filaparedes != NULL)
                            {
                                paredecin *aux_free;
                                
                                aux_free = filaparedes;
                                filaparedes = filaparedes->next;
                                free(aux_free);
                            }
                            free(mapa);
                        }else
                        {
                            int i, j, t, x;
                            int a, b;
                            int p, q;

                            int *sz;
                            int *mapa_aux; 

                            mapa_aux = (int*) malloc(sizeof(int)*(num_l*num_c));
                            if (mapa_aux == NULL)
                                exit(0);
                            sz = (int*) malloc(sizeof(int)*(num_l*num_c));
                            if (sz == NULL)
                                exit(0);

                            for (i = 0; i < (num_l*num_c); i++)
                            {
                                mapa_aux[i] = i;
                                sz[i] = 1;
                            }

                            for (i = 0; i < num_l; i++)
                            {
                                for ( j = 0; j < num_c; j++)
                                {   
                                    if ((i + 1) < num_l) 
                                    { 
                                        p = i*num_c +j;
                                        q = (i+1)*num_c +j;
                                        
                                        for (a = p; a != mapa_aux[a]; a = mapa_aux[a]);   
                                        for (b = q; b != mapa_aux[b]; b = mapa_aux[b]);

                                        if (mapa[p] != mapa[q]) 
                                            continue;

                                        if (sz[a] < sz[b]) {
                                            mapa_aux[a] = b;
                                            sz[b] += sz[a];
                                            t = b;
                                        }
                                        else {
                                            mapa_aux[b] = a;
                                            sz[a] += sz[b];
                                            t = a;
                                        }

                                        for (a = i*num_c + j; a != mapa_aux[a]; a = x) {
                                            x = mapa_aux[a];
                                            mapa_aux[a] = t;
                                        }
                                        for (b = (i+1)*num_c + j; b != mapa_aux[b]; b = x) {
                                            x = mapa_aux[b];
                                            mapa_aux[b] = t;
                                        }
                                    }
                                }
                            }

                            for (i = 0; i < num_l; i++)
                            {
                                for ( j = 0; j < num_c; j++)
                                {   
                                    if ((j + 1) < num_c)
                                    { 
                                        p = i*num_c + j;
                                        q = i*num_c + j + 1;

                                        for (a = p; a != mapa_aux[a]; a = mapa_aux[a]);   
                                        for (b = q; b != mapa_aux[b]; b = mapa_aux[b]);

                                        if (mapa[p] != mapa[q])
                                            continue;

                                        if (sz[a] < sz[b]) {
                                            mapa_aux[a] = b;
                                            sz[b] += sz[a];
                                            t = b;
                                        }
                                        else {
                                            mapa_aux[b] = a;
                                            sz[a] += sz[b];
                                            t = a;
                                        }

                                        for (a = i*num_c + j; a != mapa_aux[a]; a = x) {
                                            x = mapa_aux[a];
                                            mapa_aux[a] = t;
                                        }
                                        for (b = i*num_c + j + 1; b != mapa_aux[b]; b = x) {
                                            x = mapa_aux[b];
                                            mapa_aux[b] = t;
                                        }
                                    }
                                }
                            }

                            for (i = 0; i < num_l; i++)
                            {
                                for ( j = 0; j < num_c; j++)
                                {
                                    if(mapa[i*num_c + j] == 0){
                                        mapa_aux[i*num_c + j] = (-1)*mapa_aux[i*num_c + j];
                                    }else
                                        mapa_aux[i*num_c + j] = mapa[i*num_c + j];
                                }
                            }

                            free(sz);
                            free(mapa);
                            if (mapa_aux[0] == mapa_aux[(p1l-1)*num_c+(p1c-1)])
                            {
                                while (filaparedes != NULL)
                                {
                                    paredecin *aux_free;

                                    aux_free = filaparedes;
                                    filaparedes = filaparedes->next;
                                    free(aux_free);
                                }
                                free(mapa_aux);
                                fprintf( fp_out,"0\n\n\n");
                            }else
                            {
                                int num_salas = 0;
                                int encontrou = 0;
                                int *salas_id; 
                                fila *Fila = NULL, *aux, *new;

                                for (i = 0; i < num_l; i++)
                                {
                                    for (j = 0; j < num_c; j++)
                                    {
                                        if (mapa_aux[i*num_c + j] < -1 || mapa_aux[i*num_c + j] == 0)
                                        {
                                            for (aux = Fila; aux != NULL; aux = aux->next)
                                            {
                                                if (mapa_aux[i*num_c + j] == aux->value)
                                                {
                                                    encontrou = 1;
                                                }
                                            }
                                            if (encontrou == 0)
                                            {
                                                new = (fila*) malloc(sizeof(fila));
                                                new->value = mapa_aux[i*num_c + j];
                                                new->next = Fila;
                                                Fila = new;
                                                num_salas++;
                                            }
                                        }
                                        encontrou = 0;
                                    }
                                }

                                salas_id = (int*) malloc(sizeof(int)*num_salas);
                                if (salas_id == NULL)
                                    exit (0);

                                for (i = num_salas - 1; i > -1; i--)
                                {
                                    salas_id[i] = Fila->value;
                                    aux = Fila;
                                    Fila = Fila->next;
                                    free(aux);
                                }

                                Graph *G;
                                Edge *e;

                                G = GRAPHinit(num_salas);

                                /* ler fila com as paredes e comparar as suas adjacencias e meter no grafo */
                                while (filaparedes != NULL)
                                {
                                    paredecin *aux_free;
                                    int sala1 = 0, sala2 = 0;
                                    int i;

                                    if (filaparedes->cord_c + 1 < num_c  && filaparedes->cord_c - 1 >= 0 && (mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c-1)] < -1 || mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c-1)] == 0) && (mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c+1)] < -1 || mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c+1)] == 0))
                                    {
                                        for (i = 0; i < num_salas; i++)
                                        {
                                            if (mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c-1)] == salas_id[i])
                                            {
                                                sala1 = i;
                                            }
                                            if (mapa_aux[filaparedes->cord_l*num_c + (filaparedes->cord_c+1)] == salas_id[i])
                                            {
                                                sala2 = i;
                                            }
                                        }

                                        if (sala1 != sala2)
                                        {
                                            e = EDGE(sala1, sala2, mapa_aux[filaparedes->cord_l*num_c + filaparedes->cord_c], (filaparedes->cord_l*num_c + filaparedes->cord_c));
                                            GRAPHinsertE(G, e);
                                        }
                                    }

                                    if (filaparedes->cord_l + 1 < num_l  && filaparedes->cord_l - 1 >= 0 && (mapa_aux[(filaparedes->cord_l-1)*num_c + filaparedes->cord_c] < -1 || mapa_aux[(filaparedes->cord_l-1)*num_c + filaparedes->cord_c] == 0) && (mapa_aux[(filaparedes->cord_l+1)*num_c + filaparedes->cord_c] < -1 || mapa_aux[(filaparedes->cord_l+1)*num_c + filaparedes->cord_c] == 0))
                                    {
                                        for (i = 0; i < num_salas; i++)
                                        {
                                            if (mapa_aux[(filaparedes->cord_l-1)*num_c + filaparedes->cord_c] == salas_id[i])
                                            {
                                                sala1 = i;
                                            }
                                            if (mapa_aux[(filaparedes->cord_l+1)*num_c + filaparedes->cord_c] == salas_id[i])
                                            {
                                                sala2 = i;
                                            }
                                        }
                                        if (sala1 != sala2)
                                        {
                                            e = EDGE(sala1, sala2, mapa_aux[filaparedes->cord_l*num_c + filaparedes->cord_c], (filaparedes->cord_l*num_c + filaparedes->cord_c));
                                            GRAPHinsertE(G, e);
                                        }
                                    }

                                    aux_free = filaparedes;
                                    filaparedes = filaparedes->next;
                                    free(aux_free);
                                }

                                int sala_de_p = 0; /* guarda o número que define a sala de p */
                                for (a = 0; a < num_salas; a++)
                                {
                                    if (mapa_aux[(p1l-1)*num_c + (p1c-1)] == salas_id[a])
                                    {
                                        sala_de_p = a;
                                    }
                                }

                                free(salas_id);
                                free(mapa_aux);

                                int *st;
                                st = (int*) malloc(sizeof(int)*G->V);
                                if (st == NULL)
                                    exit (0);
                                int *wt;
                                wt = (int*) malloc(sizeof(int)*G->V);
                                if (wt == NULL)
                                    exit (0);

                                GRAPHpfs(G, sala_de_p, st, wt, fp_out, num_c);
                                free(st);
                                free(wt);
                                GRAPHDestroy(G);
                            }
                        }
                    }

                    if (num_pecas_aux == 0 && free_pass == 0)
                    {
                        counter = 0;
                    }
                }
            }

            if (free_pass == 1)
            {
                if (num_pecas_aux > 0)
                {
                    num_pecas_aux--;
                }else
                {
                    counter_aux = 0;
                    counter = 0;
                    free_pass = 0;              
		        }  
            }
        }
    }
}
