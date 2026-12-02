@echo off
cd /d "%~dp0"
where gcc >nul 2>nul
if errorlevel 1 (
 echo GCC nao encontrado. Instale ou configure o GCC no PATH e reabra o VSCode.
 exit /b 1
)
if not exist build mkdir build
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_musica.c src/musica.c -o build/test_m01.exe
if errorlevel 1 exit /b 1
build\test_m01.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M02/TESTE_INCREMENTAL_M02.c src/lse.c -o build/test_m02.exe
if errorlevel 1 exit /b 1
build\test_m02.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M03/test_m03.c src/lse.c -o build/test_m03.exe
if errorlevel 1 exit /b 1
build\test_m03.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M04/test_m04.c src/lse.c -o build/test_m04.exe
if errorlevel 1 exit /b 1
build\test_m04.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M05/test_m05.c src/lse.c -o build/test_m05.exe
if errorlevel 1 exit /b 1
build\test_m05.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M06/test_m06.c src/lse.c src/pilha.c -o build/test_m06.exe
if errorlevel 1 exit /b 1
build\test_m06.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M07/test_m07.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/test_m07.exe
if errorlevel 1 exit /b 1
build\test_m07.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M08/test_m08.c src/lse.c src/fila.c -o build/test_m08.exe
if errorlevel 1 exit /b 1
build\test_m08.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude missoes/M09/test_m09.c src/lse.c src/pilha.c src/fila.c src/player.c -o build/test_m09.exe
if errorlevel 1 exit /b 1
build\test_m09.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_lse.c src/lse.c -o build/test_lse.exe
if errorlevel 1 exit /b 1
build\test_lse.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_pilha.c src/pilha.c src/lse.c -o build/test_pilha.exe
if errorlevel 1 exit /b 1
build\test_pilha.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_fila.c src/fila.c src/lse.c -o build/test_fila.exe
if errorlevel 1 exit /b 1
build\test_fila.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_m05_m08_proprios.c src/player.c src/pilha.c src/fila.c src/lse.c -o build/test_proprios.exe
if errorlevel 1 exit /b 1
build\test_proprios.exe
if errorlevel 1 exit /b 1
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude tests/test_miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/test_miniplayer.exe
if errorlevel 1 exit /b 1
build\test_miniplayer.exe
if errorlevel 1 exit /b 1
echo Todos os testes passaram.
