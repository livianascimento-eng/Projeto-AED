# Relatório de testes

## Como executar
Na pasta `miniplayer`, o comando `make test` executa, em ordem:
1. `test_m01` → compila `tests/test_musica.c` + `src/musica.c` e executa;
2. `test_m02` até `test_m09` → incluídos automaticamente pelos `missoes/M*/Makefile.incremental`;
3. `build/test_lse` → teste geral da lista (`tests/test_lse.c`);
4. `test_proprios` → testes próprios das M05–M08 (`tests/test_m05_m08_proprios.c`);
5. `test_futuras` → testes gerais de música, lista, pilha e fila;
6. `test_miniplayer` → integração da biblioteca com o player (M09).

No Windows, `testar.bat` compila e executa os mesmos testes sem precisar de `make`. O teste extra de falhas de alocação roda com `make test_falhas` (só no Linux, porque usa o GNU ld).

Todos os testes compilam com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`. O `make` para no primeiro `assert` que falhar.

## Casos de teste
| ID | Missão | Função/contrato | Entrada/cenário | Resultado esperado | Resultado obtido | Status |
|---|---|---|---|---|---|---|
| T01 | M01 | musica_criar | dados válidos (1, "Teste", "Artista", 180) | ponteiro não nulo e campos corretos | conforme esperado | aprovado |
| T02 | M01 | musica_criar | alterar o array de origem depois de criar | título da música não muda (cópia independente) | conforme esperado | aprovado |
| T03 | M01 | musica_criar | título e artista com 199 caracteres | truncados em 79 caracteres + '\0' | conforme esperado | aprovado |
| T04 | M01 | musica_criar | strings vazias, duração 0 | música válida | conforme esperado | aprovado |
| T05 | M01 | musica_criar / musica_destruir | título NULL, artista NULL, duração -1; destruir NULL | retorna NULL; destruir NULL não falha | conforme esperado | aprovado |
| T06 | M02 | lse_criar | criar duas listas | ponteiros válidos e diferentes | conforme esperado | aprovado |
| T07 | M02 | lse_tamanho / lse_primeiro | lista recém-criada | 0 e NULL, sem alterar a lista | conforme esperado | aprovado |
| T08 | M02 | lse_destruir | lista vazia com callback contador | callback chamado 0 vezes | conforme esperado | aprovado |
| T09 | M03 | lse_percorrer | lista vazia; lista NULL; callback NULL | nenhuma visita | conforme esperado | aprovado |
| T10 | M03 | lse_inserir_inicio | inserir A, B, C | tamanho 3, primeiro C, percurso C→B→A | conforme esperado | aprovado |
| T11 | M03 | lse_inserir_inicio | carga NULL | aceita; tamanho 4, primeiro NULL | conforme esperado | aprovado |
| T12 | M03 | carga genérica | inserir `t_musica` automática | percurso visita a música; id preservado | conforme esperado | aprovado |
| T13 | M03 | lse_destruir | 3 ints no heap + 1 NULL com destrutor | destrutor chamado 4 vezes; cargas automáticas intactas sem destrutor | conforme esperado | aprovado |
| T14 | M03 | robustez | lse_inserir_inicio(NULL, ...), lse_tamanho(NULL), lse_destruir(NULL, ...) | 0, -1 e nada, sem acesso inválido | conforme esperado | aprovado |
| T15 | M04 | lse_inserir_fim | lista vazia e não vazia (10, 20, 30) | ordem preservada, tamanho 1 e depois 3 | conforme esperado | aprovado |
| T16 | M04 | lse_buscar | primeiro, intermediário, último, ausente, comparador NULL | carga / NULL; lista não se altera | conforme esperado | aprovado |
| T17 | M04 | lse_remover | meio, fim e início de A→B→C→D | cadeia religada e tamanho correto após cada remoção | conforme esperado | aprovado |
| T18 | M04 | lse_remover | chave inexistente; único elemento; reinserção | NULL sem alteração; lista vazia; reinserção funciona | conforme esperado | aprovado |
| T19 | M04 | lse_remover | chave duplicada (5, 5, 8) | remove só a primeira ocorrência | conforme esperado | aprovado |
| T20 | M04 | lse_remover_inicio | lista vazia, com elementos e com um elemento | NULL / carga do início / lista vazia | conforme esperado | aprovado |
| T21 | M04 | carga genérica | registro `t_musica` buscado e removido por id | carga correta; restante preservado | conforme esperado | aprovado |
| T22 | M04 | robustez | lista NULL e comparador NULL em todas as operações | 0 / NULL sem acesso inválido | conforme esperado | aprovado |
| T23 | — | test_lse | inserir 2 no início e remover 3 vezes | &b, &a, NULL | conforme esperado | aprovado |

## Casos de teste M05–M09
| Teste | O que foi conferido | Resultado |
|---|---|---|
| M05 | Vazia, início, meio, fim, empates com registros, tamanho, inválidos e reinserção | passou |
| M06 | LIFO, topo sem remoção, instâncias independentes, vazio, NULL e callback | passou |
| M07 | Navegação, limites, ramificação, mesma referência e músicas emprestadas | passou |
| M08 antes de otimizar | FIFO, callback e operações mistas da lista | passou |
| M08 depois de otimizar | Mesmos casos, atualizando fim em todas as mutações | passou |
| Próprios | Intercalação na pilha, 100 ciclos de fila vazia e navegação com repetição/erro/ramificação | passou |
| Falhas de alocação | Criação parcial de player (com a fila), empilhamento na navegação, enfileirar e próximo sem alterar a fila, inserções da LSE | passou |
| M09 | Fila e navegação independentes, duplicatas, fila vazia, mesma música, instâncias independentes | passou |
| Integração (test_miniplayer) | Biblioteca dona das músicas, player com referências, destruição na ordem certa | passou |
| M01–M04 e testes gerais | Regressão das etapas anteriores | passou |

O teste de falhas troca `malloc`/`free` por wrappers do GNU ld, conta as alocações pendentes e confirma zero ao final dos cenários.
As asserções fornecidas em M06–M08 não foram alteradas. Em M05, os marcadores `assert(1==0)` foram substituídos por testes reais.
A complexidade O(1) da inserção no fim foi conferida pela leitura do código: `lse_inserir_fim` liga `fim->prox` ao novo nó sem laço. Testes funcionais sozinhos não provam complexidade.
A demonstração (`./build/miniplayer`) monta a biblioteca ordenada por id e segue a simulação do enunciado da M09: reproduzir A, enfileirar B e C, próximo (B), anterior (A), próximo (C) e avançar falhando sem alterar o estado.

## Casos-limite
- **Estrutura vazia:** T07, T08, T09, T15.
- **Estrutura com um elemento:** T10 (primeira inserção), T18 (remoção do nó único).
- **Chave inexistente:** T16, T18.
- **Falha de alocação:** simulada em `tests/test_falhas.c` (M07 a M09), que troca `malloc`/`free` por versões que falham após N chamadas e contam alocações pendentes.

## Memória
- Execução com `-fsanitize=address,undefined` (AddressSanitizer, LeakSanitizer e UndefinedBehaviorSanitizer): M01 a M09, integração, testes próprios e testes gerais passaram, sem acessos inválidos, comportamento indefinido ou vazamentos detectados.
- `make test_falhas` confirma zero alocações pendentes ao final dos cenários de falha.

## Execuções registradas
| Data | Ambiente | Comando | Resultado |
|---|---|---|---|
| 21/11/2026 | Linux, GCC 13.3 | `make clean && make test` | sem avisos; M01–M04 e test_lse passaram |
| 21/11/2026 | Linux, GCC 13.3 | `make test` com `-fsanitize=address,undefined` | sem erros nem vazamentos |
| 02/12/2026 | Linux, GCC 13.3 | `make clean && make test` | sem avisos; M01–M09, testes próprios, gerais e integração passaram |
| 02/12/2026 | Linux, GCC 13.3 | `make test_falhas` | Falhas de alocacao: OK |
| 02/12/2026 | Linux, GCC 13.3 | `make test` com `-fsanitize=address,undefined` | sem erros nem vazamentos |

## Problemas encontrados
- M02: na primeira execução, o teste falhou em `teste_lista_vazia` porque `lse_criar` ainda era stub e retornava `NULL`. Corrigido na implementação.
- M03: incompatibilidade de nomes `t_lse_visitar`/`t_visitar` no enunciado, resolvida com um typedef alias.
- M05: os testes fornecidos tinham `assert(1==0)` como marcadores; foram substituídos por testes reais.
- M08: `fim` precisava ser atualizado ao remover o último nó e na inserção ordenada no final; os testes de lista mista confirmaram a correção.
- M04: o teste fornecido usava `t_musica` sem incluir `musica.h` e inicializava só dois campos; acrescentamos o include e completamos a inicialização. As asserções fornecidas não foram alteradas.
- M09: o `Makefile.incremental` da M07 não compila `fila.c`, que o player passou a usar. A dependência foi acrescentada no Makefile principal, sem alterar o arquivo fornecido.
- M09: os testes fornecidos não simulam falha de alocação; `tests/test_falhas.c` cobre `player_enfileirar` e `player_proximo` falhando sem alterar a fila nem a música atual.
