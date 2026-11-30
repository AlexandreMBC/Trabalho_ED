#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;

// TODO: implemente team_create -- aloca o time, copia id/name e zera as 5
// estatísticas (wins, draws, losses, goals_scored, goals_conceded)
Match *Match_Create(int id_match, int id_team1, int id_team2, int t1_goals, int t2_goals);

// Funções que retornam informações das partidas, baseado na linha da leitura do arquivo
// retorna id da partida
int match_id(int id_match);

// retorna quem é time 1
int id_t1(int id_match);

// retorna quem é time 2
int id_t2(int id_match);

//retorna pontos do time 1
int goals_t1(int id_match);

//retorna pontos do time 2
int goals_t2(Team *t, int id_match);

//libera memória da struct
void match_free(Match *t);

#endif
