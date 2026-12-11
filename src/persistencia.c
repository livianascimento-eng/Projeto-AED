#include "persistencia.h"
#include "musica.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

/* O callback da LSE nao recebe contexto. Uso sequencial, nao reentrante. */
static FILE *saida;
static int valido;
static int texto_valido(const char *s) {
    for (int i = 0; i < 80; i++) {
        if (!s[i]) return i > 0;
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    }
    return 0;
}
static void validar(void *carga) {
    const t_musica *m = carga;
    if (!m || m->duracao < 0 || !texto_valido(m->titulo) ||
        !texto_valido(m->artista)) valido = 0;
}
static void gravar(void *carga) {
    const t_musica *m = carga;
    if (valido && fprintf(saida, "%d;%s;%s;%d\n", m->id, m->titulo,
                           m->artista, m->duracao) < 0) valido = 0;
}
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    saida = NULL;
    valido = 1;
    if (!biblioteca || !caminho || !*caminho) return 0;
    lse_percorrer(biblioteca, validar);
    if (!valido) return 0; /* Nao apaga arquivo existente com dados invalidos. */
    saida = fopen(caminho, "w");
    if (!saida) return 0;
    lse_percorrer(biblioteca, gravar);
    if (fclose(saida) != 0) valido = 0;
    saida = NULL;
    return valido;
}
static int inteiro(const char *s, int *valor) {
    const char *p = s;
    if (*p == '+' || *p == '-') p++;
    if (!*p) return 0;
    for (; *p; p++) if (*p < '0' || *p > '9') return 0;
    errno = 0;
    char *fim;
    long n = strtol(s, &fim, 10);
    if (errno == ERANGE || *fim || n < INT_MIN || n > INT_MAX) return 0;
    *valor = (int)n;
    return 1;
}
static int inserir_linha(t_lse *l, char *linha) {
    char *campos[4] = {linha, NULL, NULL, NULL};
    int n = 1, id, duracao;
    for (char *p = linha; *p; p++) {
        if (*p == ';') {
            if (n == 4) return 0;
            *p = '\0'; campos[n++] = p + 1;
        }
    }
    if (n != 4 || !inteiro(campos[0], &id) ||
        !inteiro(campos[3], &duracao) || duracao < 0 ||
        strlen(campos[1]) > 79 || strlen(campos[2]) > 79 ||
        !texto_valido(campos[1]) || !texto_valido(campos[2])) return 0;
    t_musica *m = musica_criar(id, campos[1], campos[2], duracao);
    if (!m) return 0;
    if (!lse_inserir_fim(l, m)) { musica_destruir(m); return 0; }
    return 1;
}
t_lse *biblioteca_carregar(const char *caminho) {
    if (!caminho || !*caminho) return NULL;
    FILE *f = fopen(caminho, "r");
    if (!f) return NULL;
    t_lse *l = lse_criar();
    if (!l) { fclose(f); return NULL; }
    char linha[256];
    size_t n = 0;
    int c, ok = 1;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\0') { ok = 0; break; }
        if (c == '\n') {
            if (n && linha[n-1] == '\r') n--;
            linha[n] = '\0';
            if (!inserir_linha(l, linha)) { ok = 0; break; }
            n = 0;
        } else {
            if (n == sizeof linha - 1) { ok = 0; break; }
            linha[n++] = (char)c;
        }
    }
    if (ok && n) { linha[n] = '\0'; ok = inserir_linha(l, linha); }
    if (ferror(f)) ok = 0;
    if (fclose(f) != 0) ok = 0;
    if (!ok) { lse_destruir(l, musica_destruir); return NULL; }
    return l;
}
