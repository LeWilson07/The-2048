#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#include "utils.h"





int fd;
int ret;


void restore_terminal() {
    system("/bin/stty icanon echo");
}

void handle_sigint(int sig)
{
    restore_terminal();
    close(fd);
    kill(ret,SIGINT);
    exit(EXIT_SUCCESS);

}


int main()
{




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
        //juste icanon : désactive la validation avec entrée et echo : affiche pas les lettre quand tu les presses
        system("/bin/stty -icanon -echo");

        char c;
        int dir;


    while (1)
        {
            // getchar() lit directement un caractère
            c = getchar(); 

            dir = -1; 
            //les flèche renvoie 3 caractères a la suite, le 3ème est celui qui nous interesse pour savoir la dir
            if (c == 27) { 
                getchar(); 
                
                switch(getchar()) { 
                    case 'A': dir = UP;    break; 
                    case 'B': dir = DOWN;  break; 
                    case 'C': dir = RIGHT; break; 
                    case 'D': dir = LEFT;  break; 
                }
            }
            // zqsd
            else {
                switch (c)
                {
                    case 'z': dir = UP;    break;
                    case 's': dir = DOWN;  break;
                    case 'q': dir = LEFT;  break;
                    case 'd': dir = RIGHT; break;
                }
            }


            if (dir != -1) {
                int n = write(fd, &dir, sizeof(int));
                if(n < 0){
                    perror("Write");
                }
            }
        }
    }


    return 0;
}
