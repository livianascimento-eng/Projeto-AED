/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}


static void teste_vazia_inicio_meio_fim(void) {
    t_lse *l = lse_criar(); assert(l);
    int a=30,b=10,c=20,d=40;
    assert(lse_inserir_ordenado(l,&a,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&b,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&c,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&d,comparar_int)==1);
    assert(lse_tamanho(l)==4);
    assert(lse_remover_inicio(l)==&b);
    assert(lse_remover_inicio(l)==&c);
    assert(lse_remover_inicio(l)==&a);
    assert(lse_remover_inicio(l)==&d);
    assert(lse_tamanho(l)==0);
    lse_destruir(l,NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);

    assert(lse_inserir_ordenado(l,&a,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&b,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&c,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&d,comparar_musica)==1);
    assert(lse_tamanho(l)==4);
    assert(lse_remover_inicio(l)==&c);
    assert(lse_remover_inicio(l)==&a);
    assert(lse_remover_inicio(l)==&b);
    assert(lse_remover_inicio(l)==&d);
    lse_destruir(l,NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int a=2,b=1;
    assert(lse_inserir_ordenado(NULL,&a,comparar_int)==0);
    t_lse *l=lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l,&a,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&b,NULL)==0);
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&a);
    assert(lse_remover_inicio(l)==&a);
    assert(lse_inserir_ordenado(l,&b,comparar_int)==1);
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&b);
    lse_destruir(l,NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
