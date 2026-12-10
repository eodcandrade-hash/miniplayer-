# Diário de bordo
> Integrantes: Ester Andrade e Gabriel Rodrigues. 

## Missão M01 — 11/11
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: implementar `musica_criar` e `musica_destruir` e fazer `tests/test_musica.c` passar.
- O que implementamos: alocação dinâmica de `t_musica`, cópia segura dos textos (truncando em 79 caracteres e sempre com `'\0'`) e `free` em `musica_destruir`.
- Decisão técnica e justificativa: copiar as strings em vez de guardar os ponteiros, pois a música não deve depender da vida de strings de quem chamou. Retornar `NULL` para `titulo`/`artista` nulos e `duracao < 0`, para não criar objetos inválidos. `musica_destruir(void *)` aceita `NULL` e serve de callback para a lista.
- Problema encontrado e solução: `strncpy` não termina a string quando a origem é longa; resolvemos escrevendo `'\0'` na última posição (função `copiar_texto`).
- Evidências de testes: antes, `test_musica` falhava (`Assertion 'm != NULL' failed`, pois o stub devolvia `NULL`). Depois: `test_musica: OK`, inclusive com AddressSanitizer.
- Próxima ação: definir a interface da lista (M02).

## Missão M02 — 13/11
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: criar a lista vazia, `lse_tamanho`, `lse_primeiro` e a destruição de lista vazia, preservando `t_elem` interno ao `lse.c`.
- O que implementamos: `lse_criar` (aloca e zera `inicio`/`tamanho`), `lse_tamanho`, `lse_primeiro`.
- Decisão técnica e justificativa: `lse_tamanho(NULL)` devolve 0 e `lse_primeiro(NULL)` devolve `NULL`, para que consultas nunca derrubem o programa. Alocação sempre verificada.
- Problema encontrado e solução: o `lse.c` tinha ficado com os _stubs_ antigos misturados ao código novo (sem fechar chaves e com `(void)l` em função cujo parâmetro era `lista`), e nada compilava (28 erros no teste M02). Apagamos os stubs e reescrevemos cada função completa.
- Evidências de testes: antes, `make -f missoes/M02/Makefile.incremental test_m02` não compilava. Depois: `M02: teste de contrato passou.`
- Próxima ação: inserção no início, percurso e destruição (M03).

## Missão M03 — 16/11
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: inserir no início, percorrer com callback e destruir a lista.
- O que implementamos: `lse_inserir_inicio`, `lse_percorrer`, `lse_destruir`, a função auxiliar privada `criar_elem_lse` e os testes do `test_m03.c` (que tinham `assert(1==0)` como lacunas).
- Decisão técnica e justificativa: carga `NULL` é aceita na inserção (um nó ainda é um nó). `lse_destruir` chama o destrutor uma vez por nó e, com `NULL`, não toca nas cargas.
- Problema encontrado e solução: (1) o código antigo fazia `novo->inicio = novo` e não retornava valor; o certo é `novo->prox = lista->inicio; lista->inicio = novo;`. (2) Na destruição é preciso guardar `prox` antes do `free`. (3) O enunciado da M03 cita `t_visitar` na assinatura, mas define `t_lse_visitar`; adotamos `t_lse_visitar` em todo o projeto. (4) `lse.h` usava `t_lse_comparador` num ponto e `t_comparador` em outros; unificamos em `t_lse_comparador`.
- Evidências de testes: `M03: todos os testes passaram.`; sem erros de memória com AddressSanitizer/LeakSanitizer.
- Próxima ação: inserir no fim, buscar e remover (M04).

## Missão M04 — 18/11
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio` e testes de regressão M03 + M04.
- O que implementamos: as quatro operações e as lacunas do `test_m04.c`: inserção no fim, busca (primeiro/meio/último/ausente), remoção (início, meio, fim, único, inexistente), chaves duplicadas e reinserção.
- Decisão técnica e justificativa: a ordem dos argumentos do comparador é `(carga, chave)`, como no teste do professor (antes estava invertida em `lse_buscar`). `lse_remover` mantém `ant` e `cam`; só o nó é liberado e a carga é devolvida a quem chamou. Sem ponteiro `fim` (O(n)), como pede a M04. Cargas `NULL` não são usadas em busca/remoção: devolver `NULL` também significa "não encontrado".
- Problema encontrado e solução: (1) `lse_buscar` retornava `NULL` dentro do `while` (só olhava o 1º nó). (2) `lse_remover` não atualizava `ant` (quebrava a remoção no meio) e não decrementava `tamanho`. (3) `lse_remover_inicio` tinha `assert(lista==NULL)` invertido e `tamanho-1;` sem efeito. (4) `test_m04.c` usava `t_musica` (tipo inexistente nesse arquivo) onde o tipo local se chama `musica_t`; corrigimos o nome do tipo, sem tocar em nenhuma asserção.
- Evidências de testes: `M04: todos os testes passaram.`; `M02`, `M03` também passam (sem regressões); sanitizers sem erros. Mutações propositais (remover `tamanho--`, remover a atualização de `ant`) são detectadas pelo teste M04.
- Próxima ação: M05, inserção ordenada e ampliação dos testes.

## Missão M05 — 23/11
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: implementar `lse_inserir_ordenado` (inserção em lista já ordenada) e completar `test_m05.c`.
- O que implementamos: `lse_inserir_ordenado` em `src/lse.c`, com três ponteiros (`ant`, `atual`, `novo`) e o comparador `t_lse_comparador`. Também preenchemos as lacunas do `test_m05.c` (que tinham `assert(1==0)`): lista vazia, início, meio, fim, empates estáveis, argumentos inválidos e reinserção.
- Decisão técnica e justificativa: o laço avança enquanto `comparar(atual->carga, nova) <= 0`; assim o elemento novo entra depois dos iguais e a inserção é estável. O comparador recebe duas cargas (existente, nova), diferente da busca por chave. Em argumento inválido ou falha de `malloc`, a lista não é alterada (o nó é criado antes de mexer nos ponteiros).
- Problema encontrado e solução: o enunciado cita `t_comparador` na assinatura, mas o nosso projeto usa `t_lse_comparador` (decisão da M03); mantivemos `t_lse_comparador`. No teste de empates, o `assert(1==0)` ficava depois do `lse_destruir`; reorganizamos para conferir a ordem antes de destruir.
- Evidências de testes: antes, `test_m05` falhava (`assert(1==0)` e função sem implementação). Depois: `M05: todos os testes passaram.`, e M02, M03 e M04 continuam passando.
- Próxima ação: pilha (M06).

## Missão M06 — 25/11
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: TAD Pilha genérico, LIFO, reutilizando a lista.
- O que implementamos: as cinco funções de `src/pilha.c`, só com delegação a `lse_*`: `pilha_criar` (`lse_criar`), `pilha_empilhar` (`lse_inserir_inicio`), `pilha_desempilhar` (`lse_remover_inicio`), `pilha_topo` (`lse_primeiro`) e `pilha_destruir` (`lse_destruir`). Teste próprio `intercalacao` no `test_m06.c`.
- Decisão técnica e justificativa: o topo é o início da lista (O(1)); remover no fim custaria O(n). Em `pilha_criar`, se a lista não puder ser criada, liberamos a pilha já alocada (falha parcial). Não validamos carga `NULL`, conforme o enunciado, mas documentamos a ambiguidade. A pilha não copia cargas.
- Problema encontrado e solução: era preciso incluir `<stdlib.h>` para `malloc`/`free`, e `pilha_destruir` precisa liberar a pilha **depois** da lista.
- Evidências de testes: antes, `test_pilha` falhava (`pilha_criar` devolvia `NULL`). Depois: `M06: todos os testes passaram.` e `test_pilha: OK`; sem erros de memória com AddressSanitizer.
- Próxima ação: histórico e navegação (M07).

## Missão M07 — 27/11
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: controlador `t_player` com duas pilhas (histórico e avanço) para navegar entre músicas.
- O que implementamos: `include/player.h` e `src/player.c` com `player_criar`, `player_reproduzir`, `player_anterior`, `player_avancar`, `player_atual` e `player_destruir`, mais a função privada `transferir`. Teste próprio `repetida_no_historico` no `test_m07.c`.
- Decisão técnica e justificativa: `anterior` e `avançar` são simétricos, então ambos usam `transferir(origem, destino)`. Na transferência, primeiro consultamos o topo da origem, depois empilhamos a atual no destino e só então desempilhamos da origem; assim, se empilhar falhar, o estado anterior fica intacto. `player_reproduzir` com a mesma referência retorna 1 sem mexer em nada (preserva o avanço); com outra música, esvazia o avanço. O player só guarda referências e nunca libera músicas.
- Problema encontrado e solução: a primeira reprodução não pode empilhar `NULL` (`atual == NULL`); tratamos esse caso à parte. `player_criar` precisa liberar o que já alocou se alguma pilha falhar (`pilha_destruir(NULL)` é aceito).
- Evidências de testes: antes, `test_m07` nem compilava (`player.h` não existia). Depois: `M07: todos os testes passaram.`; sem erros de memória com AddressSanitizer.
- Próxima ação: fila e otimização da lista (M08).

## Missão M08 — 30/11
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: TAD Fila (FIFO) por composição com a LSE e, depois, otimizar a inserção no fim com um ponteiro `fim`.
- O que implementamos: (A) as cinco funções de `src/fila.c`, com delegação a `lse_*` (enfileirar usa `lse_inserir_fim`, desenfileirar usa `lse_remover_inicio`). (B) campo privado `t_elem *fim` em `struct lse` e revisão de **todas** as operações: criar, inserir início/fim/ordenado, remover início, remover por chave e destruir. Teste próprio `fim_apos_remocoes`.
- Decisão técnica e justificativa: o `fim` só existe dentro de `lse.c`, então nenhum contrato público mudou. Os casos delicados são remover o último nó (`fim = ant`) e remover o único (`inicio` e `fim` viram `NULL`). Em `lse_inserir_ordenado`, `fim` é atualizado quando o nó entra depois de todos, inclusive nos empates.
- Problema encontrado e solução: é fácil esquecer de atualizar o `fim` em operações que não parecem mexer no final (como `lse_remover` de um nó do final). Por isso escrevemos o teste `fim_apos_remocoes`. Quando o ponteiro `fim` é propositalmente removido de `lse_remover`, `lse_inserir_ordenado` ou `lse_inserir_inicio`, o `test_m08` falha.
- Complexidade (por inspeção do código, pois testes funcionais não provam complexidade): `lse_inserir_fim` não tem laço, só `lista->fim->prox = novo`. Enfileirar passou de O(n) para O(1).
- Evidências de testes: `test_m08` passou **antes** da otimização (fila sobre `lse_inserir_fim` com percurso) e **depois** (com `fim`). `M08: testes aprovados`; `make test_missoes` passa de M02 a M08; sem erros de memória com AddressSanitizer.
- Próxima ação: atualizar a documentação final e fazer o commit da M08.

## Missão M09 — 02/12
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: integrar a fila de reprodução (M08) ao player (M07) sem duplicar estruturas.
- O que implementamos: campo privado `t_fila *fila` em `src/player.c`; `player_enfileirar`, `player_proxima` e `player_proximo` (declaradas em `include/player.h`); criação e destruição do player passaram a incluir a fila.
- Decisão técnica e justificativa: `player_proximo` consulta a frente da fila, chama `player_reproduzir` e só depois retira a entrada. Assim reaproveita as regras da M07 (mesma música não muda as pilhas, nova música esvazia o avanço, primeira reprodução não empilha `NULL`) e, se a reprodução falhar, a fila continua intacta. `anterior`, `avançar` e `reproduzir` não consomem a fila.
- Problema encontrado e solução: como `player.c` passou a usar a fila, o `missoes/M07/Makefile.incremental` deixou de linkar (`undefined reference` a `fila_*`). Acrescentamos `src/fila.c` e `include/fila.h` na lista de dependências dele, sem alterar o teste da M07.
- Evidências de testes: antes, `test_m09` não compilava (funções inexistentes). Depois: `M09: testes aprovados.`; M07 e M08 continuam passando; sem erros de memória com AddressSanitizer.
- Próxima ação: persistência da biblioteca em arquivo (M10).

## Missão M10 — 04/12
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: salvar a biblioteca em arquivo de texto e reconstruí-la em outra execução.
- O que implementamos: `include/persistencia.h` e `src/persistencia.c` com `biblioteca_salvar` e `biblioteca_carregar`; o programa curto de demonstração `src/demo.c` (alvo `make demo`) com duas execuções (`salvar` e `carregar`); teste próprio `teste_proprio` no `test_m10.c`.
- Decisão técnica e justificativa: o formato é uma linha por música (`id;titulo;artista;duracao`), pois gravar valores em texto permite reconstruir a lista sem ponteiros. Em `salvar`, todos os registros são validados antes de abrir com `"w"`, porque abrir apaga o arquivo antigo. Em `carregar`, lemos caractere a caractere com limite de 255 bytes para detectar linha longa e NUL, e validamos antes de `musica_criar`. O contexto do callback (`FILE *` e erro) é uma variável privada do módulo, o que torna a função sequencial e não reentrante (documentado).
- Problema encontrado e solução: (1) `strnlen` não existe em `-std=c11` (aviso de declaração implícita); trocamos por um laço que olha no máximo 80 bytes. (2) Em erro de carga é preciso destruir a lista parcial com `musica_destruir` e, se a inserção falhar, liberar a música que ainda não entrou na lista. (3) Na troca de biblioteca, o player antigo deve ser destruído antes da biblioteca antiga.
- Evidências de testes: antes, `test_m10` não compilava (`persistencia.h` não existia). Depois: `M10: testes passaram`, com ida e volta, vazia, CRLF, última linha sem quebra, entradas inválidas, linha longa, NUL e arquivo existente preservado; sem erros de memória com AddressSanitizer. Duas execuções do `demo` (`salvar` e depois `carregar`) mostram a mesma biblioteca.
- Próxima ação: revisar a documentação e fazer o commit da M10.


## Missão M11 — 07/12
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: consolidar. Integrar biblioteca, player e persistência em uma aplicação executável com menu, sem criar novos TADs, e produzir evidências para a M12.
- O que implementamos: `src/main.c` com o menu textual (cadastrar, listar, localizar por ID, tocar, enfileirar, atual, ver próxima, próximo, anterior, avançar, salvar, carregar); `src/miniplayer.c` só mostra o banner; `Makefile` liga todos os módulos na aplicação e ganhou `test_sistema`, `test_sistema_san`, `test_m11_proprio` e `test_m11_proprio_san`; `tests/sistema_m11.sh` (teste de sistema com várias execuções); `tests/test_m11_proprio.c` (casos limite).
- Decisão técnica e justificativa: (1) duas variáveis do `main.c` (`biblioteca` e `player`) guardam a sessão; sem struct nova e sem TAD. (2) Carregar prepara a nova biblioteca e o novo player vazio antes de descartar os antigos; em falha a sessão fica intacta; depois destrói o player e só então a biblioteca. (3) Toda entrada passa por `fgets` + `strtol` com validação completa; linha longa é descartada e EOF encerra com limpeza. (4) O menu recusa IDs repetidos no cadastro; se houver repetidos vindos de arquivo, a busca devolve a primeira ocorrência e a listagem mostra a posição. (5) Não oferecemos exclusão, assim o player nunca fica com referência pendente.
- Problema encontrado e solução: na revisão (Gabriel), o menu rejeitava IDs negativos, que o formato M10 aceita. Passamos a aceitar qualquer `int`. Também percebemos que o alvo da aplicação não ligava os módulos novos. Por fim, reescrevemos M09, M10 e M11 com funções pequenas e comentários simples, para a dupla conseguir explicar cada linha; os mesmos testes (inclusive os do professor) continuam passando.
- Evidências de testes: `make test`, `make test_missoes`, `make test_m11` e `make test_m11_san` passaram; regressão M02–M11 também com ASan/UBSan; `make test_sistema` (cinco execuções) e `make test_sistema_san` passaram; quatro mutações propositais foram detectadas. Detalhes em `docs/relatorio-testes.md` (T64 a T79).
- Próxima ação: commit, ensaio da demonstração e M12 (09/12): arquitetura, reprodução, persistência e testes; cada integrante explica uma decisão técnica.
