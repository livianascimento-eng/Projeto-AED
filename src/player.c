#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stdlib.h>

struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

t_player *player_criar(void) {
    t_player *p = malloc(sizeof *p);
    if (!p) return NULL;
    p->atual = NULL;
    p->historico = pilha_criar();
    if (!p->historico) { free(p); return NULL; }
    p->avanco = pilha_criar();
    if (!p->avanco) {
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    p->fila = fila_criar();
    if (!p->fila) {
        pilha_destruir(p->avanco, NULL);
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    return p;
}
int player_reproduzir(t_player *p, t_musica *m) {
    if (!p || !m) return 0;
    if (p->atual == m) return 1;
    /* So mudo a atual depois de conseguir guardar a anterior. */
    if (p->atual && !pilha_empilhar(p->historico, p->atual)) return 0;
    p->atual = m;
    while (pilha_desempilhar(p->avanco)) { }
    return 1;
}
static int transferir(t_player *p, t_pilha *origem, t_pilha *destino) {
    t_musica *proxima = pilha_topo(origem);
    if (!proxima) return 0;
    if (!pilha_empilhar(destino, p->atual)) return 0;
    pilha_desempilhar(origem);
    p->atual = proxima;
    return 1;
}
int player_anterior(t_player *p) {
    return p ? transferir(p, p->historico, p->avanco) : 0;
}
int player_avancar(t_player *p) {
    return p ? transferir(p, p->avanco, p->historico) : 0;
}
t_musica *player_atual(const t_player *p) {
    return p ? p->atual : NULL;
}
int player_enfileirar(t_player *p, t_musica *m) {
    if (!p || !m) return 0;
    return fila_enfileirar(p->fila, m);
}
t_musica *player_proxima(const t_player *p) {
    return p ? fila_frente(p->fila) : NULL;
}
int player_proximo(t_player *p) {
    if (!p) return 0;
    t_musica *m = fila_frente(p->fila);
    if (!m) return 0;
    /* So retiro da fila depois que a reproducao deu certo. */
    if (!player_reproduzir(p, m)) return 0;
    fila_desenfileirar(p->fila);
    return 1;
}
void player_destruir(t_player *p) {
    if (!p) return;
    /* As musicas continuam pertencendo a quem as criou. */
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);
    free(p);
}
