# Diário de bordo
## Missão M01 — 11/11
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: escrever `musica_criar` e `musica_destruir` em `src/musica.c`, usando alocação dinâmica, cópia segura de strings e liberação de memória, até o `test_musica` passar.
- O que implementamos: `musica_criar` faz `malloc` de uma `t_musica`, copia título e artista e guarda id e duração. Ela devolve `NULL` se título ou artista forem `NULL`, se a duração for negativa ou se o `malloc` falhar. `musica_destruir` recebe `void *` e chama `free` (aceita `NULL`).
- Decisão técnica e justificativa: os textos são copiados com `strncpy` e o `'\0'` é colocado à mão na última posição, para nunca passar dos buffers de 80 caracteres. A `musica_destruir` recebe `void *` para depois servir de callback no `lse_destruir`, já que a lista guarda cargas genéricas.
- Problema encontrado e solução: (1) o compilador reclamou de `-Wnewline-eof`, porque faltava uma quebra de linha no fim de `src/musica.c`; só adicionamos a linha. (2) Rodamos `make` dentro de `src/` e de `tests/` e deu "No rule to make target": o `Makefile` fica na raiz `miniplayer/`, então os comandos têm que ser rodados de lá.
- Evidências de testes: `make build/test_musica && ./build/test_musica` imprimiu `test_musica: OK`.
- Próxima ação: M02 — contratos dos TADs e `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir` em `src/lse.c`, com os papéis trocados.


## Missão M02 — 13/11
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: fazer a lista vazia em `src/lse.c` (`lse_criar`, `lse_tamanho`, `lse_primeiro`, `lse_destruir`) e passar no teste da M02 sem mexer no teste.
- O que implementamos: `lse_criar` aloca a lista com `inicio == NULL` e `tamanho == 0`; `lse_tamanho` e `lse_primeiro` só consultam, sem efeito colateral; `lse_destruir` anda pela lista liberando os nós e a própria lista, e só chama o callback da carga se ele não for `NULL`.
- Decisão técnica e justificativa: deixamos o `t_elem` escondido em `lse.c` e a carga como `void *`, para pilha e fila usarem a lista sem saber como ela é por dentro. Também tratamos `NULL` nas consultas e na destruição, para evitar acesso inválido.
- Problema encontrado e solução: as pastas das missões estavam na raiz do projeto, mas os Makefiles incrementais esperam `missoes/Mxx/`. Movemos `M02` e `M03` para `missoes/` e colocamos o bloco de integração no `Makefile`, como o guia do professor manda.
- Evidências de testes: antes de implementar, `make test_m02` falhou por causa dos stubs; depois, imprimiu `M02: teste de contrato passou.` e o `test_musica: OK` continuou passando.
- Próxima ação: M03 — percurso da LSE (`make test_m03`), com os papéis trocados de novo.


## Missão M03 — 16/11
- Integrantes e papéis: Hagata (codificou) e Adrya (revisou).
- Objetivo: fazer o encadeamento e o percurso da lista em `src/lse.c`: `lse_inserir_inicio`, `lse_percorrer` (nova, com `t_lse_visitar` em `lse.h`) e revisar o `lse_destruir`, até o `make test_m03` passar.
- O que implementamos: `criar_no` (função interna que aloca um nó); `lse_inserir_inicio` (liga o novo nó ao antigo primeiro, só depois atualiza `inicio` e aumenta `tamanho`); `lse_percorrer` (laço de `inicio` até `NULL`, chamando o callback com a carga). Também completamos os testes do esqueleto (`test_m03.c`): lista vazia, 1 e 3 elementos (ordem inversa à inserção), carga `NULL`, cargas `int` e `t_musica`, destruição com callback e `lse_inserir_inicio(NULL, ...)`.
- Decisão técnica e justificativa: aceitar carga `NULL` (um nó continua sendo um nó), deixando registrado que `lse_primeiro` fica ambíguo nesse caso. `t_elem` segue em `lse.c` e o callback recebe só a carga.
- Problema encontrado e solução: (1) o enunciado fala em `lse_percorrer(..., t_visitar)`, mas o `typedef` se chama `t_lse_visitar`; usamos `t_lse_visitar` nos dois lugares. (2) Os testes do kit começam com `assert(1==0)` de propósito, então a dupla precisava preenchê-los.
- Evidências de testes: `make test_m03` imprimiu `M03: todos os testes passaram.`
- Próxima ação: M04 — `lse_inserir_fim`, `lse_buscar`, `lse_remover` e `lse_remover_inicio`.


## Missão M04 — 18/11
- Integrantes e papéis: Hagata (codificou) e Adrya (revisou).
- Objetivo: fazer inserção no fim, busca por chave com callback e remoção (por chave e do início), sem quebrar nada da M01 à M03.
- O que implementamos: `lse_inserir_fim` (anda até o último nó, O(n)); `lse_buscar` (devolve a primeira carga com `comparar == 0`); `lse_remover` (usa `anterior` e `atual`, trata cabeça, meio e cauda, libera só o nó e devolve a carga); `lse_remover_inicio`. Completamos o `test_m04.c`: inserção em lista vazia e não vazia, busca de primeiro/meio/último/ausente, remoção de meio/fim/início/único/inexistente, chave duplicada e remoção seguida de reinserção.
- Decisão técnica e justificativa: o `lse_remover` não libera a carga porque a lista não sabe quem é o dono dela; quem chama `musica_destruir` é a biblioteca. Não usamos cargas `NULL` em busca e remoção, já que se confundiriam com "não encontrado".
- Problema encontrado e solução: (1) o `test_m04.c` do kit usava `t_musica` sem declarar e não compilava; trocamos por `musica_t`, o tipo que o próprio teste define e que o comparador usa (nenhuma asserção foi mexida para esconder defeito). (2) O enunciado cita `t_comparador_lse`, mas o `lse.h` usa `t_comparador`; ficamos com `t_comparador`.
- Evidências de testes: `make test_m04` imprimiu `M04: todos os testes passaram.`; `make test_missoes` rodou M02, M03 e M04.
- Próxima ação: M05 — `lse_inserir_ordenado` e mais testes.


## Missão M05 — 23/11
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: fazer `lse_inserir_ordenado` com comparador genérico em `src/lse.c`, cuidando de `tamanho`, `inicio` e do encapsulamento do `t_elem`, e passar no `make test_m05` sem regressão de M02 a M04.
- O que implementamos: `lse_inserir_ordenado` aloca o nó com `criar_no`, usa `anterior` e `atual` para achar a posição (anda enquanto `comparar(atual->carga, nova) <= 0`), liga o novo nó e atualiza `inicio` ou `anterior->prox`. Retorna 0 e não altera a lista se `lista` ou `comparar` forem `NULL`, ou se o `malloc` falhar. Completamos o `test_m05.c`: lista vazia, início, meio e fim, duplicados estáveis, todos iguais, argumentos inválidos sem alterar a lista, remoção e reinserção, e registros `musica_t` ordenados por `id`.
- Decisão técnica e justificativa: usamos `<= 0` no laço para a inserção ser estável (os iguais ficam na ordem de chegada). O nó é alocado antes de mexer nos ponteiros, então um `malloc` que falha não estraga a lista. Não copiamos a carga, porque a biblioteca é dona das músicas. Também não colocamos o ponteiro `fim`, que fica para a M08.
- Problema encontrado e solução: (1) o enunciado cita `t_lse_comparador`, mas o `lse.h` usa `t_comparador`; mantivemos `t_comparador`. (2) O `test_m05.c` do kit começava com `assert(1==0)` e tinha funções vazias; a dupla completou os testes (nenhuma asserção foi enfraquecida para esconder defeito). (3) Não simulamos falha de `malloc`; a garantia de "lista intacta" vem da ordem das operações (alocar antes de ligar) e foi conferida lendo o código.
- Evidências de testes: `make test_m05` falhou com o kit original (`assert(1==0)`) e, depois da implementação, imprimiu `M05: todos os testes passaram.`; `make test_missoes` rodou M02, M03, M04 e M05; `test_musica` e `test_lse` continuam `OK`. Também compilamos com `-fsanitize=address,undefined`, sem erros.
- Próxima ação: M06 — pilha como especialização da lista (25/11), reaproveitando `lse_inserir_inicio` e `lse_remover_inicio`.


## Missão M06 — 25/11
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: implementar a pilha LIFO em `src/pilha.c` por composição com a LSE, sem copiar código de encadeamento, e fazer `make test_m06` passar sem regressão em M02–M05.
- O que implementamos: `pilha_criar` (aloca a pilha e chama `lse_criar`; se a lista falhar, libera a pilha e devolve `NULL`), `pilha_empilhar` (delega a `lse_inserir_inicio`), `pilha_desempilhar` (delega a `lse_remover_inicio`, devolve a carga sem liberar), `pilha_topo` (delega a `lse_primeiro`) e `pilha_destruir` (repassa o callback a `lse_destruir` e libera a pilha). Adicionamos ao `test_m06.c` a função `intercalacao`, que mistura empilhar, desempilhar e topo (inclui o cenário A, B, C, topo, desempilhar, D) e reutiliza a pilha depois de esvaziada.
- Decisão técnica e justificativa: a pilha só tem um campo, `t_lse *lista`, e usa apenas a interface pública da lista, então `t_elem` continua privado a `lse.c`. O topo é o início da lista porque assim empilhar e desempilhar ficam O(1). Não validamos carga `NULL` na pilha: o enunciado manda usar cargas não nulas, já que `NULL` se confunde com pilha vazia. Para o histórico, a destruição usará callback `NULL`, pois as músicas são da biblioteca.
- Problema encontrado e solução: ao implementar `pilha_destruir`, esquecemos o `free` da struct da pilha (só chamamos `lse_destruir`). O `test_m06` passou mesmo assim, porque as asserções não detectam vazamento; só o `leaks` acusou memória não liberada. Corrigimos acrescentando o `free(p)` depois de `lse_destruir` e rodamos o teste de novo, que continuou passando e sem vazamentos.
- Evidências de testes: `make test_m06` falhou com os stubs originais (`Assertion 'p' failed` em `lifo`) e, depois da implementação, imprimiu `M06: todos os testes passaram.`; `make test_missoes` executou M02 a M06; `test_musica`, `test_lse` e `test_pilha` continuam `OK`. Compilado também com `-fsanitize=address,undefined`, sem erros.
- Próxima ação: M07 — histórico de reprodução (27/11), usando a pilha para recuperar a música mais recente.