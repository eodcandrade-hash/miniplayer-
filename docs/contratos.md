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

