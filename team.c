#include "team.h"
#include <stdlib.h>
#include <string.h>

struct team {
    int id;
    char *name;
    int wins;
    int draws;
    int losses;
    int goals_scored;
    int goals_conceded;
};

Team *team_create(int id, const char *name) {
    Team *t = malloc(sizeof(struct team));
    if (t == NULL) return NULL;

    t->id = id;
    t->name = malloc(strlen(name) + 1);
    if (t->name == NULL) {
        free(t);
        return NULL;
    }
    strcpy(t->name, name);

    t->wins = 0;
    t->draws = 0;
    t->losses = 0;
    t->goals_scored = 0;
    t->goals_conceded = 0;
    return t;
}

int team_id(Team *t) { return t->id; }

const char *team_name(Team *t) { return t->name; }

int team_wins(Team *t) { return t->wins; }

int team_draws(Team *t) { return t->draws; }

int team_losses(Team *t) { return t->losses; }

int team_goals_scored(Team *t) { return t->goals_scored; }

int team_goals_conceded(Team *t) { return t->goals_conceded; }


void team_free(Team *t) {
    if (t == NULL) return;
    free(t->name);
    free(t);
}

void team_result(Team *t, int scored_g, int conceded_g){
    if (conceded_g > scored_g) t->losses++;
    else if (scored_g > conceded_g) t->wins++;
    else t->draws++;

    t->goals_scored += scored_g;
    t->goals_conceded += conceded_g;
}

int team_goal_diff(Team *t) { return t->goals_scored - t->goals_conceded; }

int team_points(Team *t) { return (t->wins * 3) + t->draws; }

//Return 1 if team a > team b. 0 otherwise.
int team_compare_rank(Team *ta, Team *tb) {
    if (team_points(ta) > team_points(tb)) { return 1;}
    else if  (team_points(tb) > team_points(ta)) { return 0;}
    else if (team_wins(ta) > team_wins(tb)) { return 1;}
    else if (team_wins(tb) > team_wins(ta)) { return 0;}
    else if (team_goal_diff(ta) > team_goal_diff(tb)) { return 1;}
    else if (team_goal_diff(tb) > team_goal_diff(ta)) { return 0;}
    else if (team_goals_scored(ta) > team_goals_scored(tb)) { return 1;}
    else if (team_goals_scored(tb) > team_goals_scored(ta)) { return 0;}
    else if (team_id(ta) < team_id(tb)) {return 1;}
    else { return 0;}
}