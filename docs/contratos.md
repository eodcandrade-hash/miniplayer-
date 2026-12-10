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

