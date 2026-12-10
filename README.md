# MiniPlayer — ICC002 (2026/2)
Projeto integrador progressivo, em duplas, em C. Reprodução **simulada**.

## Compilação
`make` e `./build/miniplayer`.

## Testes
`make test`. **ATENÇÃO:** os testes estão preparados para falhar até que os stubs sejam implementados. Isso é intencional. Comece com `make build/test_musica && ./build/test_musica`.

## Contratos
- `void *carga` é genérico; a lista não conhece `t_musica`.
- A lista possui os nós, **não** as cargas, salvo quando `lse_destruir` recebe callback destruidor.
- Remover devolve a carga e libera apenas o nó.
- Pilha e fila reutilizam `lse_*`, sem manipular `t_elem`.
- Biblioteca possui as músicas; histórico e fila só as referenciam.
- Antes de liberar uma música, remover referências a ela de fila e histórico.

## Como documentar
Preencher `docs/arquitetura.md`, `docs/contratos.md`, `docs/diario-de-bordo.md` e `docs/relatorio-testes.md` a cada missão. Ver `GUIA_ESTUDANTE.md`.

## Estado atual (após a M03)
| Missão | Conteúdo | Situação |
|---|---|---|
| M01 | `musica_criar` / `musica_destruir` | concluída |
| M02 | `lse_criar`, `lse_tamanho`, `lse_primeiro` | concluída |
| M03 | `lse_inserir_inicio`, `lse_percorrer`, `lse_destruir` | concluída |

## Como executar o que existe hoje
```bash
make                       # compila o miniplayer
make test_missoes          # testes das missões M02 a M03
make build/test_musica && ./build/test_musica   # M01
```
`make test` roda os testes do kit (música, lista, pilha e fila).

Os testes de cada missão ficam em `missoes/Mxx/` e são incluídos pelo `Makefile` com `-include $(wildcard missoes/M*/Makefile.incremental)`.

## Decisões da dupla
- `lse_tamanho(NULL)` devolve 0; `lse_primeiro(NULL)` devolve `NULL`.
