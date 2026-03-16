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

#include<stdio.h>
#include<stdlib.h>
#include<limits.h>

/* nossos includes */
#include"Item.h"
#include"LinkedList.h"
#include"graph.h"
#include"fila.h"

#define maxWT INT_MAX/2 /* define o número maximo possivel que é ir de uma sala para a outra */
#define P (wt[v] + ((Node*)getItemLinkedList(t))->custo)


/******************************************************************************
 *  Estruturas utlizadas para definir os grafos, as arestas e guardar variáveis
 *  auxiliares como é o caso do vértice do custo da parede e da posição da parede
 *****************************************************************************/
struct graph {int V; int E; LinkedList **adj;};
struct edge {int v; int w; int value; int wall;};
struct node {int nod; int custo; int parede;};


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
Edge *EDGE(int v, int w, int cost, int cord)
{
    Edge *e = (Edge*) malloc(sizeof(Edge));
    if (e == NULL)
        exit(0);
    e->v = v;
    e->w = w;
    e->value = cost;
    e->wall = cord;

    return e;
}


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
Graph *GRAPHinit(int V)
{
    int v;
    Graph *G = (Graph*) malloc(sizeof(Graph));
    if (G == NULL)
        exit(0);
    G->V = V;
    G->E = 0;
    G->adj = (LinkedList **) malloc(V * sizeof(LinkedList*));
    if (G->adj == NULL)
        exit (0);
    for (v = 0; v < V; v++)
        G->adj[v] = NULL;
    return G;
}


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
void GRAPHinsertE(Graph *G, Edge *e)
{
    int encontrou = 0;
    /* no caso de haver mais que uma sala a ligar 2 salas diferentes guardar apenas o menor valor */
    if (G->adj[e->v] != NULL && G->adj[e->w] != NULL) 
    {
        LinkedList *t;
        for (t = G->adj[e->v]; t != NULL; t = getNextNodeLinkedList(t))
        {
            if (((Node*)getItemLinkedList(t))->nod == e->w)
            {                
                if (((Node*)getItemLinkedList(t))->custo > e->value)
                {
                    ((Node*)getItemLinkedList(t))->parede = e->wall;
                    ((Node*)getItemLinkedList(t))->custo = e->value;
                }
                encontrou = 1;
            }
        }
        for (t = G->adj[e->w]; t != NULL; t = getNextNodeLinkedList(t))
        {
            if (((Node*)getItemLinkedList(t))->nod == e->v)
            {                
                if (((Node*)getItemLinkedList(t))->custo > e->value)
                {
                    ((Node*)getItemLinkedList(t))->parede = e->wall;
                    ((Node*)getItemLinkedList(t))->custo = e->value;
                }
                encontrou = 1;
            }
        }
        if (encontrou == 0)
        {
            Node *Nod1, *Nod2;
            Nod1 = (Node*) malloc(sizeof(Node));
            Nod2 = (Node*) malloc(sizeof(Node));
            Nod1->nod = e->v;
            Nod2->nod = e->w;
            Nod1->custo = e->value;
            Nod2->custo = e->value;
            Nod1->parede = e->wall;
            Nod2->parede = e->wall;
            G->adj[e->v] = insertUnsortedLinkedList(G->adj[e->v], (Item) Nod2);
            G->adj[e->w] = insertUnsortedLinkedList(G->adj[e->w], (Item) Nod1);
            G->E++;
        }
        encontrou = 0;
    }else
    {
        Node *Nod1, *Nod2;
        Nod1 = (Node*) malloc(sizeof(Node));
        Nod2 = (Node*) malloc(sizeof(Node));
        Nod1->nod = e->v;
        Nod2->nod = e->w;
        Nod1->custo = e->value;
        Nod2->custo = e->value;
        Nod1->parede = e->wall;
        Nod2->parede = e->wall;
        G->adj[e->v] = insertUnsortedLinkedList(G->adj[e->v], (Item) Nod2);
        G->adj[e->w] = insertUnsortedLinkedList(G->adj[e->w], (Item) Nod1);
        G->E++;
    }
    free(e);
}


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
void GRAPHpfs(Graph *G, int s, int st[], int wt[], FILE *fp_out, int num_c)
{
    int v, w, x;
    int broken_walls = 0;
    LinkedList *t;
    F *Fila, *New;
    F *Walls = NULL;
    Node *Nod;

    for (v = 0; v < G->V; v++)
    {
        st[v] = -1;
        wt[v] = maxWT;
    }

    Nod = (Node*) malloc(sizeof(Node));
    Nod->nod = 0;
    Fila = CreatNode((Item) Nod);
    wt[0] = 0;
    while (!Filaempty(Fila))
    {
        Fila = Filadelmin(Fila, &v);
        if (wt[v] != maxWT)
        {
            for (t = G->adj[v]; t != NULL; t = getNextNodeLinkedList(t))
            {
                if (wt[w = ((Node*)getItemLinkedList(t))->nod] > P)
                {
                    if (wt[w] == maxWT)
                    {
                        wt[w] = P;
                        st[w] = v;

                        Nod = (Node*) malloc(sizeof(Node));
                        Nod->nod = w;
                        Nod->custo = wt[w];
                        New = CreatNode((Item) Nod);
                        Fila = PutNodeOrd(Fila, New);   
                    }else
                    {
                        int custo;

                        wt[w] = P;
                        st[w] = v;

                        custo = wt[w];
                        Fila = Filadec(Fila, w, custo);
                    }
                }
            }
        }
    }
    /* Não é necessario libertar a fila pois a mesma é libertada ao longo do algoritmo */

    /* procura em st pelo menor caminho para ir da sala s até à sala 0 */
    int found = 0;
    for (x = s; x != st[x]; x = st[x])
    {
        if (st[s] == -1)
        {
            break;
        }else if (st[x] == -1)
        {
            found = 1;
            break;
        }
    }

    /* se o caminho for possivel à medida que se vai vendo o caminho vai se colocando os dados relativos à parede que liga ambas as paredes */
    if (found)
    {
        for (x = s; x != st[x]; x = st[x])
        {
            /* Tirar o local onde está a parede que preciamos de partir e o seu custo */
            for (t = G->adj[x]; t != NULL; t = getNextNodeLinkedList(t))
            {
                if (((Node*)getItemLinkedList(t))->nod == st[x])
                {
                    if (Walls == NULL)
                    {   
                        broken_walls++;
                        Nod = (Node*) malloc(sizeof(Node));
                        Nod->nod = ((Node*)getItemLinkedList(t))->nod;
                        Nod->custo = ((Node*)getItemLinkedList(t))->custo;
                        Nod->parede = ((Node*)getItemLinkedList(t))->parede;
                        Walls = CreatNode((Item) Nod);
                    }else
                    {
                        broken_walls++;
                        Nod = (Node*) malloc(sizeof(Node));
                        Nod->custo = ((Node*)getItemLinkedList(t))->custo;
                        Nod->parede = ((Node*)getItemLinkedList(t))->parede;
                        New = CreatNode((Item) Nod);
                        Walls = PutNode(Walls, New);
                    }
                }
            }
            if (st[x] == -1)
            {
                break;
            }
        }

        /* imprimir custo minimo que é ir da sala s à sala 0 */
        fprintf(fp_out, "%d\n", wt[s]);
        /* número de paredes partidas */
        fprintf(fp_out, "%d\n", broken_walls);

        while (!Filaempty(Walls))
        {   
            int linhacord; /* linha onde está a parede */
            int colunacord; /* coluna onde está a parede */

            linhacord = ((Node*)(FilagetItem(Walls)))->parede/num_c + 1;
            colunacord = ((Node*)(FilagetItem(Walls)))->parede - (linhacord-1)*num_c + 1;

            fprintf(fp_out, "%d %d %d\n", linhacord, colunacord, ((Node*)(FilagetItem(Walls)))->custo);

            Walls = Filadelmin(Walls, &v);
        }
        fprintf(fp_out, "\n\n");
    }else
    {
        fprintf(fp_out, "-1\n\n\n");
    }
}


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
void GRAPHDestroy(Graph *G)
{
    int v;
    LinkedList *Aux, *Aux_free;
    for (v = 0; v < G->V; v++)
    {
        Aux = G->adj[v];
        while (Aux != NULL)
        {
            Aux_free = Aux;
            Aux = getNextNodeLinkedList(Aux);
            free(getItemLinkedList(Aux_free));
            free(Aux_free);
        }
    }
    free(G->adj);
    free(G);
}
