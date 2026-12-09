# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (LSE, Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas
- Por que `void *`? Para a LSE não precisar saber o que está guardando: ela só segura um ponteiro, seja de música, de pilha ou de fila, e por isso nunca menciona `t_musica`. Quando precisa comparar ou liberar uma carga, recebe uma função por callback (como `musica_destruir` em `lse_destruir`).
- Quem é dono das cargas? As músicas são da biblioteca: ela cria com `musica_criar` e libera com `musica_destruir`. A lista cuida só dos nós. `lse_remover` devolve a carga e libera apenas o nó; `lse_destruir(lista, NULL)` libera só os nós e só leva as cargas junto quando recebe um callback.
- Como tratar referências compartilhadas? Fila e histórico guardam apenas ponteiros para músicas que continuam na biblioteca; nada é copiado. Por isso, antes de liberar uma música, ela precisa sair da fila e do histórico, senão sobra ponteiro apontando para memória já liberada.
- Quando adicionar o ponteiro `fim`? (Decisão na M08, com a fila.) Sem ele, inserir no final obriga a percorrer a lista toda, O(n). Como a fila precisa inserir no final e remover do início em O(1), é ali que ele compensa. O `fim` sempre aponta para o último nó e vale `NULL` quando a lista está vazia.

## M02 — Lista vazia
- **Estado inicial da lista:**
  ```
  lse_criar():   inicio -> NULL     tamanho = 0
  ```
  A regra que sempre vale: `tamanho == 0` só quando `inicio == NULL`.
- **Encapsulamento:** `t_elem` e os campos de `t_lse` existem só dentro de `lse.c`; o `lse.h` mostra apenas o tipo opaco `t_lse`. Pilha e fila usam a lista pela interface pública e não dependem de como ela é feita por dentro.
- **Genérica:** a lista guarda `void *carga` e não sabe o que é uma `t_musica`.
- **Responsabilidades de memória:** `lse_destruir` libera **sempre os nós e a lista**; as cargas só são liberadas se for passado um callback destruidor. Assim evitamos liberar duas vezes músicas que pertencem à biblioteca.
- **Consultas:** `lse_tamanho` e `lse_primeiro` só leem, sem alterar nada, e tratam lista `NULL` como vazia.
- **Custos:** `lse_criar`, `lse_tamanho` e `lse_primeiro` são O(1); `lse_destruir` é O(n), porque visita cada nó (em lista vazia, O(1)).
- O ponteiro `fim` continua para a M08.

## M03 — Encadeamento e percurso
- **Desenho do encadeamento** (inserindo `a`, depois `b`, depois `c` no início):
  ```
  vazia:     inicio -> NULL                          tamanho = 0
  após a:    inicio -> [a|*] -> NULL                 tamanho = 1
  após b:    inicio -> [b|*] -> [a|*] -> NULL        tamanho = 2
  após c:    inicio -> [c|*] -> [b|*] -> [a|*] -> NULL   tamanho = 3
  ```
  Inserir no início mexe em dois ponteiros: primeiro `novo->prox = inicio`, depois `inicio = novo`. A ordem não pode trocar: se atualizássemos `inicio` antes, perderíamos o antigo primeiro (vazamento).
- **Percurso:** `lse_percorrer` chama um callback `void (*)(void *carga)`. A aplicação só enxerga a carga, nunca o `t_elem`, e é por isso que ele segue privado em `lse.c`.
- **Função auxiliar:** `criar_no` é `static` em `lse.c`. Ela concentra o `malloc` do nó e é reaproveitada por `lse_inserir_fim`.
- **Memória:** **a lista é dona dos nós; quem insere continua dono da carga**, a não ser que `lse_destruir` receba um callback destruidor.
- **Carga `NULL`:** aceita na M03 (detalhes em `docs/contratos.md`).

## M04 — Inserção no fim, busca e remoção
- **Remoção, por casos**, com `anterior` e `atual` andando pela cadeia:
  ```
  cabeça:  inicio = atual->prox
  meio:    anterior->prox = atual->prox
  cauda:   anterior->prox = NULL   (mesmo código do meio, pois atual->prox == NULL)
  único:   inicio = NULL, tamanho = 0
  ```
  Em todos eles o nó só é liberado **depois** de religar a cadeia e de guardar a carga numa variável local.
- **Comparador:** `lse_buscar` e `lse_remover` recebem um `t_comparador`, então `lse.c` não tem nenhum código específico de `t_musica`. O teste com músicas compara por `id` do lado de fora da lista.
- **Custos:** `lse_inserir_fim` é O(n) (ainda sem `fim`; a decisão fica para a M08); busca e remoção por chave são O(n); `lse_inserir_inicio` e `lse_remover_inicio` são O(1).
- **Quem libera o quê:** `lse_remover` e `lse_remover_inicio` liberam só o nó e **devolvem a carga**. Quem chama `musica_destruir` é a biblioteca, depois de tirar a música da fila e do histórico.
- **Ambiguidade do `NULL`:** ver `docs/contratos.md`.

## M05 — Inserção ordenada
- **Ponteiros `anterior` e `atual`:** o laço anda enquanto `comparar(atual->carga, carga_nova) <= 0` e para no primeiro nó **maior** que o novo (ou no fim da lista). Depois, o novo nó é ligado ao `atual`; se existe `anterior`, fazemos `anterior->prox = novo`, senão `inicio = novo`.
  ```
  vazia:   inicio -> NULL                      anterior=NULL  atual=NULL   => inicio = novo
  início:  novo=10  inicio -> [20] -> [30]     anterior=NULL  atual=[20]   => novo->prox=[20]; inicio=novo
  meio:    novo=25  [10] -> [20] -> [30]       anterior=[20]  atual=[30]   => novo->prox=[30]; [20]->prox=novo
  fim:     novo=40  [10] -> [20] -> [30]       anterior=[30]  atual=NULL   => novo->prox=NULL; [30]->prox=novo
  ```
  A ordem importa: primeiro `novo->prox = atual`, e só depois o ponteiro anterior (ou `inicio`) passa a apontar para o novo. Assim nenhum nó fica inalcançável em momento nenhum.
- **Empates e estabilidade:** com `<= 0` (e não `< 0`), o novo elemento passa por cima de todos os iguais e entra depois deles, então chaves iguais ficam na ordem em que chegaram.
- **Comparador genérico:** `lse.c` continua sem conhecer `t_musica`. Para mudar o critério (id, título, duração) basta trocar a função `comparar`. Todas as inserções de uma mesma lista precisam usar o **mesmo** critério; se misturar, a lista deixa de ser ordenada e o resultado fica indefinido.
- **Custos:** inserir no início é O(1), pois só mexe em `inicio`. A inserção ordenada precisa andar até achar a posição, então é O(n) no pior caso e O(1) no melhor. O espaço extra é O(1), um nó. Sem ponteiro `fim`, inserir no final ainda exige percorrer a lista (decisão adiada para a M08).
- **Memória:** a lista aloca um nó e guarda o ponteiro da carga, sem copiar a `t_musica`; a biblioteca segue como dona das músicas.
- `t_elem` continua privado a `lse.c`; os testes só usam `lse_tamanho` e `lse_percorrer`. A função reaproveita o `criar_no`.



## M06 — Pilha por composição
- **Composição:** `struct pilha { t_lse *lista; }` fica privada em `pilha.c`. A pilha *tem uma* lista e delega todas as operações a ela, sem copiar código de encadeamento e sem conhecer `t_elem`. Só usa a interface pública de `lse.h`.
  ```
  pilha_criar        -> lse_criar
  pilha_empilhar     -> lse_inserir_inicio
  pilha_desempilhar  -> lse_remover_inicio
  pilha_topo         -> lse_primeiro
  pilha_destruir     -> lse_destruir (+ free da pilha)
  ```
- **O topo é o início da lista.** Por isso as três operações principais são O(1): inserir e remover no início só mexem em `inicio`. Tirar no fim de uma LSE sem ponteiro `fim` seria O(n), porque seria preciso percorrer até o penúltimo nó.
- **Desenho** (empilhar A, B, C; consultar topo; desempilhar; empilhar D):
  ```
  vazia:        topo -> NULL
  empilhar A:   topo -> [A] -> NULL
  empilhar B:   topo -> [B] -> [A] -> NULL
  empilhar C:   topo -> [C] -> [B] -> [A] -> NULL
  topo():       devolve C, nada muda
  desempilhar:  devolve C;   topo -> [B] -> [A] -> NULL
  empilhar D:   topo -> [D] -> [B] -> [A] -> NULL
  ```
  Ordem de saída restante: D, B, A. O `topo` não remove nada porque só chama `lse_primeiro`, que é consulta.
- **Responsabilidades de memória:** a pilha aloca a própria struct e a lista; os nós são da lista; as **cargas continuam sendo de quem as empilhou**. `pilha_desempilhar` devolve a carga sem liberar. `pilha_destruir(p, NULL)` libera só nós, lista e pilha, que é o que o histórico (M07) vai usar, já que as músicas pertencem à biblioteca. Com callback não nulo, cada carga é liberada, e só vale se tiver dono exclusivo.
- **Criação sem sobras:** se `lse_criar` falhar depois do `malloc` da pilha, a pilha é liberada antes de devolver `NULL`.
- **Custos:** `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar` e `pilha_topo` são O(1); `pilha_destruir` é O(n), sem contar o callback. A pilha não precisa de ponteiro `fim`; a decisão sobre ele continua na M08.
- **Carga `NULL`:** não usada, porque se confundiria com pilha vazia (ver `docs/contratos.md`).

## M07 — Histórico e navegação (`include/player.h`, `src/player.c`)
- **Composição de duas pilhas.** `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; }` fica privada em `player.c`. O controlador usa só a interface pública de `pilha.h`; não conhece nós nem a lista interna, e a LSE continua sem saber o que é `t_musica`.
  ```
  historico (topo = tocada logo antes)   atual   avanco (topo = para onde "avançar" vai)
  ```
- **Fluxo das operações** (pilhas da base para o topo):
  ```
  reproduzir X (X != atual):  historico.push(atual); atual = X; avanco = vazio
  anterior:                   avanco.push(atual);    atual = historico.pop()
  avancar:                    historico.push(atual); atual = avanco.pop()
  ```
- **Exemplo** (igual ao do enunciado): A, B, C → `anterior` → `anterior` → `avançar` → D.
  ```
  Reproduzir A   - | A | -
  Reproduzir B   A | B | -
  Reproduzir C   A,B | C | -
  Anterior       A | B | C
  Anterior       - | A | C,B
  Avançar        A | B | C
  Reproduzir D   A,B | D | -      (o avanço C foi descartado: ramificação)
  ```
- **Invariantes:** (1) as pilhas nunca guardam `NULL`; (2) se `atual == NULL`, as duas pilhas estão vazias (só há histórico depois da primeira reprodução); (3) o player nunca libera músicas, só guarda ponteiros emprestados.
- **Ordem das operações e falha de alocação.** Em `anterior`/`avancar`, o topo da origem é só *consultado* (`pilha_topo`), a atual é empilhada no destino e **só depois** o topo da origem é removido. Se `pilha_empilhar` falhar (memória), nada foi alterado. Em `reproduzir`, a atual é empilhada antes de trocar `atual` e esvaziar o avanço, pelo mesmo motivo.
- **Referências compartilhadas.** A biblioteca (ou o chamador) é dona das músicas; histórico, avanço e atual só referenciam. Antes de excluir uma música da biblioteca será preciso retirá-la do player (exclusão segura, missão posterior), senão sobra ponteiro pendente. A mesma música pode aparecer em várias posições do histórico (A, B, A, ...), pois cada entrada é uma referência independente.
- **Custos:** `player_anterior` e `player_avancar` são O(1) (uma consulta, um empilhar e um desempilhar, todos O(1)). `player_reproduzir` é O(1) para empilhar, mas esvaziar o avanço custa O(k), com k = tamanho do avanço; é o custo de descartar a ramificação. `player_destruir` é O(n) no total de entradas das duas pilhas. A repetição da mesma música é O(1) e não altera nada.

## M08 — Fila e otimização da LSE (`include/fila.h`, `src/fila.c`, `src/lse.c`)
- **Etapa A — fila por composição.** `struct fila { t_lse *lista; }` privada em `fila.c`. A frente da fila é o início da lista e o fim da fila é o fim da lista:
  ```
  fila_criar        -> lse_criar
  fila_enfileirar   -> lse_inserir_fim
  fila_desenfileirar-> lse_remover_inicio
  fila_frente       -> lse_primeiro
  fila_destruir     -> lse_destruir (+ free da fila)
  ```
- **Atividade 1 — desenho** (fila A, B, C; duas retiradas; uma inserção D):
  ```
  inicial:        frente -> [A] -> [B] -> [C] -> NULL
  desenfileirar:  devolve A;  frente -> [B] -> [C]
  desenfileirar:  devolve B;  frente -> [C]
  enfileirar D:   frente -> [C] -> [D] -> NULL
  ```
  Ordem de saída restante: C, D (primeiro a entrar, primeiro a sair).
- **Etapa B — ponteiro `fim` na LSE.** `struct lse` ganhou `t_elem *fim` (continua privado em `lse.c`; `lse.h` não mudou). Antes, `lse_inserir_fim` percorria os n nós até o último: **O(n)**, e a fila herdaria esse custo em `enfileirar`. Agora liga o novo nó direto em `fim->prox` e atualiza `fim`: **O(1)**, sem nenhum laço. Por inspeção do código: `lse_inserir_fim` não tem `while`/`for`, só um teste de lista vazia e duas atribuições.
- **Invariantes da LSE** (documentados em `lse.c`): vazia ⇒ `inicio == NULL`, `fim == NULL`, `tamanho == 0`; não vazia ⇒ `inicio` e `fim` não nulos, `fim` alcançável a partir de `inicio`, `fim->prox == NULL`, nós == `tamanho`; um nó ⇒ `inicio == fim`.
- **Revisão de todas as operações que alteram a estrutura:**

  | Operação | O que muda em `fim` |
  |---|---|
  | `lse_criar` | `fim = NULL` |
  | `lse_inserir_inicio` | se a lista estava vazia, `fim = novo` |
  | `lse_inserir_fim` | `fim->prox = novo` (ou `inicio = novo` se vazia) e `fim = novo` |
  | `lse_inserir_ordenado` | se não há nó seguinte (`atual == NULL`), `fim = novo`; cobre lista vazia, fim e empates (o novo vai depois dos iguais) |
  | `lse_remover_inicio` | se a lista ficou vazia, `fim = NULL` |
  | `lse_remover` | se removeu o último nó, `fim = anterior` (vira `NULL` se era o único) |
  | `lse_destruir` | libera tudo; não precisa tocar em `fim` |
  | falhas de `malloc` | o nó é alocado antes de qualquer ligação: lista (e `fim`) intactos |
- **Custos (antes → depois):**

  | Operação | Antes | Depois |
  |---|---|---|
  | `fila_enfileirar` | O(n) | O(1) |
  | `fila_desenfileirar` / `fila_frente` | O(1) | O(1) |
  | `lse_inserir_ordenado` / `lse_remover` (pior caso) | O(n) | O(n) |
  | `fila_destruir` | O(n) | O(n) |

  O ponteiro extra custa O(1) de espaço por lista. Testes funcionais não provam complexidade: a justificativa é a leitura do código.
- **Integração da fila com o player:** fica para a M09; `player.c` ainda não usa `fila.h`.


## M09 — Fila de reprodução integrada ao `player` (`include/player.h`, `src/player.c`)
- **Representação privada:** `struct player { t_musica *atual; t_pilha *historico; t_pilha *avanco; t_fila *fila; }`. O `player` usa só `pilha.h` e `fila.h`; nenhum nó ou lista interna é acessado. `player.h` só ganhou três declarações.
- **Quem possui o quê:**
  ```
  biblioteca (LSE) ──possui──> t_musica
  player ── atual ───────────> (referencia)
  player ── historico/avanco/fila ──> (referencias; so os NOS sao do player)
  ```
  `player_destruir` libera só estruturas; as músicas só são liberadas pela biblioteca.
- **Simulação do enunciado** (histórico e avanço: base → topo; fila: frente → fim):

  | Ação | Histórico | Atual | Avanço | Fila |
  |---|---|---|---|---|
  | Reproduzir A | — | A | — | — |
  | Enfileirar B, C | — | A | — | B, C |
  | Próximo | A | B | — | C |
  | Anterior | — | A | B | C |
  | Próximo | A | C | — | — |
  | Avançar | A | C | — | — (falha, nada muda) |

  `demo/demo.c m09` reproduz exatamente esta tabela. *Avançar no histórico não é consumir a fila:* o avanço guarda músicas já tocadas e desfeitas; a fila guarda músicas futuras.
- **Ordem das operações em `player_proximo`** (preserva o estado sem simular `malloc`):
  1. **consulta** a frente com `fila_frente` (não remove nada);
  2. chama `player_reproduzir(p, frente)`, a **única** etapa que pode falhar (o `malloc` do nó do histórico). Ela própria só altera `atual` e esvazia o avanço *depois* de empilhar com sucesso, então uma falha deixa tudo como estava;
  3. só então chama `fila_desenfileirar`, que apenas desliga e libera um nó e **não pode falhar**.

  Se a ordem fosse invertida (retirar antes de reproduzir), uma falha de memória perderia a música da fila sem tocá-la. Verificamos isso com `tests/inj_falha_alocacao.c`, que faz falhar cada `malloc`: com o código atual, fila, atual, histórico e avanço ficam intactos; com a ordem invertida de propósito, o harness acusa o erro (os testes normais não percebem).
- **Criação sem vazamento:** `player_criar` aloca struct → histórico → avanço → fila; cada falha libera, na ordem inversa, o que já existia (7 `malloc`s no total; falha em cada um libera tudo, conferido pelo harness).
- **Reuso dos contratos anteriores:** se a frente já é a atual, `player_reproduzir` devolve 1 sem mexer em histórico/avanço e `player_proximo` só consome a entrada. Selecionar outra música invalida o avanço.
- **Custos:** `player_enfileirar` e `player_proxima` O(1) (a M08 tornou `lse_inserir_fim` O(1)); `player_proximo` O(k + 1), k = entradas do avanço descartadas; `anterior`/`avancar` O(1); `player_destruir` O(h + a + q).
- **Efeito no build:** como `player.c` agora depende de `fila.c`, as regras de `build/test_m07_incremental` (`missoes/M07/Makefile.incremental`) e de `build/test_player` (`Makefile`) passaram a listar `src/fila.c` (e `include/fila.h`). Os testes não mudaram.


## M10 — Persistência da biblioteca (`include/persistencia.h`, `src/persistencia.c`)
- **O que se persiste:** só a biblioteca (id, título, artista, duração). Fila, histórico e música atual **não** são salvos; cada sessão começa com um player vazio. Nada de ponteiros, nós ou `fwrite` de structs: arquivo textual portável, uma música por linha.
- **Formato** (detalhes e limites em `docs/contratos.md`): `id;título;artista;duração`, campos separados por `;`, sem escape. Exemplo:
  ```
  1;Aquarela;Toquinho;240
  2;Asa Branca;Luiz Gonzaga;180
  ```
- **Salvar (Etapa A).** `lse_percorrer` só entrega a carga ao callback; por isso o `FILE *` e dois indicadores (`erro`, `invalido`) ficam numa variável estática privada (`ctx`), **reinicializada a cada chamada**. A solução é sequencial: não é reentrante nem thread-safe. Fluxo: (1) percurso de **validação** sem abrir o arquivo; (2) só se tudo for válido, `fopen("w")`; (3) percurso de gravação conferindo o retorno de cada `fprintf`; (4) `ferror` e `fclose`. Validar antes de abrir evita apagar o arquivo bom por causa de um registro ruim.
- **Carregar (Etapa B).** Lê com `fgetc`, byte a byte, num buffer de 256 bytes (um registro válido ocupa no máximo 184 bytes com CRLF), o que permite detectar linha longa e NUL embutido. Separa os 4 campos sem perder campos vazios, valida (`strtol` com verificação de intervalo e consumo total; sinal opcional; sem espaços) e só então chama `musica_criar` e `lse_inserir_fim` (preserva a ordem). Rejeita linha vazia, campo extra ou ausente e números inválidos.
- **Limpeza em falha.** Qualquer erro (linha inválida, `musica_criar` ou `lse_inserir_fim` falhando, erro de leitura ou de `fclose`) leva ao mesmo caminho: se a música ainda não entrou na lista ela é destruída; depois `lse_destruir(lista, musica_destruir)` libera as músicas e os nós já inseridos, o arquivo é fechado e a função devolve `NULL`. A entrada nunca altera a biblioteca em uso. Verificado com `tests/inj_falha_alocacao.c` (falha em cada um dos 7 `malloc`s: nada fica alocado e nenhum descritor vaza) e com AddressSanitizer (arquivo inválido na 4ª linha).
- **Troca segura da biblioteca na aplicação** (`demo/demo.c`, função `substituir`): (1) carregar a nova; se falhar, nada muda; (2) criar o player novo (se falhar, destruir a lista nova); (3) só então destruir o player antigo, **depois** a biblioteca antiga (as referências do player nunca apontam para música já liberada). Na saída: player antes da biblioteca.
  ```
  carregar(novo) ──falhou──> mantem biblioteca e player antigos
        │ ok
  player_criar ──falhou──> destroi lista nova, mantem antigos
        │ ok
  player_destruir(antigo) → lse_destruir(biblioteca antiga) → troca ponteiros
  ```
- **Custos:** salvar e carregar O(n) para n músicas de tamanho limitado (inserção no fim O(1) por causa da M08); memória auxiliar O(1) além da lista carregada.
- **Limites do formato e da solução:** sem escape de `;` (títulos com `;` são recusados); texto em bytes (UTF-8 funciona, mas o limite de 79 é em bytes, não em letras); em Windows, o modo texto troca `\n` por `\r\n` ao gravar (o carregar aceita os dois); erro de E/S no meio do salvar pode deixar arquivo parcial; contexto estático do salvar não é reentrante.
- **Demonstração (duas execuções):** `make demo`; `./build/demo salvar build/biblioteca.txt`; `./build/demo carregar build/biblioteca.txt`; `./build/demo carregar build/nao_existe.txt` (falha, preserva o estado).

## M11 — Integração e testes finais (`src/miniplayer.c`, `src/main.c`)

- Nenhum TAD novo. `miniplayer.c` é só a camada de aplicação: um menu textual sobre `lse` (biblioteca), `player` (atual, histórico, avanço e fila) e `persistencia` (arquivo M10). `main.c` só chama `miniplayer_executar` com `stdin`/`stdout` e o arquivo `biblioteca.txt` (ou o primeiro argumento).
- Propriedade: biblioteca dona das músicas; player só referencia. Pilha e fila compõem a LSE com nós privados.
- Troca de sessão (`substituir`): carregar nova biblioteca → criar novo player → só então destruir o player antigo e depois a biblioteca antiga. Falha em qualquer etapa preserva a sessão.
- Saída: salvar, destruir o player e depois a biblioteca.
- Se o arquivo existe mas é inválido na inicialização, a sessão começa vazia e o arquivo não é sobrescrito automaticamente (evita perder a biblioteca por um erro de arquivo).
- Fila e histórico não são persistidos; só a biblioteca.
- Limitações: reprodução simulada; sem exclusão de músicas; título/artista não podem ter `;`; falhas de alocação e de escrita tardia não foram simuladas no app.