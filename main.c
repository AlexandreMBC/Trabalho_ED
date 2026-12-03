#include <stdio.h>
#include <string.h>
#include "team.h"
#include "teamlist.h"
#include "match.h"
#include "matchlist.h"
#include "league.h"

#define LARG_NOME 15

// Conta caracteres UTF-8: ignora os bytes de continuação (10xxxxxx).
static int utf8_len(const char *s)
{
    int n = 0;
    for (; *s != '\0'; s++)
        if (((unsigned char)*s & 0xC0) != 0x80)
            n++;
    return n;
}

int main(void) {
    //Carga: lê os arquivos times.csv e partidas.csv, guardando seus dados em memória.
    //area dedicada aos arquivos de times
    FILE *ft = fopen("times.csv", "r");
    if (ft == NULL){
        printf("erro ao abrir times.csv\n");
        return 1; 
    }
    //variaveis que vão ser lidas no while pra alocar dados a lista
    int id_time;
    char time_nome[50];
    TeamList *tl = tl_create();
    if (tl == NULL) {
        printf("falha ao criar lista de times\n");
        fclose(ft);
        return 1;
    }
    fscanf(ft, "%*[^\n]\n"); //pra descartar a primeira linha
    while (fscanf(ft, " %d , %49[^,\r\n]", &id_time, time_nome) == 2){
        //criar o time, tratar erro, dar append no tl
        Team *t = team_create(id_time, time_nome);
        if (t == NULL) {
            printf("falha na criação da variavel time\n");
            tl_free(tl);
            fclose(ft);
            return 1;
        }
        tl_append(tl, t);
    }
    fclose(ft);

    //area dedicada aos arquivos das partidas
    FILE *fm = fopen("partidas.csv", "r");
    if (fm == NULL){
        printf("erro ao abrir partidas.csv\n");
        tl_free(tl);
        return 1;
    }
    MatchList *ml = ml_create();
    if (ml == NULL) {
        printf("falha ao criar lista de partidas\n");
        tl_free(tl);
        fclose(fm);
        return 1;
    }
    //por questões organizacionais, eu vou declarar os ids usados nas partidas aqui
    int id_partida, time1, time2, pontos_t1, pontos_t2;
    fscanf(fm, "%*[^\n]\n");
    while (fscanf(fm, " %d , %d , %d , %d , %d", &id_partida, &time1, &time2, &pontos_t1, &pontos_t2) == 5){
        //criar match, tratar erro, dar append no ml
        Match *m = Match_Create(id_partida, time1, time2, pontos_t1, pontos_t2);
        if (m == NULL) {
            printf("falha na criação de match\n");
            ml_free(ml);
            tl_free(tl);
            fclose(fm);
            return 1;
        }
        ml_insert(ml, m);
    }
    fclose(fm);

    //Apuração: percorre as partidas e, para cada uma, atualiza as estatísticas dos dois times envolvidos.
    league_update_data(ml, tl);

    //Classificação: ordena os times conforme os critérios da Seção 2.4.
    TeamList *lo = league_ordered_list(tl);
    if (lo == NULL) {
        printf("falha ao ordenar lista de times\n");
        ml_free(ml);
        return 1;
    }

    /*
    Relatório: imprime a tabela de classificação e o resumo do campeonato, e grava a tabela no
    arquivo classificacao.csv
    */
    FILE *classf = fopen("classificacao.csv", "w");
    if (classf == NULL){
        fprintf(stderr, "problema abrindo classificacao.csv\n");
        ml_free(ml);
        tl_free(lo);
        return 1;
    }

    //Lista para Leitura
    printf("%3s %2s %-*s %2s %2s %2s %3s %3s %3s %3s\n",
           "Pos", "ID", LARG_NOME, "Time", "V", "E", "D", "GM", "GS", "S", "PG");
    fprintf(classf, "Pos,ID,Time,V,E,D,GM,GS,S,PG\n");

    Team *campeao_ou_lider = NULL;
    Team *melhor_ataque = NULL;
    Team *melhor_defesa = NULL;

    int pos = 1;
    for (TeamNode *curr = tl_first(lo); curr != NULL; curr = tl_next(curr)){
        Team *t = tl_node_team(curr); // após ajustar retorno para Team* no teamlist.h/.c
        int id = team_id(t);
        const char *nome = team_name(t);
        int v = team_wins(t);
        int e = team_draws(t);
        int d = team_losses(t);
        int gm = team_goals_scored(t);
        int gs = team_goals_conceded(t);
        int s = team_goal_diff(t);
        int pg = team_points(t);

        // O printf conta bytes: somamos a diferença (bytes - caracteres) à largura.
        int largura = LARG_NOME + (int)strlen(nome) - utf8_len(nome);
        printf("%3d %2d %-*s %2d %2d %2d %3d %3d %3d %3d\n",
               pos, id, largura, nome, v, e, d, gm, gs, s, pg);

        fprintf(classf, "%d,%d,%s,%d,%d,%d,%d,%d,%d,%d\n",
                pos, id, nome, v, e, d, gm, gs, s, pg);

        if (pos == 1) {
            campeao_ou_lider = t;
        }
        if (melhor_ataque == NULL || gm > team_goals_scored(melhor_ataque)) {
            melhor_ataque = t;
        }
        if (melhor_defesa == NULL || gs < team_goals_conceded(melhor_defesa)) {
            melhor_defesa = t;
        }

        pos++;
    }
    fclose(classf);

    int partidas_disputadas = 0;
    int maior_diff = -1;
    int maior_goleada_id = -1;
    const char *goleada_t1_nome = "";
    const char *goleada_t2_nome = "";
    int goleada_g1 = 0;
    int goleada_g2 = 0;

    for (MatchNode *mn = ml_first(ml); mn != NULL; mn = ml_next(mn)) {
        Match *m = ml_node_match(mn);
        int m_id = match_id(m);
        int g1 = goals_t1(m);
        int g2 = goals_t2(m);
        int diff = (g1 > g2) ? (g1 - g2) : (g2 - g1);

        partidas_disputadas++;

        // Como ml_insert insere na cabeça da lista, a ordem de leitura do arquivo
        // corresponde a IDs menores quando há empate na diferença de gols.
        if (diff > maior_diff || (diff == maior_diff && m_id < maior_goleada_id)) {
            Team *t1 = tl_find_by_id(lo, id_t1(m));
            Team *t2 = tl_find_by_id(lo, id_t2(m));
            if (t1 != NULL && t2 != NULL) {
                maior_diff = diff;
                maior_goleada_id = m_id;
                goleada_t1_nome = team_name(t1);
                goleada_t2_nome = team_name(t2);
                goleada_g1 = g1;
                goleada_g2 = g2;
            }
        }
    }

    const int TOTAL_PARTIDAS = 45;

    printf("\n===== Resumo do campeonato =====\n");
    printf("Partidas disputadas: %d de %d\n", partidas_disputadas, TOTAL_PARTIDAS);

    if (partidas_disputadas == 0) {
        printf("Aviso: nenhuma partida foi disputada.\n");
    } else {
        if (campeao_ou_lider != NULL) {
            const char *titulo = (partidas_disputadas == TOTAL_PARTIDAS)
                                 ? "Campeão"
                                 : "Líder";
            printf("%s: %s (%d pontos)\n",
                   titulo, team_name(campeao_ou_lider), team_points(campeao_ou_lider));
        }
        if (melhor_ataque != NULL) {
            printf("Melhor ataque: %s (%d gols marcados)\n",
                   team_name(melhor_ataque), team_goals_scored(melhor_ataque));
        }
        if (melhor_defesa != NULL) {
            printf("Melhor defesa: %s (%d gols sofridos)\n",
                   team_name(melhor_defesa), team_goals_conceded(melhor_defesa));
        }
        if (maior_diff >= 0) {
            printf("Maior goleada: %s %d x %d %s\n",
                   goleada_t1_nome, goleada_g1, goleada_g2, goleada_t2_nome);
        }
    }

    ml_free(ml);
    tl_free(lo);

    return 0;
}
