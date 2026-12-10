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

## M05 — Inserção ordenada
- `lse_inserir_ordenado` fica em `lse.c` e usa o mesmo `t_lse_comparador` da busca. Como o comparador é fornecido por quem chama, a mesma lista pode ser ordenada por `id`, título ou duração sem alterar `lse.c`.
- Ponteiros usados: `ant` (nó anterior), `atual` (primeiro nó maior que o novo) e `novo`. Liga-se `ant -> novo -> atual`. Quatro situações:
  - lista vazia: `inicio = novo`;
  - início: `novo->prox = inicio; inicio = novo`;
  - meio: `ant->prox = novo; novo->prox = atual`;
  - fim: `atual == NULL`, então `ant->prox = novo; novo->prox = NULL`.
- Empates: o percurso avança enquanto `comparar(atual, nova) <= 0`, portanto o novo vem depois dos iguais (estável).
- **Por que inserir no início é O(1) e a inserção ordenada O(n)?** A primeira não precisa procurar a posição; a segunda precisa percorrer a lista até achá-la.
- **Risco de critérios diferentes:** se duas inserções usarem critérios distintos, a lista deixa de estar ordenada para qualquer um dos dois e a posição achada passa a ser incorreta. Cada lista deve usar um único critério.

## M06 — Pilha
- `pilha.c` contém só `struct pilha { t_lse *lista; }` e delegações a `lse_*`: não acessa `t_elem` nem campos de `t_lse`. A pilha **compõe** a lista (tem uma lista); não duplica o código de encadeamento.
- Topo da pilha = início da lista, porque inserir e remover no início são O(1). Remover no fim de uma LSE sem `fim` custaria O(n), pois é preciso achar o penúltimo nó.
- `pilha_topo` só consulta (`lse_primeiro`); remover é função de `pilha_desempilhar`.
- Estado após empilhar A, B, C, consultar o topo, desempilhar e empilhar D: topo → D, B, A. Saída restante: D, B, A. (O C saiu no desempilhar.)
- A pilha do histórico guarda ponteiros de músicas da biblioteca: destruí-la com callback `NULL` não libera as músicas.

## M07 — Player (histórico e navegação)
- Novo módulo `player` (`player.h`/`player.c`), com duas instâncias independentes de `t_pilha`: `historico` e `avanco`, mais a referência `atual`. Dependências: `player → pilha → lse`.
- Diagrama:
  `anterior`: `historico.topo → atual → avanco.topo`  (a atual vai para o avanço)
  `avancar`: o inverso
  `reproduzir(nova)`: `atual → historico`, `atual = nova`, avanço esvaziado.
- Uma função auxiliar privada `transferir` evita duplicar a lógica de anterior e avançar (são simétricas).
- Referências compartilhadas: as músicas pertencem à biblioteca (ou ao chamador nos testes). O player e as pilhas só guardam ponteiros e **nunca liberam** músicas.

## M08 — Fila e ponteiro `fim`
- `fila.c` segue o mesmo padrão da pilha (composição com `t_lse`): entra pelo fim com `lse_inserir_fim` e sai pelo início com `lse_remover_inicio`.
- `struct lse` ganhou `t_elem *fim` (privado). Com ele, inserir no fim deixou de percorrer a lista, o que torna `fila_enfileirar` O(1).
- Ao adicionar `fim`, todas as operações que mudam a estrutura foram revisadas (tabela em `contratos.md`). O ponto mais delicado é remover o último nó (`fim = ant`) ou o único (`inicio` e `fim` viram `NULL`).
- Complexidade, antes e depois: enfileirar O(n) → O(1); desenfileirar, frente e destruir inalteradas.
- Diagrama da fila A, B, C: `inicio → [A] → [B] → [C] ← fim`. Duas retiradas: `inicio → [C]`, com `inicio == fim`. Inserir D: `inicio → [C] → [D] ← fim`.

## M09 — Integração da fila de reprodução
- Papéis: a **lista** é a biblioteca de músicas; as **pilhas** são o histórico e o avanço; a **fila** são as próximas músicas. Nenhuma estrutura foi duplicada: o player só compõe `t_pilha` e `t_fila`, que por sua vez compõem `t_lse`. Dependências: `player → pilha, fila → lse`.
- Diagrama:
  `historico (base→topo)  |  atual  |  avanco (base→topo)`  e, à parte, `fila: frente → fim`.
  `próximo`: toca a frente da fila (a atual vai para o histórico, o avanço é esvaziado).
  `anterior` / `avançar`: só mexem nas pilhas; **não consomem a fila**.
- Simulação (confere com o `test_m09.c`): reproduzir A; enfileirar B e C; próximo (atual B, histórico A, fila C); anterior (atual A, avanço B, fila C); próximo (atual C, avanço vazio, fila vazia); avançar falha.
- **Por que o avanço ficou vazio?** Tocar uma música diferente (C no lugar de B) é uma nova ramificação, que invalida o que tinha sido "desfeito".
- **Falha de alocação:** os testes não a simulam. `player_proximo` consulta a frente, reproduz e só depois retira da fila; `player_reproduzir` e `transferir` só alteram o estado depois de empilhar com sucesso. Se uma alocação falhar, a fila e as pilhas continuam como estavam. `player_criar` libera as pilhas, a fila e o player em falha parcial.
- Duplicatas: a mesma música pode estar várias vezes na fila (e no histórico). Se a próxima já for a atual, só se consome a entrada.
- Propriedade: o player nunca libera músicas; excluir uma música da biblioteca exigiria antes retirá-la das estruturas do player (referências pendentes).

## M10 — Persistência da biblioteca
- Novo módulo `persistencia` (`persistencia.h`/`persistencia.c`), que depende de `lse` e `musica`. **A LSE continua genérica**; só este módulo conhece `t_musica` e o formato do arquivo.
- Fluxo: `LSE → percurso → serialização → arquivo` e `arquivo → desserialização → inserção no fim → LSE`. Gravam-se **valores** (`id`, `titulo`, `artista`, `duracao`), nunca ponteiros: os endereços de uma execução não existem na seguinte.
- **Callback sem contexto:** `lse_percorrer` entrega só a carga. Usamos uma variável privada do módulo (`FILE *` + indicador de erro), reinicializada em cada chamada. Isso torna `biblioteca_salvar` sequencial, não reentrante e não thread-safe. Uma alternativa seria uma versão de `lse_percorrer` com parâmetro de contexto (`void *`), mas isso alteraria a interface da LSE, que deve ser preservada.
- **Salvar:** valida todos os registros antes de abrir com `"w"` (abrir com `"w"` apaga o conteúdo anterior). Depois grava e confere cada escrita e o `fclose`.
- **Carregar:** lê caractere a caractere com limite de linha, divide em quatro campos, valida e só então chama `musica_criar` e `lse_inserir_fim`. Em erro: fecha o arquivo e destrói a lista parcial com `musica_destruir`; se a inserção falhar, libera a música que não entrou.
- **Como evitar vazamentos em arquivo inválido?** Toda saída com erro passa pelo mesmo ponto de limpeza (`fclose` + `lse_destruir(lista, musica_destruir)`), e uma música criada que não é inserida é destruída na hora.
- **Como proteger o arquivo de falhas de escrita?** Validamos antes de truncar e verificamos `fprintf`, `ferror` e `fclose`. Mesmo assim, uma falha de E/S no meio pode deixar o arquivo incompleto; gravar em arquivo temporário e renomear (`rename`) seria a extensão para tornar a troca atômica.
- **Limites do formato:** textos de 1 a 79 bytes sem `;`, CR, LF ou NUL; linhas de até 255 bytes; sem escape de `;` (uma música com `;` no título não pode ser salva); IDs não precisam ser únicos.
- **Troca de biblioteca (propriedade):** o player guarda referências para as músicas da biblioteca. Por isso: carregar a nova biblioteca e criar o novo player antes da troca; destruir o player antigo **antes** da biblioteca antiga. Se algo falhar, mantém-se o estado anterior.
- Complexidade: salvar O(n), carregar O(n), destruir a lista parcial O(n); memória auxiliar O(1) além da lista carregada.


## M11 — Aplicação integrada
- Camadas (de cima para baixo): **aplicação** (`main.c`, menu) → **biblioteca** (`t_lse` de `t_musica`) e **player** (`atual` + pilhas + fila) → `persistencia` → `lse`/`pilha`/`fila`/`musica`. Nenhum TAD novo foi criado.
- Diagrama:
  `main.c (menu) ── duas variáveis: biblioteca e player`
  `biblioteca (dona das músicas) <── referências ── player (atual, histórico, avanço, fila)`
  `biblioteca <──> biblioteca.txt  (persistencia: salvar / carregar)`
- **O que é persistido:** só a biblioteca. Fila, histórico, avanço e música atual não são gravados; depois de carregar, o player é novo e vazio.
- **Propriedade e ordem de destruição:** o player só guarda referências, então é sempre destruído **antes** da biblioteca (ao carregar e ao sair).
- **Carregar (troca de sessão):** 1) `biblioteca_carregar`; 2) `player_criar`; 3) se qualquer um falhar, nada muda; 4) `player_destruir` do antigo; 5) `lse_destruir` da biblioteca antiga; 6) as variáveis `biblioteca` e `player` passam a apontar para os novos.
- **Localizar por chave e IDs duplicados:** a busca (`lse_buscar` com comparador de ID) devolve a **primeira** ocorrência na ordem da biblioteca. O cadastro pelo menu recusa ID já existente; duplicatas só entram por arquivo editado. "Listar" mostra `[posição]` para distinguir cópias.
- **Exclusão:** não oferecida. Evita referências pendentes no player, já que a biblioteca é dona das músicas.
- **Entrada do usuário:** sempre `fgets` + `strtol` (consumo total, faixa); linha maior que o buffer é descartada; EOF no meio de qualquer pergunta encerra o programa liberando tudo.
- Cenário integrado (confere com `test_m11.c` e com o teste de sistema): reproduzir A; enfileirar B, C; próximo → B; anterior → A; próxima continua C; avançar → B; anterior → A; próximo → C; avançar falha; fila vazia.
