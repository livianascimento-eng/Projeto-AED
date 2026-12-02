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

## Decisões técnicas
**Por que `void *`?** A LSE não sabe o que guarda. Com `void *carga`, a mesma lista serve para `int`, `t_musica` ou qualquer outro tipo (o teste M03 usa os dois), e pilha e fila podem reutilizá-la sem duplicar o encadeamento. Quando a lista precisa olhar o conteúdo, ela usa callbacks fornecidos pela aplicação: `t_comparador` em `lse_buscar`/`lse_remover`, `t_lse_visitar` em `lse_percorrer` e o destrutor em `lse_destruir`.

**Quem é dono das cargas?** A lista é dona apenas dos nós: ela os aloca nas inserções e os libera em `lse_remover_inicio`, `lse_remover` e `lse_destruir`. As cargas continuam pertencendo à aplicação, porque a lista guarda o ponteiro sem copiar. `lse_remover`/`lse_remover_inicio` devolvem a carga ao chamador, que decide o que fazer com ela. `lse_destruir(l, NULL)` libera só os nós; `lse_destruir(l, musica_destruir)` libera também cada carga.

**Como tratar referências compartilhadas?** A mesma `t_musica *` poderá estar ao mesmo tempo na biblioteca, na fila de reprodução e no histórico. Só uma estrutura pode ser a dona (a biblioteca): ela é destruída com `musica_destruir`, e as outras com `NULL`. Além disso, uma música não pode ser liberada enquanto a fila ou o histórico ainda apontam para ela, porque isso deixaria ponteiros pendentes.

**Quando adicionar ponteiro `fim`?** Hoje `lse_inserir_fim` percorre a lista toda, ou seja, é O(n). Isso é aceitável até a M04. Na fila (M08), enfileirar no fim será uma operação frequente, e um ponteiro `fim` em `struct lse` torna a inserção O(1). Para isso, `fim` precisará ser atualizado em `lse_inserir_inicio` (lista vazia), `lse_inserir_fim`, `lse_remover_inicio` e `lse_remover` (quando o removido é o último), com o invariante `fim == NULL` se e somente se `inicio == NULL`.

## M01
musica.c aloca um t_musica com malloc. As strings ficam dentro da estrutura, sem alocacoes adicionais. musica_destruir usa free. Os testes usam apenas a interface publica.

## M02
A lista mantem t_elem privado em lse.c e carga generica void *. Os testes nao acessam campos internos. A lista possui os nos; as cargas so sao destruidas quando ha callback.


## M03 — Construcao e percurso
A lista continua opaca. Cada no guarda carga e prox. Ao inserir A, B e C no inicio, o inicio aponta para C, C aponta para B, B aponta para A e A aponta para NULL. O tamanho fica 3. A lista aloca os nos; a aplicacao fornece as cargas.
O percurso vai do inicio ate NULL. Insercao no inicio, primeiro e tamanho: O(1). Percurso e destruicao: O(n).

## M04 — Busca e remocao
A busca caminha pelos nos usando o comparador. A remocao guarda o no anterior para religar a cadeia. No inicio, atualiza inicio; no fim, o anterior passa a apontar para NULL. Remover libera so o no, devolvendo a carga. Inserir no fim, buscar e remover por chave: O(n); remover inicio: O(1).

## M05 — Inserção ordenada
Usei o comparador para encontrar a posição da nova carga. Avancei enquanto o valor existente era menor ou igual ao novo. Assim, os empates ficam na ordem de chegada. A lista precisa estar ordenada pelo mesmo critério; misturar critérios pode desorganizar a lista.
A operação custa O(n) no pior caso e usa O(1) de espaço adicional por inserção. Inserir no início é O(1), pois não precisa procurar uma posição. Para ordenar por título, duração ou id, basta trocar o comparador e manter o mesmo critério na lista.

Pseudocódigo:
```text
anterior = NULL; atual = inicio
criar novo; se falhar, retornar 0
enquanto atual existe e comparar(atual.carga, carga_nova) <= 0:
    anterior = atual; atual = atual.prox
novo.prox = atual
se anterior existe: anterior.prox = novo
senão: inicio = novo
se atual é NULL: fim = novo
somar 1 ao tamanho; retornar 1
```

Posição dos ponteiros antes de ligar o novo nó:

| Caso | anterior | atual | novo |
|---|---|---|---|
| Vazia | NULL | NULL | primeiro nó |
| Início | NULL | primeiro nó | menor que o primeiro |
| Meio | nó anterior | próximo nó | fica entre os dois |
| Fim | último nó | NULL | maior ou igual ao último |

Encadeamento depois da inserção (o campo fim é da M08):

```mermaid
flowchart LR
    I["Vazia: inicio e fim"] --> N["novo"] --> Z["NULL"]
```
```mermaid
flowchart LR
    I["Início: inicio"] --> N["novo"] --> A["atual"]
```
```mermaid
flowchart LR
    P["Meio: anterior"] --> N["novo"] --> A["atual"]
```
```mermaid
flowchart LR
    P["Fim: anterior"] --> N["novo = fim"] --> Z["NULL"]
```

## M06 — Pilha
A pilha tem uma lista privada. Usei inserir e remover no início para seguir LIFO: o último que entra é o primeiro que sai. Consultei o primeiro sem remover para obter o topo. Reutilizei a API da lista, sem copiar o código dos nós.

| Operação | Pilha, da base para o topo | Resultado |
|---|---|---|
| Empilhar A, B, C | A, B, C | topo C |
| Consultar topo | A, B, C | C, sem remover |
| Desempilhar | A, B | sai C |
| Empilhar D | A, B, D | saídas restantes: D, B, A |

Empilhar, desempilhar e topo custam O(1). Destruir custa O(n). Remover no fim de uma LSE custaria O(n), pois seria preciso achar o penúltimo nó. A pilha só libera cargas se receber um destrutor; no histórico, uso NULL porque as músicas pertencem ao chamador.

## M07 — Navegação
Criei player.h e player.c. O player guarda a atual e duas pilhas: histórico e avanço. Ao voltar, guardo a atual no avanço; ao avançar, guardo no histórico. Primeiro empilho no destino e só depois removo da origem, para não perder o estado se a alocação falhar.
Selecionar a mesma referência não muda nada. Selecionar outra limpa o avanço. Uma mesma música pode aparecer em posições diferentes do histórico. Não posso liberar músicas enquanto o player ainda aponta para elas.
Anterior, avançar e consultar atual custam O(1). Reproduzir outra música custa O(k), sendo k a quantidade de itens no avanço (O(1) quando vazio). Destruir custa O(h+a), com h itens no histórico e a no avanço. O espaço do player é O(h+a).

## M08 — Fila e ponteiro fim
A fila tem uma lista privada. Enfileirar usa inserir no fim; desenfileirar usa remover no início. Assim, segue FIFO. Frente apenas consulta.

| Operação | Fila, da frente para o fim | Saída |
|---|---|---|
| Inserir A, B, C | A, B, C | — |
| Retirar | B, C | A |
| Retirar | C | B |
| Inserir D | C, D | — |

Primeiro testei a fila usando a lista sem otimização. Depois adicionei fim à lista e repeti os testes. A inserção no fim agora liga diretamente fim->prox ao novo nó, sem laço. O custo caiu de O(n) para O(1). Frente e desenfileirar continuam O(1); inserir ordenado, buscar, remover por chave e destruir continuam O(n) no pior caso. O campo fim ocupa O(1) extra por lista; os nós ocupam O(n).
Atualizei fim ao inserir na lista vazia, inserir no final e remover o último. Quando removo o único nó, inicio e fim ficam NULL e tamanho fica zero. Com um nó, inicio e fim são iguais. Com mais nós, fim é alcançável e fim->prox é NULL. A destruição percorre e libera todos os nós e a lista; nenhum ponteiro da estrutura pode ser usado depois.
A integração da fila com o player fica para M09, conforme o enunciado.
