
## M01 — Módulo música (`include/musica.h`, `src/musica.c`)

### musica_criar
- Nome e assinatura: `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- Pré-condições: `titulo` e `artista` não nulos, apontando para strings terminadas em `'\0'`; `duracao >= 0`.
- Pós-condições: em sucesso, existe uma nova `t_musica` no heap com `id` e `duracao` iguais aos recebidos e `titulo`/`artista` copiados para os buffers internos (80 bytes cada). Textos maiores que 79 caracteres são truncados, e o último byte é sempre `'\0'`. As strings originais não são alteradas nem guardadas por ponteiro.
- Valor de retorno em sucesso/falha: sucesso devolve o ponteiro para a nova música; falha devolve `NULL` (título ou artista `NULL`, duração negativa ou falha do `malloc`). Nada é alocado em caso de parâmetro inválido.
- Quem aloca/libera a memória: `musica_criar` aloca. Quem recebe o ponteiro é o dono e deve liberar com `musica_destruir`. No projeto, o dono é a biblioteca.
- Invariantes preservadas: `titulo` e `artista` são sempre strings válidas terminadas em `'\0'`; `duracao >= 0`.
- Testes associados: `tests/test_musica.c` (T01).

### musica_destruir
- Nome e assinatura: `void musica_destruir(void *carga)`
- Pré-condições: `carga` é `NULL` ou um ponteiro devolvido por `musica_criar` que ainda não foi liberado.
- Pós-condições: a memória da música é liberada. O ponteiro não deve mais ser usado. Com `NULL`, nada acontece.
- Valor de retorno em sucesso/falha: não retorna valor.
- Quem aloca/libera a memória: libera a música apontada por `carga`. O parâmetro é `void *` para servir como callback de `lse_destruir`, já que a lista guarda cargas genéricas.
- Invariantes preservadas: não afeta nenhuma outra música nem nenhuma estrutura. Antes de chamar, é preciso remover referências à música de fila e histórico (regra do README).
- Testes associados: `tests/test_musica.c` (T01, que cria e destrói).


## M02 — Lista vazia (`include/lse.h`, `src/lse.c`)

### lse_criar
- Nome e assinatura: `t_lse *lse_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: existe uma lista vazia no heap, com `inicio == NULL` e `tamanho == 0`.
- Valor de retorno em sucesso/falha: sucesso devolve o ponteiro para a lista; falha de memória devolve `NULL`.
- Quem aloca/libera a memória: `lse_criar` aloca a estrutura da lista; quem a recebe deve liberá-la com `lse_destruir`.
- Invariantes preservadas: `tamanho == 0` se e somente se `inicio == NULL`.
- Testes associados: `missoes/M02/TESTE_INCREMENTAL_M02.c`.

### lse_tamanho
- Nome e assinatura: `int lse_tamanho(const t_lse *lista)`
- Pré-condições: `lista` válida (ou `NULL`, tratada como vazia).
- Pós-condições: a lista não é alterada.
- Valor de retorno em sucesso/falha: número de elementos (0 para lista recém-criada ou `NULL`).
- Quem aloca/libera a memória: não aloca nem libera.
- Invariantes preservadas: `tamanho >= 0`.
- Testes associados: `missoes/M02/TESTE_INCREMENTAL_M02.c`.

### lse_primeiro
- Nome e assinatura: `void *lse_primeiro(const t_lse *lista)`
- Pré-condições: `lista` válida (ou `NULL`).
- Pós-condições: a lista não é alterada; o elemento não é removido.
- Valor de retorno em sucesso/falha: a carga do primeiro nó; `NULL` se a lista for vazia (ou `NULL`).
- Quem aloca/libera a memória: não aloca nem libera; a carga continua pertencendo a quem a inseriu.
- Invariantes preservadas: todas as invariantes da LSE.
- Testes associados: `missoes/M02/TESTE_INCREMENTAL_M02.c`.

### lse_destruir
- Nome e assinatura: `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`
- Pré-condições: `lista` é `NULL` ou foi criada por `lse_criar` e ainda não foi destruída.
- Pós-condições: todos os nós e a estrutura da lista são liberados; o ponteiro não deve mais ser usado.
- Valor de retorno em sucesso/falha: não retorna valor; com `NULL`, nada acontece.
- Quem aloca/libera a memória: libera os nós e a lista. As cargas só são liberadas se `destruir_carga` não for `NULL`; com `NULL`, as cargas de terceiros são preservadas.
- Invariantes preservadas: não deixa nós alcançáveis nem vazamentos.
- Testes associados: `missoes/M02/TESTE_INCREMENTAL_M02.c` (lista vazia com `destruir_carga == NULL`).


## M03 — Construção e percurso da lista (`include/lse.h`, `src/lse.c`)

### lse_inserir_inicio
- Nome e assinatura: `int lse_inserir_inicio(t_lse *lista, void *carga)`
- Pré-condições: `lista` criada por `lse_criar` e ainda não destruída. `carga` pode ser `NULL` (decisão da M03).
- Pós-condições: em sucesso, existe um novo nó na cabeça apontando para o antigo primeiro; `inicio` aponta para ele e `tamanho` aumenta em 1. Em falha, a lista permanece exatamente como estava.
- Valor de retorno em sucesso/falha: `1` no sucesso; `0` se `lista == NULL` ou se o `malloc` do nó falhar.
- Quem aloca/libera a memória: a função aloca o **nó**; a carga não é copiada nem alocada (a lista só guarda o ponteiro). O nó é liberado por `lse_remover_inicio`, `lse_remover` ou `lse_destruir`; a carga continua pertencendo a quem a inseriu.
- Invariantes preservadas: `tamanho == 0` sse `inicio == NULL`; nº de nós alcançáveis a partir de `inicio` == `tamanho`; o último nó tem `prox == NULL`; sem ciclos.
- Testes associados: `missoes/M03/test_m03.c` (`teste_encadeamento_e_percurso`, `teste_carga_null`, `teste_carga_generica`, `main`).

### lse_percorrer
- Nome e assinatura: `void lse_percorrer(const t_lse *lista, t_lse_visitar cb_visitar)`, com `typedef void (*t_lse_visitar)(void *carga);`
- Pré-condições: nenhuma obrigatória; `lista` ou `cb_visitar` `NULL` são tratados.
- Pós-condições: o callback é chamado exatamente uma vez por nó, do início ao fim, recebendo a carga. A lista não é alterada. O callback **não deve** inserir nem remover nós durante o percurso.
- Valor de retorno em sucesso/falha: não retorna valor. Lista vazia, `lista == NULL` ou `cb_visitar == NULL`: nenhuma chamada ao callback, sem erro.
- Quem aloca/libera a memória: não aloca nem libera.
- Invariantes preservadas: todas (somente leitura).
- Testes associados: `missoes/M03/test_m03.c` (`teste_lista_vazia`, `teste_encadeamento_e_percurso`).

### lse_destruir (revisão na M03)
- Contrato da M02 mantido: libera todos os nós e a lista; chama `destruir_carga` **uma vez por carga, antes de liberar o nó**, apenas se `destruir_carga != NULL`. Não presume que a carga veio do heap: com `NULL`, cargas automáticas (pilha) ou de terceiros ficam intactas.
- Testes associados: `test_m03.c` (`teste_destruicao_com_callback`: 3 cargas em `malloc`, callback chamado 3 vezes; demais testes destroem com `NULL`).

### Decisão: carga `NULL`
`lse_inserir_inicio(lista, NULL)` é **aceita** e cria um nó (tamanho aumenta, o callback de percurso recebe `NULL`). Consequência: `lse_primeiro` devolve `NULL` tanto para lista vazia quanto para lista cujo primeiro nó guarda carga `NULL`; para distinguir, use `lse_tamanho`. Por isso a M04 proíbe cargas `NULL` em busca/remoção.


## M04 — Inserção no fim, busca e remoção (`include/lse.h`, `src/lse.c`)

### lse_inserir_fim
- Nome e assinatura: `int lse_inserir_fim(t_lse *lista, void *carga)`
- Pré-condições: `lista` válida. A carga **não deve ser `NULL`** nos cenários de busca/remoção (ver ambiguidade abaixo).
- Pós-condições: em sucesso, novo nó é o último; a ordem anterior é preservada; `tamanho` aumenta em 1. Em lista vazia, o novo nó também passa a ser `inicio`. Em falha, a lista não muda.
- Valor de retorno em sucesso/falha: `1` no sucesso; `0` se `lista == NULL` ou `malloc` falhar.
- Quem aloca/libera a memória: aloca o nó; a carga segue com quem a inseriu.
- Custo: O(n), pois ainda não existe ponteiro `fim` (adiado para a M08).
- Invariantes preservadas: as mesmas da M03.
- Testes associados: `missoes/M04/test_m04.c` (`teste_inserir_fim_e_buscar`, `teste_remover_*`).

### lse_buscar
- Nome e assinatura: `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: `comparar(carga, chave)` devolve 0 quando a carga corresponde à chave e **não altera** carga nem chave.
- Pós-condições: a lista não é alterada.
- Valor de retorno em sucesso/falha: a **primeira** carga correspondente; `NULL` se não houver, ou se `lista`/`comparar` forem `NULL`.
- Quem aloca/libera a memória: não aloca nem libera; a carga continua na lista.
- Invariantes preservadas: todas (somente leitura).
- Testes associados: `test_m04.c` (`teste_inserir_fim_e_buscar`, `teste_remover_inicio`, `teste_generico_musicas`, `teste_argumentos_invalidos`).

### lse_remover
- Nome e assinatura: `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`
- Pré-condições: as mesmas de `lse_buscar`.
- Pós-condições: remove **apenas o primeiro** nó correspondente, religando o anterior ao seguinte (ou atualizando `inicio` se era a cabeça); `tamanho` diminui em 1. Se não houver correspondência, nada muda.
- Valor de retorno em sucesso/falha: a carga do nó removido; `NULL` se não encontrar ou se `lista`/`comparar` forem `NULL`.
- Quem aloca/libera a memória: libera **somente o nó**. A carga é devolvida a quem chamou, que decide se a libera (ex.: `musica_destruir`).
- Invariantes preservadas: as mesmas da M03; lista que perde o único nó volta a `inicio == NULL` e `tamanho == 0`.
- Testes associados: `test_m04.c` (`teste_remover_cabeca_meio_cauda`, `teste_remover_inicio`, `teste_generico_musicas`).

### lse_remover_inicio
- Nome e assinatura: `void *lse_remover_inicio(t_lse *lista)`
- Pré-condições: nenhuma obrigatória.
- Pós-condições: remove o primeiro nó; `inicio` passa ao segundo; `tamanho` diminui em 1.
- Valor de retorno em sucesso/falha: a carga removida; `NULL` se a lista for `NULL` ou vazia.
- Quem aloca/libera a memória: libera só o nó; a carga é devolvida.
- Invariantes preservadas: as mesmas da M03.
- Testes associados: `test_m04.c` (`teste_remover_inicio`, `teste_argumentos_invalidos`); `tests/test_lse.c`.

### Ambiguidade da carga `NULL`
`NULL` significa "ausente" em `lse_buscar`, `lse_remover` e `lse_remover_inicio`; portanto, uma carga `NULL` legítima seria indistinguível de "não encontrado". Solução futura possível: devolver um código de status (`int`) e entregar a carga por parâmetro de saída, por exemplo `int lse_remover(t_lse *l, const void *chave, t_comparador cmp, void **carga_removida)`, ou simplesmente proibir `NULL` como carga em `lse_inserir_*`.


## M05 — Inserção ordenada (`include/lse.h`, `src/lse.c`)

### lse_inserir_ordenado
- Nome e assinatura: `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`
- Pré-condições: `lista != NULL` e `comparar != NULL`. A lista **já está ordenada pelo mesmo critério** de `comparar`; a operação não corrige uma lista desordenada. `comparar(carga_existente, carga_nova)` recebe duas **cargas** (diferente da busca por chave da M04), não altera nenhuma delas e devolve negativo, zero ou positivo conforme a primeira seja menor, igual ou maior que a segunda.
- Pós-condições: em sucesso, existe um novo nó com a carga na posição que mantém a lista ordenada; `tamanho` aumenta exatamente 1; nenhum outro nó é alterado nem perdido. Em empate, o novo elemento entra **depois** de todos os existentes com a mesma chave (inserção estável: preserva a ordem de chegada). Em falha, a lista não muda.
- Valor de retorno em sucesso/falha: `1` no sucesso; `0` se `lista == NULL`, `comparar == NULL` ou `malloc` falhar. O nó é alocado antes de qualquer ligação de ponteiros, então uma falha de alocação não deixa a lista pela metade.
- Quem aloca/libera a memória: aloca apenas **um nó**. Não copia a carga (guarda o ponteiro recebido); a carga continua pertencendo a quem a inseriu. O nó é liberado por `lse_remover`, `lse_remover_inicio` ou `lse_destruir`.
- Custo: tempo O(n) no pior caso (novo maior que todos), O(1) no melhor (lista vazia ou novo menor que o primeiro); espaço extra O(1) (um nó).
- Invariantes preservadas: `tamanho` correto; `tamanho == 0` se e somente se `inicio == NULL`; `inicio` aponta para o primeiro nó; o último nó aponta para `NULL`; sem ciclos; a lista continua ordenada pelo critério.
- Testes associados: `missoes/M05/test_m05.c` (`teste_vazia_inicio_meio_fim`, `teste_duplicados_estaveis`, `teste_invalido_e_reinsercao`, `teste_registros_de_musica`).
- Observação: carga `NULL` não é rejeitada pela lista (como em `lse_inserir_inicio`), mas o comparador precisa saber tratá-la; os testes usam cargas não nulas.


## M06 — Pilha por composição (`include/pilha.h`, `src/pilha.c`)

### pilha_criar
- Nome e assinatura: `t_pilha *pilha_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: existe uma pilha vazia, com uma lista vazia dentro dela.
- Valor de retorno em sucesso/falha: sucesso devolve o ponteiro para a pilha; falha de memória devolve `NULL`. Se o `malloc` da pilha der certo mas `lse_criar` falhar, a pilha é liberada antes de devolver `NULL` (nada fica alocado pela metade).
- Quem aloca/libera a memória: aloca a struct da pilha e, via `lse_criar`, a lista. Quem recebe a pilha deve liberá-la com `pilha_destruir`.
- Custo: O(1).
- Invariantes preservadas: a pilha sempre tem uma lista válida; pilha vazia equivale a lista com `tamanho == 0`.
- Testes associados: `missoes/M06/test_m06.c` (`lifo`, `independentes`, `propriedade`, `intercalacao`).

### pilha_empilhar
- Nome e assinatura: `int pilha_empilhar(t_pilha *pilha, void *carga)`
- Pré-condições: `pilha` criada por `pilha_criar` e ainda não destruída. A carga **não deve ser `NULL`** nesta missão (ver ambiguidade abaixo).
- Pós-condições: em sucesso, a carga passa a ser o topo; o antigo topo fica logo abaixo. Em falha, a pilha permanece como estava.
- Valor de retorno em sucesso/falha: `1` no sucesso; `0` se `pilha == NULL` ou se faltar memória para o nó.
- Quem aloca/libera a memória: delega a `lse_inserir_inicio`, que aloca um nó. A carga não é copiada (a pilha só guarda o ponteiro) e continua pertencendo a quem a empilhou.
- Custo: O(1).
- Invariantes preservadas: as da LSE; o último elemento empilhado é sempre o primeiro a sair.
- Testes associados: `test_m06.c` (`lifo`, `independentes`, `propriedade`, `invalidos`, `intercalacao`).

### pilha_desempilhar
- Nome e assinatura: `void *pilha_desempilhar(t_pilha *pilha)`
- Pré-condições: nenhuma obrigatória; pilha `NULL` ou vazia é tratada.
- Pós-condições: remove o topo; o elemento de baixo passa a ser o novo topo.
- Valor de retorno em sucesso/falha: a carga do antigo topo; `NULL` se a pilha for `NULL` ou estiver vazia.
- Quem aloca/libera a memória: delega a `lse_remover_inicio`, que libera só o nó. A carga **não é liberada**: quem desempilha passa a ser o dono dela.
- Custo: O(1).
- Invariantes preservadas: as da LSE.
- Testes associados: `test_m06.c` (`lifo`, `propriedade`, `invalidos`, `intercalacao`).

### pilha_topo
- Nome e assinatura: `void *pilha_topo(const t_pilha *pilha)`
- Pré-condições: nenhuma obrigatória; pilha `NULL` ou vazia é tratada.
- Pós-condições: a pilha não é alterada; o elemento não é removido.
- Valor de retorno em sucesso/falha: a carga do topo; `NULL` se a pilha for `NULL` ou estiver vazia.
- Quem aloca/libera a memória: não aloca nem libera. Delega a `lse_primeiro`.
- Custo: O(1).
- Invariantes preservadas: todas (somente leitura).
- Testes associados: `test_m06.c` (`lifo`, `independentes`, `invalidos`, `intercalacao`).

### pilha_destruir
- Nome e assinatura: `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))`
- Pré-condições: `pilha` é `NULL` ou foi criada por `pilha_criar` e ainda não foi destruída.
- Pós-condições: a lista (todos os nós) e a struct da pilha são liberadas; o ponteiro não deve mais ser usado.
- Valor de retorno em sucesso/falha: não retorna valor; com `NULL`, nada acontece.
- Quem aloca/libera a memória: repassa o callback a `lse_destruir` e depois libera a struct da pilha. Com `destruir_carga == NULL`, as cargas **não** são liberadas (é o caso do histórico, em que as músicas pertencem à biblioteca). Com callback não nulo, cada carga é liberada uma vez, então só deve ser usado quando cada carga tem um dono exclusivo.
- Custo: O(n), sem contar o custo do callback.
- Invariantes preservadas: não deixa nós alcançáveis nem vazamentos.
- Testes associados: `test_m06.c` (`propriedade`: callback chamado 2 vezes e nenhuma vez em pilha vazia; `lifo`, `independentes` e `invalidos` destroem com `NULL`).

### Ambiguidade da carga `NULL`
`pilha_topo` e `pilha_desempilhar` devolvem `NULL` para pilha vazia; portanto, uma carga `NULL` empilhada seria indistinguível de "pilha vazia". Por isso as cargas devem ser não nulas. A pilha não valida isso (decisão da M06, mesma ambiguidade da M04), e a lista continua aceitando `NULL`.

## M07 — Histórico e navegação (`include/player.h`, `src/player.c`)

### player_criar
- Nome e assinatura: `t_player *player_criar(void)`
- Pré-condições: nenhuma.
- Pós-condições: controlador sem música atual e com duas pilhas (histórico e avanço) vazias.
- Valor de retorno em sucesso/falha: ponteiro para o controlador; `NULL` se faltar memória. Se a segunda pilha falhar, a primeira e o controlador são liberados (nada fica pela metade).
- Quem aloca/libera a memória: aloca a struct e as duas pilhas; quem recebe libera com `player_destruir`.
- Custo: O(1).
- Invariantes preservadas: `atual == NULL` e as duas pilhas vazias.
- Testes associados: `missoes/M07/test_m07.c`, `tests/test_player.c`.

### player_reproduzir
- Nome e assinatura: `int player_reproduzir(t_player *p, t_musica *m)`
- Pré-condições: `p` e `m` não nulos. A música continua válida enquanto o player a referenciar.
- Pós-condições: `m` é a atual. Se havia atual diferente de `m`, ela foi empilhada no histórico; o avanço foi esvaziado. A primeira reprodução não empilha `NULL`. Se `m` for a mesma referência da atual, nada muda (o avanço é preservado).
- Valor de retorno em sucesso/falha: `1` no sucesso (inclusive mesma música); `0` se `p == NULL`, `m == NULL` ou se empilhar falhar (estado anterior intacto, pois a atual só é trocada depois do empilhamento).
- Quem aloca/libera a memória: só os nós das pilhas; as músicas nunca são alocadas nem liberadas pelo player.
- Custo: O(k), k = tamanho do avanço (esvaziá-lo); O(1) se o avanço está vazio ou a música é a mesma.
- Invariantes preservadas: pilhas sem `NULL`; atual não nula depois de uma reprodução bem-sucedida.
- Testes associados: `navegacao`, `invalidos` (M07); `tabela_do_enunciado`, `mesma_musica_preserva_avanco`, `repeticao_no_historico` (próprio).

### player_anterior
- Nome e assinatura: `int player_anterior(t_player *p)`
- Pré-condições: `p` não nulo.
- Pós-condições: se o histórico não estava vazio, a atual foi para o avanço e o topo do histórico é a nova atual. Senão, nada muda.
- Valor de retorno em sucesso/falha: `1` se voltou; `0` se `p == NULL`, histórico vazio ou empilhar falhar (nada alterado: consulta o topo, empilha no avanço e só então desempilha o histórico).
- Quem aloca/libera a memória: apenas um nó da pilha de destino; nenhuma música.
- Custo: O(1).
- Invariantes preservadas: a soma das entradas do histórico e do avanço é a mesma (a atual muda de lado); sem `NULL` nas pilhas.
- Testes associados: `navegacao`, `independentes` (M07); `longa_navegacao` (próprio).

### player_avancar
- Nome e assinatura: `int player_avancar(t_player *p)`
- Pré-condições, pós-condições e retorno: simétricos a `player_anterior`, com o avanço como origem e o histórico como destino.
- Custo: O(1).
- Testes associados: os mesmos de `player_anterior`.

### player_atual
- Nome e assinatura: `t_musica *player_atual(const t_player *p)`
- Pré-condições: nenhuma. Pós-condições: não altera o controlador.
- Valor de retorno: a referência atual, ou `NULL` se não há música ou `p == NULL`.
- Custo: O(1).

### player_destruir
- Nome e assinatura: `void player_destruir(t_player *p)`
- Pré-condições: nenhuma (aceita `NULL`, sem efeito).
- Pós-condições: libera as duas pilhas (com callback `NULL`) e o controlador. **Nunca libera músicas**: elas pertencem à biblioteca ou ao chamador e continuam válidas.
- Custo: O(n), n = total de entradas nas duas pilhas.
- Testes associados: `invalidos` (M07); `posse_das_musicas` (próprio, com músicas no heap sob ASan).

### Referências emprestadas e exclusão
O player guarda apenas ponteiros. Excluir uma música enquanto o player a referencia deixa referência pendente; a exclusão segura (retirar a música do player antes de liberar) é tarefa de missão posterior. A mesma música pode aparecer em várias posições do histórico. Cargas `NULL` não são armazenadas nas pilhas de navegação.

## M08 — Fila e revisão da LSE (`include/fila.h`, `src/fila.c`, `src/lse.c`)

### fila_criar
- Nome e assinatura: `t_fila *fila_criar(void)`
- Pré-condições: nenhuma. Pós-condições: fila vazia com lista vazia dentro.
- Valor de retorno: ponteiro para a fila; `NULL` se faltar memória (se `lse_criar` falhar, a struct da fila é liberada antes).
- Quem aloca/libera: aloca a struct e (via `lse_criar`) a lista; quem recebe libera com `fila_destruir`.
- Custo: O(1). Testes: `missoes/M08/test_m08.c` (`fifo`), `tests/test_fila.c`.

### fila_enfileirar
- Nome e assinatura: `int fila_enfileirar(t_fila *fila, void *carga)`
- Pré-condições: `fila` válida; carga não nula (ver ambiguidade abaixo).
- Pós-condições: a carga é a última da fila; as demais mantêm a ordem. Guarda o ponteiro, sem copiar.
- Retorno: `1` no sucesso; `0` se `fila == NULL` ou faltar memória (fila intacta).
- Custo: **O(1)** (O(n) antes da otimização do `fim` da LSE).
- Testes: `fifo`, `intercalado`, `muitos`.

### fila_desenfileirar
- Nome e assinatura: `void *fila_desenfileirar(t_fila *fila)`
- Pós-condições: remove a frente e devolve a carga **sem liberá-la** (quem retira passa a ser dono).
- Retorno: a carga da frente; `NULL` se a fila estiver vazia ou for `NULL`.
- Custo: O(1). Testes: `fifo`, `propriedade`, `intercalado`.

### fila_frente
- Nome e assinatura: `void *fila_frente(const t_fila *fila)`
- Pós-condições: não remove nada. Retorno: a carga da frente; `NULL` se vazia ou `NULL`.
- Custo: O(1).

### fila_destruir
- Nome e assinatura: `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))`
- Pré-condições: nenhuma (aceita `NULL`, sem efeito).
- Pós-condições: libera lista e fila. As cargas restantes só são liberadas se `destruir_carga != NULL` (e só vale se a fila for a dona delas); com `NULL`, continuam com quem as criou.
- Custo: O(n), sem contar o callback. Testes: `propriedade`, `destruir_com_restantes`.

### Ambiguidade da carga `NULL`
Mantida a política da LSE: `NULL` como carga se confunde com "fila vazia" em `fila_frente`/`fila_desenfileirar`. A fila não valida isso; os testes usam cargas não nulas.

### Revisão da LSE na M08 (sem mudar a API nem os contratos anteriores)
- `lse_inserir_fim` agora é **O(1)** (usa `fim`); contrato idêntico ao da M04: `1` no sucesso, `0` se `lista == NULL` ou `malloc` falhar, lista intacta em falha.
- Invariantes sobre `fim`: vazia ⇒ `inicio == fim == NULL`; um nó ⇒ `inicio == fim`; não vazia ⇒ `fim->prox == NULL`. `lse_inserir_inicio`, `lse_inserir_ordenado`, `lse_remover_inicio` e `lse_remover` foram revistas para mantê-los (detalhes em `docs/arquitetura.md`).
- Testes associados: `missoes/M08/test_m08.c` (`lista_mista`), `tests/test_lse_fim.c`, regressão M03 a M06.


## M09 — Fila de reprodução no controlador (`include/player.h`, `src/player.c`)

Todas as operações da M07 foram preservadas. O `t_player` agora guarda também uma `t_fila *` privada; pilhas e fila nunca armazenam `NULL`, e as músicas continuam pertencendo à biblioteca.

### player_enfileirar
- Nome e assinatura: `int player_enfileirar(t_player *p, t_musica *m)`
- Pré-condições: `m` é uma referência válida a uma música que a biblioteca ainda possui.
- Pós-condições: a referência fica no **fim** da fila. Não muda a música atual, o histórico nem o avanço. Duplicatas são permitidas.
- Retorno: `1` no sucesso; `0` se `p == NULL`, `m == NULL` ou faltar memória (fila intacta).
- Quem aloca/libera: aloca um nó da fila; a música não é copiada nem liberada.
- Custo: O(1) (graças ao ponteiro `fim` da M08). Testes: `missoes/M09/test_m09.c` (`limites`, `duplicatas_e_destruicao_com_fila_cheia`, `fifo_grande_e_navegacao`).

### player_proxima
- Nome e assinatura: `t_musica *player_proxima(const t_player *p)`
- Pós-condições: consulta a frente da fila **sem retirar** nada.
- Retorno: a próxima música; `NULL` se a fila estiver vazia ou `p == NULL`.
- Custo: O(1). Testes: `integracao`, `limites`.

### player_proximo
- Nome e assinatura: `int player_proximo(t_player *p)`
- Pré-condições: nenhuma obrigatória.
- Pós-condições: reproduz a frente da fila (com o mesmo contrato de `player_reproduzir`) e retira **exatamente uma** entrada. Se a frente for diferente da atual: a atual vai para o histórico, a frente vira a atual e o avanço é esvaziado. Se a frente for a **própria atual**: só consome a entrada, sem mudar histórico nem avanço. A primeira reprodução não empilha `NULL`.
- Retorno: `1` no sucesso; `0` se `p == NULL` ou a fila estiver vazia (nada muda). Se a reprodução falhar (falta de memória no histórico), devolve `0` e preserva fila, atual, histórico e avanço.
- Quem aloca/libera: aloca no máximo um nó do histórico; libera o nó da fila retirado. Não libera música.
- Custo: O(k + 1), k = entradas do avanço descartadas quando a música muda.
- Testes: `integracao`, `limites`, `proximo_igual_a_atual_preserva_pilhas`, `proximo_diferente_invalida_avanco`.

### player_criar e player_destruir (revisão na M09)
- `player_criar` agora também cria a fila. Se qualquer alocação falhar, libera **tudo** que já havia sido alocado (fila, avanço, histórico e a struct) na ordem inversa, e devolve `NULL`.
- `player_destruir` libera as duas pilhas, a fila e a struct (`fila_destruir(fila, NULL)`): **nunca** libera músicas, mesmo com entradas restantes na fila. Aceita `NULL`.

### Independência entre fila e navegação
`player_anterior`, `player_avancar` e `player_reproduzir` **não consomem** a fila; só `player_proximo` retira da fila. Testes: `selecao_direta_e_navegacao_nao_consomem_fila`, `fifo_grande_e_navegacao`.


## M10 — Persistência da biblioteca (`include/persistencia.h`, `src/persistencia.c`)

### Formato textual
Uma música por linha, na ordem da lista, quatro campos separados por `;` e sem cabeçalho: `id;título;artista;duração`.

- `id`: `int` decimal (pode ser negativo, aceita `+`). `duração`: `int` decimal não negativo, em segundos.
- Título e artista: de 1 a 79 **bytes** (UTF-8 conta por byte), sem `;`, CR, LF ou NUL; nunca são truncados.
- Aceitos: fim de linha LF ou CRLF e última linha sem quebra. Arquivo de zero bytes = biblioteca vazia. Duplicatas e ordem são preservadas; IDs não precisam ser únicos.
- Rejeitados: linha vazia, campo extra ou ausente, campo vazio (id, título, artista ou duração), número com espaço, `0x..`, decimal ou fora do intervalo de `int`, CR solitário, NUL embutido, linha com mais de 255 bytes.
- Limite do formato: não existe escape para `;`; por isso título ou artista com `;` **não podem** ser salvos (o salvar recusa em vez de gravar um arquivo ilegível).

### biblioteca_salvar
- Nome e assinatura: `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- Pré-condições: lista de referências válidas a `t_musica`, sem cargas `NULL`.
- Pós-condições: o arquivo contém uma linha por música, na ordem da lista. A lista e as músicas **não são alteradas**.
- Retorno: `1` se todas as escritas e o `fclose` tiverem sucesso; `0` se `biblioteca == NULL`, `caminho == NULL` ou vazio, algum registro for inválido (carga `NULL`, título/artista vazio, longo ou com `;`/CR/LF, duração negativa) ou houver falha de E/S.
- Todos os registros são validados **antes** de abrir com `"w"`: se algum for inválido, o arquivo existente fica intacto. Um erro de E/S depois da abertura pode deixar arquivo parcial (substituição atômica fica como extensão).
- Quem aloca/libera: não aloca memória; abre e fecha o arquivo. Custo: O(n) (duas passadas), memória auxiliar O(1).
- Testes: `missoes/M10/test_m10.c` (corpo principal e `teste_proprio`).

### biblioteca_carregar
- Nome e assinatura: `t_lse *biblioteca_carregar(const char *caminho)`
- Pós-condições: devolve uma **nova** lista com uma música por linha, na ordem do arquivo; a lista é dona das músicas.
- Retorno: a lista (vazia se o arquivo tiver zero bytes) ou `NULL` em qualquer erro: argumento `NULL` ou vazio, arquivo inexistente, linha inválida, falta de memória ou erro de leitura/fechamento. Em erro, o arquivo é fechado e a lista parcial é destruída com `musica_destruir`, sem vazamento.
- Quem aloca/libera: aloca a lista, cada música e cada nó; quem recebe libera com `lse_destruir(lista, musica_destruir)`. Se `lse_inserir_fim` falhar, a música ainda não inserida é destruída antes de abortar.
- Custo: O(n) para n músicas de tamanho limitado (inserção no fim O(1)); memória auxiliar O(1) além da lista carregada (buffer de 256 bytes).
- Não altera nenhuma biblioteca em uso. Testes: `missoes/M10/test_m10.c`.

### Integração e propriedade (aplicação)
Carregar **antes** de descartar o antigo; se falhar, biblioteca e player antigos ficam intactos. Em sucesso: criar o novo player (antes de descartar o antigo), destruir o player antigo e só então a biblioteca antiga. Na saída: `player_destruir` antes de `lse_destruir(biblioteca, musica_destruir)`. Fila, histórico e música atual **não** são persistidos. Implementado em `demo/demo.c` (`substituir`).

## M11 — Aplicação integrada (`include/miniplayer.h`, `src/miniplayer.c`)

### `int miniplayer_executar(FILE *in, FILE *out, const char *caminho)`
- Pré: `in`, `out` e `caminho` válidos.
- Pós: lê comandos de `in` até a opção 0 ou o fim da entrada; escreve em `out`. Ao iniciar, se `caminho` existe, tenta carregar a biblioteca; se falhar, avisa, começa vazia e não sobrescreve o arquivo ao sair. Ao sair, salva a biblioteca.
- Retorno: 0 em saída normal; 1 se não conseguiu iniciar (sem memória) ou se o salvar final falhou no fim da entrada.
- Propriedade: a biblioteca (lista) é dona das músicas; o player só guarda referências. Sempre destrói o player antes da biblioteca (na troca por carga e na saída).
- Entrada inválida (opção desconhecida, número inválido, texto fora das regras, ID inexistente ou duplicado) é rejeitada com mensagem; nada é alterado e o programa não encerra.
- Troca por carga (opção 12): carrega a nova biblioteca e cria o novo player antes de descartar os antigos; se algo falhar, a sessão fica intacta.
- IDs duplicados: o cadastro recusa ID já existente. Arquivos carregados podem ter duplicatas (M10 permite); a busca devolve a primeira ocorrência e a listagem mostra a posição (`#n`) para distinguir.
- Exclusão de músicas não é oferecida, o que evita referências soltas no player.
- Custo: cadastro, busca e listagem O(n); salvar e carregar O(n).
- Testes: `tests/test_app.c`, `missoes/M11/test_m11.c`.
