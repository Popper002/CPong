#ifndef COMMON_H_PONG
#define COMMON_H_PONG

#include "raylib/src/raylib.h" // Libreria grafica raylib
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <math.h>
#include <unistd.h>



typedef enum
{
    GAMEOVER, 
    GAMESTART,
    STOP,
    HOME
}GAMESTATE; 
GAMESTATE Gamestate; 

#endif