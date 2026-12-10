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

## Decisões técnicas (preencher)
- Por que `void *`?
- Quem é dono das cargas?
- Como tratar referências compartilhadas?
- Quando adicionar ponteiro `fim`?

---

## M01 — Música
- `musica.c` é independente: só usa `stdlib.h` e `string.h`. `t_musica` guarda cópias dos textos em arrays de 80 bytes, evitando que a música dependa do tempo de vida de strings alheias.
- `musica_destruir` recebe `void *` para ser usada como callback de `lse_destruir` sem conversões.

## M02 — Lista: criação e consultas
- `lse.h` expõe apenas o tipo opaco `t_lse`. `t_elem` (nó com `void *carga` e `prox`) e os campos de `t_lse` (`inicio`, `tamanho`) ficam **só em `lse.c`**.
- **Por que `void *`?** A lista guarda qualquer tipo (`int`, `t_musica`...) sem conhecê-lo. O custo é perder a checagem de tipos do compilador; quem chama é responsável por usar a carga com o tipo correto.
- **Quem é dono das cargas?** Quem as cria. A lista é dona apenas dos **nós**. Só `lse_destruir` com callback não nulo libera cargas.

## M03 — Lista: inserção no início, percurso, destruição
- `lse_percorrer` permite a quem usa a lista visitar os elementos por callback (`t_lse_visitar`), sem ver `t_elem`.
- Função auxiliar privada `static criar_elem_lse` centraliza a alocação de nós; é usada por todas as inserções.
- Diagrama (inserção no início): `inicio → [c] → [b] → [a] → NULL`.

## M04 — Lista: fim, busca e remoção
- Comparação por callback `t_lse_comparador(carga, chave)`: `lse.c` nunca menciona `t_musica`; a aplicação compara por `id`.
- **Remoção:** percorre mantendo `ant` (anterior) e `cam` (atual). No primeiro nó, atualiza `inicio`; nos demais, `ant->prox = cam->prox`. Libera só o nó e devolve a carga.
- Desenhos dos ponteiros que mudam:
  - lista vazia: nada a remover (`inicio == NULL`);
  - um nó `inicio → [x] → NULL`: `inicio = NULL`, `tamanho = 0`;
  - três nós `[a]→[b]→[c]`: remover `a` muda `inicio`; remover `b` muda `a->prox`; remover `c` muda `b->prox` para `NULL`.
- **Quando adicionar ponteiro `fim`?** Na M04 `lse_inserir_fim` era O(n). O ponteiro `fim` foi adicionado na M08, quando a fila passou a precisar de inserção rápida no final (ver M08).
- **Referências compartilhadas:** a biblioteca será dona das músicas; fila e histórico só guardarão ponteiros. Antes de liberar uma música, ela deve ser removida dessas estruturas (regra do README).

