# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | criação com dados válidos (1, "Teste", "Artista", 180) | ponteiro não nulo e campos com os valores recebidos | ponteiro não nulo, campos corretos; `test_musica: OK` | passou |
| T02 | M01 | musica_criar | título igual a NULL | devolve NULL | devolveu NULL | passou |
| T03 | M01 | musica_criar | artista igual a NULL | devolve NULL | devolveu NULL | passou |
| T04 | M01 | musica_criar | duração negativa (-1) | devolve NULL | devolveu NULL | passou |
| T05 | M01 | musica_criar | título com 199 caracteres (o buffer comporta 80) | título cortado em 79 caracteres, terminado em '\0', sem ultrapassar o buffer | strlen = 79; nenhum erro no AddressSanitizer | passou |
| T06 | M01 | musica_criar | duração igual a 0 | aceita e guarda 0 | música criada com duração 0 | passou |
| T07 | M01 | musica_destruir | ponteiro NULL | não faz nada e não falha | sem falha | passou |
| T08 | M01 | musica_destruir | música válida, criada com `musica_criar` | memória liberada, sem vazamento | nenhum erro no AddressSanitizer | passou |
| T09 | M02 | lse_criar | chamada de `lse_criar()` com os stubs originais | lista válida (não nula) | falhou: `lse_criar` ainda devolvia NULL (antes da implementação) | falhou (esperado) |
| T10 | M02 | lse_criar / lse_tamanho / lse_primeiro / lse_destruir | lista recém-criada; tamanho 0; primeiro NULL; destruição sem callback | lista não nula, tamanho 0, primeiro NULL e destruição sem erro | `M02: teste de contrato passou.` | passou |
| T11 | M02 | regressão M01 | `make build/test_musica && ./build/test_musica` depois de alterar `lse.c` | `test_musica: OK` | `test_musica: OK` | passou |
| T12 | M03 | lse_tamanho / lse_primeiro / lse_percorrer | lista vazia | tamanho 0, primeiro NULL e nenhuma visita | conforme o esperado | passou |
| T13 | M03 | lse_percorrer | `lista == NULL` e `callback == NULL` | nada acontece e não há falha | sem falha | passou |
| T14 | M03 | lse_inserir_inicio | 1 elemento (int) | tamanho 1, primeiro correto e 1 visita | conforme o esperado | passou |
| T15 | M03 | lse_inserir_inicio | inserção de 3 elementos: a, b, c | percurso c, b, a (LIFO); primeiro = c; tamanho 3 | conforme o esperado | passou |
| T16 | M03 | lse_inserir_inicio | carga NULL | retorna 1; tamanho 1; callback chamado 1 vez, com NULL | conforme o esperado | passou |
| T17 | M03 | lse_inserir_inicio | cargas `int` e `t_musica` | a mesma lista funciona com os dois tipos | conforme o esperado | passou |
| T18 | M03 | lse_destruir | 3 cargas no heap e callback `free` | callback chamado 3 vezes e sem vazamento | `destruidos == 3`; nenhum erro no AddressSanitizer | passou |
| T19 | M03 | lse_inserir_inicio | `lista == NULL` | retorna 0, sem acesso inválido | retornou 0 | passou |
| T20 | M04 | lse_inserir_fim | inserção em lista vazia e depois em lista com elementos (a, b, c) | ordem a, b, c; tamanho 3 | conforme o esperado | passou |
| T21 | M04 | lse_buscar | chaves do primeiro, do meio e do último | devolve a carga correta (o mesmo ponteiro guardado na lista) | conforme o esperado | passou |
| T22 | M04 | lse_buscar | chave inexistente; conferência da lista depois das buscas | NULL e lista inalterada | conforme o esperado | passou |
| T23 | M04 | lse_remover | remoção do meio, do fim e do início | devolve a carga, religa os nós e o tamanho fica correto a cada passo | conforme o esperado | passou |
| T24 | M04 | lse_remover | único elemento | devolve a carga e a lista fica vazia (primeiro NULL, tamanho 0) | conforme o esperado | passou |
| T25 | M04 | lse_remover | chave inexistente ou lista vazia | NULL e lista inalterada | conforme o esperado | passou |
| T26 | M04 | lse_remover | chave duplicada (5, 5, 8) | remove apenas a primeira ocorrência; a segunda ainda é encontrada | conforme o esperado | passou |
| T27 | M04 | lse_remover_inicio | lista vazia; lista com elementos, removendo até esvaziar | NULL na lista vazia; cargas devolvidas na ordem; NULL ao final | conforme o esperado | passou |
| T28 | M04 | lse_remover + lse_inserir_* | remoção seguida de reinserção (fim e início) | ordem e tamanho corretos | conforme o esperado | passou |
| T29 | M04 | lse_buscar / lse_remover | registros `musica_t` (tipo definido no teste) comparados por `id` | música 22 encontrada e removida; sobra a 11 | conforme o esperado | passou |
| T30 | M04 | todas | lista NULL, callback NULL e lista vazia | NULL/0 sem acesso inválido e lista inalterada | conforme o esperado | passou |
| T31 | M03/M04 | regressão M01–M02 | `make test_m02`, `test_musica`, `test_lse` | continuam passando | `M02: teste de contrato passou.`, `test_musica: OK`, `test_lse: OK` | passou |
| T32 | M05 | lse_inserir_ordenado | lista vazia; inserção do 20 | primeiro = 20; tamanho 1 | conforme o esperado | passou |
| T33 | M05 | lse_inserir_ordenado | inserção do 10 antes do 20 (início) | ordem 10, 20; primeiro = 10 | conforme o esperado | passou |
| T34 | M05 | lse_inserir_ordenado | inserção do 30 (fim) | ordem 10, 20, 30 | conforme o esperado | passou |
| T35 | M05 | lse_inserir_ordenado | inserção do 25 (meio, entre 20 e 30) | ordem 10, 20, 25, 30; tamanho 4 | conforme o esperado | passou |
| T36 | M05 | lse_inserir_ordenado | novo menor (5) e novo maior (99) que todos | ordem 5, 10, 20, 25, 30, 99; tamanho 6; primeiro = 5 | conforme o esperado | passou |
| T37 | M05 | lse_inserir_ordenado | duplicados: a(10), b(10), c(5), d(10) | ordem c, a, b, d (iguais mantêm a ordem de chegada) | conforme o esperado | passou |
| T38 | M05 | lse_inserir_ordenado | três valores iguais: x, y, z | ordem x, y, z (inserção estável) | conforme o esperado | passou |
| T39 | M05 | lse_inserir_ordenado | `lista == NULL` | retorna 0, sem acesso inválido | retornou 0 | passou |
| T40 | M05 | lse_inserir_ordenado | `comparar == NULL` (lista com elementos e lista vazia) | retorna 0; lista inalterada (tamanho e ordem) | conforme o esperado | passou |
| T41 | M05 | lse_inserir_ordenado + lse_remover/lse_remover_inicio/lse_buscar | remoção e reinserção; esvaziar a lista e inserir; busca | lista continua ordenada, com tamanho correto, e a busca encontra a carga | conforme o esperado | passou |
| T42 | M05 | lse_inserir_ordenado | registros `musica_t` fora de ordem, critério `id` | lista ordenada por `id`, guardando o ponteiro (sem cópia) | conforme o esperado | passou |
| T43 | M05 | regressão M01–M04 | `make test_missoes`, `test_musica`, `test_lse` | continuam passando | `M02`, `M03`, `M04` e `M05` passaram; `test_musica: OK`; `test_lse: OK` | passou |
| T44 | M05 | validação dos testes | defeitos introduzidos de propósito em `lse_inserir_ordenado` (ver abaixo) | `test_m05` falha em cada um | os 9 defeitos foram detectados | passou |
| T45 | M06 | pilha_criar | chamada de `pilha_criar()` com os stubs originais | pilha válida (não nula) | falhou: `Assertion 'p' failed` em `lifo` (antes da implementação) | falhou (esperado) |
| T46 | M06 | pilha_criar / pilha_topo / pilha_desempilhar | pilha recém-criada | pilha não nula; topo NULL; desempilhar NULL | conforme o esperado | passou |
| T47 | M06 | pilha_empilhar / pilha_topo / pilha_desempilhar | empilhar a, b; consultar topo duas vezes; desempilhar; empilhar c | topo = b nas duas consultas (não destrutivo); sai b; depois c, a e NULL (LIFO) | conforme o esperado | passou |
| T48 | M06 | pilha_empilhar / pilha_topo | reutilizar a pilha depois de esvaziada (empilhar a) | topo = a | conforme o esperado | passou |
| T49 | M06 | pilha_criar / pilha_empilhar | duas pilhas independentes (p com a, q com b) | desempilhar em p devolve a; topo de q continua b | conforme o esperado | passou |
| T50 | M06 | pilha_destruir | 3 cargas no heap; desempilhar uma (liberada pelo teste); destruir com callback `liberar` | callback chamado 2 vezes; carga desempilhada continua válida; sem vazamento | conforme o esperado | passou |
| T51 | M06 | pilha_destruir | pilha vazia destruída com callback | callback não é chamado | conforme o esperado | passou |
| T52 | M06 | todas | pilha NULL em empilhar, topo, desempilhar e destruir | 0 / NULL / NULL / sem falha | conforme o esperado | passou |
| T53 | M06 | pilha_empilhar / pilha_desempilhar / pilha_topo | teste próprio: A, B, C, topo, desempilhar, D; esvaziar e reutilizar | saída D, B, A, depois NULL; reutilização correta | conforme o esperado | passou |
| T54 | M06 | regressão M01–M05 | `make test_missoes`, `test_musica`, `test_lse`, `test_pilha` | continuam passando | `M02` a `M06` passaram; `test_musica: OK`; `test_lse: OK`; `test_pilha: OK` | passou |
| T55 | M07 | player_reproduzir / player_anterior / player_avancar | cenário do enunciado: A, B, C, anterior, anterior, avançar, D | atuais A, B, C, B, A, B, D; depois de D o avanço foi descartado (avançar devolve 0); anterior volta a B e A; anterior em A devolve 0 | conforme o esperado | passou |
| T56 | M07 | player_reproduzir | selecionar de novo a mesma música depois de voltar | sucesso sem alterar nada; o avanço é preservado | conforme o esperado | passou |
| T57 | M07 | player_reproduzir / player_anterior | mesma música em posições diferentes do histórico (A, B, A, B) | anterior percorre A, B, A e depois devolve 0 | conforme o esperado | passou |
| T58 | M07 | todas | controlador NULL; reproduzir com música NULL; anterior e avançar sem música | 0 / NULL sem acesso inválido; atual não muda | conforme o esperado | passou |
| T59 | M07 | player_* | dois controladores independentes | navegar em um não afeta o outro | conforme o esperado | passou |
| T60 | M07 | player_destruir | músicas no heap; destruir o player | músicas continuam válidas; o player não as libera; sem erro no AddressSanitizer | conforme o esperado | passou |
| T61 | M07 | player_anterior / player_avancar | 200 músicas: voltar tudo e avançar tudo | ordem correta nos dois sentidos; 0 nos limites | conforme o esperado | passou |
| T62 | M07 | regressão M01–M06 | `make test_missoes`, `make test` | continuam passando | M02 a M07 passaram; os 6 testes unitários `OK` | passou |
| T63 | M08 | fila_criar / fila_enfileirar / fila_desenfileirar / fila_frente | enfileirar a, b, c; frente duas vezes; desenfileirar até esvaziar | saída a, b, c (FIFO); frente não remove; NULL na fila vazia | conforme o esperado | passou |
| T64 | M08 | fila_* | operações intercaladas e reutilização depois de esvaziar | ordem FIFO mantida; a fila volta a funcionar depois de vazia | conforme o esperado | passou |
| T65 | M08 | fila_* | fila NULL em enfileirar, frente, desenfileirar e destruir | 0 / NULL / NULL / sem falha | conforme o esperado | passou |
| T66 | M08 | fila_destruir | desenfileirar não libera; destruir com callback libera só as restantes | callback chamado 1 vez (`propriedade`) e 2 vezes (`destruir_com_restantes`) | conforme o esperado | passou |
| T67 | M08 | fila_enfileirar / fila_desenfileirar | 1000 itens | saída na mesma ordem de entrada | conforme o esperado | passou |
| T68 | M08 | lse_* (ponteiro `fim`) | remover o único nó; remover o último por chave; inserir no início em lista vazia; inserir ordenado no fim e em empate; sequência mista | ordem e tamanho corretos e inserção no fim continua ligando ao último nó | conforme o esperado | passou |
| T69 | M08 | lse_* (ponteiro `fim`) | 30 operações mistas comparadas com um modelo em vetor | a lista coincide com o modelo a cada passo | conforme o esperado | passou |
| T70 | M08 | regressão M01–M07 | `make test_missoes`, `make test` | continuam passando | M02 a M08 passaram; os 6 testes unitários `OK` | passou |
| T71 | M08 | validação dos testes | defeitos injetados em `lse.c` (não zerar `fim`, não recuar `fim`, não atualizar `fim` em inserir fim, início e ordenado) | `test_m08` e `test_lse_fim` falham em cada um | todos detectados | passou |
| T72 | M09 | player_enfileirar | `p == NULL`; música `NULL`; duplicatas (a, a) | `0`, `0`; duplicatas aceitas (`1`, `1`) | conforme o esperado | passou |
| T73 | M09 | player_proxima | fila vazia, com 2 entradas, `p == NULL`; consulta repetida | `NULL`; frente correta sem retirar; `NULL` | conforme o esperado | passou |
| T74 | M09 | player_proximo | tabela do enunciado (A; enfileirar B, C; próximo; anterior; avançar; próximo) | atual, próxima, histórico e avanço como na tabela; último avançar falha sem alterar | conforme o esperado | passou |
| T75 | M09 | player_proximo | fila vazia e `p == NULL` | `0`, nada muda | `0` nos dois casos | passou |
| T76 | M09 | player_proximo | frente igual à atual (com avanço pendente; e 3 duplicatas seguidas) | consome só uma entrada; histórico e avanço intactos | conforme o esperado | passou |
| T77 | M09 | player_proximo | frente diferente da atual com avanço pendente | atual = frente; avanço limpo (`avancar` devolve 0); histórico guarda a anterior | conforme o esperado | passou |
| T78 | M09 | player_reproduzir/anterior/avancar | seleção direta e navegação com fila cheia | a fila não é consumida em nenhum caso | conforme o esperado | passou |
| T79 | M09 | player_enfileirar/proximo/anterior/avancar | 50 músicas: 50 `proximo`, 49 `anterior`, 49 `avancar` | ordem FIFO e navegação sem erro; ao final fila vazia | conforme o esperado | passou |
| T80 | M09 | player_destruir | fila não vazia; dois players independentes; músicas na pilha | músicas intactas; sem vazamento (ASan) | `a.id == 1`, `b.id == 2`; sem erros | passou |
| T81 | M09 | player_criar / proximo / enfileirar / anterior / avancar / reproduzir | falha forçada de cada `malloc` (`tests/inj_falha_alocacao.c`) | `NULL` sem nada alocado; demais operações devolvem 0 e preservam fila, atual, histórico e avanço | conforme o esperado (7 mallocs verificados) | passou |
| T82 | M09 | regressão M02–M08 | `make test_missoes`, `make test` | continuam passando | M02 a M10 passaram; 6 testes unitários `OK` | passou |
| T83 | M09 | validação dos testes | 6 defeitos injetados em `player.c` | os testes M09 falham em todos | os 6 foram detectados | passou |
| T84 | M10 | biblioteca_salvar / carregar | lista vazia, depois arquivo de zero bytes | salvar `1`; carregar devolve lista vazia | conforme o esperado | passou |
| T85 | M10 | formato | 3 músicas com duplicata; primeira linha do arquivo | `1;Aquarela;Toquinho;240`; ordem e duplicata preservadas ao recarregar | conforme o esperado | passou |
| T86 | M10 | biblioteca_carregar | CRLF e última linha sem quebra | lista com 2 ou 3 músicas | conforme o esperado | passou |
| T87 | M10 | biblioteca_carregar | linhas inválidas (campo extra, ausente, vazio; `x`, `0x10`, `1.5`, `+`, espaço; overflow de `int`; linha vazia; CR solitário) | `NULL` em todas | `NULL` em todas | passou |
| T88 | M10 | biblioteca_carregar | título e artista com 79 e 80 bytes; linha com 300 bytes; NUL embutido | 79 aceito; 80, linha longa e NUL rejeitados | conforme o esperado | passou |
| T89 | M10 | biblioteca_carregar | `INT_MIN`, `INT_MAX`, `+5`, duração `0`, UTF-8 | aceitos, com valores corretos | conforme o esperado | passou |
| T90 | M10 | biblioteca_salvar | registro inválido no fim (título vazio, duração negativa, `;`, CR, LF, sem `\0`, carga `NULL`) | `0`; arquivo existente preservado | `0` e arquivo intacto nos 7 casos | passou |
| T91 | M10 | biblioteca_salvar / carregar | argumentos `NULL`; caminho vazio; pasta inexistente; arquivo inexistente | `0` / `NULL` | conforme o esperado | passou |
| T92 | M10 | biblioteca_salvar / carregar | salvar não altera a lista; duas cargas do mesmo arquivo | lista igual; listas independentes (ponteiros distintos) | conforme o esperado | passou |
| T93 | M10 | biblioteca_carregar | erro na 4ª linha (3 músicas já criadas); falha forçada de cada `malloc` | `NULL`; lista parcial liberada; arquivo fechado | sem vazamento (ASan e harness) | passou |
| T94 | M10 | demonstração | `./build/demo salvar` e, em outra execução, `./build/demo carregar` | mesmas 3 músicas; arquivo inexistente falha e preserva o estado | conforme o esperado | passou |
| T95 | M10 | regressão M02–M09 | `make test_missoes`, `make test` | continuam passando | M02 a M10 passaram; 6 testes unitários `OK` | passou |
| T96 | M10 | validação dos testes | 9 defeitos injetados em `persistencia.c` | os testes M10 falham em todos | 8 detectados; 1 equivalente (duração negativa no carregar é recusada também por `musica_criar`) | passou |
| T97 | M11 | integração (kit) | `make test_m11` | A, B, C: próximo/anterior/avançar, salvar, recarregar | `M11: integracao aprovada` | passou |
| T98 | M11 | sanitizadores | `make test_m11_san` | sem diagnósticos no teste de integração e no teste da aplicação | `M11: integracao aprovada` e `test_app: OK`, sem diagnósticos | passou |
| T99 | M11 | teste próprio | `make test` (`test_app`) | `test_app: OK` | `test_app: OK` | passou |
| T100 | M11 | duas execuções | primeira execução salva; segundo processo lista | mesmas músicas, mesma ordem e player vazio | duas músicas recuperadas; `Atual: (nenhuma)` | passou |
| T101 | M11 | arquivo inválido | arquivo contendo `lixo` | sessão vazia; arquivo intacto | aviso de arquivo inválido, biblioteca vazia e conteúdo original preservado | passou |
| T102 | M11 | regressão | `make test_missoes`, `make test` | M02–M11 passam | M02 a M11 aprovadas; todos os testes unitários e `test_app` passaram | passou |


## Casos-limite
- Estrutura vazia: não se aplica à M01, porque ainda não existe lista. `musica_destruir(NULL)` é seguro (T07).
- Estrutura com um elemento: uma música criada e destruída sem vazamento (T01, T08).
- Chave inexistente: não se aplica à M01, pois a busca só entra na M04. Entradas inválidas (título ou artista `NULL`, duração negativa) devolvem `NULL` (T02 a T04).
- Falha de alocação (discutir estratégia de simulação): se o `malloc` devolver `NULL`, a `musica_criar` retorna `NULL` e não altera nada. Para simular, dá para compilar um teste com um `malloc` substituto que sempre falha, ou colocar a alocação numa função que o teste consiga forçar a falhar.

## Memória
- Compilação: `make build/test_musica && ./build/test_musica` (gcc, `-std=c11 -Wall -Wextra -Wpedantic -g`).
- Verificação extra: compilado com `-fsanitize=address,undefined` para T02 a T08, sem erros nem vazamentos.
- Problemas corrigidos: aviso `-Wnewline-eof` (faltava quebra de linha no fim de `src/musica.c`); a cópia das strings passou a usar `strncpy` mais `'\0'` explícito, para não estourar o buffer.

## M02 — Memória
- Comando: `make test_m02` (a partir da raiz `miniplayer/`).
- Antes: o teste falhou porque `lse_criar` devolvia `NULL`. Depois: o teste passou.
- Casos-limite desta missão: lista vazia (tamanho 0, primeiro `NULL`) e destruição de lista vazia sem callback.

## M03 — Casos-limite e memória
- Estrutura vazia: tamanho 0, `lse_primeiro == NULL` e percurso sem nenhuma visita (T12).
- Um elemento: T14. Três elementos: T15 (ordem inversa à da inserção).
- Entradas inválidas: `lse_inserir_inicio(NULL, ...)` (T19); `lse_percorrer` com lista ou callback `NULL` (T13).
- Carga `NULL`: aceita (T16). Nesse caso o `lse_primeiro` é ambíguo, por isso usamos o `lse_tamanho` para diferenciar.
- Comando: `make test_m03`. Verificação extra: compilado com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Problemas: o enunciado do kit usava `t_visitar` e o `typedef` era `t_lse_visitar` (unificamos); os testes começavam com `assert(1==0)` e foram completados.

## M04 — Casos-limite e memória
- Estrutura vazia: busca e remoção devolvem `NULL` (T25, T27). Um elemento: a remoção deixa a lista vazia (T24). Chave inexistente: T22 e T25. Chave duplicada: T26.
- Entradas inválidas: lista `NULL` e callback `NULL` (T30).
- Comando: `make test_m04`; regressão: `make test_missoes`. Verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Validação dos testes: colocamos defeitos de propósito em `lse.c` (não diminuir `tamanho` na remoção, não atualizar `inicio` ao remover a cabeça, não aumentar `tamanho` no fim, buscar o último em vez do primeiro, percurso que pula o último nó, inserção que não liga ao antigo primeiro). Os testes de M03 e M04 pegaram todos.
- Problemas: o `test_m04.c` usava `t_musica` sem declaração (trocado por `musica_t`, do próprio teste).

## M05 — Casos-limite e memória
- Estrutura vazia: inserir em lista vazia (T32). Um elemento: T33 e T34 (novo antes e depois). Início, meio e fim: T33, T35, T34 e T36.
- Chave inexistente: não se aplica, a operação não busca. Valores iguais: T37 e T38 (estabilidade).
- Entradas inválidas: lista `NULL` (T39) e comparador `NULL`, com lista vazia ou não vazia, sem alterar a lista (T40).
- Falha de alocação: o nó é alocado antes de qualquer ligação de ponteiros, então um `malloc` que falha devolve 0 sem mexer na lista. Não há teste automático para isso; conferimos lendo o código.
- Comandos: `make test_m05`; regressão: `make test_missoes`. Verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Validação dos testes (defeitos injetados e detectados): trocar `<= 0` por `< 0` (perde a estabilidade); trocar por `>= 0` (ordem decrescente); não aumentar `tamanho`; ignorar o caso da cabeça (`anterior == NULL`); não ligar o novo nó ao seguinte; tirar a checagem de `comparar == NULL`; tirar a checagem de `lista == NULL`; inverter a ordem dos argumentos do comparador; mexer na lista antes de validar os argumentos.
- Problemas: `t_lse_comparador` do enunciado contra `t_comparador` do `lse.h` (mantido `t_comparador`); `test_m05.c` do kit com `assert(1==0)` (completado).


## M06 — Casos-limite e memória
- Estrutura vazia: topo e desempilhar devolvem `NULL` (T46); destruir pilha vazia com callback não chama o callback (T51). Um elemento e reutilização depois de esvaziar: T48 e T53. Chave inexistente: não se aplica (a pilha não busca).
- Entradas inválidas: pilha `NULL` em todas as operações (T52).
- Carga `NULL`: não é usada, porque se confunde com pilha vazia (decisão do enunciado; ver `docs/contratos.md`).
- Falha de alocação: `pilha_criar` libera a pilha se `lse_criar` falhar, e `pilha_empilhar` devolve 0 sem alterar a pilha (herdado de `lse_inserir_inicio`). Não há teste automático para isso (verificado por leitura do código).
- Comandos: `make test_m06`; regressão: `make test_missoes`. Verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Complexidade: empilhar, desempilhar e topo são O(1) e destruir é O(n); conferido pela leitura de `src/pilha.c`, que só chama `lse_inserir_inicio`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`.
- Problemas: ao esquecer o `free` da struct em `pilha_destruir`, o `test_m06` ainda passou (as asserções não detectam vazamento), mas o `leaks` acusou memória não liberada. Corrigido com o `free(p)` depois de `lse_destruir`; o teste e a verificação de vazamentos foram repetidos sem problemas.

## M07 — Casos-limite e memória
- Estrutura vazia: `anterior`/`avançar` devolvem 0 sem criar atual (`navegacao`); `player_atual` é `NULL` antes de reproduzir; criar e destruir logo em seguida (`invalidos`).
- Um elemento: depois de uma única reprodução, `anterior` devolve 0 (`navegacao`).
- Entradas inválidas: controlador `NULL` em todas as operações; `player_reproduzir(p, NULL)` devolve 0 e não altera a atual (`invalidos`); `player_destruir(NULL)`.
- Mesma música: sucesso sem alteração e preserva o avanço (`navegacao`, `mesma_musica_preserva_avanco`). Repetição em posições diferentes do histórico: `repeticao_no_historico`. Ramificação (reproduzir após voltar descarta o avanço): `navegacao`, `tabela_do_enunciado`.
- Instâncias independentes: `independentes`. Posse das músicas: `posse_das_musicas` (músicas no heap continuam válidas após `player_destruir`; ASan não acusa).
- Falha de alocação: não simulada. A ordem das operações garante estado intacto: consulta o topo, empilha no destino e só então desempilha a origem; em `reproduzir`, empilha a atual antes de trocar `atual` e esvaziar o avanço. Conferido lendo `src/player.c`.
- Comandos: `make test_m07`, `make test_missoes`, `make test`. Verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Complexidade (por leitura do código): `anterior`/`avançar` O(1); `reproduzir` O(k) com k = tamanho do avanço; `destruir` O(n).

## M08 — Casos-limite e memória
- Fila vazia: `fila_frente` e `fila_desenfileirar` devolvem `NULL` (`fifo`); reuso depois de esvaziar (`fifo`, `intercalado`).
- Um elemento: enfileirar e desenfileirar um item, repetido duas vezes (`fifo`).
- Entradas inválidas: `fila_enfileirar(NULL, ...)` devolve 0; `fila_frente(NULL)` e `fila_desenfileirar(NULL)` devolvem `NULL`; `fila_destruir(NULL, NULL)` (`fifo`).
- Propriedade da carga: `fila_desenfileirar` não libera; `fila_destruir(f, callback)` libera só as restantes (`propriedade` com 1 liberação; `destruir_com_restantes` com 2).
- Volume: 1000 itens em ordem FIFO (`muitos`).
- Ponteiro `fim` da LSE: `lista_mista` (M08) e `tests/test_lse_fim.c` (remover o único nó, remover o último por chave, `inserir_inicio` em lista vazia, `inserir_ordenado` no fim e em empates, sequência longa contra um modelo em vetor).
- Validação dos testes (defeitos injetados e detectados por `test_lse_fim` e `test_m08`): não zerar `fim` em `lse_remover_inicio`; não recuar `fim` em `lse_remover`; não atualizar `fim` em `lse_inserir_fim`, `lse_inserir_inicio` ou `lse_inserir_ordenado`.
- Falha de alocação: não simulada; o nó é alocado antes de qualquer ligação, então a lista (e o `fim`) ficam intactos (conferido lendo `src/lse.c`). `fila_criar` libera a struct se `lse_criar` falhar.
- Comandos: `make test_m08`, `make test_missoes` (M02–M08), `make test`. Verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Complexidade: `fila_enfileirar` passou de O(n) para O(1) (justificado por inspeção: `lse_inserir_fim` não tem laço); `desenfileirar`/`frente` O(1); `destruir` O(n).


## M09 — Casos-limite e memória
- Fila vazia: `player_proxima` devolve `NULL` e `player_proximo` devolve 0 sem alterar nada (T73, T75). Um elemento: T74. Muitos elementos: 50 músicas (T79).
- Entradas inválidas: `player_enfileirar(NULL, ...)` e `player_enfileirar(p, NULL)` devolvem 0; `player_proxima(NULL)` e `player_proximo(NULL)` (T72, T73, T75).
- Duplicatas na fila e frente igual à atual: T72, T76. Frente diferente: T77.
- Independência: `anterior`, `avancar` e a seleção direta não consomem a fila (T78).
- Propriedade: `player_destruir` nunca libera músicas, com fila cheia ou vazia (T80).
- Falha de alocação: os testes do kit não a simulam. Explicamos a ordem das operações em `docs/arquitetura.md` (consulta → reproduz → só então retira) e conferimos com `tests/inj_falha_alocacao.c`, que faz falhar cada `malloc` (T81). Com a ordem invertida de propósito, os testes normais continuam passando e só o harness acusa o erro.
- Comandos: `make test_m09`, `make test_missoes` (M02–M10), `make test`; verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos. Harness: ver o cabeçalho de `tests/inj_falha_alocacao.c` (Linux/GNU ld).
- Problemas: `test_m07` e `test_player` deixaram de linkar até listar `src/fila.c` nas regras do `Makefile` (T82).

## M10 — Casos-limite e memória
- Estrutura vazia: biblioteca vazia grava arquivo de zero bytes e volta como lista vazia (T84). Um elemento: título de 79 bytes (T88).
- Entradas inválidas: argumentos `NULL`, caminho vazio, pasta inexistente, arquivo inexistente (T91); registros inválidos na lista (T90); arquivo malformado (T87, T88).
- Limites numéricos: `INT_MIN`, `INT_MAX`, `+`, overflow (T87, T89). Fim de linha: LF, CRLF, última linha sem quebra, linha vazia (T86, T87).
- Memória: erro depois de várias músicas criadas libera a lista parcial e fecha o arquivo (T93); salvar não aloca nem altera a lista (T92).
- Limites do formato: `;` não pode aparecer em título/artista (o salvar recusa); limite de 79 bytes e não de letras; arquivo parcial possível se a E/S falhar depois de aberto. Escrita tardia (disco cheio) não foi simulada.
- Comandos: `make test_m10`, `make test_missoes`, `make test`, `make demo`; verificação extra com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Validação dos testes: defeitos injetados em `persistencia.c` (aceitar espaço em número, não remover o CR do CRLF, salvar sem validar antes, aceitar campo extra, aceitar título longo, não liberar a lista parcial, aceitar linha vazia, recusar última linha sem quebra); todos detectados (T96).


## M11 — Casos-limite e memória
- Limites: ID `INT_MIN`; título de 79 bytes aceito e de 80 bytes recusado; duração negativa ou fora do intervalo de `int`; ponto e vírgula no título. IDs duplicados são recusados no cadastro.
- Memória: `make test_m11_san` compila e executa o teste de integração e o teste próprio da aplicação com AddressSanitizer e UndefinedBehaviorSanitizer. Nos testes executados com GCC e Clang em Linux, não foram apresentados diagnósticos. A detecção de vazamentos depende do suporte do compilador e da plataforma.
- Verificação de persistência: duas execuções independentes do aplicativo recuperaram a mesma biblioteca, preservando a ordem, com o player vazio na segunda execução.
- Arquivo inválido: o aplicativo iniciou com a biblioteca vazia e preservou o conteúdo original do arquivo inválido.
- Limitações: falhas de alocação e de escrita tardia específicas da aplicação não foram simuladas; reprodução simulada; sem exclusão de músicas.
- Comandos: `make`, `make test`, `make test_m11`, `make test_m11_san` e `make test_missoes`.
- Ferramenta específica do macOS: `leaks` pode ser utilizada como verificação adicional, mas não é requisito para integrantes que utilizam outros sistemas operacionais.
