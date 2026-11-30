#include "matchlist.h"
#include "match.h"
#include <stdlib.h>
#include <stdio.h>

struct listnode {
  Match *match;
  Node *next;
};

struct matchlist {
  Node *first;
};

Match_List *ml_create() {
  Match_List *ml = (Match_List *)malloc(sizeof(Match_List));
  if (ml == NULL) {
    return NULL;
  }
  ml->first = NULL;
  return ml;
}

int ml_is_empty(Match_List *ml) {
  if (ml == NULL) {
    return 1;
  }
  return (ml->first == NULL) ? 1 : 0;
}

void ml_insert(Match_List *ml, Match *m) {
  if (ml == NULL || m == NULL) {
    return;
  }

  Node *new_node = (Node *)malloc(sizeof(Node));
  if (new_node == NULL) {
    return;
  }

  new_node->match = m;
  new_node->next = ml->first;
  ml->first = new_node;
}

Match *ml_find_match(Match_List *ml, int id) {
  if (ml_is_empty(ml)) {
    return NULL;
  }

  for (Node *mf = ml->first; mf != NULL; mf = mf->next) {
    if (match_id(mf->match) == id) {
      return curr->match;
    }
  }

  return NULL;
}

void free_ml(Match_List *ml) {
  if (ml == NULL) {
    return;
  }

  Node *curr = ml->first;
  while (curr != NULL) {
    Node *next = curr->next;
    free(curr);
    curr = next;
  }

  free(ml);
}
