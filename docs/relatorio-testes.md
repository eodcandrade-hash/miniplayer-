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

