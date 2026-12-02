#include "pilha.h"
#include "lse.h"
#include <stdlib.h>

struct pilha { t_lse *lista; };

t_pilha *pilha_criar(void) {
    t_pilha *p = malloc(sizeof *p);
    if (!p) return NULL;
    p->lista = lse_criar();
    if (!p->lista) { free(p); return NULL; }
    return p;
}
int pilha_empilhar(t_pilha *p, void *c) {
    return p ? lse_inserir_inicio(p->lista, c) : 0;
}
void *pilha_desempilhar(t_pilha *p) {
    return p ? lse_remover_inicio(p->lista) : NULL;
}
void *pilha_topo(const t_pilha *p) {
    return p ? lse_primeiro(p->lista) : NULL;
}
void pilha_destruir(t_pilha *p, void (*d)(void *)) {
    if (!p) return;
    lse_destruir(p->lista, d);
    free(p);
}
