#ifndef MATCH_H
#define MATCH_H

typedef struct match Match;
//funções de estrutura

// dados que a struct match pede (id da partida, id do time 1 e 2, gols realizados pelo time 1 e 2)
Match *Match_Create(int id_match, int id_team1, int id_team2, int t1_goals, int t2_goals);

//libera memória da struct
void match_free(Match *m);

//funções de retorno de dados
//retorna o id da match(não sei se precisa, mas por hora vou deixar aqui)
int match_id(Match *m);

// retorna quem é time 1
int id_t1(Match *m);

// retorna quem é time 2
int id_t2(Match *m);

//retorna pontos do time 1
int goals_t1(Match *m);

//retorna pontos do time 2
int goals_t2(Match *m);

#endif
