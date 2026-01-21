#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdbool.h>

#include "game.h"
#include "2048.h"
#include "utils.h"


void *moove_score_loop(void *arg);
void *goal_loop(void *arg);

void sig_move_handler(int sig);
void sig_goal_handler(int sig);

game g;
pthread_t MoveAndScore, Goal;
int current_direction;
bool ingame;
int pipe_fd;
int pipe_affichage[2];

void sig_kill(int sig) { 
    ingame=false;
}



int main()
{
    struct sigaction sa_move, sa_goal,sa_kill;

 
    my_sigaction(&sa_kill,sig_kill,SIGINT);
    my_sigaction(&sa_move,sig_move_handler,SIGUSR1);
    my_sigaction(&sa_goal,sig_goal_handler,SIGUSR1);

    // // Handler pour Goal
    // memset(&sa_goal, 0, sizeof(sa_goal));
    // sa_goal.sa_handler = sig_goal_handler;
    // sigaction(SIGUSR2, &sa_goal, NULL);

    // // Handler pour Move & Score
    // memset(&sa_move, 0, sizeof(sa_move));
    // sa_move.sa_handler = sig_move_handler;
    // sigaction(SIGUSR1, &sa_move, NULL);

    // Création pipe anonyme
    if (pipe(pipe_affichage) == -1) {
        perror("pipe affichage");
        exit(EXIT_FAILURE);
    }

    pid_t pid = fork();
    if(pid<0){
        perror("fork dans 20248");
    }
    if (pid == 0) {
        // FILS : affichage
        close(pipe_affichage[1]);  

        char fd_str[10];
        sprintf(fd_str, "%d", pipe_affichage[0]);

        char *args[] = {
            "./bin/affichage",
            fd_str,
            NULL
        };

        execv(args[0], args);
        perror("execv");
        exit(EXIT_FAILURE);
    }


    close(pipe_affichage[0]);

    srand(time(NULL));
    init_game(&g);
    g.tab[2] = 2;
    ingame = true;

    // Création des threads
    pthread_create(&MoveAndScore, NULL, moove_score_loop, NULL);
    pthread_create(&Goal, NULL, goal_loop, NULL);

    printf("2048 lancé\n");
    write(pipe_affichage[1], &g, sizeof(game));

    // Ouverture FIFO
    mkfifo(PIPE_NAME, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);


    pipe_fd = open(PIPE_NAME, O_RDONLY);
    if(pipe_fd < 0) { perror("open"); exit(EXIT_FAILURE); }

    int dir;
    while(ingame)
    {
        if(read(pipe_fd, &dir, sizeof(int)) <= 0) continue;

        if(dir == -1)
        {
            ingame = false;
            pthread_kill(MoveAndScore, SIGUSR1);
            pthread_kill(Goal, SIGUSR1);
            break;
        }

        current_direction = dir;
        pthread_kill(MoveAndScore, SIGUSR1); // réveiller le thread Move
    }

    close(pipe_fd);

    pthread_join(MoveAndScore, NULL);
    pthread_join(Goal, NULL);

    kill(getppid(), SIGINT);
    kill(pid, SIGINT);
    close(pipe_affichage[1]);
    return EXIT_SUCCESS;
}

// Thread Move & Score
void *moove_score_loop(void *arg)
{

    while(ingame)
    {
        pause(); // attend SIGUSR1
        if(!ingame) break;

        if (move_and_score(&g, current_direction)) {
            pthread_kill(Goal, SIGUSR1); 
        }

    }
    return NULL;
}

// Thread Goal
void *goal_loop(void *arg)
{
    while(ingame)
    {
        pause(); // attend SIGUSR1
        if(!ingame) break;

        if (check_victory(&g)) {
            g.gamestate = WIN;
            ingame = false;
        }
        else if (check_end_game(&g)) {
            g.gamestate = LOOSE;
            ingame = false;
        }
        if (write(pipe_affichage[1], &g, sizeof(game)) < 0) {
            perror("write pipe affichage");
        }

    }
    return NULL;
}


// Handlers vides pour débloquer pause()
void sig_move_handler(int sig) { }
void sig_goal_handler(int sig) { }