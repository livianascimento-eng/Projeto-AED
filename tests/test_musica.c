#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "musica.h"

int main(void) {
    char titulo[] = "Teste";
    t_musica *m = musica_criar(1, titulo, "Artista", 180);
    assert(m != NULL);
    assert(m->id == 1);
    assert(strcmp(m->titulo, "Teste") == 0);
    assert(strcmp(m->artista, "Artista") == 0);
    assert(m->duracao == 180);
    titulo[0] = 'X';
    assert(strcmp(m->titulo, "Teste") == 0);
    musica_destruir(m);

    char longo[200];
    memset(longo, 'a', sizeof longo - 1);
    longo[sizeof longo - 1] = '\0';
    m = musica_criar(2, longo, longo, 0);
    assert(m != NULL);
    assert(strlen(m->titulo) == 79);
    assert(strlen(m->artista) == 79);
    assert(strncmp(m->titulo, longo, 79) == 0);
    assert(strncmp(m->artista, longo, 79) == 0);
    assert(m->duracao == 0);
    musica_destruir(m);

    m = musica_criar(3, "", "", 0);
    assert(m != NULL);
    assert(m->titulo[0] == '\0' && m->artista[0] == '\0');
    musica_destruir(m);
    assert(musica_criar(1, NULL, "Artista", 10) == NULL);
    assert(musica_criar(1, "Titulo", NULL, 10) == NULL);
    assert(musica_criar(1, "Titulo", "Artista", -1) == NULL);
    musica_destruir(NULL);
    puts("M01: testes passaram.");
    return 0;
}
