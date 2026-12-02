# MiniPlayer — ICC002

Dupla: Camila dos Santos Soares e Lívia Karolina

Gerenciador de biblioteca musical com reprodução simulada, em C.

## Estado atual
| Missão | Conteúdo | Situação |
|---|---|---|
| M01 | Música (`musica.c`) | concluída |
| M02–M04 | Lista simplesmente encadeada (`lse.c`) | concluída |
| M05 | Inserção ordenada | concluída |
| M06 | Pilha (`pilha.c`) | concluída |
| M07 | Histórico e navegação (`player.c`) | concluída |
| M08 | Fila (`fila.c`) e ponteiro `fim` na lista | concluída |
| M09 | Fila de reprodução integrada ao player | concluída |
| M10 | Persistência em arquivos | próxima missão |

## Como executar
Linux:
```sh
make test        # testes M01–M09, próprios, gerais e integração
make test_falhas # simulação de falhas de alocação
make && ./build/miniplayer
```

Windows (GCC no PATH):
```
.\testar.bat
.\rodar.bat
```

## Organização
- `include/` e `src/`: interfaces e implementações (música, lista, pilha, fila, player).
- `tests/`: testes gerais, testes próprios das M05–M08, integração biblioteca + player e teste de falhas de alocação.
- `missoes/`: enunciados e testes de cada missão.
- `docs/`: arquitetura, contratos, diário de bordo e relatório de testes.
