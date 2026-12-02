#include <assert.h>
#include <stdio.h>
#include "pilha.h"
#include "fila.h"
#include "player.h"
int main(void) {
    int a=1,b=2,c=3,d=4;
    t_pilha *p=pilha_criar(); assert(p);
    assert(pilha_empilhar(p,&a)); assert(pilha_empilhar(p,&b));
    assert(pilha_desempilhar(p)==&b);
    assert(pilha_empilhar(p,&c)); assert(pilha_empilhar(p,&d));
    assert(pilha_topo(p)==&d && pilha_topo(p)==&d);
    assert(pilha_desempilhar(p)==&d); assert(pilha_desempilhar(p)==&c);
    assert(pilha_desempilhar(p)==&a); assert(!pilha_desempilhar(p));
    pilha_destruir(p,NULL);
    t_fila *f=fila_criar(); assert(f);
    for (int i=0;i<100;i++) {
        assert(fila_enfileirar(f,&a)); assert(fila_enfileirar(f,&b));
        assert(fila_desenfileirar(f)==&a); assert(fila_desenfileirar(f)==&b);
        assert(!fila_frente(f));
    }
    fila_destruir(f,NULL);
    t_musica x={.id=1},y={.id=2},z={.id=3};
    t_player *q=player_criar(); assert(q);
    assert(player_reproduzir(q,&x)); assert(player_reproduzir(q,&y));
    assert(player_reproduzir(q,&x)); assert(player_anterior(q));
    assert(player_atual(q)==&y);
    assert(!player_reproduzir(q,NULL));
    assert(player_avancar(q) && player_atual(q)==&x);
    assert(player_anterior(q)); assert(player_reproduzir(q,&z));
    assert(!player_avancar(q));
    assert(player_anterior(q) && player_atual(q)==&y);
    assert(player_anterior(q) && player_atual(q)==&x);
    player_destruir(q);
    puts("Testes proprios M05-M08: OK");
    return 0;
}
