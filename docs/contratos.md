# Contratos dos TADs

Reunimos aqui as condições de uso de cada função, o resultado esperado e os cuidados com a memória, de acordo com a implementação do projeto.

Chamamos de carga o dado guardado em um nó. A lista, a pilha e a fila guardam o ponteiro desse dado, sem fazer uma cópia. Quando usamos um destrutor de cargas, cada dado deve ser liberado uma única vez. Ponteiros não nulos precisam apontar para objetos válidos.

## Música — M01

### `t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao)`

- Pré-condições: título e artista devem ser strings terminadas em zero; duração não negativa.
- Pós-condições: cria uma música com cópias dos textos, limitadas a 79 bytes mais o terminador. Aceita textos vazios, duração zero e qualquer ID.
- Retorno: ponteiro para a música; NULL para textos NULL, duração negativa ou falta de memória.
- Memória: a função aloca a música; quem a recebe libera com musica_destruir.
- Invariantes: textos terminados em zero e duração não negativa.
- Testes associados: tests/test_musica.c.

### `void musica_destruir(void *carga)`

- Pré-condições: música alocada e ainda não liberada, ou NULL.
- Pós-condições: libera a música; o ponteiro não pode mais ser usado.
- Retorno: não tem retorno; NULL não faz nada.
- Memória: libera a memória da música.
- Invariantes: não se aplica após a destruição.
- Testes associados: tests/test_musica.c.

## Lista encadeada — M02 a M05 e atualização da M08

Em toda lista válida, o tamanho corresponde ao número de nós. A lista vazia tem início e fim iguais a NULL. Na lista não vazia, o fim é o último nó e aponta para NULL. Não há ciclos. Chamamos essas regras de invariantes da lista nos contratos abaixo.

Cargas NULL são aceitas, mas tornam ambíguo o retorno das consultas e remoções. Para confirmar uma remoção de carga NULL, comparamos o tamanho antes e depois. Comparadores devem tratar as cargas e chaves recebidas e retornar zero quando forem iguais. Comparadores e funções de visita não devem alterar o encadeamento nem destruir a lista durante a operação.

### `t_lse *lse_criar(void)`

- Pré-condições: nenhuma.
- Pós-condições: cria lista vazia.
- Retorno: lista criada ou NULL se a alocação falhar.
- Memória: aloca a lista; lse_destruir libera.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M02/TESTE_INCREMENTAL_M02.c; missoes/M03/test_m03.c.

### `int lse_tamanho(const t_lse *lista)`

- Pré-condições: lista válida ou NULL.
- Pós-condições: consulta sem modificar.
- Retorno: número de nós; -1 para NULL.
- Memória: não aloca nem libera.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M02/TESTE_INCREMENTAL_M02.c; missoes/M03/test_m03.c.

### `void *lse_primeiro(const t_lse *lista)`

- Pré-condições: lista válida ou NULL.
- Pós-condições: consulta a primeira carga sem modificar.
- Retorno: primeira carga; NULL para lista vazia ou NULL.
- Memória: não aloca nem libera; a carga continua na lista.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M02/TESTE_INCREMENTAL_M02.c; missoes/M03/test_m03.c.

### `int lse_inserir_inicio(t_lse *lista, void *carga)`

- Pré-condições: lista válida; carga pode ser NULL.
- Pós-condições: insere no início e aumenta o tamanho em 1; atualiza o fim se estava vazia.
- Retorno: 1 no sucesso; 0 para lista NULL ou falta de memória, sem alteração.
- Memória: aloca só o nó. Não copia nem libera a carga; na falha ela continua com o chamador.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M03/test_m03.c; missoes/M08/test_m08.c.

### `int lse_inserir_fim(t_lse *lista, void *carga)`

- Pré-condições: lista válida; carga pode ser NULL.
- Pós-condições: insere no fim e aumenta o tamanho em 1; atualiza o início se estava vazia.
- Retorno: 1 no sucesso; 0 para lista NULL ou falta de memória, sem alteração.
- Memória: aloca só o nó; a carga não é copiada nem liberada.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M04/test_m04.c; missoes/M08/test_m08.c.

### `void lse_percorrer(const t_lse *lista, t_lse_visitar visitar)`

- Pré-condições: lista válida e função de visita compatível com as cargas.
- Pós-condições: visita cada carga na ordem da lista, inclusive NULL. Não altera a estrutura.
- Retorno: não tem retorno; lista ou função NULL não faz nada.
- Memória: não aloca nem libera nós. A função de visita é responsável por suas próprias ações sobre os dados.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M03/test_m03.c.

### `void *lse_remover_inicio(t_lse *lista)`

- Pré-condições: lista válida ou NULL.
- Pós-condições: retira o primeiro nó e diminui o tamanho em 1; ajusta os extremos.
- Retorno: carga removida; NULL para lista NULL ou vazia.
- Memória: libera só o nó; quem recebe a carga fica responsável por ela.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M04/test_m04.c; missoes/M08/test_m08.c.

### `void *lse_buscar(const t_lse *lista, const void *chave, t_comparador comparar)`

- Pré-condições: lista válida e comparador compatível com chave e cargas.
- Pós-condições: localiza a primeira correspondência, sem modificar.
- Retorno: carga encontrada; NULL se não encontrar ou se lista/comparador for NULL.
- Memória: não aloca nem libera; o resultado ainda pertence ao conjunto de cargas da lista.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M04/test_m04.c.

### `void *lse_remover(t_lse *lista, const void *chave, t_comparador comparar)`

- Pré-condições: lista válida e comparador compatível com chave e cargas.
- Pós-condições: remove a primeira correspondência, reduz o tamanho e ajusta início/fim; sem correspondência, não altera.
- Retorno: carga removida; NULL se não encontrar ou se lista/comparador for NULL.
- Memória: libera só o nó; devolve a responsabilidade pela carga ao chamador.
- Invariantes: as invariantes da lista são preservadas.
- Testes associados: missoes/M04/test_m04.c; missoes/M08/test_m08.c.

### `int lse_inserir_ordenado(t_lse *lista, void *carga, t_comparador comparar)`

- Pré-condições: lista já ordenada pelo mesmo comparador, que deve aceitar a carga.
- Pós-condições: insere na posição correta, depois dos iguais, aumenta o tamanho e ajusta os extremos.
- Retorno: 1 no sucesso; 0 para lista/comparador NULL ou falta de memória, sem alteração.
- Memória: aloca o nó, sem copiar a carga; na falha, a carga continua com o chamador.
- Invariantes: as invariantes da lista são preservadas. A ordem e a posição relativa dos iguais também são mantidas.
- Testes associados: missoes/M05/test_m05.c; missoes/M08/test_m08.c; tests/test_falhas.c.

### `void lse_destruir(t_lse *lista, void (*destruir_carga)(void *))`

- Pré-condições: lista válida ou NULL; destrutor, quando informado, deve aceitar cada carga, inclusive NULL.
- Pós-condições: destrói a lista. Não usar o ponteiro depois.
- Retorno: não tem retorno; lista NULL não faz nada.
- Memória: libera os nós e a lista. Chama o destrutor uma vez por nó, se informado; sem ele, as cargas não são liberadas.
- Invariantes: não se aplica após a destruição; cada nó é liberado uma vez.
- Testes associados: missoes/M02/TESTE_INCREMENTAL_M02.c; missoes/M03/test_m03.c.

Os contratos de pilha, fila e player usam tabelas. As invariantes apresentadas antes de cada tabela valem para todas as operações; depois da destruição, o objeto deixa de existir. “Próprios” indica os testes em `tests/test_m05_m08_proprios.c`; “falhas” indica `tests/test_falhas.c`; “integração” indica `tests/test_miniplayer.c`. M06 a M11 indicam `missoes/MNN/test_mNN.c`, com o número da missão.

## M06 — Pilha
Em todas as funções, a pilha mantém a lista privada e a ordem LIFO. As cargas precisam continuar válidas. NULL como carga é aceito pela lista, mas torna ambíguo o retorno das consultas e remoções. Nos testes usamos cargas não nulas.

| Nome e assinatura | Pré-condições e pós-condições | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_pilha *pilha_criar(void)` | Sem pré-condição; cria pilha vazia | ponteiro / NULL | Aloca pilha e lista; libera alocação parcial em falha | M06, falhas via player |
| `int pilha_empilhar(t_pilha *p, void *c)` | Pilha válida; c vira topo, anteriores mantidos | 1 / 0 sem alteração para p NULL ou falta de memória | Lista aloca um nó; não copia c | M06, próprios, falhas via player |
| `void *pilha_desempilhar(t_pilha *p)` | Retira só o topo; preserva LIFO | carga / NULL para p NULL ou vazia | Libera o nó; devolve a carga sem liberar | M06, próprios |
| `void *pilha_topo(const t_pilha *p)` | Consulta sem alterar | carga / NULL para p NULL ou vazia | Sem alocação/liberação | M06, próprios |
| `void pilha_destruir(t_pilha *p, void (*d)(void *))` | Pilha válida ou NULL; não usar após destruir | sem retorno; NULL não faz nada | Libera lista, nós e pilha; d opcional libera cada carga restante | M06 |

Callback de destruição exige cargas compatíveis e propriedade exclusiva para não liberar duas vezes.

## M07 — Player
Invariantes: nenhuma pilha de navegação guarda NULL; ambas são independentes; se não há atual, ambas estão vazias. As músicas pertencem ao chamador e devem permanecer válidas até não serem mais referenciadas. Nenhuma operação libera músicas.

| Nome e assinatura | Pré-condições e pós-condições | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_player *player_criar(void)` | Sem pré-condição; atual NULL e pilhas vazias | ponteiro / NULL | Aloca controlador e pilhas; libera tudo que já foi alocado se falhar | M07, falhas |
| `int player_reproduzir(t_player *p, t_musica *m)` | p e m válidos; guarda a atual no histórico e limpa o avanço. Mesma referência não altera nada | 1 / 0 para NULL ou falha de empilhar, sem alteração | Pode alocar nó; esvaziar avanço libera só nós | M07, próprios, falhas |
| `int player_anterior(t_player *p)` | p válido; passa a atual ao avanço e recupera o histórico | 1 / 0 para p NULL, histórico vazio ou falha de empilhar; preserva o estado na falha | Aloca o nó de destino antes de liberar o de origem | M07, próprios, falhas |
| `int player_avancar(t_player *p)` | p válido; passa a atual ao histórico e recupera o avanço | 1 / 0 para p NULL, avanço vazio ou falha de empilhar; preserva o estado na falha | Mesma regra de anterior | M07, próprios, falhas |
| `t_musica *player_atual(const t_player *p)` | Consulta sem alteração | referência / NULL para p NULL ou sem atual | Não aloca nem libera | M07, próprios |
| `void player_destruir(t_player *p)` | p válido ou NULL; não usar após destruir | sem retorno; NULL não faz nada | Libera pilhas e controlador, nunca músicas | M07, falhas |

## M08 — Fila
Invariantes: ordem FIFO, lista privada, tamanho e extremos corretos. A política de cargas e callback é a mesma da pilha.

| Nome e assinatura | Pré-condições e pós-condições | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `t_fila *fila_criar(void)` | Sem pré-condição; cria fila vazia | ponteiro / NULL | Aloca fila e lista, liberando alocação parcial em falha | M08, falhas |
| `int fila_enfileirar(t_fila *f, void *c)` | f válido; c entra depois do último | 1 / 0 para f NULL ou falha, sem alteração | Aloca o nó, sem copiar carga | M08, próprios |
| `void *fila_desenfileirar(t_fila *f)` | Retira somente a frente | carga / NULL para f NULL ou vazia | Libera o nó, devolve a carga | M08, próprios |
| `void *fila_frente(const t_fila *f)` | Consulta sem alteração | carga / NULL para f NULL ou vazia | Não aloca nem libera | M08, próprios |
| `void fila_destruir(t_fila *f, void (*d)(void *))` | f válido ou NULL; não usar depois | sem retorno; NULL não faz nada | Libera nós, lista e fila; callback opcional nas cargas restantes | M08 |

Atualização da LSE: inicio e fim são NULL exatamente quando tamanho é zero. Com um nó, inicio == fim; em lista não vazia, fim->prox == NULL e fim é alcançável. Revisamos criar, inserir início/fim/ordenado e remover início/por chave para preservar isso. Na destruição, todos os nós e a própria lista são liberados. As assinaturas e os retornos das operações anteriores continuam iguais.

## M09 — Fila de reprodução no player
Invariantes: a fila, o histórico e o avanço são independentes e não guardam NULL. A biblioteca continua dona das músicas; o player só guarda referências.

| Nome e assinatura | Pré-condições e pós-condições | Retorno / falha | Memória | Testes |
|---|---|---|---|---|
| `int player_enfileirar(t_player *p, t_musica *m)` | p e m válidos; m entra no fim da fila. Atual e pilhas não mudam; duplicatas permitidas | 1 / 0 para p ou m NULL ou falha de alocação, sem alteração | Aloca um nó na fila; não copia a música | M09, integração, falhas |
| `t_musica *player_proxima(const t_player *p)` | Consulta a frente da fila sem retirar | referência / NULL para p NULL ou fila vazia | Não aloca nem libera | M09, integração |
| `int player_proximo(t_player *p)` | Reproduz a frente da fila e retira exatamente uma entrada. Segue `player_reproduzir`: mesma música não mexe nas pilhas; outra limpa o avanço | 1 / 0 para p NULL, fila vazia ou falha ao reproduzir, sem alteração | Pode alocar nó no histórico; libera o nó da fila | M09, integração, falhas |

`player_criar` passa a criar também a fila, liberando tudo o que já foi alocado se alguma criação falhar. `player_destruir` libera histórico, avanço e fila, nunca as músicas. `player_anterior`, `player_avancar` e `player_reproduzir` não consomem a fila.


## M10 — persistência
### int biblioteca_salvar(const t_lse *biblioteca, const char *caminho)
- Pré-condições: lista existente com referências válidas para músicas; caminho válido.
  NULL, caminho vazio, carga NULL e registros fora do formato são rejeitados.
- Pós-condições: em sucesso, arquivo textual contém todas as músicas na ordem da lista.
  Lista e músicas não mudam. Retorna 1 em sucesso, 0 em erro.
- Formato: título/artista de 1 a 79 bytes, sem ;, CR ou LF, com zero marcando o fim do texto;
  id no intervalo de int e duração int não negativa. Strings devem ter terminador.
- Uso: a gravação é sequencial; não deve ser chamada simultaneamente, pois usa variáveis estáticas.
- Memória: não recebe propriedade das músicas; abre e fecha o próprio FILE.
- Invariantes: ordem, duplicatas, músicas e encadeamento permanecem iguais.
- Dados inválidos são detectados antes de abrir com w. Erro de E/S pode deixar
  arquivo parcial; não há substituição atômica. Verifica fprintf e fclose.
- Testes: M10 e tests/test_m10_m11_proprios.c.

### t_lse *biblioteca_carregar(const char *caminho)
- Pré-condições: caminho não nulo e não vazio para arquivo no formato M10.
- Retorno: nova lista proprietária de novas músicas; NULL em qualquer erro.
  Arquivo de zero bytes retorna lista válida vazia.
- Pós-condições: mantém campos, ordem e duplicatas. Não toca a biblioteca em uso.
- Aceita LF, CRLF e última linha sem quebra; rejeita linha vazia, NUL, excesso,
  campos extras/ausentes, texto vazio, número com espaços, lixo ou fora de int.
- Memória: o chamador libera com lse_destruir(lista, musica_destruir).
  Em erro libera lista parcial; se inserção falha, libera a música não inserida.
  Fecha arquivo também em erro; verifica ferror/fclose.
- Invariantes: nenhum registro parcialmente válido é exposto ao chamador.
- Testes: M10, M11, tests/test_m10_m11_proprios.c e tests/test_sistema.py.

## M11 — contrato da aplicação
Não cria novos TADs. A chave é a posição atual 1..n, distinguindo IDs duplicados.
A seleção e enfileiramento só recebem referências da biblioteca. A carga prepara
lista e player antes de trocar a sessão; a falha preserva tudo. Na troca e na
saída, o player é destruído antes das músicas. EOF encerra com tentativa de salvar;
erros de entrada são descartados e o menu continua. O destino de saída é definido
no início; salvar uma cópia pela opção 12 não o modifica.
