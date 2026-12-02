#ifndef TEAM_H
#define TEAM_H


typedef struct team Team;

// Aloca o time, copia id/name e zera as 5
// estatísticas (wins, draws, losses, goals_scored, goals_conceded)
Team *team_create(int id, const char *name);

//Acesso do int ID do time
int team_id(Team *t);

//Acesso da string do Nome do time
const char *team_name(Team *t);

//Acesso da int de Vitórias do time
int team_wins(Team *t);

//Acesso da int de Empates do time
int team_draws(Team *t);

//Acesso da int de Derrotas do time
int team_losses(Team *t);

//Acesso do int de Gols Marcados do time
int team_goals_scored(Team *t);

//Acesso do int de Gols Tomados do time
int team_goals_conceded(Team *t);

//Atualiza os dados do time
void team_result(Team *t, int scored_g, int conceded_g);

//Acesso a informação de Gols Marcados subtraido por Gols tomados
int team_goal_diff(Team *t);

//Retorna a quantidade de pontos que o time conquistou (3 * vitórias + empates)
int team_points(Team *t);

//Compara 2 times para decidir a classificação deles, retorna 1 se o time a vem antes do b, 0 caso contrário
int team_compare_rank(Team *ta, Team *tb);

//Free no time
void team_free(Team *t);

#endif
