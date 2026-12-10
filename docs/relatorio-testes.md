# Relatório de testes
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos | ponteiro não nulo e campos corretos | conforme esperado (ver resultados M01–M04 abaixo) | passou |

## Casos-limite
- Estrutura vazia:
- Estrutura com um elemento:
- Chave inexistente:
- Falha de alocação (discutir estratégia de simulação):

## Memória
Registrar comandos de compilação, ferramentas utilizadas e problemas corrigidos.


---

## Resultados — M01 a M04
Executados em 20/11/2026 (GCC, `-std=c11 -Wall -Wextra -Wpedantic`, sem avisos).

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos (1,"Teste","Artista",180) | ponteiro não nulo e campos corretos | ponteiro não nulo; id, título, artista e duração corretos | passou |
| T02 | M01 | musica_criar | título original alterado depois da criação | música mantém cópia própria | título preservado | passou |
| T03 | M01 | musica_criar | título e artista com 199 caracteres | truncados em 79 e terminados em `\0` | `strlen == 79` nos dois | passou |
| T04 | M01 | musica_criar | título `NULL`, artista `NULL`, duração -1 | retorna `NULL` | `NULL` nos três casos | passou |
| T05 | M01 | musica_destruir | `NULL` e música válida | sem falha; memória liberada | sem falha, sem vazamentos | passou |
| T06 | M02 | lse_criar/tamanho/primeiro | lista recém-criada | `l != NULL`, tamanho 0, primeiro `NULL` | conforme esperado | passou |
| T07 | M03 | lse_inserir_inicio / percurso | 1 elemento; depois 3 elementos (a, b, c) | tamanho correto; percurso c, b, a | conforme esperado | passou |
| T08 | M03 | lse_percorrer | lista vazia, lista `NULL`, callback `NULL` | callback nunca chamado | 0 visitas | passou |
| T09 | M03 | lse_inserir_inicio | carga `int`, registro tipo música e carga `NULL` | lista genérica; carga `NULL` aceita | conforme esperado | passou |
| T10 | M03 | lse_inserir_inicio | `lista == NULL` | retorna 0, sem acesso inválido | retornou 0 | passou |
| T11 | M03 | lse_destruir | 3 cargas no heap + callback; lista vazia; `NULL` | callback chamado 3 vezes; 0 vezes nos demais | 3 / 0 / 0 | passou |
| T12 | M04 | lse_inserir_fim | lista vazia, depois mais 2 elementos | ordem a, b, c preservada; tamanho 3 | conforme esperado | passou |
| T13 | M04 | lse_buscar | primeiro, intermediário, último, inexistente | carga correspondente / `NULL`; lista inalterada | conforme esperado | passou |
| T14 | M04 | lse_remover | início, meio, fim e único elemento | devolve a carga; religa; tamanho correto | conforme esperado | passou |
| T15 | M04 | lse_remover | chave inexistente (lista cheia e vazia) | `NULL`; lista intacta | conforme esperado | passou |
| T16 | M04 | lse_remover | chave duplicada (5, 5, 8) | remove só a primeira ocorrência | remove `a`; `b` permanece | passou |
| T17 | M04 | lse_remover_inicio | lista vazia, com 3 e com 1 elemento | `NULL` / carga do início / lista vazia | conforme esperado | passou |
| T18 | M04 | remoção + reinserção | esvaziar e inserir de novo | lista volta a funcionar | conforme esperado | passou |
| T19 | M04 | genérico (registro com `id`) | buscar e remover por `id` | comparação por callback, sem `t_musica` em `lse.c` | conforme esperado | passou |
| T20 | M04 | argumentos inválidos | lista `NULL`, callback `NULL`, lista vazia | `0` / `NULL` sem acesso inválido | conforme esperado | passou |

### Estado antes das implementações (registro)
- M01: `test_musica` falhava com `Assertion 'm != NULL' failed` (o stub devolvia `NULL`).
- M02–M04: `src/lse.c` não compilava (28 erros no teste M02: stubs misturados ao código novo, chaves faltando, `t_comparador` indefinido em `lse.h`) e `lse_percorrer` não estava declarada.

### Casos-limite
- Estrutura vazia: T06, T08, T11, T15, T17, T20.
- Estrutura com um elemento: T07, T14, T17.
- Chave inexistente: T13, T15.
- Falha de alocação: não simulada nos testes automatizados. Estratégia possível: um `malloc` "falso" (com `-Wl,--wrap=malloc` ou macro no teste) que falhe na n-ésima chamada, verificando que as funções retornam `0`/`NULL` e deixam a lista inalterada. Fica como melhoria.

### Memória
- Comandos:
  - `make test_missoes` (M02, M03, M04);
  - `make build/test_musica && ./build/test_musica`;
  - `make build/test_lse && ./build/test_lse`;
  - com sanitizers: `gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -Iinclude <teste.c> <fonte.c>`.
- Ferramentas: AddressSanitizer, UndefinedBehaviorSanitizer e LeakSanitizer (todos os testes M01–M04, sem erros nem vazamentos).
- Problemas corrigidos: `lse_buscar` olhava só o primeiro nó; `lse_remover` não atualizava `ant` nem `tamanho`; `lse_remover_inicio` com `assert` invertido; `t_musica` indefinido em `test_m04.c` (tipo local é `musica_t`).
- Os testes detectam defeitos: removendo propositalmente `tamanho--` de `lse_remover`, ou a atualização de `ant`, ou `tamanho++` de `lse_inserir_fim`, `test_m04` falha.

---

## Resultados — M05 a M08
Executados em 02/12/2026 (GCC, `-std=c11 -Wall -Wextra -Wpedantic`, sem avisos).

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T21 | M05 | lse_inserir_ordenado | lista vazia, depois 5 (início), 20 (fim) e 15 (meio) | ordem 5, 10, 15, 20; tamanho 4 | conforme esperado | passou |
| T22 | M05 | lse_inserir_ordenado | empates: ids 10, 10, 5, 10 (registro tipo música) | 5, depois os 10 na ordem de chegada | estável: primeira, segunda, terceira | passou |
| T23 | M05 | lse_inserir_ordenado | lista `NULL`, comparador `NULL` | retorna 0; lista inalterada | retornou 0; tamanho e primeiro iguais | passou |
| T24 | M05 | inserção + remoção | remover 2 e reinserir; esvaziar e inserir de novo | volta à posição correta; lista reutilizável | conforme esperado | passou |
| T25 | M06 | pilha LIFO | empilhar 1, 2; topo; desempilhar; empilhar 3 | saída 2, 3, 1; topo não remove | conforme esperado | passou |
| T26 | M06 | pilha vazia e `NULL` | topo e desempilhar em pilha vazia e `NULL`; empilhar em `NULL` | `NULL` / `NULL` / 0 | conforme esperado | passou |
| T27 | M06 | pilhas independentes | duas pilhas com registros diferentes | operações em uma não afetam a outra | conforme esperado | passou |
| T28 | M06 | pilha_destruir | 3 cargas no heap; 1 desempilhada; destruir com callback | callback chamado 2 vezes | 2 chamadas | passou |
| T29 | M06 | intercalação (teste próprio) | empilhar/topo/desempilhar misturados | ordem LIFO correta ao longo de toda a sequência | conforme esperado | passou |
| T30 | M07 | navegação | reproduzir A, B, C; anterior ×3; avançar ×3 | atual segue A, B, C; limites devolvem 0 | conforme esperado | passou |
| T31 | M07 | ramificação | anterior e depois reproduzir D | avanço é esvaziado; `avançar` devolve 0 | conforme esperado | passou |
| T32 | M07 | mesma música | reproduzir a música atual | retorna 1 e preserva o avanço | conforme esperado | passou |
| T33 | M07 | players independentes | dois players com músicas diferentes | destruir um não afeta o outro | conforme esperado | passou |
| T34 | M07 | argumentos inválidos | player `NULL`, música `NULL`, player vazio | retorna 0 / `NULL`, sem alterar o estado | conforme esperado | passou |
| T35 | M07 | referências emprestadas | `player_destruir` depois do uso | músicas continuam válidas (ids intactos) | conforme esperado | passou |
| T36 | M07 | repetida no histórico (teste próprio) | A, B, A; anterior ×2; avançar ×2 | percorre A, B, A nos dois sentidos | conforme esperado | passou |
| T37 | M08 | fila FIFO | enfileirar 1, 2; frente; desenfileirar; enfileirar 3 | saída 1, 2, 3; frente não remove | conforme esperado | passou |
| T38 | M08 | fila vazia e `NULL` | frente/desenfileirar em fila vazia e `NULL`; destruir `NULL` | `NULL`; sem falha | conforme esperado | passou |
| T39 | M08 | fila_destruir | 2 cargas no heap, 1 desenfileirada | callback chamado 1 vez (só a restante) | 1 chamada | passou |
| T40 | M08 | lista mista (ponteiro `fim`) | inserir início/fim/ordenado e remover início/chave em sequência | ordem e tamanho corretos em toda a sequência | conforme esperado | passou |
| T41 | M08 | `fim` após remoções (teste próprio) | remover último nó, remover único, inserir fim e ordenado no final | `fim` continua correto | conforme esperado | passou |

### Antes e depois da M05–M08
- M05: `test_m05` falhava (`assert(1==0)` e função sem implementação).
- M06: `test_pilha` falhava (`pilha_criar` devolvia `NULL`).
- M07: `test_m07` não compilava (`player.h` não existia).
- M08: `test_m08` e `test_fila` falhavam (`fila_criar` devolvia `NULL`).
- M08 antes da otimização (sem `fim`): `test_m08` passou. Enfileirar era O(n).
- M08 depois da otimização (com `fim`): `test_m08` continua passando, e M03 a M07 também (regressão). Enfileirar é O(1) (por inspeção do código, pois testes funcionais não provam complexidade).

### Casos-limite (M05–M08)
- Estrutura vazia: T21, T24, T26, T30, T34, T38.
- Estrutura com um elemento: T22, T25, T40, T41.
- Chave/elemento inexistente: T26, T34, T38.
- Falha de alocação: não simulada nos testes automatizados (ver estratégia na seção M01–M04). Pelo código, `player_reproduzir`, `player_anterior` e `player_avancar` só mudam o estado depois de empilhar com sucesso; `lse_inserir_ordenado`, `lse_inserir_fim` e `lse_inserir_inicio` criam o nó antes de mexer nos ponteiros.

### Memória
- Comandos: `make test` (testes do kit: música, lista, pilha e fila); `make test_missoes` (M02 a M08); AddressSanitizer: `gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -Iinclude <teste.c> <fontes.c>`.
- Ferramentas: AddressSanitizer, UndefinedBehaviorSanitizer e LeakSanitizer; todos os testes M03 a M08 sem erros nem vazamentos.
- Os testes detectam defeitos no ponteiro `fim`: ao remover propositalmente a atualização de `fim` em `lse_remover`, em `lse_inserir_ordenado` ou em `lse_inserir_inicio`, o `test_m08` falha.

---

## Resultados — M09 e M10
Executados em 05/12/2026 (GCC, `-std=c11 -Wall -Wextra -Wpedantic`, sem avisos).

| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T42 | M09 | player_proximo / navegação | reproduzir A; enfileirar B, C; próximo; anterior; próximo; avançar | atual B, A, C; avanço vazio; avançar falha | conforme esperado | passou |
| T43 | M09 | independência fila × pilhas | anterior e avançar com a fila cheia | a frente da fila não muda | `player_proxima` continua C | passou |
| T44 | M09 | fila vazia | próximo e próxima em player recém-criado | `0` e `NULL` | conforme esperado | passou |
| T45 | M09 | argumentos inválidos | player `NULL`, música `NULL` | `0` / `NULL`, sem alteração | conforme esperado | passou |
| T46 | M09 | duplicatas | enfileirar a mesma música duas vezes; próximo duas vezes | cada próximo consome 1 entrada; a mesma que já toca não muda as pilhas | `anterior` devolve 0 (histórico vazio) | passou |
| T47 | M09 | primeira reprodução | próximo com atual `NULL` | toca sem empilhar `NULL` | conforme esperado | passou |
| T48 | M09 | seleção direta | `player_reproduzir` com a fila cheia | não consome a fila | `player_proxima` inalterada | passou |
| T49 | M09 | instâncias independentes | dois players, filas diferentes | destruir um não afeta o outro | conforme esperado | passou |
| T50 | M09 | referências emprestadas | `player_destruir` | músicas continuam válidas (ids intactos) | conforme esperado | passou |
| T51 | M09 | regressão M07 e M08 | `make test_m07`, `make test_m08` | continuam passando | passaram | passou |
| T52 | M10 | salvar/carregar | lista vazia | arquivo de 0 bytes; carrega lista vazia | conforme esperado | passou |
| T53 | M10 | ida e volta | 3 músicas, com duplicata | mesma ordem e campos; 1ª linha `1;Aquarela;Toquinho;240` | conforme esperado | passou |
| T54 | M10 | formato de linha | CRLF e última linha sem quebra | aceitos | conforme esperado | passou |
| T55 | M10 | carregar inválido | duração negativa, id não numérico, título vazio, campo extra, campo faltando, número enorme, linha vazia, `1x` | retorna `NULL` | `NULL` nos 9 casos | passou |
| T56 | M10 | linha longa e NUL | campo de 300 bytes; `A\0X` no meio | `NULL` | conforme esperado | passou |
| T57 | M10 | salvar inválido | título com `;`; argumentos `NULL` | retorna 0 e **preserva** o arquivo antigo | arquivo "preservar" intacto | passou |
| T58 | M10 | arquivo inexistente | carregar caminho removido | `NULL` | conforme esperado | passou |
| T59 | M10 | limites (teste próprio) | id negativo, duração 0, título de 79 bytes; salvar o que foi carregado | ida e volta exata; arquivo idêntico | conforme esperado | passou |
| T60 | M10 | limites (teste próprio) | `+1;A;B;+5`; ` 5`; CR solto; CR final sem LF; 2147483648; título de 80 bytes | `+` aceito; os demais rejeitados | conforme esperado | passou |
| T61 | M10 | salvar inválido (teste próprio) | duração negativa; título com CR; caminho vazio; pasta inexistente | retorna 0; arquivo antigo preservado | conforme esperado | passou |
| T62 | M10 | duas execuções (demo) | `demo salvar` e depois `demo carregar` | a mesma biblioteca é recuperada | 3 músicas, mesma ordem | passou |
| T63 | M10 | arquivo inexistente (demo) | `demo carregar` de arquivo inexistente | falha sem travar | mensagem `Erro ao carregar`, código 1 | passou |

### Antes e depois (M09 e M10)
- M09: `test_m09` não compilava (`player_enfileirar`, `player_proxima` e `player_proximo` não existiam). Depois da implementação, `make test_m07` deixou de linkar até incluirmos `src/fila.c` no seu Makefile incremental.
- M10: `test_m10` não compilava (`persistencia.h` inexistente). Depois: passa.

### Casos-limite (M09 e M10)
- Estrutura vazia: T44, T52, T58.
- Estrutura com um elemento: T47, T59.
- Elemento inexistente: T44, T58.
- Falha de alocação ou de escrita tardia: **não é simulada** nos testes. Em `player_proximo`, a ordem (consultar, reproduzir, só então retirar) mantém fila e pilhas intactas se algo falhar. Em `biblioteca_carregar`, todos os caminhos de erro passam pelo mesmo ponto de limpeza (`fclose` + `lse_destruir(lista, musica_destruir)`), e uma música não inserida é destruída. Em `biblioteca_salvar`, validar antes de abrir protege o arquivo contra registros inválidos; um erro de E/S no meio pode deixar o arquivo incompleto.

### Memória
- Comandos: `make test_missoes`; AddressSanitizer: `gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined -Iinclude missoes/M10/test_m10.c src/persistencia.c src/lse.c src/musica.c`; o `demo` também foi executado com AddressSanitizer.
- Resultado: sem erros de memória nem vazamentos em M07 a M10 e no `demo`.
- Se `biblioteca_salvar` deixar de validar antes de abrir com `"w"`, o `test_m10` falha (o arquivo "antigo" é apagado).



---

## Resultados — M11 (integração e testes finais)
Executados em 07/12/2026. Ambiente: Linux, GCC 13.3, `-std=c11 -Wall -Wextra -Wpedantic -g`, sem avisos. Asserts ativos (os testes têm `#error` se `NDEBUG` estiver definido).

| ID | Tipo | Comando / cenário | Esperado | Obtido | Status |
|---|---|---|---|---|---|
| T64 | regressão (diagnóstico inicial) | `make test`, `make test_missoes` com o kit M11 recém-instalado | passam | M02–M10 e `test_musica/lse/pilha/fila` passaram, sem alterar nenhum teste | passou |
| T65 | integração | `make test_m11` (teste do professor) | `M11: integracao aprovada` | conforme esperado | passou |
| T66 | memória | `make test_m11_san` (ASan + UBSan, `detect_leaks=1`) | sem diagnósticos | nenhum diagnóstico | passou |
| T67 | regressão + memória | `make test_missoes CFLAGS="-Iinclude -fsanitize=address,undefined -fno-omit-frame-pointer" LDFLAGS="-fsanitize=address,undefined"` | M02–M11 passam sem diagnósticos | passaram, saída com código 0 | passou |
| T68 | integração (próprio) | `make test_m11_proprio`: ids duplicados salvos e carregados | 3 músicas, ordem e duplicata preservadas; busca devolve a 1ª ocorrência | conforme esperado | passou |
| T69 | integração (próprio) | id 0, duração 0, título e artista de 79 bytes, ida e volta | campos idênticos | conforme esperado | passou |
| T70 | unitário (próprio) | mesma música enfileirada 3 vezes | cada `player_proximo` consome 1 entrada; depois fila vazia | conforme esperado | passou |
| T71 | integração (próprio) | `biblioteca_carregar` com linha sem campos, duração `abc` e arquivo inexistente | `NULL` nos três; biblioteca e player antigos intactos | conforme esperado | passou |
| T72 | integração (próprio) | `biblioteca_salvar` em pasta inexistente | retorna 0; biblioteca intacta | conforme esperado | passou |
| T73 | integração (próprio) | troca de sessão: carrega, cria novo player, destrói player antigo e só depois a biblioteca antiga | sem erro de memória | ASan sem diagnósticos (`make test_m11_proprio_san`) | passou |
| T74 | sistema | `make test_sistema`, execução 1: A, B, C; tocar A; enfileirar B, C; próximo, anterior, ver próxima, avançar, anterior, próximo, avançar, ver fila; salvar | B, A, próxima C, B, A, C; avançar falha; fila vazia; arquivo salvo | conforme esperado (7 verificações OK) | passou |
| T75 | sistema | execução 2 (outro processo): carregar, listar, atual, fila, próximo, anterior, avançar | 3 músicas na mesma ordem e campos; player vazio e todas as navegações recusadas | conforme esperado (9 verificações OK) | passou |
| T76 | sistema | execução 3: cadastrar música local `-7`, tocar, carregar arquivo com linha inválida e arquivo inexistente | mensagem de erro, `Sessao mantida`, biblioteca e player intactos | conforme esperado (6 verificações OK) | passou |
| T77 | sistema | execução 4: opção não numérica, opção fora da faixa, ID não numérico, título vazio, título com `;`, duração negativa, ID inexistente, comandos com estruturas vazias | mensagens de erro, sem encerrar | conforme esperado (8 verificações OK) | passou |
| T78 | sistema | execução 5: fim de entrada no meio de um cadastro | encerra com limpeza e código 0 | conforme esperado | passou |
| T79 | sistema + memória | `make test_sistema_san` (aplicação compilada com ASan + UBSan) | mesmas verificações, sem diagnósticos | `SISTEMA M11: aprovado`, sem diagnósticos | passou |

### Mutações (os testes novos detectam defeitos?)
Alteramos temporariamente o código, rodamos e restauramos o original:
- `main.c` aceitando título vazio ou com `;`: `test_sistema` falhou em 4 verificações.
- `main.c` destruindo o player antes de validar o arquivo ao carregar: `test_sistema` falhou em "player intacto".
- `persistencia.c` carregando com `lse_inserir_inicio`: `test_m11_proprio` falhou em "duplicados_e_limites".
- `player.c` sem retirar a frente da fila em `player_proximo`: `test_m09` e `test_m11_proprio` falharam.
- `persistencia.c` salvando sem validar antes de abrir com `w`: `test_m10` falhou.
- Observação: o carregar em ordem inversa **passa** no `test_m10` do professor, porque a lista dele (1, 2, 1) é um palíndromo; quem detecta é o nosso `test_m11_proprio`.

### Defeitos e correções (M11)
- Defeito encontrado na revisão: o menu recusava IDs negativos, mas o formato M10 os aceita; uma música assim, vinda de arquivo, não poderia ser localizada. Correção: o menu aceita qualquer `int` como ID, e o teste de sistema usa `-7`.
- Reescrita para facilitar o estudo: M09, M10 e M11 foram refeitas com funções menores (persistência de 258 para 174 linhas) e rodamos tudo de novo: `make test_missoes`, sanitizadores e as mutações acima.
- O alvo `make` da aplicação só ligava `main.c` e `miniplayer.c`; passou a ligar todos os módulos.
- Nenhum teste anterior foi alterado, nenhum `assert` foi desabilitado.

### Limitações e pendências (M11)
- Falha de alocação e falha de escrita tardia continuam **não simuladas** nos testes.
- Título e artista não podem conter `;` (o menu recusa).
- O contexto do callback de `biblioteca_salvar` é global: não é reentrante.
- IDs repetidos só aparecem se vierem de arquivo editado; o menu não os cria. A busca sempre devolve a primeira ocorrência e "Listar" mostra a posição `[n]` de cada uma.
- Exclusão de música não foi oferecida na aplicação (opcional no enunciado), por isso nenhuma referência do player pode ficar pendente.
- O teste do professor verifica o cenário pelas APIs, não pelo menu; o menu é coberto por `tests/sistema_m11.sh`, que confere o texto impresso (se uma mensagem mudar, o teste precisa mudar).
- Os alvos `test_m11` e `test_m11_san` usam o mesmo arquivo temporário e não devem rodar em paralelo.
- Commit e ensaio da M12: a fazer pela dupla.
