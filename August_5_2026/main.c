#include "Game.h"

int main()
{
    TheGame* game = (TheGame*)malloc(sizeof(TheGame));
    Loop(game);  
    free(game);  
}