#include "miniplayer.h"
#include "persistencia.h"
#include "player.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* Descarta o restante de entradas longas, sem deixar lixo para o menu. */
static int ler(const char *pergunta, char *s, size_t capacidade) {
    printf("%s", pergunta); fflush(stdout);
    size_t n = 0;
    int c, ok = 1;
    while ((c = getchar()) != EOF && c != '\n') {
        if (!c || n + 1 >= capacidade) ok = 0;
        else s[n++] = (char)c;
    }
    if (n && s[n-1] == '\r') n--;
    s[n] = 0;
    return ok && n > 0;
}
static int numero(const char *pergunta, int *valor) {
    char s[64], *fim;
    if (!ler(pergunta, s, sizeof s)) return 0;
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    if (!*p) return 0;
    for (; *p; p++) if (*p < '0' || *p > '9') return 0;
    errno = 0;
    long n = strtol(s, &fim, 10);
    if (errno || *fim || n < INT_MIN || n > INT_MAX) return 0;
    *valor = (int)n; return 1;
}
static int campo(const char *s) { return *s && !strpbrk(s, ";\r\n"); }
static int indice;
static void mostrar(void *carga) {
    const t_musica *m = carga;
    printf("%d: id=%d | %s | %s | %d s\n", ++indice, m->id,
           m->titulo, m->artista, m->duracao);
}
static void consultar(const char *nome, t_musica *m) {
    printf("%s: %s\n", nome, m ? m->titulo : "(vazia)");
}
/* A chave e a posicao (1..n), que distingue inclusive IDs repetidos. */
static int alvo;
static t_musica *encontrada;
static void localizar(void *carga) {
    if (++indice == alvo) encontrada = carga;
}
static t_musica *escolher(t_lse *l) {
    if (!numero("Posicao da musica (use listar): ", &alvo) || alvo < 1) return NULL;
    indice = 0; encontrada = NULL;
    lse_percorrer(l, localizar);
    return encontrada;
}
static int cadastrar(t_lse *l) {
    int id, duracao;
    char titulo[80], artista[80];
    if (!numero("ID: ", &id) || !ler("Titulo: ", titulo, sizeof titulo) ||
        !campo(titulo) || !ler("Artista: ", artista, sizeof artista) ||
        !campo(artista) || !numero("Duracao em segundos: ", &duracao) || duracao < 0) return 0;
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (!m) return 0;
    if (!lse_inserir_fim(l, m)) { musica_destruir(m); return 0; }
    return 1;
}
int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "--demo-m09")) {
        miniplayer_exibir_apresentacao(); return 0;
    }
    const char *destino = argc == 2 ? argv[1] : "data/biblioteca.txt";
    if (argc > 2 || !*destino) { puts("Uso: miniplayer [arquivo de saida]"); return 1; }
    t_lse *l = lse_criar();
    t_player *p = player_criar();
    if (!l || !p) {
        player_destruir(p); lse_destruir(l, musica_destruir);
        puts("Falha ao iniciar."); return 1;
    }
    puts("MiniPlayer M01-M11 - reproducao simulada");
    puts("Use 11 para carregar. A chave das musicas e a posicao na lista.");
    int opcao;
    for (;;) {
        puts("\n--- MENU ---\n"
             "0 - Sair e salvar\n"
             "1 - Cadastrar\n"
             "2 - Listar\n"
             "3 - Localizar\n"
             "4 - Reproduzir\n"
             "5 - Atual\n"
             "6 - Enfileirar\n"
             "7 - Proxima\n"
             "8 - Consumir fila\n"
             "9 - Anterior\n"
             "10 - Avancar\n"
             "11 - Carregar\n"
             "12 - Salvar\n");
        if (!numero("Opcao: ", &opcao)) {
            if (feof(stdin)) break;
            puts("Entrada invalida."); continue;
        }
        if (!opcao) break;
        int ok = 1;
        if (opcao == 1) ok = cadastrar(l);
        else if (opcao == 2) {
            indice = 0; lse_percorrer(l, mostrar);
            if (!indice) puts("Biblioteca vazia.");
        } else if (opcao == 3 || opcao == 4 || opcao == 6) {
            t_musica *m = escolher(l);
            if (!m) ok = 0;
            else if (opcao == 3) { indice = alvo - 1; mostrar(m); }
            else if (opcao == 4) ok = player_reproduzir(p, m);
            else ok = player_enfileirar(p, m);
        } else if (opcao == 5) consultar("Atual", player_atual(p));
        else if (opcao == 7) consultar("Proxima", player_proxima(p));
        else if (opcao == 8) ok = player_proximo(p);
        else if (opcao == 9) ok = player_anterior(p);
        else if (opcao == 10) ok = player_avancar(p);
        else if (opcao == 11 || opcao == 12) {
            char caminho[512];
            if (!ler("Caminho do arquivo: ", caminho, sizeof caminho)) ok = 0;
            else if (opcao == 12) ok = biblioteca_salvar(l, caminho);
            else {
                t_lse *nova = biblioteca_carregar(caminho);
                t_player *novo = nova ? player_criar() : NULL;
                if (!nova || !novo) {
                    player_destruir(novo); lse_destruir(nova, musica_destruir);
                    puts("Carga falhou; sessao preservada."); ok = 0;
                } else {
                    player_destruir(p); lse_destruir(l, musica_destruir);
                    l = nova; p = novo;
                    puts("Biblioteca carregada; player vazio.");
                }
            }
        } else ok = 0;
        puts(ok ? "OK" : "Operacao nao realizada (entrada invalida, estrutura vazia ou falha).");
    }
    int salvo = biblioteca_salvar(l, destino);
    printf("%s: %s\n", salvo ? "Biblioteca salva" : "Erro ao salvar biblioteca", destino);
    player_destruir(p); lse_destruir(l, musica_destruir);
    return salvo ? 0 : 1;
}
