#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "game.h"
#include "utils.h"

#define RESET       "\x1B[0m"
#define BOLD        "\x1B[1m"
#define WHITE_FG    "\x1B[37m"
#define BLACK_FG    "\x1B[30m"

#define BG_EMPTY    "\x1B[48;5;250m"
#define BG_2        "\x1B[48;5;255m"
#define BG_4        "\x1B[48;5;253m"
#define BG_8        "\x1B[48;5;215m"
#define BG_16       "\x1B[48;5;208m"
#define BG_32       "\x1B[48;5;203m"
#define BG_64       "\x1B[48;5;196m"
#define BG_128      "\x1B[48;5;227m"
#define BG_256      "\x1B[48;5;226m"
#define BG_512      "\x1B[48;5;220m"
#define BG_1024     "\x1B[48;5;214m"
#define BG_2048     "\x1B[48;5;220m"

void  kill_handler(int s);


void print_tile(int val) {
    if (val == 0) {
        printf("|" BG_EMPTY "      " RESET);
        return;
    }

    char *bg_color;
    char *fg_color = BLACK_FG;

    switch (val) {
        case 2:    bg_color = BG_2; break;
        case 4:    bg_color = BG_4; break;
        case 8:    bg_color = BG_8; fg_color = WHITE_FG; break;
        case 16:   bg_color = BG_16; fg_color = WHITE_FG; break;
        case 32:   bg_color = BG_32; fg_color = WHITE_FG; break;
        case 64:   bg_color = BG_64; fg_color = WHITE_FG; break;
        case 128:  bg_color = BG_128; break;
        case 256:  bg_color = BG_256; break;
        case 512:  bg_color = BG_512; break;
        case 1024: bg_color = BG_1024; break;
        case 2048: bg_color = BG_2048; fg_color = WHITE_FG; break;
        default:   bg_color = BG_64; fg_color = WHITE_FG; break;
    }

    printf("|%s%s %4d %s", bg_color, fg_color, val, RESET);
}
int fd;

int main(int argc, char *argv[]){
    if (argc != 2) {
        fprintf(stderr, "utilisation: affichage <fd>\n");
        exit(EXIT_FAILURE);
    }

    fd = atoi(argv[1]);
    game g;


    struct sigaction killsig;
    my_sigaction(&killsig,kill_handler,SIGINT);


    while (read(fd, &g, sizeof(game)) > 0) {
        printf("\033[H\033[J"); 

        printf(BOLD "\n   === 2048 MiaouEntreprise ===\n\n" RESET);
        printf(BOLD "   SCORE : \x1B[33m%d\n\n" RESET, g.scores);
        
        printf("   ---------------------------\n");
        for (int i = 0; i < 4; i++) {
            printf("   ");
            for (int j = 0; j < 4; j++) {
                print_tile(g.tab[i * 4 + j]);
            }
            printf("|\n   ---------------------------\n");
        }

        if (g.gamestate == WIN) {
            printf("\n\x1B[32m" BOLD "   *** VICTOIRE ! TU AS ATTEINT %d ! ***\n" RESET,WINCONDITION);
        } else if (g.gamestate == LOOSE) {
            printf("\n\x1B[31m" BOLD "   *** GAME OVER : PLUS DE COUPS POSSIBLES ***\n" RESET);
        } else {
            printf("\n   (z=HAUT, s=BAS, q=GAUCHE, d=DROITE. Ctrl+C pour quitter)\n");
        }
    }
    printf("\x1B[0m\n");
    return 0;
}

void  kill_handler(int s){
    close(fd);
    exit(EXIT_SUCCESS);
}
