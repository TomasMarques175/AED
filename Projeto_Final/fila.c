/******************************************************************************
 *
 * NAME
 *      fila.c
 *
 * DESCRIPTION
 *      Funções responsaveis pela criação e manipulação de listas utlizadas 
 *      depois como auxilio em outras funções
 *
 *****************************************************************************/

#include <stdlib.h>
#include <stdio.h>

#include"Item.h"
#include"fila.h"

/* estrutura de dados auxiliar com 2 variaveis para int */
struct node {int nod; int custo;};


/* estrutura de dados auxiliar com um pointer para Item com o principal objetivo 
de ser utilizado como uma struct e um ponteiro para o proximo elemneto da fila */
struct fila
{
    Item this;
    F *next;
};


/******************************************************************************
 * CreatNode ()
 *
 * Arguments: V - variavel de tipo abstarto
 * Returns: Fila - struct Fila com a variável V
 * Side-Effects: nenhum
 *
 * Description: cria uma struct do tipo Fila contendo a variável V
 *****************************************************************************/
F *CreatNode(Item v)
{
    F *Fila;
    Fila = (F*) malloc(sizeof(F));
    Fila->next = NULL;
    Fila->this = v;
    return Fila;
}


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
F* PutNode(F *Fila, F *New)
{
    New->next = Fila;
    Fila = New;
    return Fila;
}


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
F* PutNodeOrd(F *Fila, F *New)
{
    F *Aux;
    F *leftN, *rightN;

    Aux = Fila;

    /* se existir fila procurar onde colocar a nova node caso contrário a nova struct passa a ser a lista */
    if (Fila != NULL)
    {
        if (Fila->next == NULL)
        {
            if (((Node*)FilagetItem(Fila))->custo > ((Node*)FilagetItem(New))->custo)
            {
                New->next = Fila;
                Fila = New;
                return Fila;
            }else
            {
                Aux->next = New;
                return Fila;
            }
        }
        
        /* se a struct tiver mais que 2 elementos */
        if ((Aux != NULL) && ((Aux->next != NULL))) /* vamos agora procurar o melhor local para colocar w na fila, de acordo com o seu peso */
        {
            leftN = Aux;
            rightN = Aux->next;

            if (((Node*)FilagetItem(leftN))->custo > ((Node*)FilagetItem(New))->custo) /* se o primeiro elemento da fila tiver um peso maior inseri-mos a struct no inicio */
            {
                New->next = Fila;
                Fila = New;
                return Fila;
            }
            
            while(rightN != NULL) /* se tivermos que inserir no meio da lista procurar um elemento que seja maior que a struct que queremos inserir na fila */
            {
                if (((Node*)FilagetItem(rightN))->custo > ((Node*)FilagetItem(New))->custo)
                {
                    leftN->next = New;
                    New->next = rightN;
                    return Fila;
                }else{
                    leftN = leftN->next;
                    rightN = rightN->next;
                }
            }

            if (rightN == NULL) /* no caso de n encontrar-mos nenhuma strcut com peso superior ao da struct que pretende-mos inserir, a struct é colocada no fim da fila */
            {
                leftN->next = New;
                return Fila;
            }
        }
    }else
    {
        Fila = New;
    }
    return Fila;
}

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
F* Filadec(F *Fila, int w, int custo)
{
    F *Aux;
    F *leftN, *rightN;

    Aux = Fila;

    if (Fila != NULL)
    {
        F *Vertice;
        
        if (((Node*)FilagetItem(Fila))->nod != w) /* se a primeira struct tiver o valor de w n é preciso atualizar a sua posição na lista */
        {
            /* se o 1º argumento da fila não era w ent há pelo menos mais 1 argumento na fila */
            if ((Aux != NULL) && ((Aux->next != NULL))) /* no caso de w n estar na 1ª posição vamos realizar uma operação de procura pela lista até encontrar a struct com o valor de w */
            {
                leftN = Aux;
                rightN = Aux->next;

                while(rightN != NULL)
                {
                    if (((Node*)FilagetItem(rightN))->nod == w) /* se encontrarmos uma struct com o valor de w removemos da lista para adicionar novamente mais tarde no local certo, de acordo com o seu peso */
                    {
                        leftN->next = rightN->next;
                        rightN->next = NULL;
                        Vertice = rightN;
                    }else{
                        leftN = leftN->next;
                        rightN = rightN->next;
                    }
                }
            }
        }else
        {
            ((Node*)FilagetItem(Fila))->custo = custo;
            return Fila;
        }

        ((Node*)FilagetItem(Vertice))->custo = custo;

        Aux = Fila;

        if ((Aux != NULL) && ((Aux->next != NULL))) /* vamos agora procurar o melhor local para colocar w na fila, de acordo com o seu peso */
        {
            leftN = Aux;
            rightN = Aux->next;

            if (((Node*)FilagetItem(leftN))->custo > ((Node*)FilagetItem(Vertice))->custo) /* se o primeiro elemento da fila tiver um peso maior inseri-mos a struct que tiramos da fila no inicio */
            {
                Vertice->next = Fila;
                Fila = Vertice;
                return Fila;
            }
            
            while(rightN != NULL)
            {
                if (((Node*)FilagetItem(rightN))->custo > ((Node*)FilagetItem(Vertice))->custo) /* assim que encontrar-mos um elemento com um peso superior ao da struct que retirámos da lista, colocamos a struct removida antes da struct com maior peso encontrada */
                {
                    leftN->next = Vertice;
                    Vertice->next = rightN;
                    return Fila;
                }else{
                    leftN = leftN->next;
                    rightN = rightN->next;
                }
            }

            if (rightN == NULL) /* no caso de n encontrar-mos nenhuma strcut com peso superior ao da struct que pretende-mos inserir, a struct é colocada no fim da fila */
            {
                leftN->next = Vertice;
                return Fila;
            }
        }
    }
    return Fila;
}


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
int Filaempty(F *Fila)
{
    if(Fila == NULL)
        return 1;
    return 0;
}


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
F *Filadelmin(F *Fila, int *w)
{
    F *Aux;

    *w = ((Node*)FilagetItem(Fila))->nod;
    Aux = Fila;
    Fila = Fila->next;
    free(FilagetItem(Aux));
    free(Aux);

    return Fila;
}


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
Item FilagetItem(F *Fila)
{
    if(Fila == NULL)
        return NULL;

    return Fila->this;
}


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
F *FilagetNextNode(F *Fila)
{
  return ((Fila == NULL) ? NULL : Fila->next);
}