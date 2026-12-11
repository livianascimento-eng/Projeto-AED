# MiniPlayer — ICC002

Dupla: Camila dos Santos Soares e Lívia Karolina

Neste trabalho, implementamos um gerenciador de músicas em C. Usamos uma lista encadeada para a biblioteca, pilhas para o histórico e uma fila para as próximas músicas. A reprodução é simulada: o programa mostra a música atual, mas não toca áudio.

Também implementamos o cadastro, a busca, a navegação pelo histórico e a leitura e gravação da biblioteca em arquivo.

## Como executar

Os comandos devem ser executados dentro da pasta `miniplayer`. É necessário ter o GCC instalado.

No Windows, pelo terminal do VS Code (PowerShell):

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic -Iinclude src/main.c src/miniplayer.c src/musica.c src/lse.c src/pilha.c src/fila.c src/player.c src/persistencia.c -o miniplayer.exe
.\miniplayer.exe
```

No Linux, com GCC e Make:

```sh
make
./build/miniplayer
```

## Uso do programa

No menu, podemos cadastrar, listar e localizar músicas, escolher a música atual, montar a fila e voltar ou avançar no histórico. A seleção é feita pela posição da música na listagem, começando em 1. IDs repetidos são permitidos.

Ao sair com a opção 0 ou ao encerrar a entrada, o programa tenta salvar a biblioteca em `data/biblioteca.txt`. Para abrir esse arquivo em outra execução, usamos a opção 11 e informamos o caminho. A opção 12 salva uma cópia em outro caminho. O programa não carrega a biblioteca automaticamente.

Salvamos uma música por linha, no formato `id;titulo;artista;duracao`. O histórico, a fila e a música atual não são salvos. O menu não tem opção de excluir músicas.

## Testes

No Linux, executamos os testes pelo Make:

```sh
make test
make test_sistema
```

O primeiro comando reúne os testes das missões e os testes próprios. O segundo verifica o menu em execuções separadas e precisa de Python 3. Os testes extras de falha de memória e de sanitizadores ficam nos comandos `make test_falhas` e `make test_m11_san`.

## Pastas

- `src/`: implementação do programa.
- `include/`: declarações das funções e dos tipos.
- `tests/`: testes gerais e próprios.
- `missoes/`: enunciados e testes das missões.
- `docs/`: contratos, arquitetura, diário de bordo e relatório de testes.
