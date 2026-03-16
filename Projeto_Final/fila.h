/******************************************************************************
 *
 * NAME
 *      fila.h
 *
 * DESCRIPTION
 *      header com todas as funções de manipulação de listas necessarias para 
 *      a criação e manipulação das filas
 *   
 *
 *****************************************************************************/

#ifndef filaHeader
#define filaHeader

/* nossos includes */
#include"Item.h"
#include"LinkedList.h"
#include"graph.h"

/* estrutura de dados utilizada para definir a lista auxiliar */
typedef struct fila F;


/******************************************************************************
 * CreatNode ()
 *
 * Arguments: V - variavel de tipo abstarto
 * Returns: Fila - struct Fila com a variável V
 * Side-Effects: nenhum
 *
 * Description: cria uma struct do tipo Fila contendo a variável V
 *****************************************************************************/
F *CreatNode(Item v);


/******************************************************************************
 * PutNode ()
 *
 * Arguments: Fila - struct do tipo fila
 *            New - struct do tipo fila
 * Returns: Fila - nova lista que agora tem o elemento New adicionada
 * Side-Effects: nenhum
 *
 * Description: Adiciona a struct New ao inico da fila e atualiza o ponteiro 
 *              fila para a nova ponta da fila
 *****************************************************************************/
F* PutNode(F *Fila, F *New);


/******************************************************************************
 * PutNodeOrd ()
 *
 * Arguments: Fila - struct do tipo fila
 *            New - struct do tipo fila
 *         
 * Returns: Fila - struct Fila com novem ordem
 * Side-Effects: nenhum
 *
 * Description: percorre lista até encontrar um local onde o peso da nova struct 
 *              é menor que o peso das seguintes 
 *             
 *****************************************************************************/
F* PutNodeOrd(F *Fila, F *New);


/******************************************************************************
 * Filadec ()
 *
 * Arguments: Fila - struct do tipo fila
 *            w - inteir
 *            custo - inteiro 
 *         
 * Returns: Fila - struct Fila com novem ordem
 * Side-Effects: nenhum
 *
 * Description: atualiza a posição da struct com o valor da sala igual a w se 
 *              esta já existir caso contrario cria uma struct do tipo fila e 
 *              mete na fila de acordo com o peso da struct 
 *****************************************************************************/
F* Filadec(F *Fila, int w, int custo);


/******************************************************************************
 * Filaempty ()
 *
 * Arguments: Fila - struct do tipo fila
 *         
 * Returns: 1 ou 0 - inteiro que indica se a fila está vazia ou não
 * Side-Effects: nenhum
 *
 * Description: Vê se a fila está vazia. No caso de ser verdade retorna 1 caso 
 *              contrário retorna 0
 *****************************************************************************/
int Filaempty(F *Fila);


/******************************************************************************
 * Filadelmin ()
 *
 * Arguments: Fila - struct do tipo fila
 *            w - inteiro passado por referência
 * Returns: Fila - struct Fila
 * Side-Effects: altera o valor de w
 *
 * Description: mete o valor da struct que aponta para o inicio da fila na 
 *              variavel w e devolve o ponteiro atualizado da Fila
 *****************************************************************************/
F* Filadelmin(F *Fila, int *w);


/******************************************************************************
 * FilagetItem ()
 *
 * Arguments: Fila - struct do tipo fila
 * Returns: Fila->this se Fila for diferente de NULL
 * Side-Effects: nenhum
 *
 * Description: recebe uma estrutura do tipo fila e retorna this no caso de 
 *              Fila não ser igual a NULL
 *****************************************************************************/
Item FilagetItem(F *Fila);


/******************************************************************************
 * FilagetNextNode ()
 *
 * Arguments: Fila - struct do tipo fila
 * Returns: Fila->next se Fila for diferente de NULL
 * Side-Effects: nenhum
 *
 * Description: recebe uma estrutura do tipo fila e retorna a estrutura seguinte
 *              de Fila ou NULL
 *****************************************************************************/
F * FilagetNextNode(F *Fila);

/* End of: Protect multiple inclusions   */
                           
#endif