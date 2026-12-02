#include "miniplayer.h"
#include "player.h"
#include <stdio.h>

void miniplayer_exibir_apresentacao(void) {
    t_musica a={.id=1,.titulo="Musica A"};
    t_musica b={.id=2,.titulo="Musica B"};
    t_musica c={.id=3,.titulo="Musica C"};
    t_player *p=player_criar();
    if (!p) { puts("Nao foi possivel criar o player."); return; }
    puts("MiniPlayer - demonstracao da navegacao M07");
    if (!player_reproduzir(p,&a) || !player_reproduzir(p,&b) ||
        !player_reproduzir(p,&c)) {
        puts("Falha ao guardar o historico.");
        player_destruir(p);
        return;
    }
    printf("Reproduzi A, B e C. Atual: %s\n",player_atual(p)->titulo);
    if (player_anterior(p)) printf("Anterior: %s\n",player_atual(p)->titulo);
    if (player_avancar(p)) printf("Avancar: %s\n",player_atual(p)->titulo);
    player_destruir(p);
    puts("As musicas sao simuladas; nao ha reproducao de audio.");
}
