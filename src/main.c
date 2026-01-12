#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
int main()
{
    printf("Main lancé\n");

    int ret;
    if((ret = fork()) < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    } else if(ret == 0) {
        // Processus fils


        char *args[] = {"./bin/2048", NULL};
        execv(args[0], args);
        perror("execv");
        exit(EXIT_FAILURE);


    } else {


        // Processus père
        int status;
        waitpid(ret, &status, 0);
        if(WIFEXITED(status)) {
            printf("Le processus 2048 c'est terminé avec le code %d\n", WEXITSTATUS(status));
        } else {
            printf("Le processus 2048 ne c'est pas terminé normalement\n");
        }

        
    }


    return 0;
}
