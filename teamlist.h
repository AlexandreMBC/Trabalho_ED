#ifndef TEAMLIST_H
#define TEAMLIST_H

#include "team.h"

typedef struct teamnode TeamNode;
typedef struct teamlist TeamList;

//Cria uma lista de times duplamente encadeada vazia e retorna o ponteiro para ela
TeamList *tl_create(void);

//Insere um time no final da lista encadeada
void tl_append(TeamList *tl, Team *t);

//Retorna o numero de times ao todo na lista
int tl_size(TeamList *tl);

//Retorna o ponteiro do Time na posição i, em ordem e inserção
Team *tl_get(TeamList *tl, int i);

//Dá free na lista de times e em cada time dentro da lista
void tl_free(TeamList *tl);

//Retorna um ponteiro para o time de respectivo ID
Team* tl_find_by_id(TeamList *tl, int id);

//Insere um time na lista de forma a refletir a classificação do time corretamente (Deve ser usado após atualizar os dados do time)
void tl_insert_ordered(TeamList *tl, Team *t);

//Dá free na lista de times, sem dar free nos times em si
void tl_free_without_teams(TeamList *tl);

//Retorna um ponteiro pro primeiro node da lista de times
TeamNode *tl_first(TeamList *tl);

//Retorna um ponteiro pro próximo node de um node de time
TeamNode *tl_next(TeamNode *n);

//Retorna um ponteiro para o time correspondente de um node
TeamNode *tl_node_team(TeamNode *n);

#endif
