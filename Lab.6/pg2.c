#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "LinkedList.h"
#include "defs.h"

int comparisonItemFnt(Item a, Item b)
{
    if(a>b)return 2;
    if(a<b)return -2;

    return 0;
}


FILE *OpenFile(char *name, char *mode)
{
   FILE *fp=NULL;

   fp = fopen(name, mode);
   if (fp == NULL) {
      fprintf(stderr, "Error: Unable to open file '%s'\n.", name);
      exit(EXIT_FAILURE);
   }
   return fp;
}
    


/*********************************************************
 *                                                       * 
 *                                                       *
 *                                                       * 
 *                                                       * 
*********************************************************/ 
void freeItemFnt(Item aux)
{
    free(aux);
    return;
}


/*********************************************************
 *                                                       * 
 *                                                       *
 *                                                       * 
 *                                                       * 
*********************************************************/ 
typedef struct Node
{
    int nod;
    int custo;

}node;




/*********************************************************
 *                                                       * 
 *                                                       *
 *                                                       * 
 *                                                       * 
*********************************************************/ 



int main(int argc, char **argv){

    FILE *fp_in=NULL, *fp_out=NULL;
    char *filename_in= NULL, *filename_out=NULL;

    int point, V=0, E=0, v, w, custo, length, nod1,nod2; /*******/
    LinkedList *aux = initLinkedList(),*aux1 = initLinkedList();
    LinkedList **adj=NULL;
    node *Nod1=NULL,*Nod2=NULL;
    int err=0;


    if (argc != 2 || strstr(argv[1], ".edge") == NULL)
    {
        exit(EXIT_FAILURE);
    }

    filename_in = argv[1];

    for (v = 0; v <= strlen(filename_in); v++)
    {
        if (filename_in[v] == '.'){
            point = v;
        }
    }

    filename_out = (char *)calloc((point + strlen(".ladj") + 1), sizeof(char));
    strncpy(filename_out, filename_in, point);
    strcat(filename_out, ".ladj");

    fp_in = OpenFile( filename_in, "r");

    
    fscanf(fp_in,"%d",&V);
    fscanf(fp_in,"%d",&E);
  
    adj=(LinkedList **)calloc( V, sizeof(*adj));

    for (v = 0; v < V; v++)
        adj[v] = initLinkedList();


    for(v=0;v<E;v++)
    {
        Nod1=(node*)malloc(sizeof(node));
        Nod2=(node*)malloc(sizeof(node));

        fscanf(fp_in,"%d %d %d", &nod1, &nod2, &custo);

        Nod1->nod=nod1;
        Nod2->nod=nod2;
        Nod1->custo=Nod2->custo=custo;
        
        adj[nod1] = insertSortedLinkedList(adj[nod1], (Item) Nod2, comparisonItemFnt, &err);
        adj[nod2] = insertSortedLinkedList(adj[nod2], (Item) Nod1, comparisonItemFnt, &err); 
    }
    fclose(fp_in);

    fp_out=OpenFile(filename_out,"w");
    fprintf(fp_out,"%d\n",V);

    for(v=0;v<V;v++){
        aux=adj[v];
        length = lengthLinkedList(adj[v]);
        for(w=0;w<length;aux = getNextNodeLinkedList(aux),w++){
            aux1 = getItemLinkedList(aux);
            fprintf(fp_out,"%d:%d ",((node*)aux1)->nod,((node*)aux1)->custo);
        }  
        fprintf(fp_out,"-1\n");
    }

    fclose(fp_out);
    free(filename_out);
    for(v=0;v<V;v++){
        freeLinkedList(adj[v],freeItemFnt);
    }
    free(adj);


    return EXIT_SUCCESS;
}
