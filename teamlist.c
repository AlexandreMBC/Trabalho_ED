#include "teamlist.h"
#include "team.h"
#include <stdlib.h>


struct teamnode {
    Team *team;
    TeamNode *next;
    TeamNode *prev;
};

struct teamlist {
    TeamNode *head;
    TeamNode *tail;
    int size;
};

TeamList *tl_create(void) {
    TeamList *tl = malloc(sizeof(TeamList));
    if (tl == NULL) return NULL;

    tl->head = NULL;
    tl->tail = NULL;
    tl->size = 0;
    return tl;
}

void tl_append(TeamList *tl, Team *t) {
    TeamNode *n = malloc(sizeof(TeamNode));
    if (n == NULL) return;

    n->team = t;
    n->next = NULL;
    n->prev = tl->tail;

    if (tl->tail == NULL)
        tl->head = n;
    else
        tl->tail->next = n;

    tl->tail = n;
    tl->size++;
}

int tl_size(TeamList *tl) {
    return tl->size;
}

Team *tl_get(TeamList *tl, int i) {
    TeamNode *cur = tl->head;
    for (int k = 0; k < i; k++)
        cur = cur->next;
    return cur->team;
}

void tl_free(TeamList *tl) {
    if (tl == NULL) return;

    TeamNode *cur = tl->head;
    while (cur != NULL) {
        TeamNode *next = cur->next; 
        team_free(cur->team);
        free(cur);
        cur = next;
    }
    free(tl);
}

Team* tl_find_by_id(TeamList *tl, int id){
    if (tl == NULL) return NULL;

    for(TeamNode *i = tl->head; i != NULL; i = i->next){
        if (team_id(i->team) == id) { return i->team;}
    }
    return NULL;
}

void tl_insert_ordered(TeamList *tl, Team *t){
    TeamNode *n = malloc(sizeof(TeamNode));
    if (n == NULL) return;
    n->team = t;

    if (tl->size == 0){ //Lista vazia
        n->next = NULL;
        n->prev = NULL;
        tl->head = n;
        tl->tail = n;
        tl->size++;
        return;
    }

    for (TeamNode *i = tl->head; i !=  NULL; i = i->next){
        if (team_compare_rank(t, i->team) == 1){ //Time vem antes de algum outro time
            n->next = i;
            n->prev = i->prev;
            if (i->prev != NULL) i->prev->next = n;
            i->prev = n;
            if (i == tl->head){ tl->head = n;}
            tl->size++;
            return;
        }
    }

    n->prev = tl->tail; //Time vem antes de nenhum
    n->next = NULL;
    tl->tail->next = n;
    tl->tail = n;
    tl->size++;
}

void tl_free_without_teams(TeamList *tl) {
    if (tl == NULL) return;

    TeamNode *cur = tl->head;
    while (cur != NULL) {
        TeamNode *next = cur->next; 
        free(cur);
        cur = next;
    }
    free(tl);
}

TeamNode *tl_first(TeamList *tl) { 
    if (tl == NULL) return NULL;
    return tl->head;
}

TeamNode *tl_next(TeamNode *n) { 
    if (n == NULL) return NULL;
    return n->next;
}

Team *tl_node_team(TeamNode *n) {
    if (n == NULL) return NULL;
    return n->team;
}
