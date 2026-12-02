@echo off
cd /d "%~dp0"
where gcc >nul 2>nul
if errorlevel 1 (
 echo GCC nao encontrado. Instale ou configure o GCC no PATH e reabra o VSCode.
 exit /b 1
)
if not exist build mkdir build
gcc -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c -o build/miniplayer.exe
if errorlevel 1 exit /b 1
build\miniplayer.exe
