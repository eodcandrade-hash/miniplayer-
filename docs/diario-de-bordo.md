# Diário de bordo
> Integrantes: Ester Andrade e Gabriel Rodrigues. 

## Missão M01 — 11/11
- Integrantes e papéis: Ester codifica, Gabriel revisa.
- Objetivo: implementar `musica_criar` e `musica_destruir` e fazer `tests/test_musica.c` passar.
- O que implementamos: alocação dinâmica de `t_musica`, cópia segura dos textos (truncando em 79 caracteres e sempre com `'\0'`) e `free` em `musica_destruir`.
- Decisão técnica e justificativa: copiar as strings em vez de guardar os ponteiros, pois a música não deve depender da vida de strings de quem chamou. Retornar `NULL` para `titulo`/`artista` nulos e `duracao < 0`, para não criar objetos inválidos. `musica_destruir(void *)` aceita `NULL` e serve de callback para a lista.
- Problema encontrado e solução: `strncpy` não termina a string quando a origem é longa; resolvemos escrevendo `'\0'` na última posição (função `copiar_texto`).
- Evidências de testes: antes, `test_musica` falhava (`Assertion 'm != NULL' failed`, pois o stub devolvia `NULL`). Depois: `test_musica: OK`, inclusive com AddressSanitizer.
- Próxima ação: definir a interface da lista (M02).

## Missão M02 — 13/11
- Integrantes e papéis: Gabriel codifica, Ester revisa.
- Objetivo: criar a lista vazia, `lse_tamanho`, `lse_primeiro` e a destruição de lista vazia, preservando `t_elem` interno ao `lse.c`.
- O que implementamos: `lse_criar` (aloca e zera `inicio`/`tamanho`), `lse_tamanho`, `lse_primeiro`.
- Decisão técnica e justificativa: `lse_tamanho(NULL)` devolve 0 e `lse_primeiro(NULL)` devolve `NULL`, para que consultas nunca derrubem o programa. Alocação sempre verificada.
- Problema encontrado e solução: o `lse.c` tinha ficado com os _stubs_ antigos misturados ao código novo (sem fechar chaves e com `(void)l` em função cujo parâmetro era `lista`), e nada compilava (28 erros no teste M02). Apagamos os stubs e reescrevemos cada função completa.
- Evidências de testes: antes, `make -f missoes/M02/Makefile.incremental test_m02` não compilava. Depois: `M02: teste de contrato passou.`
- Próxima ação: inserção no início, percurso e destruição (M03).

