#include <stdint.h>
#include <stdbool.h>
#include "utils.h"

//state of the game
#define PLAYING 0
#define WIN 1
#define LOOSE 2

#define WINCONDITION  2048

typedef struct game
{
    int tab[16];
    status gamestate;
    int scores;
}game;


void init_game(game *g);
bool check_end_game(const game *g);
bool check_victory(const game *g);
void end_game(game *g);


void set_val(game *g,int i, int j);
int get_val(const game *g ,int i , int j);

int get_random_empty_index(game *g);


bool move_and_score(game *g, direction direction);

void print_debug_tab(game *g);

bool slide_and_merge(int line[4], int *score);

bool has_possible_merge(const game *g);

bool has_empty_cell(const game *g);