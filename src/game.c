
#include "game.h"
#include <stdio.h>
void init_game(game *g){
    memset(g->tab,0,sizeof(g->tab));
    g->gamestate = 0;
    g->scores = 0;
}

bool check_end_game(const game *g)
{
    if (has_empty_cell(g))
        return false;

    if (has_possible_merge(g))
        return false;

    return true;
}

bool check_victory(const game *g)
{
    for (int i = 0; i < 16; i++)
    {
        if (g->tab[i] == 2048)
            return true;
    }
    return false;
}

void end_game(game *g);


void set_val(game *g, int i, int j)
{
    g->tab[i * 4 + j] = 0;
}

int get_val(const game *g, int i, int j)
{
    return g->tab[i * 4 + j];
}




void print_debug_tab(game *g)
{
    int i, j;

    printf("----- DEBUG GRID -----\n");
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            printf("%4d ", g->tab[i * 4 + j]);
        }
        printf("\n");
    }
    printf("----------------------\n");
}


int get_random_empty_index(game *g)
{
    int empty_indices[16];
    int count = 0;
    int i;

    for (i = 0; i < 16; i++)
    {
        if (g->tab[i] == 0)
        {
            empty_indices[count] = i;
            count++;
        }
    }

    if (count == 0)
        return -1;

    return empty_indices[rand() % count];
}


bool slide_and_merge(int line[4], int *score)
{
    int tmp[4] ={0};
    int i, j = 0;
    bool changed = false;

    for (i = 0; i < 4; i++){
        if (line[i] != 0){
            tmp[j++] = line[i];
        }
    }

    for (i = 0; i < 3; i++)
    {
        if (tmp[i] != 0 && tmp[i] == tmp[i + 1])
        {
            tmp[i] *= 2;
            *score += tmp[i];
            tmp[i + 1] = 0;
             changed = true;
        }
    }

    int final[4] ={0};
    j = 0;
    for (i = 0; i < 4; i++){
        if (tmp[i] != 0){
            final[j++] = tmp[i];
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (line[i] != final[i]){
            changed = true;
        }
        line[i] = final[i];
    }
    return changed;
}


bool move_and_score(game *g, direction direction)
{
    printf("move and score\n");
    bool moved = false;
    int i, j;
    int line[4];

    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            switch (direction)
            {
            case LEFT:
                line[j] = g->tab[i * 4 + j];
                break;
            case RIGHT:
                line[j] = g->tab[i * 4 + (3 - j)];
                break;
            case UP:
                line[j] = g->tab[j * 4 + i];
                break;
            case DOWN:
                line[j] = g->tab[(3 - j) * 4 + i];
                break;
            }
        }

        if (slide_and_merge(line, &g->scores))
            moved = true;

        for (j = 0; j < 4; j++)
        {
            switch (direction)
            {
            case LEFT:
                g->tab[i * 4 + j] = line[j];
                break;
            case RIGHT:
                g->tab[i * 4 + (3 - j)] = line[j];
                break;
            case UP:
                g->tab[j * 4 + i] = line[j];
                break;
            case DOWN:
                g->tab[(3 - j) * 4 + i] = line[j];
                break;
            }
        }
    }

    if (moved)
    {
        int idx = get_random_empty_index(g);
        if (idx != -1){
            if ((rand() % 2) == 0) { 
              g->tab[idx] = 4;
            } else {
                g->tab[idx] = 2;
            }
        }
    }

    return moved;
}


bool has_possible_merge(const game *g)
{
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            int current = g->tab[i * 4 + j];

            // Droite
            if (j < 3 && current == g->tab[i * 4 + (j + 1)])
                return true;

            // Bas
            if (i < 3 && current == g->tab[(i + 1) * 4 + j])
                return true;
        }
    }
    return false;
}


bool has_empty_cell(const game *g)
{
    for (int i = 0; i < 16; i++)
    {
        if (g->tab[i] == 0)
            return true;
    }
    return false;
}





