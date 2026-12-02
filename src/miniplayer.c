#include "miniplayer.h"
#include "player.h"
#include "musica.h"
#include "lse.h"
#include <stdio.h>

static int comparar_id(const void *carga, const void *chave) {
    int a = ((const t_musica *)carga)->id, b = *(const int *)chave;
    return (a > b) - (a < b);
}
static int comparar_musicas(const void *x, const void *y) {
    int a = ((const t_musica *)x)->id, b = ((const t_musica *)y)->id;
    return (a > b) - (a < b);
}
static void mostrar_musica(void *carga) {
    const t_musica *m = carga;
    printf("  %d - %s (%s)\n", m->id, m->titulo, m->artista);
}
static t_musica *buscar(t_lse *biblioteca, int id) {
    return lse_buscar(biblioteca, &id, comparar_id);
}
static void mostrar_estado(const char *acao, const t_player *p) {
    const t_musica *atual = player_atual(p), *prox = player_proxima(p);
    printf("%-12s atual: %-8s proxima na fila: %s\n", acao,
           atual ? atual->titulo : "-", prox ? prox->titulo : "-");
}
static int montar_biblioteca(t_lse *biblioteca) {
    const char *titulos[] = {"Musica C", "Musica A", "Musica B"};
    const int ids[] = {3, 1, 2};
    for (int i = 0; i < 3; i++) {
        t_musica *m = musica_criar(ids[i], titulos[i], "Artista", 180);
        if (!m) return 0;
        if (!lse_inserir_ordenado(biblioteca, m, comparar_musicas)) {
            musica_destruir(m);
            return 0;
        }
    }
    return 1;
}

void miniplayer_exibir_apresentacao(void) {
    t_lse *biblioteca = lse_criar();
    t_player *p = player_criar();
    if (!biblioteca || !p || !montar_biblioteca(biblioteca)) {
        puts("Nao foi possivel iniciar o MiniPlayer.");
        player_destruir(p);
        lse_destruir(biblioteca, musica_destruir);
        return;
    }
    puts("MiniPlayer - demonstracao da M09");
    puts("Biblioteca (ordenada por id):");
    lse_percorrer(biblioteca, mostrar_musica);

    t_musica *a = buscar(biblioteca, 1);
    t_musica *b = buscar(biblioteca, 2);
    t_musica *c = buscar(biblioteca, 3);
    if (player_reproduzir(p, a)) mostrar_estado("Reproduzir A", p);
    if (player_enfileirar(p, b) && player_enfileirar(p, c))
        mostrar_estado("Enfileirar", p);
    if (player_proximo(p)) mostrar_estado("Proximo", p);
    if (player_anterior(p)) mostrar_estado("Anterior", p);
    if (player_proximo(p)) mostrar_estado("Proximo", p);
    if (!player_avancar(p)) mostrar_estado("Avancar", p);
    puts("Avancar falhou: o avanco esta vazio e a fila nao e consumida.");

    player_destruir(p);
    lse_destruir(biblioteca, musica_destruir);
    puts("As musicas sao simuladas; nao ha reproducao de audio.");
}
