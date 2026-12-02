#include "fila.h"
#include "lse.h"
#include <stdlib.h>

struct fila { t_lse *lista; };

t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof *f);
    if (!f) return NULL;
    f->lista = lse_criar();
    if (!f->lista) { free(f); return NULL; }
    return f;
}
int fila_enfileirar(t_fila *f, void *c) {
    return f ? lse_inserir_fim(f->lista, c) : 0;
}
void *fila_desenfileirar(t_fila *f) {
    return f ? lse_remover_inicio(f->lista) : NULL;
}
void *fila_frente(const t_fila *f) {
    return f ? lse_primeiro(f->lista) : NULL;
}
void fila_destruir(t_fila *f, void (*d)(void *)) {
    if (!f) return;
    lse_destruir(f->lista, d);
    free(f);
}
