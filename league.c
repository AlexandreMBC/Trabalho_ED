#include <stdio.h>
#include "league.h"
#include "matchlist.h"
#include "match.h"
#include "teamlist.h"
#include "team.h"
#include <stdlib.h>

void league_update_data(MatchList *ml,TeamList *tl){

    for(MatchNode *i = ml_first(ml); i != NULL; i = ml_next(i)){
      Team *t1 = tl_find_by_id(tl, id_t1(ml_node_match(i)));
      if (t1 == NULL) {fprintf(stderr,"Error: T1 id not found on match num %d\n", match_id(ml_node_match(i))); continue;} //Caso dê problema (id nao exise), pula a iteração e escreve aonde foi o problema no stderr.
      Team *t2 = tl_find_by_id(tl, id_t2(ml_node_match(i)));
      if (t2 == NULL) {fprintf(stderr,"Error: T2 id not found on match num %d\n", match_id(ml_node_match(i))); continue;} //Caso dê problema (id nao exise), pula a iteração e escreve aonde foi o problema no stderr.

      team_result(t1,goals_t1(ml_node_match(i)),goals_t2(ml_node_match(i)));
      team_result(t2,goals_t2(ml_node_match(i)),goals_t1(ml_node_match(i)));
    }
}

TeamList *league_ordered_list(TeamList *tl){
    TeamList *ordered_tl = tl_create();
    if (ordered_tl == NULL) {fprintf(stderr,"Error: Failed to create the ordered teamlist"); return NULL;} //Caso dê problema (criação da lista), escreve aonde foi o problema no stderr.

    for(TeamNode *i = tl_first(tl); i != NULL; i = tl_next(i)){
        tl_insert_ordered(ordered_tl,tl_node_team(i));
    }
    tl_free_without_teams(tl);
    return ordered_tl;
}
