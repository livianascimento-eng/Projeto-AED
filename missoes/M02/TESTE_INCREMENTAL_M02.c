#include <assert.h>
#include <stdio.h>
#include "lse.h"

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL && "lse_criar deve retornar uma lista valida");
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    lse_destruir(l, NULL);
}
static void teste_criar(void) {
    t_lse *a = lse_criar(), *b = lse_criar();
    assert(a != NULL);
    assert(b != NULL);
    assert(a != b);
    lse_destruir(a, NULL);
    lse_destruir(b, NULL);
}
static void teste_tamanho(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_tamanho(l) == 0);
    lse_destruir(l, NULL);
}
static void teste_primeiro(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_primeiro(l) == NULL);
    assert(lse_primeiro(l) == NULL);
    assert(lse_tamanho(l) == 0);
    lse_destruir(l, NULL);
}
static int chamadas = 0;
static void contar_destruicao(void *carga) {
    (void)carga;
    chamadas++;
}
static void teste_destruir(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    chamadas = 0;
    lse_destruir(l, contar_destruicao);
    assert(chamadas == 0);
}
int main(void) {
    teste_lista_vazia();
    teste_criar();
    teste_tamanho();
    teste_primeiro();
    teste_destruir();
    puts("M02: testes de contrato passaram.");
    return 0;
}
