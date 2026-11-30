//Processamento das partidas... criar a struct de match aqui; e funções relacionadas as mesmas
#include "match.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct match{
  int id;
  int time_1;
  int time_2;
  int goals_t1;
  int goals_t2;

} 

Match *Match_Create(int id_match, int id_team1, int id_team2, int t1_goals, int t2_goals){
  //cria a lista match  
  match *partida = (match *)malloc(sizeof(match));
  
  //se der problema, volta
  if (match == NULL){ 
    return NULL; 
  }

  //criação das informações
  partida->id = id_match;
  partida->time_1 = id_team1;
  partida->time_2 = id_team2;
  partida->goals_t1 = t1_goals;
  partida->goals_t2 = t2_goals;

  return partida;
}

void match_free(match*m){ free(m)}
