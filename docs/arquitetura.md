# Arquitetura
## Componentes
| Módulo | Responsabilidade | Dependências |
|---|---|---|
| musica | Dados da música | biblioteca padrão |
| lse | Nós genéricos e encadeamento | biblioteca padrão |
| pilha | Política LIFO | lse |
| fila | Política FIFO | lse |
| player | Navegação (histórico e avanço) e fila de reprodução | pilha, fila, musica |
| miniplayer | Simulação e integração | demais TADs |

## Diagrama de dependências
MiniPlayer → (Biblioteca LSE, Player)
Player → (Pilha, Fila) → LSE → t_elem interno.

## Decisões técnicas
**Por que `void *`?** A LSE não sabe o que guarda. Com `void *carga`, a mesma lista serve para `int`, `t_musica` ou qualquer outro tipo (o teste M03 usa os dois), e pilha e fila podem reutilizá-la sem duplicar o encadeamento. Quando a lista precisa olhar o conteúdo, ela usa callbacks fornecidos pela aplicação: `t_comparador` em `lse_buscar`/`lse_remover`, `t_lse_visitar` em `lse_percorrer` e o destrutor em `lse_destruir`.

**Quem é dono das cargas?** A lista é dona apenas dos nós: ela os aloca nas inserções e os libera em `lse_remover_inicio`, `lse_remover` e `lse_destruir`. As cargas continuam pertencendo à aplicação, porque a lista guarda o ponteiro sem copiar. `lse_remover`/`lse_remover_inicio` devolvem a carga ao chamador, que decide o que fazer com ela. `lse_destruir(l, NULL)` libera só os nós; `lse_destruir(l, musica_destruir)` libera também cada carga.

**Como tratar referências compartilhadas?** A mesma `t_musica *` poderá estar ao mesmo tempo na biblioteca, na fila de reprodução e no histórico. Só uma estrutura pode ser a dona (a biblioteca): ela é destruída com `musica_destruir`, e as outras com `NULL`. Além disso, uma música não pode ser liberada enquanto a fila ou o histórico ainda apontam para ela, porque isso deixaria ponteiros pendentes.

**Quando adicionar ponteiro `fim`?** Até a M04, `lse_inserir_fim` percorria a lista toda, ou seja, era O(n), o que era aceitável. Na fila (M08), enfileirar no fim passou a ser uma operação frequente, então adicionamos o ponteiro `fim` em `struct lse` e a inserção no fim ficou O(1). Para isso, `fim` passou a ser atualizado em `lse_inserir_inicio` (lista vazia), `lse_inserir_fim`, `lse_remover_inicio` e `lse_remover` (quando o removido é o último), e também em `lse_inserir_ordenado` quando o novo nó fica no final, com o invariante `fim == NULL` se e somente se `inicio == NULL`.

## M01
musica.c aloca um t_musica com malloc. As strings ficam dentro da estrutura, sem alocacoes adicionais. musica_destruir usa free. Os testes usam apenas a interface publica.

## M02
A lista mantem t_elem privado em lse.c e carga generica void *. Os testes nao acessam campos internos. A lista possui os nos; as cargas so sao destruidas quando ha callback.


## M03 — Construcao e percurso
A lista continua opaca. Cada no guarda carga e prox. Ao inserir A, B e C no inicio, o inicio aponta para C, C aponta para B, B aponta para A e A aponta para NULL. O tamanho fica 3. A lista aloca os nos; a aplicacao fornece as cargas.
O percurso vai do inicio ate NULL. Insercao no inicio, primeiro e tamanho: O(1). Percurso e destruicao: O(n).

## M04 — Busca e remocao
A busca caminha pelos nos usando o comparador. A remocao guarda o no anterior para religar a cadeia. No inicio, atualiza inicio; no fim, o anterior passa a apontar para NULL. Remover libera so o no, devolvendo a carga. Inserir no fim, buscar e remover por chave: O(n); remover inicio: O(1).

| Lista antes | Remoção | Ponteiros que mudam | Lista depois |
|---|---|---|---|
| vazia | qualquer | nenhum (retorna NULL) | vazia |
| A | A | inicio = NULL; tamanho 0 | vazia |
| A → B → C | A (início) | inicio = B | B → C |
| A → B → C | B (meio) | A->prox = C | A → C |
| A → B → C | C (fim) | B->prox = NULL | A → B |

## M05 — Inserção ordenada
Usamos o comparador para encontrar a posição da nova carga. Avançamos enquanto o valor existente era menor ou igual ao novo. Assim, os empates ficam na ordem de chegada. A lista precisa estar ordenada pelo mesmo critério; misturar critérios pode desorganizar a lista.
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
A pilha tem uma lista privada. Usamos inserir e remover no início para seguir LIFO: o último que entra é o primeiro que sai. Consultamos o primeiro sem remover para obter o topo. Reutilizamos a API da lista, sem copiar o código dos nós.

| Operação | Pilha, da base para o topo | Resultado |
|---|---|---|
| Empilhar A, B, C | A, B, C | topo C |
| Consultar topo | A, B, C | C, sem remover |
| Desempilhar | A, B | sai C |
| Empilhar D | A, B, D | saídas restantes: D, B, A |

Empilhar, desempilhar e topo custam O(1). Destruir custa O(n). Remover no fim de uma LSE custaria O(n), pois seria preciso achar o penúltimo nó. A pilha só libera cargas se receber um destrutor; no histórico, usamos NULL porque as músicas pertencem ao chamador.

## M07 — Navegação
Criamos player.h e player.c. O player guarda a atual e duas pilhas: histórico e avanço. Ao voltar, guardamos a atual no avanço; ao avançar, guardamos no histórico. Primeiro empilhamos no destino e só depois removemos da origem, para não perder o estado se a alocação falhar.
Selecionar a mesma referência não muda nada. Selecionar outra limpa o avanço. Uma mesma música pode aparecer em posições diferentes do histórico. Não podemos liberar músicas enquanto o player ainda aponta para elas.
Anterior, avançar e consultar atual custam O(1). Reproduzir outra música custa O(k), sendo k a quantidade de itens no avanço (O(1) quando vazio). Destruir custa O(h+a), com h itens no histórico e a no avanço. O espaço do player é O(h+a).

## M08 — Fila e ponteiro fim
A fila tem uma lista privada. Enfileirar usa inserir no fim; desenfileirar usa remover no início. Assim, segue FIFO. Frente apenas consulta.

| Operação | Fila, da frente para o fim | Saída |
|---|---|---|
| Inserir A, B, C | A, B, C | — |
| Retirar | B, C | A |
| Retirar | C | B |
| Inserir D | C, D | — |

Primeiro testamos a fila usando a lista sem otimização. Depois adicionamos fim à lista e repetimos os testes. A inserção no fim agora liga diretamente fim->prox ao novo nó, sem laço. O custo caiu de O(n) para O(1). Frente e desenfileirar continuam O(1); inserir ordenado, buscar, remover por chave e destruir continuam O(n) no pior caso. O campo fim ocupa O(1) extra por lista; os nós ocupam O(n).
Atualizamos fim ao inserir na lista vazia, inserir no final e remover o último. Quando removemos o único nó, inicio e fim ficam NULL e tamanho fica zero. Com um nó, inicio e fim são iguais. Com mais nós, fim é alcançável e fim->prox é NULL. A destruição percorre e libera todos os nós e a lista; nenhum ponteiro da estrutura pode ser usado depois.
A integração da fila com o player foi feita na M09.

## M09 — Fila de reprodução no player
O player passou a ter `t_fila *fila` junto com o histórico e o avanço, usando só as interfaces públicas de pilha e fila. A biblioteca (uma LSE de músicas criadas com `musica_criar`) é dona das músicas; o player recebe referências obtidas com `lse_buscar`. Na demonstração, o player é destruído antes da biblioteca, e só a biblioteca usa `musica_destruir`.

| Ação | Histórico | Atual | Avanço | Fila |
|---|---|---|---|---|
| Reproduzir A | — | A | — | — |
| Enfileirar B, C | — | A | — | B, C |
| Próximo | A | B | — | C |
| Anterior | — | A | B | C |
| Próximo | A | C | — | — |
| Avançar | A | C | — | — (falha, sem alteração) |

Ordem das operações em `player_proximo`: consultar a frente da fila, reproduzir e só então retirar. Se `player_reproduzir` falhar por falta de memória ao empilhar, nada foi retirado da fila e o estado anterior continua intacto. Na criação, cada estrutura é criada em sequência, e uma falha libera as anteriores.
Complexidade: enfileirar e consultar a próxima O(1) (graças ao ponteiro `fim` da M08); próximo O(k+1), com k entradas no avanço a limpar quando a música muda; anterior/avançar O(1); destruir O(h+a+q).


## M10–M11 — Persistência e aplicação integrada
`persistencia.c` usa somente as interfaces públicas de LSE e música. O menu fica
em `main.c`; a apresentação anterior foi mantida em `miniplayer.c`.
A biblioteca possui as músicas, e o player guarda referências emprestadas.
O menu não remove músicas; cadastro e carga preservam ordem e duplicatas.
A posição na lista é a chave para selecionar, mesmo quando IDs se repetem.

Salvar percorre primeiro para validar todos os registros, sem abrir/truncar o
arquivo. Depois abre e grava com um contexto privado FILE* + indicador de erro,
pois o callback da LSE não recebe contexto. Esse uso é sequencial, não reentrante
e não seguro para threads. O contexto é reinicializado em cada chamada.
Carregar lê por fgetc em buffer limitado, detecta NUL e excesso e valida números
com strtol e limites de int. Não usa strtok para não perder campos vazios.
LF, CRLF e última linha sem quebra são aceitos. CR isolado é rejeitado.

Em erro de criação ou inserção, libera a música ainda não inserida e toda a lista
parcial. Verifica ferror e fclose. O menu prepara a nova lista e um player vazio;
só depois destrói o player antigo e a biblioteca antiga. Se qualquer preparação
falha, a sessão anterior permanece intacta. Ao sair, salva e destrói player antes
da biblioteca. Não persiste ponteiros nem estado de reprodução.

Salvar e carregar: O(n) para n músicas com campos limitados. Cada inserção no fim
é O(1), conforme M08. Espaço auxiliar O(1), além das O(n) músicas e nós carregados.
Listar e localizar por posição são O(n), cadastro no fim é O(1).
A troca de sessão também precisa liberar O(h+a+q+n) estruturas antigas.
