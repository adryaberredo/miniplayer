#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "lse.h"
/* M10: persistencia da biblioteca em arquivo texto, uma musica por linha:
 *   id;titulo;artista;duracao
 * Nao expoe nos da LSE nem grava ponteiros ou structs binarias. */

/* Grava a biblioteca (lista de t_musica*) em caminho, na ordem da lista.
 * 1 se todas as escritas e o fclose tiverem sucesso; 0 em erro (argumento
 * NULL, caminho vazio, registro invalido ou falha de E/S). Valida todos os
 * registros ANTES de abrir o arquivo. Nao altera a lista nem as musicas. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);

/* Le o arquivo e devolve uma NOVA lista que e dona das musicas (destruir com
 * lse_destruir(lista, musica_destruir)). NULL em qualquer erro, inclusive
 * arquivo inexistente ou invalido; nesse caso nada fica alocado. Arquivo de
 * zero bytes devolve lista vazia. */
t_lse *biblioteca_carregar(const char *caminho);
#endif
