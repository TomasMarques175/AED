/******************************************************************************
 *
 * NAME
 *      graph.h
 *
 * DESCRIPTION
 *      header do file graph.c que apresenta todas as funções de manipulação 
 *      dos grafos
 *
 *
 *  Implementation details:
 *      o grafo apresenta uma lista de adjacências e todas as funções são 
 *      utilizadas com base num grafo com lista de adjacências
 *
 *****************************************************************************/

#ifndef graphHeader
#define graphHeader

/* nossos includes */
#include"Item.h"
#include"LinkedList.h"


/******************************************************************************
 *  Estruturas utlizadas para definir os grafos, as arestas e guardar variáveis
 *  auxiliares como é o caso do vértice do custo da parede e da posição da parede
 *****************************************************************************/
typedef struct edge Edge;
typedef struct graph Graph;
typedef struct node Node;


/******************************************************************************
 * EDGE ()
 *
 * Arguments: v, w - números das salas
 *            cost - custo da parede que as liga
 *            cord - posição no mapa da parede
 * Returns: e - struct edge com os valores passados como argumentos na função
 * Side-Effects: nenhum
 *
 * Description: cria uma edge com os valores passados como referencia na função
 *              que servem posteriormente para a construção do grafo
 *****************************************************************************/
Edge *EDGE(int v, int w, int cost, int cord);


/******************************************************************************
 * GRAPHinit ()
 *
 * Arguments: V - número de salas no labirinto
 * Returns: G - Grafo que tem todas as salas do labirinto
 * Side-Effects: nenhum
 *
 * Description: inicializa o grafo responsavel por representar as diferentes salas
 *              com as paredes de menor custo que as separam 
 *****************************************************************************/
Graph *GRAPHinit(int V);


/******************************************************************************
 * GRAPHinsertE ()
 *
 * Arguments: G - Grafo que tem todas as salas do labirinto
 *            e - aresta com os valores das salas que estão ligadas por uma 
 *            parede cinzenta
 * Returns: (void)
 * Side-Effects: altera o grafo e liberta a memoria alocada para a criação da aresta
 *
 * Description: insere no grafo para os vertices correspondentes a duas salas 
 *              ligadas por uma parede o seu custo e a posição da parede
 *****************************************************************************/
void GRAPHinsertE(Graph *G, Edge *e);


/******************************************************************************
 * GRAPHpfs ()
 *
 * Arguments: G - Grafo que tem todas as salas do labirinto
 *            s - número do vertice no grafo a que corresponde a sala do ponto
 *            a que queremos chegar vindos da origem
 *            st - shortest path tree - união dos caminhos mais curtos do ponto 0
 *            a qualquer outro ponto se possivel   
 *            wt - indica a custo que é ir de uma certa sala até à sala 0
 *            fp_out - ficheiro de saida para o qual são escritos os resultados
 *            num_c - número de colunas do labirinto
 * Returns: (void)
 * Side-Effects: nenhum
 *
 * Description: utiliza o algoritmo de Dijkstra para procurar o custo minimo 
 *              que é ir da sala de s até à origem do labirinto(primeira sala)
 *****************************************************************************/
void GRAPHpfs(Graph *G, int a, int st[], int wt[], FILE *fp_out, int num_c);


/******************************************************************************
 * GRAPHDestroy ()
 *
 * Arguments: G - Grafo que tem todas as salas do labirinto
 * Returns: (void)
 * Side-Effects: elimina o grafo G
 *
 * Description: liberta toda a memoria alocada para a construção do grafo 
 *              incluindo o próprio grafo
 *****************************************************************************/
void GRAPHDestroy(Graph *G);

/* End of: Protect multiple inclusions   */
                           
#endif