#include "musica.h"
#include <stdlib.h>
#include <stdio.h>

/* Cria uma musica independente. Strings longas sao truncadas.
   Strings nulas ou duracao negativa sao rejeitadas com NULL.
   Quem recebe a musica deve libera-la com musica_destruir. */
t_musica *musica_criar(int id, const char *titulo,
                      const char *artista, int duracao) {
    if (titulo == NULL || artista == NULL || duracao < 0)
        return NULL;

    t_musica *m = malloc(sizeof *m);
    if (m == NULL)
        return NULL;

    m->id = id;
    snprintf(m->titulo, sizeof m->titulo, "%s", titulo);
    snprintf(m->artista, sizeof m->artista, "%s", artista);
    m->duracao = duracao;
    return m;
}

/* Libera a musica. Aceita NULL; nao usar a musica apos esta chamada. */
void musica_destruir(void *carga) {
    free(carga);
}
