# Contratos dos TADs
Para **cada função**, preencher:
- Nome e assinatura:
- Pré-condições:
- Pós-condições:
- Valor de retorno em sucesso/falha:
- Quem aloca/libera a memória:
- Invariantes preservadas:
- Testes associados:

## Invariantes da LSE
- `tamanho >= 0`.
- `tamanho == 0` se e somente se `inicio == NULL`.
- Há exatamente `tamanho` nós alcançáveis a partir de `inicio`.
- O último nó aponta para `NULL` e não há ciclos.

## M01
- musica_criar(int id, const char *titulo, const char *artista, int duracao): recebe strings validas terminadas em zero; rejeita NULL e duracao negativa. Retorna uma musica alocada ou NULL se entrada invalida/alocacao falhar. Copia titulo e artista para arrays proprios de 80 bytes, truncando para 79 bytes mais terminador. Aceita strings vazias, duracao zero e qualquer id. O chamador e dono da musica. Testes: tests/test_musica.c.
- musica_destruir(void *carga): recebe NULL ou musica alocada ainda nao liberada. Libera uma vez, sem retorno. O ponteiro fica invalido e nao deve ser reutilizado.
- Politicas de validacao e truncamento sao escolhas desta implementacao; o kit nao as detalha.

## M02
- lse_criar(void): deve retornar lista vazia alocada ou NULL em falha de memoria.
- lse_tamanho(const t_lse *l): para lista valida recem-criada, deve retornar zero sem modifica-la.
- lse_primeiro(const t_lse *l): para lista valida vazia, deve retornar NULL sem modifica-la.
- lse_destruir(t_lse *l, void (*destruir)(void *)): recebe lista valida; deve liberar a lista. Em lista vazia nao deve chamar o destruidor de cargas. Nao acessar a lista depois.
- Testes: missoes/M02/TESTE_INCREMENTAL_M02.c. Implementado; ver contratos M03.
- Nao se exige comportamento para lista NULL, pois esse contrato nao consta no guia.


## M03 — Contratos implementados (atualizam as pendencias da M02)
- lse_criar: aloca lista vazia; retorna NULL se malloc falhar.
- lse_tamanho: retorna numero de nos; para lista NULL retorna -1.
- lse_primeiro: retorna primeira carga; lista NULL ou vazia retorna NULL.
- lse_inserir_inicio: aceita carga NULL; retorna 1 no sucesso, 0 para lista NULL ou falha de malloc, sem alterar a lista nessa falha. A carga continua sob responsabilidade do chamador.
- lse_percorrer: visita cada carga em ordem, inclusive NULL; lista ou callback NULL nao faz nada. O callback nao deve alterar a estrutura nem destruir a lista durante o percurso.
- lse_destruir: lista NULL nao faz nada; libera nos e lista. Se houver destrutor, chama uma vez por no, inclusive para carga NULL. O callback deve aceitar as cargas fornecidas. Sem callback, nao libera cargas. Nao acessar a lista depois.
- O enunciado alterna t_lse_visitar e t_visitar. Foi adicionado um alias para compatibilidade.
- Testes: missoes/M03/test_m03.c. Preservam-se tamanho, encadeamento finito e ausencia de ciclos.

## M04 — Contratos adotados
- lse_inserir_fim: mesmas regras de memoria e retorno de inserir_inicio, mas acrescenta depois do ultimo no.
- lse_remover_inicio: retorna a carga e libera apenas o primeiro no. Lista NULL ou vazia retorna NULL. Decrementa tamanho somente se remove um no.
- lse_buscar: comparador retorna zero para igualdade; retorna a primeira carga correspondente, sem modificar a lista. Retorna NULL se nao encontra ou se lista/comparador e NULL.
- lse_remover: remove apenas a primeira correspondencia, libera o no e devolve a carga ao chamador. Falha retorna NULL sem mudar a lista. Atualiza tamanho e inicio quando necessario.
- Chave e carga NULL sao repassadas ao comparador; ele deve saber trata-las se usadas. Todos os ponteiros de cargas nao nulas devem permanecer validos.
- Uma carga NULL torna o retorno ambiguo: na remocao, conferir a mudanca do tamanho. A assinatura original foi preservada.
- As operacoes nao copiam cargas. Nao usar destrutor que libera duas vezes uma carga compartilhada.
- API futura: para eliminar a ambiguidade, a remocao poderia retornar um codigo de status e devolver a carga por um parametro de saida, por exemplo `int lse_remover(t_lse *l, const void *chave, t_comparador cmp, void **carga_removida)`. Assim, carga NULL e "nao encontrado" ficariam distintos.
- Testes: missoes/M04/test_m04.c (teste fornecido, completado pela dupla).

## M05 — Inserção ordenada
- Assinatura: `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`.
- Antes: lista válida e ordenada pelo mesmo comparador. Cargas compatíveis com o comparador; NULL só pode ser usado se ele souber tratar.
- Depois: acrescenta um nó na posição correta, após os iguais; tamanho aumenta em 1 e inicio/fim são atualizados.
- Retorno: 1 no sucesso; 0 para lista/comparador NULL ou falha de alocação, sem modificar a lista.
- Memória: a lista aloca o nó, sem copiar a carga. Remoção/destruição libera o nó. Carga só é liberada por callback ou pelo dono.
- Invariantes: ordem estável, tamanho correto, encadeamento sem ciclos e fim correto.
- Testes: M05, M08 e test_falhas.

## M06 — Pilha
Em todas as funções, a pilha mantém a lista privada e a ordem LIFO. As cargas precisam continuar válidas. NULL como carga é aceito pela lista, mas torna ambíguo o retorno das consultas e remoções. Nos testes usamos cargas não nulas.

| Nome e assinatura | Antes e depois | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_pilha *pilha_criar(void)` | Sem pré-condição; cria pilha vazia | ponteiro / NULL | Aloca pilha e lista; libera alocação parcial em falha | M06, falhas via player |
| `int pilha_empilhar(t_pilha *p, void *c)` | Pilha válida; c vira topo, anteriores mantidos | 1 / 0 sem alteração para p NULL ou falta de memória | Lista aloca um nó; não copia c | M06, próprios, falhas via player |
| `void *pilha_desempilhar(t_pilha *p)` | Retira só o topo; preserva LIFO | carga / NULL para p NULL ou vazia | Libera o nó; devolve a carga sem liberar | M06, próprios |
| `void *pilha_topo(const t_pilha *p)` | Consulta sem alterar | carga / NULL para p NULL ou vazia | Sem alocação/liberação | M06, próprios |
| `void pilha_destruir(t_pilha *p, void (*d)(void *))` | Pilha válida ou NULL; não usar após destruir | sem retorno; NULL não faz nada | Libera lista, nós e pilha; d opcional libera cada carga restante | M06 |

Callback de destruição exige cargas compatíveis e propriedade exclusiva para não liberar duas vezes.

## M07 — Player
Invariantes: nenhuma pilha de navegação guarda NULL; ambas são independentes; se não há atual, ambas estão vazias. As músicas pertencem ao chamador e devem permanecer válidas até não serem mais referenciadas. Nenhuma operação libera músicas.

| Nome e assinatura | Antes e depois | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_player *player_criar(void)` | Sem pré-condição; atual NULL e pilhas vazias | ponteiro / NULL | Aloca controlador e pilhas; libera tudo que já foi alocado se falhar | M07, falhas |
| `int player_reproduzir(t_player *p, t_musica *m)` | p e m válidos; guarda a atual no histórico e limpa o avanço. Mesma referência não altera nada | 1 / 0 para NULL ou falha de empilhar, sem alteração | Pode alocar nó; esvaziar avanço libera só nós | M07, próprios, falhas |
| `int player_anterior(t_player *p)` | p válido; passa a atual ao avanço e recupera o histórico | 1 / 0 para p NULL, histórico vazio ou falha de empilhar; preserva o estado na falha | Aloca o nó de destino antes de liberar o de origem | M07, próprios, falhas |
| `int player_avancar(t_player *p)` | p válido; passa a atual ao histórico e recupera o avanço | 1 / 0 para p NULL, avanço vazio ou falha de empilhar; preserva o estado na falha | Mesma regra de anterior | M07, próprios, falhas |
| `t_musica *player_atual(const t_player *p)` | Consulta sem alteração | referência / NULL para p NULL ou sem atual | Não aloca nem libera | M07, próprios |
| `void player_destruir(t_player *p)` | p válido ou NULL; não usar após destruir | sem retorno; NULL não faz nada | Libera pilhas e controlador, nunca músicas | M07, falhas |

## M08 — Fila
Invariantes: ordem FIFO, lista privada, tamanho e extremos corretos. A política de cargas e callback é a mesma da pilha.

| Nome e assinatura | Antes e depois | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_fila *fila_criar(void)` | Sem pré-condição; cria fila vazia | ponteiro / NULL | Aloca fila e lista, liberando alocação parcial em falha | M08, falhas |
| `int fila_enfileirar(t_fila *f, void *c)` | f válido; c entra depois do último | 1 / 0 para f NULL ou falha, sem alteração | Aloca o nó, sem copiar carga | M08, próprios |
| `void *fila_desenfileirar(t_fila *f)` | Retira somente a frente | carga / NULL para f NULL ou vazia | Libera o nó, devolve a carga | M08, próprios |
| `void *fila_frente(const t_fila *f)` | Consulta sem alteração | carga / NULL para f NULL ou vazia | Não aloca nem libera | M08, próprios |
| `void fila_destruir(t_fila *f, void (*d)(void *))` | f válido ou NULL; não usar depois | sem retorno; NULL não faz nada | Libera nós, lista e fila; callback opcional nas cargas restantes | M08 |

Atualização da LSE: inicio e fim são NULL exatamente quando tamanho é zero. Com um nó, inicio == fim; em lista não vazia, fim->prox == NULL e fim é alcançável. Revisamos criar, inserir início/fim/ordenado e remover início/por chave para preservar isso. Na destruição, todos os nós e a própria lista são liberados. As assinaturas e os retornos das operações anteriores continuam iguais.

## M09 — Fila de reprodução no player
Invariantes: a fila, o histórico e o avanço são independentes e não guardam NULL. A biblioteca continua dona das músicas; o player só guarda referências.

| Nome e assinatura | Antes e depois | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `int player_enfileirar(t_player *p, t_musica *m)` | p e m válidos; m entra no fim da fila. Atual e pilhas não mudam; duplicatas permitidas | 1 / 0 para p ou m NULL ou falha de alocação, sem alteração | Aloca um nó na fila; não copia a música | M09, integração, falhas |
| `t_musica *player_proxima(const t_player *p)` | Consulta a frente da fila sem retirar | referência / NULL para p NULL ou fila vazia | Não aloca nem libera | M09, integração |
| `int player_proximo(t_player *p)` | Reproduz a frente da fila e retira exatamente uma entrada. Segue `player_reproduzir`: mesma música não mexe nas pilhas; outra limpa o avanço | 1 / 0 para p NULL, fila vazia ou falha ao reproduzir, sem alteração | Pode alocar nó no histórico; libera o nó da fila | M09, integração, falhas |

`player_criar` passa a criar também a fila, liberando tudo o que já foi alocado se alguma criação falhar. `player_destruir` libera histórico, avanço e fila, nunca as músicas. `player_anterior`, `player_avancar` e `player_reproduzir` não consomem a fila.

