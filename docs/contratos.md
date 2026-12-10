# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

---

## M01 — TAD Música (`include/musica.h`, `src/musica.c`)

### `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`
- **Pré-condições:** `titulo` e `artista` não nulos; `duracao >= 0` (segundos). `id` pode ser qualquer inteiro; a unicidade não é verificada pelo TAD.
- **Pós-condições:** objeto alocado no heap com os campos preenchidos. `titulo` e `artista` são **copiados** para os arrays internos (80 bytes cada); textos com 80 caracteres ou mais são **truncados** em 79 e sempre terminam em `'\0'`. Alterar a string original depois não afeta a música.
- **Retorno:** ponteiro para a música em caso de sucesso; `NULL` se `titulo`/`artista` forem `NULL`, se `duracao < 0` ou se `malloc` falhar.
- **Memória:** aloca com `malloc`; **quem chama é dono** do ponteiro e deve liberar com `musica_destruir`.
- **Invariantes:** `titulo` e `artista` são strings C válidas (terminadas em `'\0'`).
- **Testes:** `tests/test_musica.c` (T01–T05 do relatório).

### `void musica_destruir(void *carga)`
- **Pré-condições:** `carga` é `NULL` ou foi devolvido por `musica_criar` e ainda não foi liberado.
- **Pós-condições:** a memória da música é liberada; o ponteiro passa a ser inválido.
- **Retorno:** nenhum. `NULL` é aceito e não faz nada.
- **Memória:** libera a música. A assinatura `void *` permite usá-la como callback `destruir_carga` de `lse_destruir`.
- **Testes:** `tests/test_musica.c`.

---

## M02 — TAD Lista Simplesmente Encadeada: criação e consultas (`include/lse.h`, `src/lse.c`)

### `t_lse *lse_criar(void)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** lista vazia: `inicio == NULL` e `tamanho == 0`.
- **Retorno:** ponteiro para a lista; `NULL` se faltar memória.
- **Memória:** aloca só a estrutura da lista. Quem chama libera com `lse_destruir`.
- **Invariantes:** todas as invariantes da LSE (acima) valem para a lista vazia.
- **Testes:** `missoes/M02/TESTE_INCREMENTAL_M02.c`; `missoes/M03/test_m03.c`.

### `int lse_tamanho(const t_lse *lista)`
- **Pré-condições:** nenhuma. **Decisão da dupla:** `lista == NULL` é tratada como lista sem elementos.
- **Pós-condições:** a lista não é modificada.
- **Retorno:** número de nós; `0` para lista vazia ou `NULL`.
- **Memória:** não aloca nem libera. **Custo:** O(1) (lê o campo `tamanho`).
- **Testes:** M02, M03 e M04 (`conferir` em `test_m04.c`).

### `void *lse_primeiro(const t_lse *lista)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** a lista não é modificada (apenas consulta, não remove).
- **Retorno:** carga do primeiro nó; `NULL` se a lista for `NULL` ou estiver vazia.
- **Memória:** não aloca nem libera. A carga continua pertencendo a quem a inseriu.
- **Observação:** como a carga `NULL` é permitida (ver M03), `NULL` pode significar "vazia" ou "primeiro nó com carga nula"; use `lse_tamanho` para distinguir.
- **Testes:** M02, M03, M04.

---

## M03 — Inserção no início, percurso e destruição

### `int lse_inserir_inicio(t_lse *lista, void *carga)`
- **Pré-condições:** `lista` válida. `carga` pode ser `NULL`.
- **Pós-condições:** novo nó no início apontando para o antigo primeiro; `tamanho` aumenta em 1; a carga é **guardada por referência**, sem cópia.
- **Retorno:** `1` no sucesso; `0` se `lista == NULL` ou se faltar memória (lista inalterada).
- **Memória:** aloca um nó (`t_elem`). A carga continua pertencendo a quem a inseriu. **Custo:** O(1).
- **Decisão:** carga `NULL` é aceita ("um nó ainda é um nó"). Isso gera ambiguidade com o retorno `NULL` de busca/remoção; por isso a M04 não usa cargas `NULL` (ver abaixo).
- **Testes:** `test_m03.c` (`teste_encadeamento_e_percurso`, `teste_carga_generica`), `tests/test_lse.c`.

### `void lse_percorrer(const t_lse *lista, t_lse_visitar visitar)`
- **Tipo:** `typedef void (*t_lse_visitar)(void *carga);`
- **Pré-condições:** o callback não deve inserir nem remover nós da lista durante o percurso.
- **Pós-condições:** `visitar` é chamado uma vez por nó, do início ao fim; a lista não é modificada.
- **Retorno:** nenhum. Não faz nada se `lista == NULL` ou `visitar == NULL`; em lista vazia o callback não é chamado.
- **Memória:** não aloca nem libera. **Custo:** O(n).
- **Testes:** `test_m03.c`; `conferir` em `test_m04.c`.

### `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`
- **Pré-condições:** `lista` é `NULL` ou foi criada por `lse_criar` e ainda não foi destruída.
- **Pós-condições:** todos os nós e a própria lista são liberados. Se `destruir_carga != NULL`, é chamada **uma vez por nó**, antes de liberar o nó; se for `NULL`, as cargas não são tocadas (não se presume que estejam no heap).
- **Retorno:** nenhum. `lista == NULL` não faz nada.
- **Memória:** libera nós e lista. Quem ainda tiver ponteiro para a lista ou, no caso de `destruir_carga != NULL`, para as cargas, não pode mais usá-los.
- **Implementação:** o ponteiro `prox` é guardado antes de `free` do nó atual.
- **Testes:** `test_m03.c` (`teste_destruicao_com_callback`), M04 (destruição com `NULL`); executados com AddressSanitizer/LeakSanitizer sem erros.

---

## M04 — Inserção no fim, busca e remoção

**Tipo do comparador:** `typedef int (*t_lse_comparador)(const void *carga, const void *chave);` — retorna `0` quando a carga corresponde à chave. A ordem dos argumentos é **(carga, chave)**, como nos testes do professor. O comparador não pode alterar carga nem chave. A lista nunca conhece `t_musica`: quem chama fornece o comparador (por exemplo, por `id`).

**Ambiguidade da carga `NULL`:** `lse_buscar`, `lse_remover` e `lse_remover_inicio` devolvem `NULL` para "não encontrado" e também seriam `NULL` para uma carga `NULL` armazenada. Por isso, **nos cenários de busca/remoção não se devem inserir cargas `NULL`**. Uma API futura poderia resolver isso devolvendo o código de sucesso/falha pelo retorno e a carga por um parâmetro de saída (`int lse_remover(lista, chave, cmp, void **saida)`), ou fornecendo `lse_contem`/índice.

### `int lse_inserir_fim(t_lse *lista, void *carga)`
- **Pré-condições:** `lista` válida.
- **Pós-condições:** novo nó é o último; a ordem dos demais é preservada; `tamanho` aumenta em 1.
- **Retorno:** `1` no sucesso; `0` se `lista == NULL` ou faltar memória (lista inalterada).
- **Memória:** aloca um nó; a carga continua sendo de quem a inseriu.
- **Custo:** O(n) na M04 (percorria a cadeia). **Atualizado na M08:** O(1), pois usa o ponteiro `fim` (ver M08).
- **Testes:** `test_m04.c` (`teste_inserir_fim_e_buscar`, `teste_remover_*`).

### `void *lse_buscar(const t_lse *lista, const void *chave, t_lse_comparador comparar)`
- **Pré-condições:** `comparar` não nulo.
- **Pós-condições:** a lista **não** é modificada.
- **Retorno:** a **primeira** carga com `comparar(carga, chave) == 0`; `NULL` se não houver, ou se `lista`/`comparar` forem `NULL`.
- **Memória:** não aloca nem libera; a carga devolvida continua na lista.
- **Custo:** O(n).
- **Testes:** `test_m04.c` (primeiro, intermediário, último, inexistente, lista vazia, `NULL`, `int` e registro tipo música).

### `void *lse_remover(t_lse *lista, const void *chave, t_lse_comparador comparar)`
- **Pré-condições:** `comparar` não nulo.
- **Pós-condições:** remove **somente o primeiro** nó correspondente; religa o anterior ao seguinte (ou atualiza `inicio` se for o primeiro nó); `tamanho` diminui em 1. Se não encontrar, a lista fica intacta.
- **Retorno:** a carga removida; `NULL` se não encontrada ou se `lista`/`comparar` forem `NULL`.
- **Memória:** libera **apenas o nó**; **a carga é devolvida e quem a recebe decide se a libera** (por exemplo, `musica_destruir`).
- **Custo:** O(n).
- **Invariantes:** ao esvaziar a lista, `inicio == NULL` e `tamanho == 0`.
- **Testes:** `test_m04.c` (início, meio, fim, único elemento, chave inexistente, chave duplicada, reinserção).

### `void *lse_remover_inicio(t_lse *lista)`
- **Pré-condições:** nenhuma.
- **Pós-condições:** remove o primeiro nó, atualiza `inicio` e diminui `tamanho`.
- **Retorno:** a carga do nó removido; `NULL` se a lista for `NULL` ou estiver vazia.
- **Memória:** libera só o nó; a carga é devolvida a quem chamou. **Custo:** O(1).
- **Testes:** `test_m04.c` (`teste_remover_inicio`, `teste_argumentos_invalidos`), `tests/test_lse.c`.

---

---

## M05 — Inserção ordenada

### `int lse_inserir_ordenado(t_lse *lista, void *carga, t_lse_comparador comparar)`
- **Pré-condições:** `lista != NULL` e `comparar != NULL`. A lista já deve estar ordenada pelo **mesmo critério** de `comparar`; a operação não corrige uma lista desordenada.
- **Comparação:** chamada como `comparar(carga_existente, carga_nova)`. Aqui os **dois** argumentos são cargas (diferente da busca por chave da M04). Retorna negativo, zero ou positivo se a primeira for menor, igual ou maior que a segunda.
- **Pós-condições:** a carga nova fica na posição que mantém a ordem; `tamanho` aumenta exatamente 1; nenhum nó fica inacessível nem há ciclos.
- **Empates (estabilidade):** a carga nova é inserida **depois** de todas as que têm a mesma chave, preservando a ordem de chegada. Na prática, o percurso avança enquanto `comparar(atual, nova) <= 0`.
- **Retorno:** `1` no sucesso; `0` se `lista` ou `comparar` forem `NULL`, ou se faltar memória (lista inalterada).
- **Memória:** aloca um único nó; a carga é guardada por referência (sem copiar a `t_musica`) e continua pertencendo a quem a criou.
- **Complexidade:** tempo O(n) no pior caso (percorre até achar a posição; a inserção no início de `lse_inserir_inicio` é O(1) porque não precisa procurar); espaço O(1).
- **Invariantes:** `inicio` aponta para o primeiro nó (ou `NULL` se vazia); `tamanho` bate com o número de nós.
- **Testes:** `missoes/M05/test_m05.c` (lista vazia, início, meio, fim, empates estáveis, argumentos inválidos, remoção seguida de reinserção, `int` e registro tipo música).

---

## M06 — TAD Pilha (`include/pilha.h`, `src/pilha.c`)

**Composição:** a pilha guarda apenas um `t_lse *lista` (privado) e delega tudo a `lse_*`. O **topo** é o **início** da lista. Não há código de encadeamento na pilha. Cargas `NULL` não devem ser usadas: `NULL` também é o retorno de pilha vazia.

| Função | Delega para | Pré-condições | Retorno | Custo |
|---|---|---|---|---|
| `t_pilha *pilha_criar(void)` | `lse_criar` | nenhuma | pilha vazia; `NULL` se faltar memória (libera alocação parcial) | O(1) |
| `int pilha_empilhar(t_pilha *pilha, void *carga)` | `lse_inserir_inicio` | pilha válida | `1` sucesso; `0` se pilha `NULL` ou falta de memória (pilha inalterada) | O(1) |
| `void *pilha_desempilhar(t_pilha *pilha)` | `lse_remover_inicio` | nenhuma | carga do topo (sem liberá-la); `NULL` se vazia ou `NULL` | O(1) |
| `void *pilha_topo(const t_pilha *pilha)` | `lse_primeiro` | nenhuma | carga do topo **sem remover**; `NULL` se vazia ou `NULL` | O(1) |
| `void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *))` | `lse_destruir` | `pilha` `NULL` ou válida | nada; `NULL` não faz nada | O(n) |

- **Memória:** a pilha aloca nós e a si mesma. **Não copia nem é dona das cargas**, salvo se `destruir_carga != NULL` na destruição, que então libera cada carga restante (só use se cada carga tiver dono exclusivo). Para guardar referências emprestadas (por exemplo, músicas da biblioteca), destrua com `NULL`.
- **Invariantes:** as da LSE, valendo para a lista interna. Duas pilhas criadas separadamente são independentes.
- **Testes:** `missoes/M06/test_m06.c` (LIFO, topo não destrutivo, vazio, `NULL`, independência, propriedade das cargas e o teste próprio `intercalacao`); `tests/test_pilha.c`.

---

## M07 — Histórico e navegação (`include/player.h`, `src/player.c`)

**Representação privada:** `t_musica *atual`, `t_pilha *historico` (músicas já tocadas; topo = mais recente) e `t_pilha *avanco` (músicas desfeitas por `player_anterior`; topo = próxima). O player usa só a interface pública de `pilha.h`. Ele **guarda referências**: as músicas são de quem as criou (a biblioteca, ou o chamador nos testes) e o player **nunca** as libera. Não se armazena `NULL` nas pilhas.

| Função | Contrato |
|---|---|
| `t_player *player_criar(void)` | Sem música atual e com as duas pilhas vazias. `NULL` se faltar memória, liberando o que foi alocado. |
| `int player_reproduzir(t_player *p, t_musica *m)` | Rejeita (`0`) `p` ou `m` `NULL`. Se a atual for diferente de `m`: empilha a atual no histórico (a primeira reprodução não empilha `NULL`), passa a tocar `m` e **esvazia o avanço**. Se `m` for a mesma referência que já toca: retorna `1` sem alterar nada (o avanço é preservado). Se empilhar falhar: retorna `0` e o estado anterior fica intacto. |
| `int player_anterior(t_player *p)` | `0` se `p` for `NULL` ou o histórico estiver vazio (sem alterar nada). Senão: a atual vai para o avanço, o topo do histórico passa a ser a atual e retorna `1`. |
| `int player_avancar(t_player *p)` | Simétrica: origem é o avanço e destino é o histórico. |
| `t_musica *player_atual(const t_player *p)` | Música atual; `NULL` se não houver ou se `p` for `NULL`. Não altera nada. |
| `void player_destruir(t_player *p)` | Libera as duas pilhas e o player; **nunca** as músicas. Aceita `NULL`. |

- **Ordem segura em anterior/avançar** (função auxiliar privada `transferir`): consulta o topo da origem, empilha a atual no destino e **só então** remove da origem. Assim, se empilhar falhar, nada muda.
- **Complexidade:** `player_anterior` e `player_avancar`, O(1). `player_reproduzir` é O(1) mais o custo de esvaziar o avanço: O(k), sendo k o tamanho do avanço. `player_destruir`: O(n + k), sendo n o tamanho do histórico e k o do avanço.
- **Referências pendentes:** se a biblioteca excluir uma música, é preciso retirá-la do player antes (regra do README). O player não tem como saber.
- **A mesma música pode aparecer em posições diferentes do histórico** (por exemplo, A, B, A).
- **Invariantes:** o histórico só tem elementos se houver música atual; nenhuma pilha contém `NULL`.
- **Testes:** `missoes/M07/test_m07.c` (navegação, limites, ramificação, mesma música, instâncias independentes, `NULL`, referências emprestadas e o teste próprio `repetida_no_historico`).

---

## M08 — Fila e otimização da LSE

### Etapa A — TAD Fila (`include/fila.h`, `src/fila.c`)
**Composição:** a fila guarda só um `t_lse *lista` (privado) e delega tudo a `lse_*`. Entra pelo **fim** e sai pelo **início**. Cargas `NULL` não devem ser usadas (ambíguo com fila vazia, mesma política da LSE).

| Função | Delega para | Retorno | Custo |
|---|---|---|---|
| `t_fila *fila_criar(void)` | `lse_criar` | fila vazia; `NULL` se faltar memória (libera alocação parcial) | O(1) |
| `int fila_enfileirar(t_fila *fila, void *carga)` | `lse_inserir_fim` | `1` sucesso; `0` se fila `NULL` ou falta de memória (fila inalterada) | O(n) antes da etapa B; **O(1)** depois |
| `void *fila_desenfileirar(t_fila *fila)` | `lse_remover_inicio` | carga da frente (sem liberá-la); `NULL` se vazia ou `NULL` | O(1) |
| `void *fila_frente(const t_fila *fila)` | `lse_primeiro` | carga da frente **sem remover**; `NULL` se vazia ou `NULL` | O(1) |
| `void fila_destruir(t_fila *fila, void (*destruir_carga)(void *))` | `lse_destruir` | nada; `NULL` não faz nada | O(n) |

- **Memória:** a fila não copia cargas. `fila_desenfileirar` devolve a carga sem liberá-la. Com `destruir_carga != NULL`, só as cargas ainda na fila são liberadas; com `NULL`, nenhuma.
- **Testes:** `missoes/M08/test_m08.c` (FIFO, propriedade, lista mista); `tests/test_fila.c`.

### Etapa B — Ponteiro `fim` na LSE (`src/lse.c`)
Acrescentado **apenas** à representação privada: `struct lse { t_elem *inicio; t_elem *fim; int tamanho; }`. O contrato público de nenhuma função mudou.

**Invariantes novos:**
- Lista vazia: `inicio == NULL`, `fim == NULL` e `tamanho == 0`.
- Lista não vazia: `inicio` e `fim` não nulos; `fim` é alcançável a partir de `inicio` e `fim->prox == NULL`; o número de nós é `tamanho`.
- Lista com um nó: `inicio == fim`.

**Como cada operação mantém o `fim`:**

| Operação | O que faz com `fim` |
|---|---|
| `lse_criar` | `fim = NULL` |
| `lse_inserir_inicio` | se a lista estava vazia, `fim = novo` |
| `lse_inserir_fim` | liga `fim->prox = novo` (sem percorrer) e `fim = novo`; em lista vazia, `inicio = fim = novo` |
| `lse_inserir_ordenado` | se o nó entrou depois de todos (inclusive em empates), `fim = novo` |
| `lse_remover_inicio` | se a lista ficou vazia, `fim = NULL` |
| `lse_remover` | se removeu o último nó, `fim = ant` (que é `NULL` se era o único) |
| `lse_destruir` | libera tudo; nada a atualizar |

- **Complexidade:** inserir no fim passou de O(n) para O(1) (ligação direta ao último nó, sem laço). `lse_inserir_ordenado` e `lse_remover` continuam O(n) no pior caso. Espaço extra: O(1) por lista (um ponteiro).
- **Em caso de falha** (falta de memória), nenhuma operação altera `inicio`, `fim` nem `tamanho`.
- **Testes:** `test_m08.c` (`lista_mista`, que mistura todas as operações, e o teste próprio `fim_apos_remocoes`); regressão M03, M04 e M05.

---

## M09 — Integração da fila de reprodução (`include/player.h`, `src/player.c`)

**Representação privada atualizada:** `t_musica *atual`, `t_pilha *historico`, `t_pilha *avanco` e **`t_fila *fila`** (próximas músicas). O player usa só as interfaces públicas de pilha e fila. As operações da M07 continuam com o mesmo contrato. A fila, como as pilhas, guarda **referências** para músicas que pertencem à biblioteca e **não aceita `NULL`**.

| Função | Contrato |
|---|---|
| `int player_enfileirar(t_player *p, t_musica *m)` | Acrescenta a referência `m` ao **final** da fila. Retorna `1` no sucesso; `0` se `p` ou `m` forem `NULL` ou faltar memória (fila intacta). Não muda a música atual nem as pilhas. Repetidas são permitidas. Custo O(1). |
| `t_musica *player_proxima(const t_player *p)` | **Consulta** a frente da fila sem retirar. `NULL` se a fila estiver vazia ou `p` for `NULL`. Custo O(1). |
| `int player_proximo(t_player *p)` | Toca a frente da fila e retira **exatamente uma** entrada. Segue `player_reproduzir`: se for outra música, a atual vai para o histórico e o avanço é esvaziado; se for a mesma que já toca, só consome a entrada (histórico e avanço intactos); a primeira reprodução não empilha `NULL`. Retorna `1` no sucesso; `0` se `p` for `NULL`, a fila estiver vazia ou a reprodução falhar (fila e estado intactos). Custo O(k + 1), com k = tamanho do avanço. |
| `t_player *player_criar(void)` | Agora também cria a fila. Se qualquer pilha ou a fila falhar, libera tudo que já foi alocado e retorna `NULL`. |
| `void player_destruir(t_player *p)` | Libera as duas pilhas, a fila e o player. **Nunca libera músicas.** Aceita `NULL`. Custo O(h + a + q). |

- **`player_anterior`, `player_avancar` e `player_reproduzir` não consomem a fila.** Próximo ≠ avançar: *próximo* consome a frente da fila; *avançar* recupera o topo da pilha de avanço.
- **Ordem das operações em `player_proximo` (preserva o estado se algo falhar):** 1) consulta a frente (`fila_frente`); 2) chama `player_reproduzir`, que só altera o estado depois de empilhar com sucesso; 3) só então retira a entrada da fila. Se o passo 2 falhar, nada foi retirado.
- **Propriedade:** a biblioteca possui as músicas; o player apenas as referencia. Não exclua músicas ainda referenciadas por ele.
- **Invariantes:** nenhuma estrutura contém `NULL`; o histórico só tem elementos se houver música atual.
- **Testes:** `missoes/M09/test_m09.c` (`integracao`, `limites`) e regressão M07 e M08.

---

## M10 — Persistência da biblioteca (`include/persistencia.h`, `src/persistencia.c`)

**Escopo:** só a biblioteca (lista de músicas) é gravada. Fila, histórico e música atual **não** são persistidos. Nunca se gravam ponteiros, nós ou `structs` em binário. A LSE continua genérica: só `persistencia.c` conhece `t_musica`.

**Formato textual:** uma música por linha, na ordem da lista, quatro campos separados por `;`:
```text
1;Aquarela;Toquinho;240
2;Asa Branca;Luiz Gonzaga;180
```
- `id`: inteiro decimal no intervalo de `int` (pode ser negativo); `duracao`: inteiro decimal não negativo, em segundos. Sinal `+` ou `-` opcional, sem espaços.
- `titulo` e `artista`: de 1 a 79 bytes, sem `;`, CR, LF ou NUL.
- Sem cabeçalho. Arquivo de zero bytes representa biblioteca vazia. Ordem e duplicatas preservadas. Não há exigência de IDs únicos.
- Ao ler, aceita LF, CRLF e última linha sem quebra. Rejeita linha vazia, campos a mais ou a menos, número inválido ou fora do intervalo, texto vazio ou maior que 79 bytes (**não trunca**), byte NUL e linha com mais de 255 bytes.

### `int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)`
- **Pré-condições:** `biblioteca` e `caminho` não nulos; `caminho` não vazio; a lista só contém referências válidas a músicas (sem cargas `NULL`).
- **Pós-condições:** o arquivo contém uma linha por música, na ordem da lista. A biblioteca e as músicas **não são modificadas**.
- **Retorno:** `1` se todas as escritas e o `fclose` tiverem sucesso; `0` em argumento inválido, registro inválido (texto vazio, com `;`, CR ou LF, com mais de 79 bytes, ou duração negativa) ou erro de abertura, escrita ou fechamento.
- **Ordem das operações:** 1) **valida todos os registros antes** de abrir com `"w"`, por um percurso de validação; assim um registro inválido **não trunca** um arquivo existente; 2) abre; 3) percorre gravando com `fprintf`; 4) confere o erro de escrita (`fprintf`, `ferror`) e o retorno de `fclose`.
- **Contexto do callback:** `lse_percorrer` só entrega a carga, então o `FILE *` e o indicador de erro ficam em uma variável privada do módulo, reinicializada a cada chamada. A solução é **sequencial, não reentrante e não thread-safe**.
- **Limite:** um erro de E/S durante a gravação pode deixar o arquivo incompleto (a substituição atômica por arquivo temporário seria uma extensão).
- **Memória:** não aloca. **Custo:** O(n) tempo; O(1) memória auxiliar.
- **Testes:** `missoes/M10/test_m10.c`.

### `t_lse *biblioteca_carregar(const char *caminho)`
- **Pré-condições:** `caminho` não nulo e não vazio.
- **Pós-condições:** devolve uma **nova** lista com as músicas do arquivo, na mesma ordem; a lista é **proprietária das músicas** (liberar com `lse_destruir(lista, musica_destruir)`).
- **Retorno:** a lista (vazia, se o arquivo tiver zero bytes) ou `NULL` em qualquer erro: argumento inválido, arquivo inexistente, linha inválida, erro de leitura ou de `fclose`, falta de memória.
- **Como lê:** caractere a caractere (`fgetc`) com limite de 255 bytes por linha; assim detecta linha longa e NUL embutido. Separa os quatro campos sem perder campos vazios. Valida números com `strtol` (sinal opcional e dígitos, sem espaços, consumo total, `errno`, intervalo de `int`) e valida os textos **antes** de chamar `musica_criar`. Insere com `lse_inserir_fim`.
- **Limpeza em erro:** fecha o arquivo e destrói a lista parcial com `musica_destruir`; se a inserção falhar, destrói a música que ainda não entrou na lista. Nenhum vazamento em arquivo inválido.
- **Memória:** aloca a lista e uma música por linha; **quem recebe é dono**. **Custo:** O(n) tempo (inserção no fim é O(1) desde a M08); O(1) de memória auxiliar além da lista.
- **Testes:** `missoes/M10/test_m10.c`.

### Integração e propriedade (aplicação `src/main.c`, opção Carregar)
- **Biblioteca possui as músicas; o player só as referencia.** Por isso, ao trocar de biblioteca: carrega a nova **antes** de descartar a antiga; cria o novo player; se qualquer passo falhar, o estado antigo é mantido. Só então destrói o **player antigo antes da biblioteca antiga**.
- Ao sair: salva a biblioteca (tratando o erro) e destrói o player **antes** da biblioteca.



## M11 — Aplicação (`src/main.c`)
A M11 não acrescenta funções públicas nem altera contratos M01–M10. As funções do `main.c` são `static` (privadas); os contratos relevantes são os do comportamento do menu.

### Contratos do menu
- **Entrada:** cada pergunta lê uma linha. Número inválido, fora da faixa, vazio ou linha longa demais → mensagem de erro, nada é alterado, o menu volta. EOF encerra o programa normalmente (código 0), destruindo player e biblioteca.
- **Cadastrar:** ID `int` (qualquer valor de `int`, inclusive negativo) que ainda não exista; título e artista de 1 a 79 caracteres, sem `;`; duração `int >= 0`. Sucesso: a música é criada com `musica_criar` e entra no fim da biblioteca. Se a inserção falhar, a música é destruída (ainda é de quem criou).
- **Localizar / tocar / enfileirar:** por ID, com `lse_buscar`; ID inexistente → "Musica nao encontrada." sem alterar o player. Com IDs repetidos, usa a primeira ocorrência.
- **Atual / ver próxima / próximo / anterior / avançar:** só chamam `player_*`; com estruturas vazias mostram mensagem e não alteram nada.
- **Salvar:** `biblioteca_salvar` no caminho informado (Enter = `data/biblioteca.txt`); falha mostra erro e não altera a sessão. O arquivo `data/` precisa existir.
- **Carregar:** troca atômica da sessão. Pré-condição de sucesso: o arquivo é válido e há memória para o novo player. Pós-condição: biblioteca nova, player novo e **vazio** (fila e histórico não são persistidos). Em qualquer falha, a biblioteca e o player atuais ficam como estavam.
- **Propriedade de memória:** biblioteca é dona das músicas; player só referencia; destruição sempre na ordem player → biblioteca. A aplicação não oferece exclusão de música.
- **Invariante da sessão:** toda referência guardada no player aponta para uma música que está na biblioteca atual.
- **Limitação:** a reprodução é simulada (só imprime texto).
