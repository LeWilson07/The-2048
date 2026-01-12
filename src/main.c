#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "utils.h"





int fd;

void handle_sigint(int sig)
{
    int quit = -1;
    write(fd, &quit, sizeof(int));
    close(fd);
    exit(0);
}


int main()
{
    printf("Main lancé\n");

    int ret;


    mkfifo(PIPE_NAME,  S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);


    if((ret = fork()) < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else 
    if(ret == 0) {
        char *args[] = {"./bin/2048", NULL};
        execv(args[0], args);
        perror("execv");
        exit(EXIT_FAILURE);
    } else {


        // Processus père

        fd = open(PIPE_NAME, O_WRONLY);

        if (fd < 0)
        {
            perror("open moov");
            exit(EXIT_FAILURE);
        }

        struct sigaction sa;
        sa.sa_handler = handle_sigint;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = 0;
        sigaction(SIGINT, &sa, NULL);

        char c;
        int dir;

        printf("z=UP s=DOWN q=LEFT d=RIGHT Ctrl+C=quit\n");

        while (1)
        {
            scanf(" %c", &c);

            switch (c)
            {
            case 'z': dir = UP; break;
            case 's': dir = DOWN; break;
            case 'q': dir = LEFT; break;
            case 'd': dir = RIGHT; break;
            default: continue;
            }

            int n =write(fd, &dir, sizeof(int));
            if(n<0){
                perror("Write");
            }
        }
    
    }


    return 0;
}
