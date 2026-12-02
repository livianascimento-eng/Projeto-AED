# Diário de bordo

> Modelo por missão: integrantes e papéis, objetivo, o que implementamos, decisão técnica, problema e solução, evidências de testes, próxima ação. Os papéis de quem programa e quem revisa se alternam a cada missão.

Integrantes: **Camila** e **Lívia**

---

## Missão M01 — 11/11 — Memória e música
- **Papéis:** programou: Camila · revisou e escreveu os testes: Lívia
- **Objetivo:** criar e destruir um `t_musica` com alocação dinâmica.
- **O que implementamos:** `musica_criar` e `musica_destruir` em `src/musica.c`; testes em `tests/test_musica.c`.
- **Decisão técnica:** `titulo` e `artista` são arrays fixos de 80 bytes dentro da struct. Copiamos as strings com `snprintf`, então um único `malloc`/`free` basta. Rejeitamos `NULL` e duração negativa retornando `NULL`.
- **Problema e solução:** um título maior que 79 caracteres estouraria o array se fosse copiado com `strcpy`. Com `snprintf(m->titulo, sizeof m->titulo, "%s", titulo)` a string é truncada em 79 caracteres mais o `'\0'`. O teste com uma string de 199 caracteres confirma isso.
- **Evidências:** `make test_m01` → "M01: testes passaram." (ver relatório T01–T05).
- **Próxima ação:** definir a interface da lista (M02).

## Missão M02 — 13/11 — TADs e contratos
- **Papéis:** programou: Lívia · revisou: Camila
- **Objetivo:** definir `t_lse` como tipo opaco e implementar lista vazia, consultas e destruição.
- **O que implementamos:** `lse_criar`, `lse_tamanho`, `lse_primeiro` e `lse_destruir` em `src/lse.c`.
- **Decisão técnica:** `t_elem` e os campos de `struct lse` ficam só em `lse.c`; o `.h` expõe apenas `typedef struct lse t_lse`. A carga é `void *`.
- **Problema e solução:** na primeira execução, o teste falhou no primeiro `assert` de `teste_lista_vazia`, porque o stub de `lse_criar` retornava `NULL`. Implementamos a alocação com `inicio = NULL` e `tamanho = 0`, e o teste passou.
- **Evidências:** `make test_m02` → "M02: testes de contrato passaram." (T06–T08).
- **Próxima ação:** inserção e percurso (M03).

## Missão M03 — 16/11 — Construção e percurso
- **Papéis:** programou: Camila · revisou: Lívia
- **Objetivo:** inserir no início, percorrer com callback e destruir com callback opcional.
- **O que implementamos:** `lse_inserir_inicio`, `lse_percorrer` e `lse_destruir` completa; preenchemos `missoes/M03/test_m03.c`.
- **Decisão técnica:** aceitamos carga `NULL`, porque um nó continua sendo um nó, e o destrutor é chamado uma vez por nó, inclusive para carga `NULL`. Para lista `NULL`, `lse_tamanho` retorna -1.
- **Problema e solução:** o enunciado declara `typedef ... t_lse_visitar`, mas usa `t_visitar` na assinatura de `lse_percorrer`, o que não compila. Acrescentamos `typedef t_lse_visitar t_visitar;` em `lse.h` para aceitar os dois nomes.
- **Evidências:** `make test_m03` → "M03: todos os testes passaram." (T09–T14).
- **Próxima ação:** busca e remoção (M04).

## Missão M04 — 18/11 — Inserção no fim, remoção e busca
- **Papéis:** programou: Lívia · revisou: Camila
- **Objetivo:** implementar `lse_inserir_fim`, `lse_remover_inicio`, `lse_buscar` e `lse_remover`.
- **O que implementamos:** as quatro funções, a partir dos comentários TODO M04 de `lse.c`, e testes próprios em `missoes/M04/test_m04.c`.
- **Decisão técnica:** `lse_remover` percorre a lista guardando o nó `anterior` para religar a cadeia. Ela libera só o nó e devolve a carga ao chamador. O comparador retorna 0 para igualdade.
- **Problema e solução:** remover o último nó exige que `anterior->prox` vire `NULL`, e remover o primeiro exige atualizar `inicio`. Os dois casos foram testados separadamente. Outro ponto: se a carga for `NULL`, o retorno de `lse_remover` fica ambíguo. Documentamos que, nesse caso, é preciso conferir se o tamanho mudou.
- **Pendência:** não recebemos o enunciado oficial da M04. Precisamos confirmar com o professor se as funções e os testes estão de acordo.
- **Evidências:** `make test_m04` → "M04: todos os testes passaram." (T15–T22).
- **Próxima ação:** inserção ordenada (M05, 23/11).

## M05 — Inserção ordenada
Implementei a inserção usando o comparador. Mantive os iguais na ordem de chegada e completei os testes que estavam com assert(1==0). Testei vazio, início, meio, fim, empates e entradas inválidas. Os testes passaram.

## M06 — Pilha
Implementei a pilha reaproveitando a lista. Tratei falha na criação para não deixar memória alocada. Acrescentei um teste intercalando inserções, consultas e retiradas. Os testes da missão e os anteriores passaram.

## M07 — Histórico
Criei o player com duas pilhas. Para não perder a música quando falta memória, empilho antes de remover. Testei voltar, avançar, selecionar a mesma música e escolher outra depois de voltar. Também simulei falhas de alocação. Os testes passaram.

## M08 — Fila
Implementei a fila usando a lista e rodei M08 antes de otimizar. Depois acrescentei fim e atualizei as inserções e remoções. Repeti os testes e conferi no código que inserir no fim não percorre a lista. Todos passaram. A próxima etapa é integrar a fila ao player na M09.
