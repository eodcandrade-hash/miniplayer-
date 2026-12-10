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

