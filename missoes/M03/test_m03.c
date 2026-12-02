/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"
#include "musica.h"
static void *esperados[4];
static int visitas, destruicoes;
static void verificar_ordem(void *carga) {
    assert(visitas < 4);
    assert(carga == esperados[visitas++]);
}
static void destruir_int(void *carga) { destruicoes++; free(carga); }
static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l && lse_tamanho(l) == 0 && lse_primeiro(l) == NULL);
    visitas = 0;
    lse_percorrer(l, verificar_ordem);
    lse_percorrer(NULL, verificar_ordem);
    lse_percorrer(l, NULL);
    assert(visitas == 0);
    lse_destruir(l, destruir_int);
    assert(destruicoes == 0);
    assert(lse_tamanho(NULL) == -1 && lse_primeiro(NULL) == NULL);
    lse_destruir(NULL, NULL);
}
static void teste_encadeamento_e_percurso(void) {
    int a = 10, b = 20, c = 30;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_inicio(l, &a));
    assert(lse_tamanho(l) == 1 && lse_primeiro(l) == &a);
    esperados[0] = &a; visitas = 0;
    lse_percorrer(l, verificar_ordem); assert(visitas == 1);
    assert(lse_inserir_inicio(l, &b));
    assert(lse_inserir_inicio(l, &c));
    assert(lse_tamanho(l) == 3 && lse_primeiro(l) == &c);
    esperados[0] = &c; esperados[1] = &b; esperados[2] = &a;
    visitas = 0; lse_percorrer(l, verificar_ordem); assert(visitas == 3);
    assert(lse_inserir_inicio(l, NULL));
    assert(lse_tamanho(l) == 4 && lse_primeiro(l) == NULL);
    esperados[0] = NULL; esperados[1] = &c; esperados[2] = &b; esperados[3] = &a;
    visitas = 0; lse_percorrer(l, verificar_ordem); assert(visitas == 4);
    lse_destruir(l, NULL); /* Cargas automaticas nao devem ser liberadas. */
    assert(a == 10 && b == 20 && c == 30);
}
static void teste_carga_generica(void) {
    t_musica m = {1, "Musica", "Artista", 120};
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_inicio(l, &m));
    esperados[0] = &m; visitas = 0;
    lse_percorrer(l, verificar_ordem); assert(visitas == 1);
    assert(((t_musica *)lse_primeiro(l))->id == 1);
    lse_destruir(l, NULL);
}
static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar(); assert(l);
    for (int i = 0; i < 3; i++) {
        int *p = malloc(sizeof *p); assert(p); *p = i;
        assert(lse_inserir_inicio(l, p));
    }
    assert(lse_inserir_inicio(l, NULL));
    destruicoes = 0; lse_destruir(l, destruir_int);
    assert(destruicoes == 4); /* Inclui a carga NULL. */
}
int main(void) {
    teste_lista_vazia(); teste_encadeamento_e_percurso();
    teste_carga_generica(); teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    puts("M03: todos os testes passaram."); return 0;
}
