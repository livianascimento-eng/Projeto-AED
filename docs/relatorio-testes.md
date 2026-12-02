# Relatório de testes

## Como executar
Na pasta `miniplayer`, o comando `make test` executa, em ordem:
1. `test_m01` → compila `tests/test_musica.c` + `src/musica.c` e executa;
2. `test_m02` até `test_m08` → incluídos automaticamente pelos `missoes/M*/Makefile.incremental`;
3. `build/test_lse` → teste geral da lista (`tests/test_lse.c`).

Todos os testes compilam com `gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude`. O `make` para no primeiro `assert` que falhar. Os testes de pilha e fila (`make test_futuras`) agora estão implementados e passam.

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
| T15 | M04 | operações em lista vazia | remover_inicio, buscar, remover | NULL | conforme esperado | aprovado |
| T16 | M04 | lse_inserir_fim | 10, 20, 30, 20 | ordem preservada, tamanho 4 | conforme esperado | aprovado |
| T17 | M04 | lse_buscar | chave presente / ausente / comparador NULL | carga / NULL / NULL | conforme esperado | aprovado |
| T18 | M04 | lse_remover | chave repetida (20) | remove só a primeira ocorrência (meio) | conforme esperado | aprovado |
| T19 | M04 | lse_remover | último nó, primeiro nó, nó único | cadeia religada, tamanho correto | conforme esperado | aprovado |
| T20 | M04 | lse_remover | chave ausente / comparador NULL | NULL, lista inalterada | conforme esperado | aprovado |
| T21 | M04 | propriedade da carga | remover carga do heap | carga devolvida intacta; chamador libera | conforme esperado | aprovado |
| T22 | M04 | robustez | lista NULL em inserir_fim, remover_inicio, buscar, remover | 0 / NULL sem acesso inválido | conforme esperado | aprovado |
| T23 | — | test_lse | inserir 2 no início e remover 3 vezes | &b, &a, NULL | conforme esperado | aprovado |

## Casos-limite
- **Estrutura vazia:** T07, T08, T09, T15.
- **Estrutura com um elemento:** T10 (primeira inserção), T19 (remoção do nó único).
- **Chave inexistente:** T17, T20.
- **Falha de alocação:** tratada no código (retorno `NULL`/0 sem alterar a lista), mas não simulada nos testes. Seria possível simular trocando `malloc` por uma função que falha após N chamadas.

## Memória
- Execução com `-fsanitize=address,undefined` (AddressSanitizer, LeakSanitizer e UndefinedBehaviorSanitizer): M01 a M04 e test_lse passaram, sem acessos inválidos, comportamento indefinido ou vazamentos detectados.

## Execuções registradas
| Data | Ambiente | Comando | Resultado |
|---|---|---|---|
| 21/11/2026 | Linux, GCC 13.3 | `make clean && make test` | sem avisos; M01–M04 e test_lse passaram |
| 21/11/2026 | Linux, GCC 13.3 | `make test` com `-fsanitize=address,undefined` | sem erros nem vazamentos |

## Problemas encontrados
- M02: na primeira execução, o teste falhou em `teste_lista_vazia` porque `lse_criar` ainda era stub e retornava `NULL`. Corrigido na implementação.
- M03: incompatibilidade de nomes `t_lse_visitar`/`t_visitar` no enunciado, resolvida com um typedef alias.

## Atualização M05–M08 — 02/12/2026
Executei `make test` e `make test_falhas` no Linux com GCC. Todos passaram, sem avisos de compilação. O alvo test agora inclui M01 a M08, testes gerais de lista/pilha/fila e os testes próprios.

| Teste | O que conferi | Resultado |
|---|---|---|
| M05 | Vazia, início, meio, fim, empates com registros, tamanho, inválidos e reinserção | passou |
| M06 | LIFO, topo sem remoção, instâncias independentes, vazio, NULL e callback | passou |
| M07 | Navegação, limites, ramificação, mesma referência e músicas emprestadas | passou |
| M08 antes de otimizar | FIFO, callback e operações mistas da lista | passou |
| M08 depois de otimizar | Mesmos casos, atualizando fim em todas as mutações | passou |
| Próprios | Intercalação na pilha, 100 ciclos de fila vazia e navegação com repetição/erro/ramificação | passou |
| Falhas de alocação | Criação parcial de player/fila, empilhamento na navegação e inserções da LSE | passou |
| M01–M04 e testes gerais | Regressão das etapas anteriores | passou |

O teste de falhas usa wrappers de malloc/free do GNU ld, conta alocações pendentes e confirma zero ao final dos cenários. É um teste extra para Linux (`make test_falhas`).
Rodei M01–M08 e os testes próprios também com AddressSanitizer e UndefinedBehaviorSanitizer: passaram sem erros detectados. LeakSanitizer não funcionou neste ambiente por restrição de ptrace; executei com ASAN_OPTIONS=detect_leaks=0. Portanto, esta rodada não comprova ausência de todos os vazamentos.
Os scripts .bat usam os mesmos testes funcionais, mas não foram executados em Windows neste ambiente. A demonstração foi compilada e executada no Linux: atual C, anterior B e avanço C.
Mantive as asserções fornecidas em M06–M08. Em M05, substituí os marcadores de falha por testes reais. A complexidade O(1) da inserção no fim foi conferida pelo código, pois os testes funcionais sozinhos não provam isso.
