/* Teste extra para GCC/Linux: simula falhas sem mudar os fontes dos TADs. */
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include "player.h"
#include "fila.h"
#include "lse.h"
void *__real_malloc(size_t n);
void __real_free(void *p);
static int falhar=-1, vivos;
void *__wrap_malloc(size_t n) {
    if (falhar==0) return NULL;
    if (falhar>0) --falhar;
    void *p=__real_malloc(n);
    if (p) ++vivos;
    return p;
}
void __wrap_free(void *p) {
    if (p) --vivos;
    __real_free(p);
}
static int cmp(const void *a,const void *b) {
    return (*(const int*)a>*(const int*)b)-(*(const int*)a<*(const int*)b);
}
int main(void) {
    for (int i=0;i<7;i++) {
        falhar=i; assert(player_criar()==NULL); assert(vivos==0);
    }
    for (int i=0;i<2;i++) {
        falhar=i; assert(fila_criar()==NULL); assert(vivos==0);
    }
    falhar=-1;
    t_player *p=player_criar(); assert(p);
    t_musica a={.id=1},b={.id=2},c={.id=3};
    assert(player_reproduzir(p,&a)); assert(player_reproduzir(p,&b));
    falhar=0;
    assert(!player_anterior(p) && player_atual(p)==&b);
    falhar=-1; assert(player_anterior(p) && player_atual(p)==&a);
    falhar=0;
    assert(!player_reproduzir(p,&c) && player_atual(p)==&a);
    assert(!player_avancar(p) && player_atual(p)==&a);
    falhar=-1; assert(player_avancar(p) && player_atual(p)==&b);
    assert(player_enfileirar(p,&c) && player_proxima(p)==&c);
    falhar=0;
    assert(!player_enfileirar(p,&a) && player_proxima(p)==&c);
    assert(!player_proximo(p) && player_atual(p)==&b && player_proxima(p)==&c);
    falhar=-1;
    assert(player_proximo(p) && player_atual(p)==&c && player_proxima(p)==NULL);
    assert(player_anterior(p) && player_atual(p)==&b);
    player_destruir(p); assert(vivos==0);
    int a1=1,a2=2;
    t_lse *l=lse_criar(); assert(l); assert(lse_inserir_inicio(l,&a1));
    falhar=0;
    assert(!lse_inserir_inicio(l,&a2)); assert(!lse_inserir_fim(l,&a2));
    assert(!lse_inserir_ordenado(l,&a2,cmp));
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&a1);
    falhar=-1; assert(lse_inserir_fim(l,&a2));
    assert(lse_remover_inicio(l)==&a1); assert(lse_remover_inicio(l)==&a2);
    lse_destruir(l,NULL); assert(vivos==0);
    puts("Falhas de alocacao: OK");
    return 0;
}
