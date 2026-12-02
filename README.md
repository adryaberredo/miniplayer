# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Compilação
`make` e `./build/miniplayer`.

## Testes
`make test`. **ATENÇÃO:** os testes estão preparados para falhar até que os stubs sejam implementados. Isso é intencional. Comece com `make build/test_musica && ./build/test_musica`.

## Estado atual
- **M02, M03, M04, M05 e M06 concluídas:**
  - Lista (`src/lse.c`): `lse_criar/tamanho/primeiro/destruir`, `lse_inserir_inicio`, `lse_percorrer`, `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio` e `lse_inserir_ordenado`.
  - Pilha (`src/pilha.c`): `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir`, feitas por composição com a LSE (o topo é o início da lista).
  - Rode `make test_missoes` (ou `make test_m02`, `make test_m03`, `make test_m04`, `make test_m05`, `make test_m06`); `test_lse` e `test_pilha` também passam.
- `test_fila` segue falhando de propósito até a missão correspondente (M08).
- Como executar (a partir da pasta `miniplayer/`): `make build/test_musica && ./build/test_musica`.

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.
- A pilha guarda só o ponteiro da carga, sem copiá-la; `pilha_desempilhar` devolve a carga sem liberar. `pilha_destruir(pilha, NULL)` libera apenas nós, lista e pilha, e é o que o histórico deve usar, pois as músicas pertencem à biblioteca.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.
