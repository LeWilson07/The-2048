#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "utils.h"





int fd;
int ret;

void handle_sigint(int sig)
{
    printf("Aurevoir\n");
    close(fd);
    kill(ret,SIGINT);
    exit(EXIT_SUCCESS);

}


int main()
{
    printf("Main lancé\n");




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
        // memset(&sa, 0, sizeof(sa));
        // sa.sa_handler = handle_sigint;
        // sigaction(SIGINT, &sa, NULL);
        my_sigaction(&sa,handle_sigint,SIGINT);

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
