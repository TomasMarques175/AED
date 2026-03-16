#include<stdio.h>
#include<stdlib.h>
#include <string.h>


int main() {


int num_c=0;
int num_l=0;
int lcord=0;
int ccord=0;
int linhacord=0;
int colunacord=0;
int vetor;

printf("omg:\n");

scanf("%d %d", &num_l,&num_c);


printf("omg2:\n");
scanf("%d %d", &lcord,&ccord);

vetor = (lcord-1)*num_c + (ccord -1 );

printf("array= %d\n", vetor);

linhacord= vetor/num_c +1 ;
printf("linha= %d\n",linhacord);

colunacord= vetor - ((linhacord-1)* num_c)+1;
printf("coluna= %d\n",colunacord);

 return EXIT_SUCCESS;
}   