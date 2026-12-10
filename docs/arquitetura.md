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

