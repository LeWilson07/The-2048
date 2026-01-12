#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define QUIT -1

#define PIPE_NAME "moov"


#include <stdint.h>
#include <stdbool.h>


typedef uint8_t status;
typedef uint8_t direction;



typedef struct game
{
    int tab[16];
    status gamestate;
    int scores;
}game;

void init_game(game *g);
bool check_end_game(const game *g);
void end_game(game *g);

void set_val(game *g,int i, int j);
int get_val(const game *g ,int i , int j);

void print_debug_tab(game *g);

int get_random_empty_index(game *g);


bool move_and_score(game *g, direction direction);

bool slide_and_merge(int line[4], int *score);