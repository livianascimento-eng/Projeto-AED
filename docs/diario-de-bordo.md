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
- **O que implementamos:** as quatro funções em `src/lse.c` e as partes do `missoes/M04/test_m04.c` marcadas para a dupla completar (inserção no fim, busca, remoções no início/meio/fim e remoção do início).
- **Decisão técnica:** `lse_remover` percorre a lista guardando o nó `anterior` para religar a cadeia. Ela libera só o nó e devolve a carga ao chamador. O comparador retorna 0 para igualdade.
- **Problema e solução:** remover o último nó exige que `anterior->prox` vire `NULL`, e remover o primeiro exige atualizar `inicio`. Os dois casos foram testados separadamente. Outro ponto: se a carga for `NULL`, o retorno de `lse_remover` fica ambíguo. Documentamos que, nesse caso, é preciso conferir se o tamanho mudou.
- **Ajuste no teste fornecido:** o teste usa `t_musica`, mas só incluía `lse.h`; acrescentamos `#include "musica.h"` e completamos a inicialização das músicas (`{11,"A","",0}`) para compilar sem avisos. Nenhuma asserção fornecida foi alterada.
- **Evidências:** `make test_m04` → "M04: todos os testes passaram." (T15–T22).
- **Próxima ação:** inserção ordenada (M05, 23/11).

## Missão M05 — 23/11 — Inserção ordenada
- **Papéis:** programou: Camila · revisou: Lívia
- **Objetivo:** inserir cargas em ordem usando um comparador genérico, sem ordenar a lista inteira depois.
- **O que implementamos:** `lse_inserir_ordenado` em `src/lse.c` e os testes de `missoes/M05/test_m05.c`, que estavam com `assert(1==0)`.
- **Decisão técnica:** avançamos enquanto `comparar(atual->carga, carga_nova) <= 0`. Com `<=`, o novo elemento entra depois dos iguais, então os empates ficam na ordem de chegada (inserção estável).
- **Problema e solução:** se o `malloc` do novo nó falhasse depois de começar a mexer nos ponteiros, a lista ficaria quebrada. Por isso alocamos o nó antes de percorrer e só religamos `anterior`/`inicio` no final.
- **Evidências:** `make test_m05` → "M05: todos os testes passaram."; regressão M03/M04 passou.
- **Próxima ação:** pilha (M06).

## Missão M06 — 25/11 — Pilha
- **Papéis:** programou: Lívia · revisou: Camila
- **Objetivo:** implementar uma pilha LIFO genérica por composição com a LSE.
- **O que implementamos:** `pilha_criar`, `pilha_empilhar`, `pilha_desempilhar`, `pilha_topo` e `pilha_destruir` em `src/pilha.c`, delegando para `lse_inserir_inicio`, `lse_remover_inicio` e `lse_primeiro`; teste próprio de intercalação em `tests/test_m05_m08_proprios.c`.
- **Decisão técnica:** a pilha usa o início da lista como topo, porque inserir e remover no início são O(1). Remover no fim de uma LSE seria O(n), já que seria preciso achar o penúltimo nó.
- **Problema e solução:** em `pilha_criar`, se a pilha fosse alocada e `lse_criar` falhasse, a pilha vazaria. Tratamos liberando a pilha antes de retornar `NULL`.
- **Evidências:** `make test_m06` → "M06: todos os testes passaram."; testes próprios e regressão passaram.
- **Próxima ação:** histórico e navegação (M07).

## Missão M07 — 27/11 — Histórico e navegação
- **Papéis:** programou: Camila · revisou: Lívia
- **Objetivo:** navegar entre músicas (anterior/avançar) com duas pilhas independentes.
- **O que implementamos:** `include/player.h` e `src/player.c` com `atual`, `historico` e `avanco`; demonstração em `src/miniplayer.c`.
- **Decisão técnica:** na transferência entre pilhas, primeiro consultamos o topo da origem, depois empilhamos a atual no destino e só então removemos da origem. Assim, se o empilhamento falhar, o estado continua igual.
- **Problema e solução:** se o player fosse destruído com um destrutor de cargas, as músicas da biblioteca seriam liberadas por engano. `player_destruir` destrói as pilhas com `NULL`, e as músicas continuam pertencendo a quem as criou. Também simulamos falhas de alocação em `tests/test_falhas.c`.
- **Evidências:** `make test_m07` → "M07: todos os testes passaram."; `make test_falhas` → "Falhas de alocacao: OK".
- **Próxima ação:** fila e ponteiro `fim` (M08).

## Missão M08 — 30/11 — Fila e otimização da LSE
- **Papéis:** programou: Lívia · revisou: Camila
- **Objetivo:** implementar uma fila FIFO por composição e tornar a inserção no fim O(1).
- **O que implementamos:** `src/fila.c`, delegando para `lse_inserir_fim` e `lse_remover_inicio`; campo `fim` em `struct lse`.
- **Decisão técnica:** rodamos `make test_m08` antes de otimizar, para ter uma referência. Depois acrescentamos `fim` e repetimos os testes. A inserção no fim liga `fim->prox` direto ao novo nó, sem laço.
- **Problema e solução:** `fim` precisa ser atualizado em todas as operações que mudam a lista. Os casos mais fáceis de esquecer eram remover o último nó (em `lse_remover`, `fim` passa a ser o `anterior`) e a inserção ordenada no final. Os testes de lista mista da M08 cobrem esses casos.
- **Evidências:** `make test_m08` → "M08: testes aprovados", antes e depois da otimização; regressão M01–M07 passou.
- **Próxima ação:** integrar a fila ao player (M09, 02/12).

## Missão M09 — 02/12 — Integração da fila de reprodução
- **Papéis:** programou: Camila · revisou: Lívia
- **Objetivo:** integrar a fila FIFO da M08 ao player da M07, sem mudar a navegação por histórico e avanço.
- **O que implementamos:** `player_enfileirar`, `player_proxima` e `player_proximo` em `src/player.c`, com `t_fila *fila` na representação privada; demonstração com biblioteca em `src/miniplayer.c`; teste de integração em `tests/test_miniplayer.c`.
- **Decisão técnica:** `player_proximo` consulta a frente da fila, chama `player_reproduzir` e só retira da fila se a reprodução deu certo. Assim reaproveitamos as regras da M07 (mesma música não muda as pilhas; música diferente limpa o avanço).
- **Problema e solução:** com a fila dentro do player, o teste da M07 parou de compilar, porque o `Makefile.incremental` da M07 não inclui `fila.c`. Para não alterar o arquivo fornecido, acrescentamos essa dependência no Makefile principal.
- **Evidências:** `make test_m09` → "M09: testes aprovados."; `make test_missoes` passou de M01 a M09.
- **Próxima ação:** persistência em arquivos (M10).

## Missão M10 — 04/12 — Persistência da biblioteca
- **Papéis:** programou: Lívia · revisou: Camila
- **Objetivo:** salvar a biblioteca em arquivo texto e reconstruí-la em outra execução, sem gravar ponteiros nem o estado do player.
- **O que implementamos:** `include/persistencia.h` e `src/persistencia.c` com `biblioteca_salvar` e `biblioteca_carregar`; teste próprio em `tests/test_m10_m11_proprios.c`.
- **Decisão técnica:** `biblioteca_salvar` percorre a lista duas vezes: primeiro só valida os registros e, só se todos forem válidos, abre o arquivo com `w` e grava. Assim, dados inválidos nunca apagam um arquivo que já existia. Como o callback de `lse_percorrer` só recebe a carga, usamos um contexto privado (`FILE*` e indicador de erro) reiniciado a cada chamada; por isso o salvamento não é reentrante.
- **Problema e solução:** `musica_criar` trunca títulos com mais de 79 bytes, então um arquivo com campo longo seria aceito em silêncio. Validamos o tamanho e os caracteres de cada campo antes de criar a música. Também não usamos `strtok`, porque ele junta separadores seguidos e perderia campos vazios como `1;A;;10`; separamos os campos manualmente.
- **Evidências:** `make test_m10` → "M10: testes passaram"; `make test_persistencia_proprios` → "M10/M11 proprios: OK".
- **Próxima ação:** integração e testes finais (M11, 07/12).

## Missão M11 — 07/12 — Integração e testes finais
- **Papéis:** programou: Camila · revisou: Lívia
- **Objetivo:** integrar biblioteca, player e persistência em uma aplicação com menu textual.
- **O que implementamos:** menu em `src/main.c` (cadastrar, listar, localizar, reproduzir, fila, navegação, carregar e salvar); a demonstração da M09 continua acessível com `--demo-m09`; teste do menu em `tests/test_sistema.py`, com três execuções separadas do programa.
- **Decisão técnica:** a chave para escolher uma música é a sua posição na listagem (1..n). Como a biblioteca aceita IDs repetidos, buscar por ID não identificaria uma música única; a posição sempre identifica.
- **Problema e solução:** se a carga destruísse a sessão antes de terminar, um arquivo inválido deixaria o programa sem biblioteca. A opção 11 carrega a nova biblioteca e cria um player vazio primeiro; só se as duas coisas derem certo destrói o player antigo e depois a biblioteca antiga. Outro problema: uma entrada longa demais deixava o resto da linha para a próxima pergunta do menu; a função de leitura descarta o restante da linha.
- **Evidências:** `make test_m11` → "M11: integracao aprovada"; `make test_m11_san` sem diagnósticos; `make test_sistema` com as três execuções aprovadas (`docs/evidencias/`).
- **Próxima ação:** apresentação (M12, 09/12).
