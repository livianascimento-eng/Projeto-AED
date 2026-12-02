# MiniPlayer — Missões 1 a 8

Implementei inserção ordenada, pilha, histórico com duas pilhas e fila. Atualizei a lista para inserir no fim em O(1). As explicações estão em docs e os testes de cada missão estão em missoes.

## Rodar no Windows com VSCode
1. Extraia o ZIP.
2. Abra no VSCode a pasta miniplayer, onde estão testar.bat e rodar.bat.
3. Abra Terminal > Novo Terminal.
4. Confira se o GCC funciona: `gcc --version`.
5. Execute `./testar.bat` para compilar e testar M01–M08 e os testes próprios.
6. Execute `./rodar.bat` para compilar e mostrar a demonstração.

No PowerShell também pode usar ` .\testar.bat` e ` .\rodar.bat` (sem o espaço inicial).
Se o GCC não for encontrado, é preciso instalar/configurar um compilador GCC para Windows no PATH e reabrir o VSCode. A extensão C/C++ sozinha não instala o compilador. Os scripts não precisam de make.
O programa é uma simulação: mostra as músicas A, B e C, volta para B e avança para C. Não toca áudio nem abre menu. A integração da fila com o player pertence à M09.

## Rodar no Linux
```sh
make test
make
./build/miniplayer
```

Para uma missão: `make test_m05` (troque por m06, m07 ou m08).
Para a regressão das missões: `make test_missoes`.
Teste extra de falta de memória no Linux: `make test_falhas`.

## Arquivos principais
- src/lse.c: inserção ordenada e ponteiro fim.
- src/pilha.c e src/fila.c: composição com a lista.
- include/player.h e src/player.c: atual, anterior e avançar.
- missoes/M05 a M08: enunciados e testes.
- tests/test_m05_m08_proprios.c: testes adicionais.
- docs: arquitetura, contratos, diário e resultados.
- src/miniplayer.c: demonstração simples da navegação.

A pasta build é criada ao compilar. Não precisa baixar nada para dentro dela.
