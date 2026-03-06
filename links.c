#include "links.h"
#include "game.h"

link red_links[MAX_LINKS];
int red_link_count=0;
link blue_links[MAX_LINKS];
int blue_link_count=0;

int check_redlink(int r,int c){
    for(int i=0;i<red_link_count;i++) {
        if((red_links[i].r1==r &&red_links[i].c1==c)|| (red_links[i].r2 ==r && red_links[i].c2==c)) {
            return 1;
        }
    }
    return 0;
}
int check_bluelink(int r,int c){
    for(int i=0;i<blue_link_count;i++){
        if((blue_links[i].r1==r && blue_links[i].c1== c) || (blue_links[i].r2==r && blue_links[i].c2== c)) {
            return 1;
        }
    }
    return 0;
}
void new_links(int r, int c, char color) {
    for (int i=0;i<8;i++) {
        int beside_row=r+Kx[i];
        int beside_col=c+Ky[i];
        if(beside_row>=1&&beside_row<boardsize && beside_col>=1&&beside_col<boardsize && board[beside_row][beside_col]==color){
            if(!check_cross_existing_link(color,r,c,beside_row,beside_col)){
                if(color=='R'){
                    if(red_link_count<MAX_LINKS){
                        red_links[red_link_count].r1=r;
                        red_links[red_link_count].c1=c;
                        red_links[red_link_count].r2=beside_row;
                        red_links[red_link_count].c2=beside_col;
                        red_link_count++;
                    }
                }
                else{
                    if(blue_link_count<MAX_LINKS){
                        blue_links[blue_link_count].r1=r;
                        blue_links[blue_link_count].c1=c;
                        blue_links[blue_link_count].r2=beside_row;
                        blue_links[blue_link_count].c2=beside_col;
                        blue_link_count++;
                    }
                }
            }
        }
    }
}
int check_linked(char color, int r1, int c1, int r2, int c2) {
    link* links;
    int count;      
    if(color=='R'){
        links=red_links;
        count=red_link_count;
    }else{
        links=blue_links;
        count=blue_link_count;
    }
    for(int i=0;i<count;i++){
        if((links[i].r1==r1 && links[i].c1==c1 && links[i].r2==r2 && links[i].c2==c2)|| 
            (links[i].r1==r2 && links[i].c1==c2 && 
             links[i].r2==r1 && links[i].c2==c1))
            return 1;
    }
    return 0;
}
