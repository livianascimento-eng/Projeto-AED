#include "lse.h"
#include <stdlib.h>
/* Os nos e os campos da lista ficam privados neste arquivo. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;
struct lse { t_elem *inicio; t_elem *fim; int tamanho; };

t_lse *lse_criar(void) {
    t_lse *l = malloc(sizeof *l);
    if (l) { l->inicio = NULL; l->fim = NULL; l->tamanho = 0; }
    return l;
}
int lse_tamanho(const t_lse *l) { return l ? l->tamanho : -1; }
void *lse_primeiro(const t_lse *l) {
    return l && l->inicio ? l->inicio->carga : NULL;
}
int lse_inserir_inicio(t_lse *l, void *c) {
    if (!l) return 0;
    t_elem *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->carga = c;
    novo->prox = l->inicio;
    l->inicio = novo;
    if (!l->fim) l->fim = novo;
    l->tamanho++;
    return 1;
}
void lse_percorrer(const t_lse *l, t_lse_visitar visitar) {
    if (!l || !visitar) return;
    for (t_elem *p = l->inicio; p; p = p->prox) visitar(p->carga);
}
int lse_inserir_fim(t_lse *l, void *c) {
    if (!l) return 0;
    t_elem *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    novo->carga = c;
    novo->prox = NULL;
    if (!l->inicio) l->inicio = novo;
    else l->fim->prox = novo;
    l->fim = novo;
    l->tamanho++;
    return 1;
}
void *lse_remover_inicio(t_lse *l) {
    if (!l || !l->inicio) return NULL;
    t_elem *p = l->inicio;
    void *carga = p->carga;
    l->inicio = p->prox;
    if (!l->inicio) l->fim = NULL;
    free(p);
    l->tamanho--;
    return carga;
}
void *lse_buscar(const t_lse *l, const void *ch, t_comparador cmp) {
    if (!l || !cmp) return NULL;
    for (t_elem *p = l->inicio; p; p = p->prox)
        if (cmp(p->carga, ch) == 0) return p->carga;
    return NULL;
}
void *lse_remover(t_lse *l, const void *ch, t_comparador cmp) {
    if (!l || !cmp) return NULL;
    t_elem *anterior = NULL, *p = l->inicio;
    while (p && cmp(p->carga, ch) != 0) {
        anterior = p;
        p = p->prox;
    }
    if (!p) return NULL;
    if (anterior) anterior->prox = p->prox;
    else l->inicio = p->prox;
    if (l->fim == p) l->fim = anterior;
    void *carga = p->carga;
    free(p);
    l->tamanho--;
    return carga;
}
/* Empates ficam na ordem em que chegaram. */
int lse_inserir_ordenado(t_lse *l, void *c, t_comparador cmp) {
    if (!l || !cmp) return 0;
    t_elem *novo = malloc(sizeof *novo);
    if (!novo) return 0;
    t_elem *anterior = NULL, *atual = l->inicio;
    while (atual && cmp(atual->carga, c) <= 0) {
        anterior = atual;
        atual = atual->prox;
    }
    novo->carga = c;
    novo->prox = atual;
    if (anterior) anterior->prox = novo;
    else l->inicio = novo;
    if (!atual) l->fim = novo;
    l->tamanho++;
    return 1;
}
void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (!l) return;
    t_elem *p = l->inicio;
    while (p) {
        t_elem *proximo = p->prox;
        if (destruir) destruir(p->carga);
        free(p);
        p = proximo;
    }
    free(l);
}
