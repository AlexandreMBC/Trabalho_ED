#include "matchlist.h"
#include "match.h"
#include <stdlib.h>

struct matchnode {
  Match *match;
  MatchNode *next;
};

struct matchlist {
  MatchNode *first;
};

MatchList *ml_create() {
  MatchList *ml = (MatchList *)malloc(sizeof(MatchList));
  if (ml == NULL) {
    return NULL;
  }
  ml->first = NULL;
  return ml;
}

int ml_is_empty(MatchList *ml) {
  if (ml == NULL) {
    return 1;
  }
  return (ml->first == NULL) ? 1 : 0;
}

void ml_insert(MatchList *ml, Match *m) {
  if (ml == NULL || m == NULL) {
    return;
  }

  MatchNode *new_node = (MatchNode *)malloc(sizeof(MatchNode));
  if (new_node == NULL) {
    return;
  }

  new_node->match = m;
  new_node->next = ml->first;
  ml->first = new_node;
}

Match *ml_find_match(MatchList *ml, int id) {
  if (ml_is_empty(ml)) {
    return NULL;
  }

  for (MatchNode *mf = ml->first; mf != NULL; mf = mf->next) {
    if (match_id(mf->match) == id) {
      return mf->match;
    }
  }

  return NULL;
}

void ml_free(MatchList *ml) {
  if (ml == NULL) {
    return;
  }

  MatchNode *curr = ml->first;
  while (curr != NULL) {
    MatchNode *next = curr->next;
    match_free(curr->match);
    free(curr);
    curr = next;
  }
}

  void ml_free(MatchList *ml) {
  if (ml == NULL) {
    return;
  }

  MatchNode *curr = ml->first;
  while (curr != NULL) {
    MatchNode *next = curr->next;
    match_free(curr->match);
    free(curr);
    curr = next;
  }

  free(ml);
}

MatchNode *ml_first(MatchList *ml) { return ml->first;}

MatchNode *ml_next(MatchNode *n) { return n->next;}

Match *ml_node_match(MatchNode *n) { return n->match;}
