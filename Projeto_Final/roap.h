/******************************************************************************
*
* NAME
*   roap.h
*
* DESCRIPTION
*   Apresenta as funções essenciais para a execução da 1ª e 2ª fase do projeto
*
******************************************************************************/

#ifndef roap_H_INCLUDED
#define roap_H_INCLUDED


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
void ler_ficheiro_fase1(FILE *fp_in, FILE *fp_out);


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
void ler_ficheiro_fase2(FILE *fp_in, FILE *fp_out);

#endif // roap_H_INCLUDED