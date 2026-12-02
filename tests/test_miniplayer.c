#include <assert.h>
#include <stdio.h>
#include "lse.h"
#include "musica.h"
#include "player.h"
/* Integracao: a biblioteca e dona das musicas; o player so guarda referencias. */
static int comparar_id(const void *carga, const void *chave) {
    int a = ((const t_musica *)carga)->id, b = *(const int *)chave;
    return (a > b) - (a < b);
}
int main(void) {
    t_lse *biblioteca = lse_criar(); assert(biblioteca);
    for (int id = 1; id <= 3; id++) {
        t_musica *m = musica_criar(id, "Titulo", "Artista", 100 + id);
        assert(m && lse_inserir_fim(biblioteca, m));
    }
    int id1 = 1, id2 = 2, id3 = 3;
    t_musica *a = lse_buscar(biblioteca, &id1, comparar_id);
    t_musica *b = lse_buscar(biblioteca, &id2, comparar_id);
    t_musica *c = lse_buscar(biblioteca, &id3, comparar_id);
    assert(a && b && c);
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, a));
    assert(player_enfileirar(p, b) && player_enfileirar(p, c));
    assert(player_proximo(p) && player_atual(p) == b);
    assert(player_anterior(p) && player_atual(p) == a);
    assert(player_proximo(p) && player_atual(p) == c);
    assert(!player_avancar(p) && player_atual(p) == c);
    player_destruir(p);
    assert(lse_tamanho(biblioteca) == 3 && b->id == 2);
    lse_destruir(biblioteca, musica_destruir);
    puts("test_miniplayer: OK");
    return 0;
}
