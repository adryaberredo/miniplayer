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

## Missão M07 — 27/11
- Integrantes e papéis: Hagata (codificou) e Adrya (revisou).
- Objetivo: criar o controlador de navegação `t_player` (`include/player.h`, `src/player.c`) com duas pilhas independentes da M06 (histórico e avanço), sem quebrar M02–M06.
- O que implementamos: `player_criar` (libera o que já alocou se alguma pilha falhar), `player_reproduzir` (empilha a atual no histórico, seleciona a nova e esvazia o avanço; a primeira reprodução não empilha `NULL`; a mesma referência é sucesso sem alteração), `player_anterior` e `player_avancar` (operações simétricas), `player_atual` e `player_destruir` (libera pilhas e controlador, nunca as músicas). Escrevemos `tests/test_player.c` com a tabela do enunciado, a mesma música preservando o avanço, repetição no histórico, posse das músicas (heap + ASan) e uma navegação longa de 200 músicas.
- Decisão técnica e justificativa: em `anterior`/`avancar` consultamos o topo com `pilha_topo`, empilhamos no destino e só então desempilhamos a origem. Assim, se o `malloc` do empilhamento falhar, o estado anterior fica intacto. Em `reproduzir` fazemos o mesmo: a atual é empilhada antes de trocar `atual` e esvaziar o avanço. O player só usa `pilha.h`; a LSE e `t_elem` continuam encapsulados. Não guardamos `NULL` nas pilhas.
- Problema encontrado e solução: esvaziar o avanço em `reproduzir` precisa de um laço de `pilha_desempilhar` (a pilha não tem "limpar"); por isso `reproduzir` custa O(k). Não mexemos na interface da pilha, porque a M06 não deve mudar.
- Reflexão: *anterior/avançar são O(1)* porque só consultam, empilham e desempilham o topo (tudo O(1)). *Selecionar outra música pode custar O(k)* porque descartar a ramificação exige esvaziar o avanço. *Referências pendentes* se evitam retirando a música do player antes de a biblioteca excluí-la (exclusão segura fica para missão posterior). *A mesma música pode aparecer em várias posições do histórico* (A, B, A), pois cada posição é uma referência separada.
- Evidências de testes: `make test_m07` imprime `M07: todos os testes passaram.`; `make test_missoes` roda M02 a M08; `make test` inclui `test_player`. Compilado com `-fsanitize=address,undefined`, sem erros nem vazamentos.
- Próxima ação: M08 — fila FIFO e ponteiro `fim` na LSE.


## Missão M08 — 30/11
- Integrantes e papéis: Hagata (codificou) e Adrya (revisou).
- Objetivo: (A) implementar a fila FIFO por composição com a LSE; (B) otimizar `lse_inserir_fim` para O(1) com um ponteiro `fim`, sem mudar API nem contratos anteriores.
- Etapa A: `src/fila.c` guarda só `t_lse *lista` e delega a `lse_criar`, `lse_inserir_fim`, `lse_remover_inicio`, `lse_primeiro` e `lse_destruir`. `fila_criar` libera a struct se a lista falhar. `make test_m08` passou com `lse_inserir_fim` ainda O(n). Complexidade registrada antes da mudança: `fila_enfileirar` O(n).
- Etapa B: acrescentamos `t_elem *fim` só à `struct lse` (em `lse.c`; `lse.h` não mudou). Revisamos todas as operações que mudam a estrutura: `lse_criar` (`fim = NULL`), `lse_inserir_inicio` (lista vazia define `fim`), `lse_inserir_fim` (liga em `fim->prox`, sem percurso), `lse_inserir_ordenado` (se não há seguinte, `fim = novo`, inclusive em empates), `lse_remover_inicio` (lista vazia zera `fim`) e `lse_remover` (se removeu o último, `fim = anterior`). `lse_destruir` não precisa mudar.
- Decisão técnica e justificativa: invariantes escritos como comentário em `lse.c` (vazia ⇒ `inicio == fim == NULL`; um nó ⇒ `inicio == fim`; `fim->prox == NULL`). A fila não mudou nada na Etapa B, porque só usa a interface pública da lista. Justificamos O(1) por inspeção: `lse_inserir_fim` não tem laço.
- Problema encontrado e solução: o ponteiro `fim` fica pendente em dois casos fáceis de esquecer: remover o único nó e remover o último por chave. Escrevemos `tests/test_lse_fim.c` (sequências mistas contra um modelo em vetor) e `tests/test_fila.c` ampliado (reuso depois de esvaziar, 1000 itens, destruição com callback).
- Evidências de testes: `make test_m08`, `make test_missoes` (M02 a M08), `make test` e `-fsanitize=address,undefined`, tudo sem falhas. Validamos os testes com defeitos injetados em `lse.c` (não zerar `fim` ao esvaziar, não recuar `fim` ao remover o último, não atualizar `fim` em `inserir_fim`, em `inserir_inicio` ou em `inserir_ordenado`); todos foram detectados por `test_lse_fim` e `test_m08`.
- Próxima ação: M09 — integrar a fila ao `player` (02/12) e criar a simulação em `miniplayer.c`.


## Missão M09 — 02/12
- Integrantes e papéis: Hagata (codificou) e Adrya (revisou).
- Objetivo: integrar a fila FIFO da M08 ao controlador `player` da M07, sem quebrar M02–M08 nem mudar a interface de pilha e fila.
- O que implementamos: `t_fila *fila` na struct privada do `player`; `player_enfileirar` (rejeita `NULL`, delega a `fila_enfileirar`), `player_proxima` (consulta a frente) e `player_proximo`. `player_criar` agora cria a fila e libera tudo o que já havia sido alocado se algo falhar; `player_destruir` também destrói a fila (nunca as músicas). Completamos `test_m09.c` com cinco testes próprios: frente igual à atual (só consome), frente diferente (invalida o avanço), seleção direta e navegação sem consumir a fila, fila de 50 músicas com ida e volta pelo histórico e pelo avanço, e duplicatas com destruição de fila cheia.
- Decisão técnica e justificativa: `player_proximo` **consulta** a frente, chama `player_reproduzir` (a única etapa que pode falhar, e que preserva o estado se falhar) e **só depois** retira da fila. Assim uma falha de alocação não perde a música da fila. `player_proximo` reaproveita `player_reproduzir` para herdar o contrato da M07 (mesma referência = só consome; outra = invalida o avanço).
- Problema encontrado e solução: com a fila dentro de `player.c`, `make test_m07` e `make test_player` deixaram de linkar, porque as regras de compilação não listavam `src/fila.c`. Acrescentamos `src/fila.c` (e `include/fila.h`) às dependências de `missoes/M07/Makefile.incremental` e de `test_player` no `Makefile`; os testes não foram alterados.
- Falha de alocação (os testes do kit não simulam): explicamos a ordem das operações em `docs/arquitetura.md` e confirmamos com `tests/inj_falha_alocacao.c`, que faz falhar cada `malloc`; ele detecta a ordem errada (retirar da fila antes de reproduzir), que os testes normais não percebem.
- Evidências de testes: `make test_m09` imprime `M09: testes aprovados.`; `make test_missoes` roda M02 a M10; `make test` passa; AddressSanitizer/UBSan sem erros. `./build/demo m09` reproduz a tabela do enunciado. Testes validados com defeitos injetados em `player.c` (não consumir a fila, não passar pelo histórico, esquecer a fila no destruir, `proxima` sempre `NULL`, `anterior` consumindo a fila, aceitar `NULL`); todos detectados.
- Próxima ação: M10 — persistência da biblioteca em arquivo.


## Missão M10 — 04/12
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: salvar a biblioteca em arquivo textual e reconstruí-la em outra execução, sem persistir fila, histórico nem música atual.
- O que implementamos: `include/persistencia.h` e `src/persistencia.c`. `biblioteca_salvar` valida todos os registros num percurso (`lse_percorrer`, contexto estático privado), só então abre com `"w"`, confere cada `fprintf`, `ferror` e `fclose`. `biblioteca_carregar` lê byte a byte com `fgetc` (limite de 256 bytes por linha, detecta NUL), separa os quatro campos sem perder vazios, valida com `strtol` (intervalo e consumo total) e insere com `lse_inserir_fim`. Em qualquer erro, destrói a música ainda não inserida e a lista parcial com `musica_destruir` e fecha o arquivo. `demo/demo.c` mostra salvar, encerrar e carregar em outra execução, com troca segura de biblioteca e player.
- Teste próprio (`teste_proprio` em `test_m10.c`): limites de `int` (`INT_MIN`, `INT_MAX`, sinal `+`), título/artista com 79 bytes (aceito) e 80 (rejeitado), UTF-8, CRLF e última linha sem quebra, zero bytes, 20 arquivos inválidos (espaço em número, `0x10`, decimal, vazio, campo extra, CR solitário...), registros que o salvar recusa **sem apagar** o arquivo existente (título vazio, duração negativa, `;`, CR, LF, título sem `\0`, carga `NULL`), caminho vazio ou inexistente, e independência de duas cargas do mesmo arquivo.
- Decisão técnica e justificativa: validar **antes** de abrir com `"w"`, porque `"w"` apaga o arquivo anterior; um registro ruim não pode destruir um arquivo bom. Sem escape para `;`: o salvar recusa em vez de gravar um arquivo que não voltaria igual. A biblioteca em uso nunca é alterada durante a leitura; a aplicação só troca biblioteca e player depois de carregar com sucesso e de criar o novo player.
- Problema encontrado e solução: (1) `lse_percorrer` só entrega a carga ao callback, então o `FILE *` ficou num contexto estático reinicializado a cada chamada (sequencial, não reentrante). (2) `strtol` ignora espaços iniciais e aceita `"+"`; por isso conferimos o primeiro caractere (sinal ou dígito), `endptr` e `ERANGE`. (3) Uma linha vazia é erro, mas o fim do arquivo depois do último `\n` não é; tratamos os dois casos separadamente em `ler_linha`.
- Limpeza em falha e limites: ver `docs/arquitetura.md`. Os testes não injetam falhas de alocação ou de escrita tardia; `tests/inj_falha_alocacao.c` faz falhar cada `malloc` do carregar e confirma que nada fica alocado e que o arquivo é fechado. Escrita tardia (disco cheio) não foi simulada; o código só confere os retornos.
- Evidências de testes: `make test_m10` imprime `M10: testes passaram`; `make test_missoes` roda M02 a M10; `make test` passa; AddressSanitizer/UBSan sem erros. Demonstração: `./build/demo salvar build/biblioteca.txt` e, em outra execução, `./build/demo carregar build/biblioteca.txt` listam as mesmas 3 músicas; com arquivo inexistente a carga falha e o estado antigo é preservado. Validamos os testes com defeitos injetados em `persistencia.c` (número com espaço, CR no CRLF, salvar sem validar, campo extra, título longo, lista parcial vazando, linha vazia aceita, última linha sem quebra recusada); todos detectados. A checagem de duração negativa no carregar é redundante com `musica_criar` (que já recusa), por isso remover só ela não muda o resultado.
- Próxima ação: M11 (07/12) — integração e testes finais.

## Missão M11 — 07/12
- Integrantes e papéis: Adrya (codificou) e Hagata (revisou).
- Objetivo: integrar biblioteca, player e persistência numa aplicação executável (menu textual), sem novos TADs, e fechar os testes finais.
- O que implementamos: `miniplayer_executar` em `src/miniplayer.c` (cadastrar, listar, localizar, selecionar, atual, enfileirar, próxima, consumir fila, anterior, avançar, salvar, carregar, sair), `main.c`, alvo do app no Makefile ligando todos os módulos e `tests/test_app.c`.
- Decisão técnica e justificativa: IDs duplicados são recusados no cadastro; a busca devolve a primeira ocorrência e a listagem mostra a posição. Não oferecemos exclusão, pois a fila e o histórico guardam referências. Arquivo inválido na inicialização não é sobrescrito na saída.
- Problema encontrado e solução: [PREENCHER com algo real que vocês encontraram; se nada ocorreu, escrevam isso].
- Evidências de testes: `make test_m11`, `make test_m11_san`, `make test_missoes` e `make test` (inclui `test_app`). Duas execuções do app: a 1ª cadastra e sai, a 2ª lista a biblioteca recuperada. Arquivo inválido mantém a sessão e o arquivo intactos.
- Teste próprio (`tests/test_app.c`): estruturas vazias, entradas inválidas, ID `INT_MIN`, título de 79 e 80 bytes, ID duplicado, `;`, duração negativa e fora de `int`, fila consumida até esvaziar, duas execuções, arquivo inválido e carga falhando no meio da sessão.
- Próxima ação: M12 (09/12) — ensaiar a apresentação.
