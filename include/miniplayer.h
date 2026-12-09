#ifndef MINIPLAYER_H
#define MINIPLAYER_H

#include <stdio.h>

/* Mensagem de abertura do programa. */
void miniplayer_exibir_apresentacao(void);

/* M11: aplicacao de menu textual (reproducao simulada).
 * Le comandos de 'in', escreve em 'out' e persiste a biblioteca em 'caminho'
 * (formato M10). Devolve 0 se terminou normalmente (saida ou fim da entrada)
 * e 1 se nao conseguiu iniciar a sessao ou se a biblioteca nao pode ser salva
 * na saida. Nunca encerra por entrada invalida. */
int miniplayer_executar(FILE *in, FILE *out, const char *caminho);

#endif
