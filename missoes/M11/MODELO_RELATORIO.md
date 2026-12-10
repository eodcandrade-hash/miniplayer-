# Evidências M11
Dupla: Ester Andrade e Gabriel Rodrigues | Commit: (a preencher após o commit) | Ambiente: Linux, GCC 13.3, `-std=c11 -Wall -Wextra -Wpedantic -g`, 07/12/2026

| Caso/comando | Esperado | Obtido | Status | Evidência |
|---|---|---|---|---|
| make test | aprovação | 4 testes do kit: OK | passou | docs/relatorio-testes.md T64 |
| make test_missoes | aprovação | M02 a M11 aprovadas, sem avisos | passou | T64 |
| make test_m11 | aprovação | `M11: integracao aprovada` | passou | T65 |
| make test_m11_san | sem diagnósticos | nenhum diagnóstico | passou | T66 |
| regressão M02–M11 com sanitizadores | sem diagnósticos | nenhum diagnóstico | passou | T67 |
| duas execuções | biblioteca recuperada | 3 músicas, mesma ordem e campos; player vazio | passou | `make test_sistema` (T74, T75) |
| arquivo inválido | sessão preservada | `Erro ao carregar ... Sessao mantida.`; biblioteca e player intactos | passou | T76 |
| teste próprio | definir | duplicatas, limites (id 0, duração 0, 79 bytes), fila com repetidas, inválido, salvar impossível, troca segura | passou | `make test_m11_proprio` (T68 a T73) |
| entradas inválidas / EOF | sem encerrar abruptamente | mensagens de erro; EOF encerra com limpeza | passou | T77, T78 |
| aplicação com sanitizadores | sem diagnósticos | `SISTEMA M11: aprovado`, sem diagnósticos | passou | `make test_sistema_san` (T79) |

## Defeitos e correções
- O menu recusava IDs negativos, que o formato M10 aceita. Corrigido: qualquer `int`.
- O alvo `make` da aplicação não ligava os módulos de player, fila, pilha, lista e persistência. Corrigido no `Makefile`.
- M09, M10 e M11 foram reescritas com funções menores para facilitar a explicação; todos os testes foram rodados de novo e passam.
- Mutações propositais (título vazio ou com `;` aceito, descartar a sessão antes de validar, carregar na ordem inversa, `próximo` sem consumir a fila, salvar sem validar) foram detectadas pelos testes novos e depois desfeitas.

## Limitações e pendências
- Falha de alocação e falha de escrita tardia não são simuladas.
- `;` não pode aparecer em título ou artista; o contexto do callback de salvar é global (não reentrante).
- Sem exclusão de músicas na aplicação (opcional).
- O teste de sistema confere o texto impresso pelo menu.
- Pendente: commit identificável e ensaio da demonstração.

## Roteiro de demonstração M12
1. `make test_missoes` e `make test_m11_san`: regressão e memória.
2. `make && ./build/miniplayer`: cadastrar A, B, C; tocar A; enfileirar B e C; próximo, anterior, ver próxima, avançar, anterior, próximo, avançar (falha), ver fila (vazia).
3. Salvar (11) e sair (0). Abrir de novo, carregar (12), listar (2) e mostrar o player vazio (6, 7).
4. Carregar um arquivo inválido e mostrar que a biblioteca continua igual.
5. Explicar uma decisão técnica cada: Ester (troca de sessão: preparar antes, destruir player antes da biblioteca); Gabriel (validar antes de abrir com `"w"` na persistência).
