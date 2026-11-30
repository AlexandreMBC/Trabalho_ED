#ifndef MATCHLIST_H
#define MATCHLIST_H
#include "match.h"

typedef struct Node listnode;
typedef struct matchlist Match_List;

// cria a lista encadeada
Match_List *ml_create();

// Checa se tá vazio, se sim, retorna 1, senão retorna 0
int ml_is_empty(Match_List *ml);

void free_ml(Match_List *ml); 

// insere match dentro de matchlist
void ml_insert(Match_List *ml, Match *m);

// Retorna match;
Match *ml_find_match(Match_List *ml, int id);

#endif
