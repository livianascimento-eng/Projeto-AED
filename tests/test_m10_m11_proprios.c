#include "persistencia.h"
#include "musica.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
static const char *arq = "build/proprio.txt";
static void escrever(const char *s) {
    FILE *f = fopen(arq, "wb"); assert(f);
    assert(fputs(s, f) >= 0); assert(fclose(f) == 0);
}
int main(void) {
    char titulo[80], linha[256];
    memset(titulo, 'T', 79); titulo[79] = 0;
    snprintf(linha, sizeof linha, "%d;%s;Artista;%d", INT_MIN, titulo, INT_MAX);
    escrever(linha);
    t_lse *l = biblioteca_carregar(arq); assert(l && lse_tamanho(l) == 1);
    t_musica *m = lse_primeiro(l);
    assert(m->id == INT_MIN && m->duracao == INT_MAX && strlen(m->titulo) == 79);
    assert(biblioteca_salvar(l, arq)); lse_destruir(l, musica_destruir);
    const char *ruins[] = {" 1;A;B;1", "1;A;B;1 ", "+;A;B;1", "1;A;B;1\r",
                          "1;A\rZ;B;1", "1;A;B;", "\n", "1;A;;1", "1;A;B;0x10"};
    for (size_t i = 0; i < sizeof ruins / sizeof *ruins; i++) {
        escrever(ruins[i]); assert(!biblioteca_carregar(arq));
    }
    snprintf(linha, sizeof linha, "1;%sX;B;1", titulo);
    escrever(linha); assert(!biblioteca_carregar(arq));
    escrever("+1;A;B;+0\r\n-2;C;D;2");
    l = biblioteca_carregar(arq); assert(l && lse_tamanho(l) == 2);
    assert(!biblioteca_salvar(l, "") && !biblioteca_carregar(""));
    assert(!biblioteca_salvar(l, "build/diretorio_inexistente/arquivo"));
    m = lse_primeiro(l);
    memset(m->titulo, 'X', sizeof m->titulo);
    escrever("preservado"); assert(!biblioteca_salvar(l, arq));
    FILE *f = fopen(arq, "r"); assert(f);
    assert(fgets(linha, sizeof linha, f) && !strcmp(linha, "preservado"));
    assert(!fclose(f)); lse_destruir(l, musica_destruir);
    l = lse_criar(); assert(l && lse_inserir_fim(l, NULL));
    assert(!biblioteca_salvar(l, arq)); lse_destruir(l, NULL);
    assert(!remove(arq)); puts("M10/M11 proprios: OK"); return 0;
}
