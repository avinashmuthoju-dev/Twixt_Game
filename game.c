#include <string.h>
#include "board.h"
#include "links.h"
#include "game.h"

int visited[boardsize][boardsize];
int Kx[8]={2,2,-2,-2,1,1,-1,-1};
int Ky[8]={1,-1,1,-1,2,-2,2,-2};
int cross_linkCheck(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4){
    if ((x1 == x3 && y1 == y3) || (x1 == x4 && y1 == y4) || (x2 == x3 && y2 == y3) || (x2 == x4 && y2 == y4))
        return 0;
    long long v1 = (long long)(x2 - x1) * (y3 - y1) - (long long)(y2 - y1) * (x3 - x1);
    long long v2 = (long long)(x2 - x1) * (y4 - y1) - (long long)(y2 - y1) * (x4 - x1);
    long long v3 = (long long)(x4 - x3) * (y1 - y3) - (long long)(y4 - y3) * (x1 - x3);
    long long v4 = (long long)(x4 - x3) * (y2 - y3) - (long long)(y4 - y3) * (x2 - x3);
    if (((v1 > 0 && v2 < 0) || (v1 < 0 && v2 > 0)) && ((v3 > 0 && v4 < 0) || (v3 < 0 && v4 > 0)))
        return 1;
    return 0;
}
int check_cross_existing_link(char color,int r1,int c1,int r2,int c2){
    (void)color;
    for(int i=0;i<red_link_count;i++){
        if(cross_linkCheck(c1,r1,c2,r2,
                           red_links[i].c1, red_links[i].r1,
                           red_links[i].c2, red_links[i].r2))
            return 1;
    }
    for(int i=0; i<blue_link_count;i++){
        if(cross_linkCheck(c1,r1,c2,r2, blue_links[i].c1, blue_links[i].r1, blue_links[i].c2, blue_links[i].r2))
            return 1;
    }
    return 0;
}
int red_path(int r,int c){
    if(r < 1 || r >= boardsize || c < 1 || c >= boardsize) return 0;
    if(board[r][c]!='R') return 0;
    if(visited[r][c]) return 0;
    visited[r][c]=1;
    if(r==boardsize-1) return 1;
    for(int i=0;i<8;i++){
        int next_row=r+Kx[i];
        int next_col=c+Ky[i];
        if(next_row>=1 && next_row<boardsize && next_col>=1 && next_col<boardsize && 
            board[next_row][next_col]=='R' && 
            check_linked('R',r,c,next_row,next_col)){
            if (red_path(next_row,next_col)) return 1;
        }
    }
    return 0;
}
int red_wins(){
    for(int i=0;i<boardsize;i++)
        for (int j=0;j<boardsize;j++)
            visited[i][j] = 0;
    for(int j=1;j<boardsize;j++) {
        if(board[1][j]=='R'){
            if(red_path(1,j)) return 1;
        }
    }
    return 0;
}
int blue_path(int r, int c) {
    if(r<1 ||r>=boardsize || c<1 || c>=boardsize) return 0;
    if(board[r][c]!='B')  return 0;
    if(visited[r][c]) return 0;
    visited[r][c]=1;
    if(c==boardsize-1) return 1;
    for(int i=0;i<8;i++){
        int next_row = r+Kx[i];
        int next_col = c+Ky[i];
        if(next_row>=1 && next_row<boardsize && next_col>=1 && next_col<boardsize && board[next_row][next_col]=='B' && 
            check_linked('B',r,c,next_row,next_col)){
            if(blue_path(next_row,next_col)) return 1;
        }
    }  
    return 0;
}
int blue_wins(){
    for(int i=0;i<boardsize;i++)
        for(int j=0;j<boardsize;j++)
            visited[i][j] = 0;
    for(int i=1;i<boardsize;i++){
        if(board[i][1]=='B'){
            if(blue_path(i,1)) return 1;
        }
    }
    return 0;
}
