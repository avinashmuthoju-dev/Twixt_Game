#ifndef LINKS_H
#define LINKS_H

#include "board.h"

#define MAX_LINKS 2000

typedef struct{
    int r1,c1,r2,c2;
} link;
extern link red_links[MAX_LINKS];
extern int red_link_count;
extern link blue_links[MAX_LINKS];
extern int blue_link_count;
int check_redlink(int r,int c);
int check_bluelink(int r,int c);
void new_links(int r,int c,char color);
int check_linked(char color, int r1, int c1, int r2, int c2);

#endif
