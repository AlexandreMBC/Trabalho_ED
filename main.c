#include <stdio.h>
#include "teamlist.h"
#include "matchlist.h"
#include "loader.h"
#include "league.h"
#include "report.h"

int main(void) {
    //Carga: lê os arquivos times.csv e partidas.csv, guardando seus dados em memória.
    //area dedicada aos arquivos de times
    FILE *ft = fopen("times.csv", "r");
    if (ft == NULL){
        printf("erro ao abrir times.csv");
        return 1; 
    }
    //variaveis que vão ser lidas no while pra alocar dados a lista
    int id_time;
    char time_nome[12];
    TeamList *tl = tl_create();
    fscanf(ft, "%*[^\n]\n"); //pra descartar a primeira linha
    while (fscanf(ft, " %d , %11[^,\r\n]", &id_time, time_nome) == 2){
        Team *t = team_create(id_time, &time_nome);
        if (t == NULL) {
            printf("falha na criação da variavel time");
            return 1;
                }
        tl_append(tl, t);
    }
    
    //area dedicada aos arquivos das partidas
    File *fm = fopen("partidas_completo.csv", "r");
    if (fm == NULL){
        printf("erro ao abrir partidas_completo.csv");
        break; 
    } 
    Match_List *ml = ml_create();
    //por questões organizacionais, eu vou declarar os ids usados nas partidas aqui
    int id_partida, time1, time2, goals_t1, goals_t2;
    fscanf(fm, "%*[^\n]\n");
    while (fscanf(fm, "%d , %d , %d , %d , %d", &id_partida, &time1, &time2, &goals_t1, &goals_t2 == 5){
        //criar match, tratar erro, dar append no ml
        match *m = match_create(&id_partida, &time1, &time2, &goals_t1, &goals_t2);
        if (m==NULL) {
            prinf("falha na criação de match");
            return 1;
        }
        ml_insert(ml, m);
    }
        
    //Apuração: percorre as partidas e, para cada uma, atualiza as estatísticas dos dois times envolvidos.

    //Classificação: ordena os times conforme os critérios da Seção 2.4.

    //Relatório: imprime a tabela de classificação e o resumo do campeonato, e grava a tabela no
    //arquivo classificacao.csv.

    return 0;
}
