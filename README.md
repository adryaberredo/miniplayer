# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo em C da disciplina Algoritmos e Estrutura de Dados I ministrada pelo professor Cesar Melo. Reprodução **simulada**.
- Integrantes:
  * Adrya Vieira
  * Hágata Rodrigues

## Compilação
`make` e `./build/miniplayer [arquivo]`.

## Testes
`make test`. Os testes unitários incluem a aplicação integrada (`test_app`) e os módulos de M01 a M10. Para rodar um teste isolado: `make build/test_musica && ./build/test_musica`.

## Estado atual
- **M02 a M11 concluídas:**
  - Lista (`src/lse.c`): `lse_criar/tamanho/primeiro/destruir`, `lse_inserir_inicio`, `lse_percorrer`, `lse_inserir_fim` (O(1), com ponteiro `fim` privado desde a M08), `lse_buscar`, `lse_remover`, `lse_remover_inicio` e `lse_inserir_ordenado`.
  - Pilha (`src/pilha.c`): `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir`, por composição com a LSE (o topo é o início da lista).
  - Controlador (`src/player.c`, M07): `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`, com duas pilhas independentes (histórico e avanço). O player só referencia as músicas, nunca as libera.
  - Fila (`src/fila.c`, M08): `fila_criar`, `fila_enfileirar`, `fila_desenfileirar`, `fila_frente` e `fila_destruir`, por composição com a LSE (frente = início, fim da fila = fim da lista).
  - Fila no controlador (`src/player.c`, M09): `player_enfileirar`, `player_proxima` e `player_proximo`. A fila é independente do histórico e do avanço: só `player_proximo` consome a fila; `anterior`, `avancar` e `player_reproduzir` não.
  - Persistência (`src/persistencia.c`, M10): `biblioteca_salvar` e `biblioteca_carregar`, arquivo texto `id;título;artista;duração`, uma música por linha. Só a biblioteca é persistida (fila, histórico e música atual não).
  - Aplicação (`src/miniplayer.c`, M11): menu textual (cadastrar, listar, localizar, selecionar, enfileirar, próxima, anterior, avançar, salvar, carregar). `make` e `./build/miniplayer [arquivo]` (padrão `biblioteca.txt`): ao sair a biblioteca é salva e, na próxima execução, recuperada.
  - Rode `make test_missoes` (ou `make test_m02` ... `make test_m10`). `make test` roda os testes unitários: `test_musica`, `test_lse`, `test_lse_fim`, `test_pilha`, `test_fila` e `test_player`.
- Demonstração (M09 e M10): `make demo`, depois `./build/demo m09`; `./build/demo salvar build/biblioteca.txt` e, em outra execução, `./build/demo carregar build/biblioteca.txt`.
- Verificação extra opcional de falha de alocação (Linux/GNU ld): comando no cabeçalho de `tests/inj_falha_alocacao.c`.
- Próxima: M12 (apresentação, 09/12).
- Como executar (a partir da pasta `miniplayer/`): `make build/test_musica && ./build/test_musica`.

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`; o player usa só `pilha_*`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.
- O player (M07) guarda só ponteiros para músicas e `player_destruir` nunca as libera. A fila devolve a carga em `fila_desenfileirar` sem liberar; `fila_destruir(fila, NULL)` libera só nós.
- A pilha guarda só o ponteiro da carga, sem copiá-la; `pilha_desempilhar` devolve a carga sem liberar. `pilha_destruir(pilha, NULL)` libera apenas nós, lista e pilha, e é o que o histórico deve usar, pois as músicas pertencem à biblioteca.