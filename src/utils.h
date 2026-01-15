#define UP 0
#define DOWN 1
#define LEFT 2
#define RIGHT 3
#define QUIT -1

#define PIPE_NAME "moov"

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdbool.h>

typedef uint8_t direction;
typedef uint8_t status;

int my_sigaction(struct sigaction * sa,void  func(int),int SIGNAL );