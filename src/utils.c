#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdbool.h>


int my_sigaction(struct sigaction * sa,void  func(int),int SIGNAL ){
    memset(sa, 0, sizeof(*sa));    
    sa->sa_handler = func;
    int error_code =sigaction(SIGNAL, sa, NULL);
    if(error_code){
        perror(" my_sigaction sigaction");
    }
    return error_code;
}