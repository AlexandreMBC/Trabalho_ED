#ifndef LEAGUE_H
#define LEAGUE_H

#include "matchlist.h"
#include "teamlist.h"


//Atualiza os dados dos times conforme percorre a lista de partidas do campeonato
void league_update_data(MatchList *ml,TeamList *tl);

//Devolve uma lista de times duplamente encadeada nova, reordernada com a classificação correta exigida, dá free no tl mandado como parametro no final
TeamList *league_ordered_list(TeamList *tl);

#endif
