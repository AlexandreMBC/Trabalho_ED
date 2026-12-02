#ifndef MATCHLIST_H
#define MATCHLIST_H
#include "match.h"

typedef struct matchnode MatchNode;
typedef struct matchlist MatchList;

// cria a lista encadeada
MatchList *ml_create();

// Checa se tá vazio, se sim, retorna 1, senão retorna 0
int ml_is_empty(MatchList *ml);

void ml_free(MatchList *ml); 

// insere match dentro de matchlist
void ml_insert(MatchList *ml, Match *m);

// Retorna match;
Match *ml_find_match(MatchList *ml, int id);

//Retorna um ponteiro pro primeiro node da lista de partidas
MatchNode *ml_first(MatchList *ml);

//Retorna um ponteiro pro próximo node de um node
MatchNode *ml_next(MatchNode *n);

//Retorna um ponteiro para a partida correspondente de um node
Match *ml_node_match(MatchNode *n);

#endif
