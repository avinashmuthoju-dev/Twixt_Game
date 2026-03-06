#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "links.h"

extern int visited[boardsize][boardsize];
extern int Kx[8];
extern int Ky[8];

int cross_linkCheck(int x1, int y1, int x2, int y2,int x3, int y3, int x4, int y4);
int check_cross_existing_link(char color,int r1,int c1,int r2,int c2);
int red_path(int r,int c);
int red_wins();
int blue_path(int r,int c);
int blue_wins();

#endif
