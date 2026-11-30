#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// TODO: implemente team_create -- aloca o time, copia id/name e zera as 5
// estatísticas (wins, draws, losses, goals_scored, goals_conceded)
Match *Match_Create(int id_match, int id_team1, int id_team2, int t1_goals, int t2_goals);

//libera memória da struct
void match_free(Match *t);

#endif
