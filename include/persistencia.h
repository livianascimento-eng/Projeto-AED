#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "lse.h"
/* Salvar nao transfere propriedade. Carregar devolve lista dona das musicas. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);
t_lse *biblioteca_carregar(const char *caminho);
#endif
