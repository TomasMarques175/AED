/******************************************************************************
 * (c) 2010-2020 IST AED Team
 * Last modified: abl 2020-04-21
 *
 * NAME
 *   sortwords.c
 *
 * DESCRIPTION
 *   Main program for unique word finding and sorting with tables
 *
 * COMMENTS
 *   Code for preliminary distribution, to be completed
 ******************************************************************************/

#include <stdlib.h>
#include <string.h>
#include <stdio.h>


#include "word.h"

#define exch(A, B) {Item t = A; A = B; B = t; }

enum sort_order {ascending, descending};

enum sort_criteria {alphabetic, length, occurrences};


int OP_CNT = 0;     /* global variable, to simplify complexity assessment */


/******************************************************************************
 * sort ()
 *
 * Arguments: a - table of items to sort
 *            l, r - limits on table to consider
 *            less - item comparison function
 * Returns: (void)
 * Side-Effects: table is sorted in place
 *
 * Description: implements "some" sorting algorithm for abstract type (Item),
 *       using also an abstract type comparison function (*less)
 *           a[] - array of abstract type Item to be sorted
 *           l - index of first element in the array to be sorted
 *           r - last element of the array to be sorted
 *           (*less)(Item,Item) - abstract type comparison function
 *****************************************************************************/
/*
void sort(Item a[], int l, int r, int (*less) (Item, Item), int *OP_CNT)
{
   int i, j;
   *OP_CNT += 2;

   for (i = l; i <= r; i++) {
      *OP_CNT += 3;
      Item v;
      v= a[i];
      *OP_CNT += 2;
      j = i;
      *OP_CNT += 1;
      while (j > l && less(v, a[j - 1])) {
         *OP_CNT += 1;
         a[j] = a[j - 1];
         *OP_CNT += 3;
         j--;
         *OP_CNT += 1;
      }
      a[j] = v;
      *OP_CNT += 2;
   }
   return;
}
*/

int partition(Item a[], int l, int r, int (*less) (Item, Item), int *OP_CNT)
{
   int i, j;
   Item v;
   *OP_CNT += 3;

   v = a[r]; i = l-1; j = r;
   *OP_CNT += 4;

   for (;;)
   {
   while (less(a[++i], v));
   *OP_CNT += 3;
      while (less(v, a[--j]))
      {
         *OP_CNT += 3;
         *OP_CNT += 1;
         if (j == l) 
            break;
         *OP_CNT += 1;
         if (i >= j)
            break;
         exch(a[i], a[j]);
         *OP_CNT += 3;
      }
   }
   exch(a[i], a[r]);
   *OP_CNT += 3;
   return i;
}

void quicksort(Item a[], int l, int r, int (*less) (Item, Item), int *OP_CNT)
{
   int i;
   *OP_CNT += 1;

   *OP_CNT += 1;
   if (r <= l) return;

   i = partition(a, l, r, less, &OP_CNT);
   *OP_CNT += 1;
   quicksort(a, l, i-1, less, &OP_CNT);
   quicksort(a, i+1, r, less, &OP_CNT);
}


/******************************************************************************
* main ()
*
*****************************************************************************/

int main(int argc, char **argv)
{
   int TnumWords;              /* total number of words in input file */
   int numWords;               /* number of distint words in input file */
   Tabword tabword;              /* table holding the structure */

   /* default initialization for alfabetic order and ascending */
   enum sort_criteria criterio = alphabetic;
   enum sort_order sentido  = ascending;
   char *file = argv[1];

   argv++;             /* get past prog and file names */
   while (*(++argv)) {
      if (strcmp(*argv, "-alfabetica") == 0)
         criterio = alphabetic;
      else if (strcmp(*argv, "-ocorrencias") == 0)
         criterio = occurrences;
      else if (strcmp(*argv, "-comprimento") == 0)
         criterio = length;
      else if (strcmp(*argv, "-a") == 0)
         sentido = ascending;
      else if (strcmp(*argv, "-d") == 0)
         sentido = descending;
      else {
         fprintf(stderr, "Wrong arguments\n");
         exit(3);
      }
   }
   TnumWords = AllocWordArray(&tabword, file);
   printf("Total number of words: %d\n", TnumWords);

   numWords = FillInWordArray(tabword, file);
   printf("Number of different words = %d\n", numWords);

   OP_CNT = 0;

   /*  Call the sorting function using as argument the
       appropriate comparison function selected by user option */

   if ((criterio == alphabetic) && (sentido == ascending))
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessAlphabetica, &OP_CNT);
   }else if ((criterio == alphabetic) && (sentido == descending))
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessAlphabeticd, &OP_CNT);
   }else if ((criterio == occurrences) && (sentido == ascending))
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessNumUsesa, &OP_CNT);
   }else if ((criterio == occurrences) && (sentido == descending))
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessNumUsesd, &OP_CNT);
   }else if ((criterio == length) && (sentido == ascending))
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessLengtha, &OP_CNT);
   }else
   {
      quicksort((Item*) tabword, 0, numWords - 1, LessLengthd, &OP_CNT);
   }

   /* ---------------------------------------- */
   printf("Accesses count for sort: %d\n", OP_CNT);

   WriteFile(tabword, file, numWords);
   /* printf("Number of different words: %d\n", n_palavras); */

   /* -- Insert code to call functions to free allocated memory -- */

   /*==== TODO ====*/
   FreeWordArray(&tabword, numWords);

   /* ------------------------------------------------------------ */

   return 0;
}
