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

## Estado atual (após a M11)
| Missão | Conteúdo | Situação |
|---|---|---|
| M01 | `musica_criar` / `musica_destruir` | concluída |
| M02 | `lse_criar`, `lse_tamanho`, `lse_primeiro` | concluída |
| M03 | `lse_inserir_inicio`, `lse_percorrer`, `lse_destruir` | concluída |
| M04 | `lse_inserir_fim`, `lse_buscar`, `lse_remover`, `lse_remover_inicio` | concluída |
| M05 | `lse_inserir_ordenado` | concluída |
| M06 | TAD pilha (`pilha_*`) | concluída |
| M07 | histórico e navegação (`player_*`) | concluída |
| M08 | TAD fila (`fila_*`) e ponteiro `fim` na lista | concluída |
| M09 | fila de reprodução no player (`player_enfileirar`, `player_proxima`, `player_proximo`) | concluída |
| M10 | persistência da biblioteca (`biblioteca_salvar`, `biblioteca_carregar`) | concluída |
| M11 | aplicação com menu, integração e testes finais | concluída (falta o commit) |

## Como executar o que existe hoje
```bash
make                       # compila o miniplayer
make test_missoes          # testes das missões M02 a M11
make build/test_musica && ./build/test_musica   # M01
make build/test_lse && ./build/test_lse
```
### Demonstração (M09 e M10: duas execuções)
```bash
make demo
./build/demo salvar   data/biblioteca.txt   # cria 3 músicas e grava no arquivo
./build/demo carregar data/biblioteca.txt   # em outra execução, recupera a biblioteca do arquivo
```
O formato do arquivo é uma música por linha: `id;titulo;artista;duracao`.

`make test` roda os testes do kit (música, lista, pilha e fila).

Os testes de cada missão ficam em `missoes/Mxx/` e são incluídos pelo `Makefile` com `-include $(wildcard missoes/M*/Makefile.incremental)`.

## Aplicação (M11)
```bash
make && ./build/miniplayer     # menu textual (0 = sair)
```
Opções: 1 cadastrar, 2 listar, 3 localizar por ID, 4 tocar, 5 enfileirar, 6 atual, 7 ver próxima da fila, 8 próximo, 9 anterior, 10 avançar, 11 salvar, 12 carregar. Ao salvar/carregar, Enter usa `data/biblioteca.txt`. Carregar troca biblioteca e player (o player volta vazio); se o arquivo for inválido, a sessão fica como estava.

### Testes da M11
```bash
make test                  # kit: música, lista, pilha, fila
make test_missoes          # M02 a M11 (inclui o teste do professor)
make test_m11              # integração do professor
make test_m11_san          # idem com AddressSanitizer + UBSan
make test_m11_proprio      # nosso teste de casos limite (make test_m11_proprio_san com sanitizadores)
make test_sistema          # menu em 5 execuções (duas execuções, arquivo inválido, entradas inválidas)
make test_sistema_san      # idem, aplicação com sanitizadores
```
Evidências, defeitos e limitações: `docs/relatorio-testes.md` (T64 a T79).

## Decisões da dupla
- Tipos públicos da lista: `t_lse_comparador` (ordem `(carga, chave)`) e `t_lse_visitar`.
- `lse_tamanho(NULL)` devolve 0; `lse_primeiro(NULL)` devolve `NULL`.
- Carga `NULL` é aceita na inserção, mas **não** deve ser usada em busca/remoção (ver `docs/contratos.md`, M04).
- `lse_inserir_ordenado`: o comparador recebe `(carga_existente, carga_nova)` e, em empates, a nova entra depois (estável).
- Pilha e fila só delegam a `lse_*`; o ponteiro `fim` é privado a `lse.c`.
- O player guarda referências e nunca libera músicas.
- `test_m04.c`: corrigido `t_musica` para `musica_t` (tipo local do arquivo), sem alterar nenhuma asserção.
- O player agora tem uma fila de reprodução; `próximo` consome a fila e `anterior`/`avançar` só usam as pilhas.
- Só a biblioteca é persistida (fila, histórico e música atual não). O arquivo grava valores, nunca ponteiros.
- `missoes/M07/Makefile.incremental`: acrescentado `src/fila.c` às dependências, pois o player passou a usar a fila.
- M11: menu em `src/main.c`, sem novos TADs; o `Makefile` principal liga todos os módulos na aplicação. IDs duplicados: o cadastro os recusa e a busca devolve a primeira ocorrência. Exclusão de música não é oferecida (evita referências pendentes). O destino do arquivo é `data/` (a pasta precisa existir).
