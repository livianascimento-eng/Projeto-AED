#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"
/* Neste contrato, zero significa igualdade. NULL tambem pode ser comparado. */
static int comparar(const void *c, const void *ch) {
    if (!c || !ch) return c == ch ? 0 : 1;
    return (*(const int *)c > *(const int *)ch) - (*(const int *)c < *(const int *)ch);
}
static void *ordem[4];
static int n;
static void visitar(void *c) { assert(n < 4); assert(c == ordem[n++]); }
static void conferir(t_lse *l, int tamanho) {
    assert(lse_tamanho(l) == tamanho);
    n = 0; lse_percorrer(l, visitar); assert(n == tamanho);
}
int main(void) {
    int a = 10, b = 20, c = 30, repetido = 20, ausente = 99;
    t_lse *l = lse_criar(); assert(l);
    assert(!lse_remover_inicio(l));
    assert(!lse_buscar(l, &a, comparar));
    assert(!lse_remover(l, &a, comparar));
    assert(lse_inserir_fim(l, &a));
    assert(lse_inserir_fim(l, &b));
    assert(lse_inserir_fim(l, &c));
    assert(lse_inserir_fim(l, &repetido));
    ordem[0] = &a; ordem[1] = &b; ordem[2] = &c; ordem[3] = &repetido;
    conferir(l, 4);
    assert(lse_buscar(l, &a, comparar) == &a);
    assert(lse_buscar(l, &b, comparar) == &b);
    assert(lse_buscar(l, &c, comparar) == &c);
    assert(!lse_buscar(l, &ausente, comparar));
    assert(!lse_buscar(l, &a, NULL));
    assert(!lse_remover(l, &a, NULL));
    assert(!lse_remover(l, &ausente, comparar)); conferir(l, 4);
    assert(lse_remover(l, &b, comparar) == &b); /* Meio e primeira ocorrencia. */
    ordem[1] = &c; ordem[2] = &repetido; conferir(l, 3);
    assert(lse_remover(l, &b, comparar) == &repetido); /* Fim. */
    conferir(l, 2);
    assert(lse_remover(l, &a, comparar) == &a); /* Inicio. */
    ordem[0] = &c; conferir(l, 1);
    assert(lse_remover(l, &c, comparar) == &c); conferir(l, 0);
    assert(lse_primeiro(l) == NULL);
    assert(lse_inserir_fim(l, NULL));
    assert(lse_tamanho(l) == 1);
    assert(lse_remover(l, NULL, comparar) == NULL); conferir(l, 0);
    assert(lse_inserir_fim(l, &a)); assert(lse_inserir_inicio(l, &b));
    assert(lse_remover_inicio(l) == &b); assert(lse_remover_inicio(l) == &a);
    conferir(l, 0); lse_destruir(l, NULL);
    /* Remocao transfere a carga ao chamador, sem libera-la. */
    l = lse_criar(); assert(l);
    int *p = malloc(sizeof *p); assert(p); *p = 10;
    assert(lse_inserir_fim(l, p));
    assert(lse_remover(l, &a, comparar) == p);
    assert(*p == 10); free(p); lse_destruir(l, free);
    assert(lse_inserir_fim(NULL, &a) == 0);
    assert(!lse_remover_inicio(NULL));
    assert(!lse_buscar(NULL, &a, comparar));
    assert(!lse_remover(NULL, &a, comparar));
    puts("M04: todos os testes passaram."); return 0;
}
